#!/usr/bin/env python3
"""Tests for the public-branch check (hstpublic.py check_tree), on a throwaway git repository. No game data."""
from __future__ import annotations

import contextlib
import io
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstpublic as P  # noqa: E402


class CheckTreeTests(unittest.TestCase):
    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.repo = Path(self.tmp.name)
        for args in (("init", "-q"), ("config", "user.email", "t@example.invalid"), ("config", "user.name", "t")):
            self.git(*args)
        self.write("ORIGINS.json", "{}\n")
        self.write("README.md", "public\n")

    def tearDown(self) -> None:
        self.tmp.cleanup()

    def git(self, *args: str) -> str:
        return subprocess.run(["git", *args], cwd=self.repo, check=True, capture_output=True, text=True).stdout

    def write(self, rel: str, text: str) -> None:
        (self.repo / rel).parent.mkdir(parents=True, exist_ok=True)
        (self.repo / rel).write_text(text, encoding="utf-8")

    def check(self) -> tuple[int, int]:
        """(worktree check, commit check) exit statuses after committing everything."""
        self.git("add", "-A")
        self.git("commit", "-q", "-m", "publish")
        with contextlib.redirect_stderr(io.StringIO()), mock.patch.object(P, "ROOT", self.repo):
            return P.check_tree(self.repo, None), P.check_tree(None, "HEAD")

    def test_a_public_tree_passes(self) -> None:
        self.assertEqual(self.check(), (0, 0))

    def test_maintainer_only_files_are_refused(self) -> None:
        # `sync` stages the whole public worktree (`git add -A`), so an untracked maintainer-only file there (the
        # accepted ledger, a lane brief) would be committed; the check is the last gate before the commit and the push
        for rel in ("data/accepted-ledger.jsonl", "docs/LANE-TASK.md", "docs/research/notes.md", "tools/hstlane.py",
                    "tools/hooks/pre-push"):
            with self.subTest(rel=rel):
                self.write(rel, "maintainer only\n")
                self.assertEqual(self.check(), (1, 1))
                self.git("rm", "-q", rel)
                self.git("commit", "-q", "-m", "drop")


TOOLS = Path(__file__).resolve().parent


@unittest.skipUnless((TOOLS / "hooks" / "pre-push").is_file(),
                     "tools/hooks/pre-push is the maintainers' own hook and is never published, so this tree has none to test")
