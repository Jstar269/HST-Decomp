#!/usr/bin/env python3
"""Maintainer tool: keep the public branch in step with the full working branch.

    python tools/hstpublic.py sync --worktree <public worktree> -m <commit message>
    python tools/hstpublic.py check <commit>          # used by the pre-push hook
    python tools/hstpublic.py check-figures <commit> --replaces <sha> --remote <url>   # the hook, for a push to main
    python tools/hstpublic.py install-hook            # install tools/hooks/pre-push

The maintainer's own repository has two branches. The local-only `full` branch tracks everything, including the
Sony SDK reconstructions that tools/hstpublish.py leaves out (EXCLUDED_CLASSES). The `public` branch, checked out
in a separate git worktree and pushed as the remote's `main`, only ever receives what hstpublish.py copies, so
neither its tree nor its history contains an excluded source.

`sync` runs hstpublish.py into a temporary directory, mirrors that tree into the public worktree (adding,
replacing and deleting files; `.git` is left alone) and commits it there when anything changed. It never pushes.

`sync` refuses to run while the full checkout has uncommitted changes to tracked files (the export copies the work
tree, so they would be published without a commit).

`check` refuses a commit whose tree contains a source (src/, wip/) that the commit's own ORIGINS.json does not
list, or lists with an excluded class, a commit that holds a maintainer-only file (tools/hstpublish.py PRIVATE_PATHS:
the accepted ledger, the lane brief and scripts; `sync` stages the whole worktree, untracked files included), and a
commit any of whose files, or whose message, holds private content (tools/hstpublish.py PRIVATE_PATH and
PRIVATE_TOKEN). The pre-push hook runs it on every pushed commit and refuses any ref other than `public`.

`check-figures <commit> --replaces <sha> --remote <url>` is the never-lower guard of tools/hstrelease.py step 3 for a
push that moves the public main to <commit>, against the main it replaces (<sha>, as the remote advertised it to the
hook; all zeros refuses unless HST_FIRST_PUBLISH=1 is set for that one push, never in a shell profile: exported, it lets
a push to any repository without a main through), so a hand `sync` and push, or a fast-forward to a commit another
branch of the remote holds, is held to the same figures as tools/hstrelease.py. The pre-push hook runs it once per push
to main.

`install-hook` installs the versioned hook (tools/hooks/pre-push, maintainer-only) in the shared .git/hooks.
"""
from __future__ import annotations

import argparse
import datetime
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstpublish

ROOT = hstpublish.ROOT


def git(cwd: Path, *args: str, text: bool = True) -> str:
    return subprocess.run(["git", *args], cwd=cwd, check=True, capture_output=True, text=text).stdout


def mirror(src: Path, dst: Path) -> None:
    """Make dst's tracked files equal to src's files; untracked and ignored files in dst (build/, try/,
    hst-config.json) are left alone."""
    want = {p.relative_to(src).as_posix() for p in src.rglob("*") if p.is_file()}
    for rel in git(dst, "ls-files").splitlines():
        if rel not in want and (dst / rel).is_file():
            (dst / rel).unlink()
            parent = (dst / rel).parent
            while parent != dst and parent.is_dir() and not any(parent.iterdir()):
                parent.rmdir()
                parent = parent.parent
    for rel in want:
        (dst / rel).parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(src / rel, dst / rel)


def sync(worktree: Path, message: str) -> int:
    # hstpublish.py copies the work tree, not a commit: an uncommitted edit would be published without ever being
    # committed on the private branch
    dirty = git(ROOT, "status", "--porcelain", "--untracked-files=no").strip()
    if dirty:
        raise SystemExit(f"refusing to sync: {ROOT} has uncommitted changes to tracked files (commit or stash them):\n"
                         f"{dirty[:400]}")
    if not (worktree / ".git").exists():
        raise SystemExit(f"{worktree} is not a git worktree")
    if git(worktree, "symbolic-ref", "--short", "HEAD").strip() != "public":
        raise SystemExit(f"{worktree} does not have the public branch checked out")
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp) / "tree"
        subprocess.run([sys.executable, str(ROOT / "tools" / "hstpublish.py"), "--out", str(out)], check=True)
        mirror(out, worktree)
    git(worktree, "add", "-A")
    if not git(worktree, "status", "--porcelain").strip():
        print("public branch already up to date")
        return 0
    rc = check_tree(worktree, None)
    if rc:
        return rc
    subprocess.run(["git", "commit", "-q", "-F", "-"], cwd=worktree, input=message, text=True, check=True)
    print(git(worktree, "log", "-1", "--oneline").strip())
    return 0