class FigureGuardTests(unittest.TestCase):
    """The never-lower guard of tools/hstrelease.py step 3 at the push: the versioned pre-push hook
    (tools/hooks/pre-push, installed here with `hstpublic.py install-hook`) runs `hstpublic.py check-figures` on the
    tip of every push to main, against the main the push replaces as the remote pushed to advertises it. Temporary
    repositories and a local bare remote; the hook text is the versioned one with only its public root commit set to
    this repository's."""

    def setUp(self) -> None:
        import test_hstrelease as T
        self.T = T
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.base = Path(self.tmp.name)
        self.repo, self.origin = self.base / "repo", self.base / "origin.git"
        self.git(self.base, "init", "-q", "--bare", str(self.origin))
        self.git(self.base, "init", "-q", "-b", "public", str(self.repo))
        for args in (("config", "user.email", "t@example.invalid"), ("config", "user.name", "t"),
                     ("config", "core.autocrlf", "false"), ("remote", "add", "origin", str(self.origin))):
            self.git(self.repo, *args)
        # the hook runs the tools of the repository it guards (the root of the shared .git)
        shutil.copytree(TOOLS, self.repo / "tools", ignore=shutil.ignore_patterns("__pycache__"))
        (self.repo / ".git" / "info" / "exclude").write_text("tools/\n", encoding="utf-8")
        self.commit({"ORIGINS.json": "{}\n", **T.published(), T.FIX: T.corrections(),
                     "docs/PROGRESS.md": T.note_of(None)}, "published")
        root = self.git(self.repo, "rev-parse", "HEAD").strip()
        hook = self.repo / "tools" / "hooks" / "pre-push"
        text, n = re.subn(r"(?m)^PUBLIC_ROOT=[0-9a-f]{40}$", f"PUBLIC_ROOT={root}", hook.read_text(encoding="utf-8"))
        self.assertEqual(n, 1)
        hook.write_bytes(text.encode("utf-8"))
        r = subprocess.run([sys.executable, str(self.repo / "tools" / "hstpublic.py"), "install-hook"], cwd=self.repo,
                           capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stderr)
        rc, err = self.push()                                   # an empty remote has no main to compare with ...
        self.assertNotEqual(rc, 0)
        self.assertIn("has no main", err)
        self.assertEqual(self.push(first=True)[0], 0, "first publish")      # ... unless this is the first publish

    @staticmethod
    def git(cwd: Path, *args: str) -> str:
        return subprocess.run(["git", *args], cwd=cwd, check=True, capture_output=True, text=True).stdout

    def commit(self, files: dict[str, str | None], message: str = "sync", where: Path | None = None) -> None:
        where = where or self.repo
        for rel, text in files.items():
            if text is None:
                self.git(where, "rm", "-q", rel)
                continue
            (where / rel).parent.mkdir(parents=True, exist_ok=True)
            (where / rel).write_text(text, encoding="utf-8")
        self.git(where, "add", "-A")
        self.git(where, "commit", "-q", "-m", message)

    def push(self, target: str = "origin", ref: str = "public:main", first: bool = False) -> tuple[int, str]:
        env = {k: v for k, v in os.environ.items() if k != "HST_FIRST_PUBLISH"}
        if first:
            env["HST_FIRST_PUBLISH"] = "1"
        r = subprocess.run(["git", "push", "-q", target, ref], cwd=self.repo, capture_output=True, text=True,
                           env=dict(env, GIT_TERMINAL_PROMPT="0"))
        return r.returncode, r.stdout + r.stderr

    def served(self, rel: str = "docs/milestones.json") -> str:
        return self.git(self.origin, "show", f"main:{rel}")

    def lowered(self, rebuild: float = 21.5) -> dict[str, str]:
        return {self.T.MS: json.dumps(self.T.milestones(rebuild))}

    def refused(self, expect: str, **push) -> None:
        before = self.git(self.origin, "rev-parse", "main")
        rc, err = self.push(**push)
        self.assertNotEqual(rc, 0, err)
        self.assertIn(expect, err)
        self.assertEqual(self.git(self.origin, "rev-parse", "main"), before)

    def clone(self) -> Path:
        other = self.base / "other"
        self.git(self.base, "clone", "-q", "-b", "main", str(self.origin), str(other))
        for args in (("config", "user.email", "t@example.invalid"), ("config", "user.name", "t")):
            self.git(other, *args)
        return other

    def test_a_hand_sync_that_lowers_a_figure_is_refused(self) -> None:
        self.commit(self.lowered())
        self.refused(f"{self.T.MS} psp-rebuild.progress: 22.1 published, now 21.5")

    def test_a_hand_sync_that_raises_or_keeps_the_figures_passes(self) -> None:
        self.commit(self.lowered(23.0))
        self.commit({"README.md": "docs only\n"}, "docs")
        self.assertEqual(self.push(), (0, ""))
        self.assertIn("23", self.served())

    def test_a_deleted_figure_file_is_refused(self) -> None:
        self.commit({self.T.OBJ: None}, "drop the report")
        self.refused(f"{self.T.OBJ}: published, now missing")

    def test_a_drop_with_its_recorded_correction_passes(self) -> None:
        T = self.T
        fix = T.corrections(T.entry(T.CorrectionTests.ALL_CODE))
        self.commit({**self.lowered(), T.FIX: fix, "docs/PROGRESS.md": T.note_of(None)})
        self.refused("does not list exactly the corrections")            # the note must list it, as step 3 requires
        self.commit({"docs/PROGRESS.md": T.note_of(fix)})
        self.assertEqual(self.push()[0], 0)

    def test_a_fast_forward_to_a_commit_another_remote_branch_holds_is_refused(self) -> None:
        # the hook's per-commit check skips every commit a branch of origin already holds; the tip is checked anyway
        other = self.clone()
        self.commit(self.lowered(), "lowered on a cloud branch", other)
        self.git(other, "push", "-q", "origin", "HEAD:refs/heads/claude/x")
        self.git(self.repo, "fetch", "-q", "origin")
        self.git(self.repo, "merge", "-q", "--ff-only", "origin/claude/x")
        self.refused(f"{self.T.MS} psp-rebuild.progress: 22.1 published, now 21.5")

    def test_a_merge_that_keeps_the_older_local_figures_is_refused(self) -> None:
        other = self.clone()
        self.commit(self.lowered(25.0), "published elsewhere", other)
        self.git(other, "push", "-q", "origin", "HEAD:main")
        self.git(self.repo, "fetch", "-q", "origin")
        self.git(self.repo, "merge", "-q", "-s", "ours", "-m", "merge, keeping the local figures", "origin/main")
        self.refused(f"{self.T.MS} psp-rebuild.progress: 25 published, now 22.1")

    def test_the_baseline_is_the_push_target_not_origin(self) -> None:
        # origin points at a repository without main (the private backup, say); the push goes to the public URL
        empty = self.base / "empty.git"
        self.git(self.base, "init", "-q", "--bare", str(empty))
        self.git(self.repo, "remote", "set-url", "origin", str(empty))
        self.commit(self.lowered())
        before = self.git(self.origin, "rev-parse", "main")
        rc, err = self.push(target=str(self.origin))
        self.assertNotEqual(rc, 0, err)
        self.assertIn(f"{self.T.MS} psp-rebuild.progress: 22.1 published, now 21.5", err)
        self.assertEqual(self.git(self.origin, "rev-parse", "main"), before)
        self.commit(self.lowered(23.0))
        self.assertEqual(self.push(target=str(self.origin))[0], 0)

    def test_a_docs_branch_on_an_older_base_is_not_compared(self) -> None:
        # a docs/* topic branch changes no figure and does not move main (the contribution check guards its merge)
        start = self.git(self.repo, "rev-parse", "HEAD").strip()
        self.commit(self.lowered(25.0))
        self.assertEqual(self.push()[0], 0)
        self.git(self.repo, "checkout", "-q", "-b", "docs/x", start)
        self.commit({"README.md": "docs\n"}, "docs")
        self.assertEqual(self.push(ref="docs/x:docs/x")[0], 0)

    def test_the_hook_refuses_tools_without_the_guard(self) -> None:
        public = self.repo / "tools" / "hstpublic.py"
        public.write_text(public.read_text(encoding="utf-8").replace("def check_figures", "def unused_figures"),
                          encoding="utf-8")
        self.commit(self.lowered(23.0))
        self.refused("no never-lower guard for a push to main")

    def test_an_unreadable_replaced_main_refuses(self) -> None:
        with mock.patch.object(P, "ROOT", self.repo):
            bad = P.check_figures("HEAD", "1" * 40, str(self.base / "gone.git"))
        self.assertEqual(len(bad), 1)
        self.assertIn("cannot read the main 111111111111", bad[0])

    def test_install_hook_keeps_a_different_hook(self) -> None:
        hooks = self.repo / ".git" / "hooks"
        (hooks / "pre-push").write_text("#!/bin/sh\nexit 0\n", encoding="utf-8")
        with mock.patch.object(P, "ROOT", self.repo), contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(P.install_hook(), 0)
        self.assertEqual((hooks / "pre-push").read_bytes(), P.HOOK.read_bytes())
        self.assertEqual([b.read_text(encoding="utf-8") for b in hooks.glob("pre-push.bak-*")], ["#!/bin/sh\nexit 0\n"])

    def test_install_hook_refuses_when_git_looks_for_hooks_elsewhere(self) -> None:
        dest = self.repo / ".git" / "hooks" / "pre-push"
        before = dest.read_bytes() if dest.exists() else None
        with mock.patch.object(P, "ROOT", self.repo):
            self.assertEqual(P.configured_hooks_path(), "")
        with mock.patch.object(P, "ROOT", self.repo), mock.patch.object(P, "configured_hooks_path", return_value="team/hooks"), \
                contextlib.redirect_stderr(io.StringIO()) as err:
            self.assertEqual(P.install_hook(), 1)
        self.assertRegex(err.getvalue(), "REFUSED: .* is set to team/hooks")
        self.assertEqual(dest.read_bytes() if dest.exists() else None, before)

    def test_install_hook_replaces_a_link_and_leaves_its_target(self) -> None:
        hooks = self.repo / ".git" / "hooks"
        for there in (True, False):                     # a link to a file, and one that points to nothing
            with self.subTest(target_exists=there):
                target = self.base / f"shared-{there}"
                if there:
                    target.write_text("someone else's hook\n", encoding="utf-8")
                (hooks / "pre-push").unlink(missing_ok=True)
                try:
                    os.symlink(target, hooks / "pre-push")
                except OSError as error:
                    self.skipTest(f"no symbolic links here: {error}")
                with mock.patch.object(P, "ROOT", self.repo), contextlib.redirect_stdout(io.StringIO()):
                    self.assertEqual(P.install_hook(), 0)
                self.assertFalse((hooks / "pre-push").is_symlink())
                self.assertEqual((hooks / "pre-push").read_bytes(), P.HOOK.read_bytes())
                self.assertEqual(target.read_text(encoding="utf-8") if there else target.exists(),
                                 "someone else's hook\n" if there else False)


if __name__ == "__main__":
    unittest.main()