def commit_blobs(commit: str):
    """(path, bytes) for every file of the commit's tree, then ("commit message", bytes); one `git cat-file --batch`."""
    entries = []
    for rec in git(ROOT, "ls-tree", "-r", "-z", commit, text=False).split(b"\0"):
        if rec:
            meta, path = rec.split(b"\t", 1)
            _mode, kind, sha = meta.split()
            if kind == b"blob":
                entries.append((path.decode("utf-8", "replace"), sha))
    out = subprocess.run(["git", "cat-file", "--batch"], cwd=ROOT, check=True, capture_output=True,
                         input=b"".join(sha + b"\n" for _, sha in entries)).stdout
    pos = 0
    for path, sha in entries:
        nl = out.index(b"\n", pos)
        size = int(out[pos:nl].split()[2])
        yield path, out[nl + 1:nl + 1 + size]
        pos = nl + 1 + size + 1
    yield "commit message", git(ROOT, "log", "-1", "--format=%B", commit, text=False)


ZERO = "0" * 40


def check_figures(commit: str, replaces: str, remote: str, first_publish: bool = False) -> list[str]:
    """The never-lower guard of tools/hstrelease.py step 3 (check() and note_problems()) for a push that moves the
    public repository's main to `commit`: every reason to refuse ([] when none). The pre-push hook runs it once per
    push to main, on the pushed tip itself, because what main serves afterwards is that tip, whatever commits other
    branches of the remote already hold. The baseline is `replaces`, the main the push replaces as the remote pushed to
    (`remote`, a name or URL) advertised it to the hook; its commit is fetched from that remote when it is not here.
    A main that does not exist there (`replaces` all zeros) refuses unless `first_publish`; then nothing is published
    and every figure passes."""
    import hstrelease
    if replaces == ZERO:
        if not first_publish:
            return [f"{remote} has no main: it is not the public repository (whose main is never deleted); for the "
                    "first publish set HST_FIRST_PUBLISH=1 for that one command only, never exported in a shell profile"]
        base = None
    else:
        have = subprocess.run(["git", "cat-file", "-e", f"{replaces}^{{commit}}"], cwd=ROOT, capture_output=True)
        if have.returncode:
            env = dict(os.environ, GIT_TERMINAL_PROMPT="0")
            got = subprocess.run(["git", "fetch", "-q", "--no-tags", remote, "refs/heads/main"], cwd=ROOT,
                                 capture_output=True, text=True, encoding="utf-8", errors="replace", env=env)
            have = subprocess.run(["git", "cat-file", "-e", f"{replaces}^{{commit}}"], cwd=ROOT, capture_output=True)
            if have.returncode:
                return [f"cannot read the main {replaces[:12]} of {remote} that the push replaces (the baseline of "
                        f"the never-lower guard): {got.stderr.strip() or 'not fetched'}"]
        base = replaces
    guarded = (*hstrelease.FIGURE_FILES, hstrelease.CORRECTIONS, hstrelease.NOTE)
    try:
        published = hstrelease.texts_at(ROOT, base, (*hstrelease.FIGURE_FILES, hstrelease.CORRECTIONS))
        candidate = {k: v for k, v in hstrelease.texts_at(ROOT, commit, guarded).items() if v is not None}
    except hstrelease.Refused as e:
        return [str(e)]
    problems = hstrelease.check(published, candidate)[0] + hstrelease.note_problems(candidate)
    where = f"{remote} main {base[:12]}" if base else "nothing published yet"
    return [f"never-lower guard (against {where}): {p}" for p in problems]


HOOK = Path(__file__).resolve().parent / "hooks" / "pre-push"


def configured_hooks_path() -> str:
    """The core.hooksPath setting git uses here, from any configuration file ("" when none sets it)."""
    r = subprocess.run(["git", "config", "--get", "core.hooksPath"], cwd=ROOT, capture_output=True, text=True, encoding="utf-8")
    return r.stdout.strip()


def install_hook() -> int:
    """Copy the versioned pre-push hook (tools/hooks/pre-push) into this repository's shared hooks directory, keeping a
    different hook that is there as pre-push.bak-<date>[-n]. A pre-push that is a symbolic link is replaced: writing
    through it would change a file somewhere else. Refuses while core.hooksPath is set, because git then never runs the
    hook installed here."""
    elsewhere = configured_hooks_path()
    if elsewhere:
        print(f"REFUSED: core.hooksPath is set to {elsewhere}, so git runs the hooks there and would never run the one "
              "installed here; nothing was installed", file=sys.stderr)
        return 1
    hooks = Path(git(ROOT, "rev-parse", "--path-format=absolute", "--git-common-dir").strip()) / "hooks"
    hooks.mkdir(exist_ok=True)
    dest, want = hooks / "pre-push", HOOK.read_bytes()
    if dest.is_symlink():
        print(f"replaced the symbolic link {dest} (it pointed to {os.readlink(dest)}, which is left as it is)")
        dest.unlink()
    if dest.exists() and dest.read_bytes() == want:
        print(f"{dest} is already the versioned hook")
        return 0
    if dest.exists():
        stem, n = f"pre-push.bak-{datetime.date.today():%Y%m%d}", 1
        backup = hooks / stem
        while backup.exists():
            n += 1
            backup = hooks / f"{stem}-{n}"
        shutil.copy2(dest, backup)
        print(f"kept the hook that was installed as {backup}")
    dest.write_bytes(want)
    dest.chmod(0o755)
    print(f"installed {HOOK} as {dest}")
    return 0


def check_tree(worktree: Path | None, commit: str | None) -> int:
    """0 when every source in the tree is listed in its ORIGINS.json with a publishable class and no file (nor the
    commit's message) holds private content (hstpublish.private_content: a local path, a home directory, a token)."""
    if commit is None:
        files = git(worktree, "ls-files").splitlines()
        origins = json.loads((worktree / "ORIGINS.json").read_text(encoding="utf-8"))
        private = hstpublish.private_content((f, (worktree / f).read_bytes()) for f in files if (worktree / f).is_file())
    else:
        files = git(ROOT, "ls-tree", "-r", "--name-only", commit).splitlines()
        origins = json.loads(git(ROOT, "show", f"{commit}:ORIGINS.json"))
        private = hstpublish.private_content(commit_blobs(commit))
    bad = [f"{p}: private content (a local path or a secret)" for p in private]
    bad += [f"{f}: maintainer-only path (hstpublish.py PRIVATE_PATHS)" for f in files
            if any(f == q or q.endswith("/") and f.startswith(q) for q in hstpublish.PRIVATE_PATHS)]
    for f in files:
        if f.split("/")[0] in ("src", "wip") and f.endswith((".c", ".cpp")):
            cls = origins.get(f)
            if cls is None or cls in hstpublish.EXCLUDED_CLASSES:
                bad.append(f"{f}: {cls or 'not in ORIGINS.json'}")
    bad += [f"ORIGINS.json lists {p} as {c}" for p, c in origins.items() if c in hstpublish.EXCLUDED_CLASSES]
    for b in bad[:20]:
        print(f"REFUSED {b}", file=sys.stderr)
    if bad:
        print(f"REFUSED: {len(bad)} non-publishable entr(y/ies)", file=sys.stderr)
        return 1
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("sync")
    s.add_argument("--worktree", type=Path, required=True)
    s.add_argument("-m", "--message", required=True)
    c = sub.add_parser("check")
    c.add_argument("commit")
    f = sub.add_parser("check-figures", help="the never-lower guard for a push of COMMIT to the public main")
    f.add_argument("commit")
    f.add_argument("--replaces", required=True, help="the main the push replaces (all zeros: none)")
    f.add_argument("--remote", required=True, help="the remote pushed to (a name or URL)")
    sub.add_parser("install-hook", help="install tools/hooks/pre-push in this repository's hooks directory")
    args = ap.parse_args()
    if args.cmd == "sync":
        return sync(args.worktree.resolve(), args.message)
    if args.cmd == "install-hook":
        return install_hook()
    if args.cmd == "check-figures":
        bad = check_figures(args.commit, args.replaces, args.remote, os.environ.get("HST_FIRST_PUBLISH") == "1")
        for b in bad[:20]:
            print(f"REFUSED {b}", file=sys.stderr)
        if bad:
            print(f"REFUSED: {len(bad)} figure problem(s)", file=sys.stderr)
        return 1 if bad else 0
    return check_tree(None, args.commit)


if __name__ == "__main__":
    raise SystemExit(main())
