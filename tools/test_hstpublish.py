#!/usr/bin/env python3
"""Tests for the public-tree export (hstpublish.py), on a throwaway git repository. No game data."""
from __future__ import annotations

import contextlib
import io
import json
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstorigin  # noqa: E402
import hstprcheck  # noqa: E402
import hstpublish as P  # noqa: E402
import hstreuse  # noqa: E402


class ExportFixture(unittest.TestCase):
    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.repo = Path(self.tmp.name) / "repo"
        self.out = Path(self.tmp.name) / "out"
        self.repo.mkdir()
        subprocess.run(["git", "init", "-q"], cwd=self.repo, check=True)

    def tearDown(self) -> None:
        self.tmp.cleanup()

    def write(self, rel: str, text: str) -> None:
        (self.repo / rel).parent.mkdir(parents=True, exist_ok=True)
        (self.repo / rel).write_text(text, encoding="utf-8")


class ExportTests(ExportFixture):
    def export(self) -> int:
        subprocess.run(["git", "add", "-A"], cwd=self.repo, check=True)
        with mock.patch.object(P, "ROOT", self.repo), \
                mock.patch.object(hstorigin, "classify", lambda *a, **k: ({}, [])), \
                mock.patch.object(sys, "argv", ["hstpublish.py", "--out", str(self.out)]), \
                contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
            return P.main()

    def test_private_paths_stay_out(self) -> None:
        self.write("data/accepted-ledger.jsonl", '{"source": "src/x/sdk.c"}\n')
        self.write("docs/LANE-TASK.md", "lane brief\n")
        self.write("tools/hooks/pre-push", "#!/bin/sh\n")
        self.write("README.md", "public\n")
        self.assertEqual(self.export(), 0)
        self.assertEqual(sorted(p.relative_to(self.out).as_posix() for p in self.out.rglob("*") if p.is_file()),
                         ["README.md"])

    @unittest.skipUnless(hasattr(os, "symlink") and os.name != "nt", "needs POSIX symbolic links")
    def test_a_symbolic_link_does_not_publish_its_target(self) -> None:
        # a tracked link to a private file (or to anything outside the tree) would be copied with its target's bytes
        self.write("data/accepted-ledger.jsonl", '{"source": "src/x/sdk.c"}\n')
        self.write("docs/LANE-TASK.md", "lane brief\n")
        self.write("README.md", "public\n")
        os.symlink("../data/accepted-ledger.jsonl", self.repo / "docs" / "ledger.jsonl")
        os.symlink("LANE-TASK.md", self.repo / "docs" / "brief.md")
        self.assertEqual(self.export(), 0)
        published = {p.relative_to(self.out).as_posix(): p.read_text(encoding="utf-8")
                     for p in self.out.rglob("*") if p.is_file()}
        self.assertEqual(published, {"README.md": "public\n"})


def annotation(*paths: str, licence: str = "LicenseRef-Newlib-Red-Hat") -> str:
    return ("\n[[annotations]]\npath = [\n" + "".join(f'  "{p}",\n' for p in paths) + "]\nprecedence = \"override\"\n"
            f'SPDX-FileCopyrightText = [\n  "x",\n]\nSPDX-License-Identifier = "{licence}"\n')


def table_row(path: str) -> str:
    return f"| `{path}` | direct | 1.12.0 | `newlib/libc/x.c` | `f` | Red-Hat | `00` |\n"


class HeldBackRowTests(ExportFixture):
    """The generated newlib parts are exported without the rows of sources that their class holds back."""
    HELD, HELD2, OPEN, GONE = "src/x/held.c", "src/x/held2.c", "src/x/open.c", "src/x/gone.c"
    CLASSES = {HELD: "gcc-unattributed", HELD2: "gcc-unattributed", OPEN: "newlib"}

    def toml(self, *blocks: str) -> str:
        return (f'version = 1\n# {self.HELD} is named here too\n{hstreuse.BEGIN_TOML}; do not edit\n# About them.\n'
                + "".join(blocks) + f'{hstreuse.END_TOML}\n\n[[annotations]]\npath = [\n  "after/**",\n]\n')

    def table(self, *paths: str) -> str:
        return (f"# newlib\n\n{hstreuse.BEGIN_MD}\n\n| Source |\n|---|\n" + "".join(table_row(p) for p in paths)
                + f"\n{hstreuse.END_MD}\n\nThe end, `x`.\n")

    def run_export(self, toml: str, table: str, missing: tuple[str, ...] = (), status: int = 0) -> tuple[str, str, str]:
        for path in (self.HELD, self.HELD2, self.OPEN):
            self.write(path, "int x;\n")
        for path, text in (("REUSE.toml", toml), ("third_party/newlib/README.md", table)):
            (self.repo / path).parent.mkdir(parents=True, exist_ok=True)
            (self.repo / path).write_bytes(text.encode("utf-8"))
        self.write("ORIGINS.json", json.dumps(self.CLASSES))
        subprocess.run(["git", "add", "-A"], cwd=self.repo, check=True)
        for path in missing:
            (self.repo / path).unlink()
        fresh = {p: c for p, c in self.CLASSES.items() if p not in missing}
        log, errors = io.StringIO(), io.StringIO()
        with mock.patch.object(P, "ROOT", self.repo), \
                mock.patch.object(hstorigin, "classify", lambda *a, **k: (dict(fresh), [])), \
                mock.patch.object(sys, "argv", ["hstpublish.py", "--out", str(self.out)]), \
                contextlib.redirect_stdout(log), contextlib.redirect_stderr(errors):
            self.assertEqual(P.main(), status)
        self.errors = errors.getvalue()
        if status:
            return "", "", log.getvalue()
        return ((self.out / "REUSE.toml").read_bytes().decode("utf-8"),
                (self.out / "third_party/newlib/README.md").read_bytes().decode("utf-8"), log.getvalue())

    def test_held_rows_go_and_the_rest_stays_byte_for_byte(self) -> None:
        other = annotation(self.OPEN, licence="LicenseRef-Newlib-OAR")
        toml, table, log = self.run_export(
            self.toml(annotation(self.HELD), annotation(self.HELD2, self.OPEN), other), self.table(self.HELD, self.HELD2, self.OPEN))
        self.assertEqual(toml, self.toml(annotation(self.OPEN), other))
        self.assertEqual(table, self.table(self.OPEN))
        for path in ("REUSE.toml", "third_party/newlib/README.md"):
            for held in (self.HELD, self.HELD2):
                self.assertEqual(log.count(f"left out of {path}: the row of {held} (origin class gcc-unattributed)"), 1)
        self.assertEqual(log.count("left out of"), 4)
        self.assertFalse((self.out / self.HELD).exists())

    def test_the_last_annotation_can_go(self) -> None:
        toml, _table, _log = self.run_export(self.toml(annotation(self.OPEN), annotation(self.HELD)), self.table(self.OPEN))
        self.assertEqual(toml, self.toml(annotation(self.OPEN)))

    def test_without_a_held_row_both_files_are_copied_as_they_are(self) -> None:
        before = self.toml(annotation(self.OPEN)), self.table(self.OPEN)
        toml, table, log = self.run_export(*before)
        self.assertEqual((toml, table), before)
        self.assertNotIn("left out of", log)

    def test_a_row_of_a_missing_file_stays_so_that_the_licence_check_refuses(self) -> None:
        before = self.toml(annotation(self.GONE, self.OPEN)), self.table(self.GONE, self.OPEN)
        toml, table, log = self.run_export(*before)
        self.assertEqual((toml, table), before)
        self.assertNotIn("left out of", log)

    def test_a_tracked_source_that_is_missing_from_the_work_tree_stops_the_export(self) -> None:
        for path in (self.HELD, self.OPEN):         # a held one and a public one
            self.run_export(self.toml(annotation(self.HELD, self.OPEN)), self.table(self.HELD, self.OPEN),
                            missing=(path,), status=1)
            self.assertFalse(self.out.exists())
            self.assertIn(f"missing from the work tree, {path} first", self.errors)

    def held_rows_only(self) -> str:
        return f'# Text of another\n# library.\n[[annotations]]\npath = [\n  "{self.HELD}",\n]\nprecedence = "override"\n'

    def test_an_annotation_with_held_rows_only_goes_in_front_of_the_generated_part(self) -> None:
        before, after = self.toml(annotation(self.OPEN)).split(hstreuse.BEGIN_TOML)
        toml, _table, log = self.run_export(before + "\n" + self.held_rows_only() + "\n" + hstreuse.BEGIN_TOML + after,
                                            self.table(self.OPEN))
        self.assertEqual(toml, before + "\n" + hstreuse.BEGIN_TOML + after)
        self.assertEqual(log.count(f"left out of REUSE.toml: the row of {self.HELD} "), 1)

    def test_an_annotation_with_held_rows_only_goes_behind_the_generated_part(self) -> None:
        generated = self.toml(annotation(self.OPEN))
        toml, _table, log = self.run_export(generated + "\n" + self.held_rows_only(), self.table(self.OPEN))
        self.assertEqual(toml, generated)
        self.assertEqual(log.count(f"left out of REUSE.toml: the row of {self.HELD} "), 1)

    def test_the_part_written_by_hand_loses_the_held_rows_too(self) -> None:
        other = "\n# About the rest.\n[[annotations]]\npath = [\n" + '  "after/**",\n]\nprecedence = "override"\n'
        block = lambda *paths: "\n# Text of another\n# library.\n[[annotations]]\npath = [\n" + "".join(
            f'  "{p}",\n' for p in paths) + ']\nprecedence = "override"\nSPDX-License-Identifier = "MIT"\n'
        generated = self.toml(annotation(self.OPEN))
        toml, _table, log = self.run_export(generated + block(self.HELD, self.OPEN, self.HELD) + other, self.table(self.OPEN))
        self.assertEqual(toml, generated + block(self.OPEN) + other)
        self.assertEqual(log.count(f"left out of REUSE.toml: the row of {self.HELD} "), 1)

    def test_a_held_source_in_a_form_that_is_not_a_row_stops_the_export(self) -> None:
        for toml, table in ((self.toml(f'\n[[annotations]]\npath = "{self.HELD}"\n'), self.table()),
                            (self.toml(), self.table().replace("| Source |", f"See `{self.HELD}`."))):
            with self.assertRaisesRegex(SystemExit, "cannot leave out the row"):
                self.run_export(toml, table)
            self.assertFalse(self.out.exists())


class RealTreeTests(unittest.TestCase):
    """One export of this very tree. The names of the private pair are put together here, so that this file, which is
    published, does not hold them."""
    NAME = "FUN_" + "00011600"                          # a private source with parts of newlib, in both modules
    # what names the function, not the file: its caller in newlib's exit.c, a test of the gate, and the generated report,
    # which lists every function of the game that has no published source
    MAY_NAME_IT = ("src/eboot/exit_0000ef40.c", "src/sharing_main/exit_0000ef40.c", "tools/test_hstgate.py",
                   "docs/objdiff-report.json")

    @classmethod
    def setUpClass(cls) -> None:
        cls.tmp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.tmp.cleanup)
        cls.out, log = Path(cls.tmp.name) / "out", io.StringIO()
        with mock.patch.object(sys, "argv", ["hstpublish.py", "--out", str(cls.out)]), contextlib.redirect_stdout(log):
            status = P.main()
        if status:
            raise AssertionError("the export of this tree is refused: " + log.getvalue()[-1000:])
        cls.log = log.getvalue()
        cls.classes = hstreuse.tracked_classes()
        cls.entries = hstreuse.newlib_entries(cls.classes)

    def test_the_licence_files_differ_only_by_the_held_rows(self) -> None:
        held = [e.rel for e in self.entries if self.classes[e.rel] in P.EXCLUDED_CLASSES]
        public = [e for e in self.entries if e.rel not in held]
        blocks = {"REUSE.toml": hstreuse.render_toml(public),
                  "third_party/newlib/README.md": hstreuse.BEGIN_MD + "\n\n" + hstreuse.render_table(public) + "\n" + hstreuse.END_MD}
        for path, block in blocks.items():
            with self.subTest(path):
                before, after = ((root / path).read_bytes().decode("utf-8") for root in (P.ROOT, self.out))
                begin, end = P.GENERATED[path]
                expected = hstreuse.splice(before, begin, end, block)
                if path == "REUSE.toml":        # written by hand: only whole annotations of held sources go
                    private = [f'"{p}"' for p, c in self.classes.items() if c in P.EXCLUDED_CLASSES]
                    expected = "\n\n".join(part for part in expected.rstrip("\n").split("\n\n")
                                           if not any(p in part for p in private)) + "\n"
                self.assertEqual(after, expected)
                for name in held:
                    self.assertIn(f"left out of {path}: the row of {name} ", self.log)
        rows = lambda path: self.log.count(f"left out of {path}: ")
        self.assertEqual(rows("third_party/newlib/README.md"), len(held))
        written = (P.ROOT / "REUSE.toml").read_text(encoding="utf-8")
        self.assertEqual(rows("REUSE.toml"), sum(f'"{p}"' in written for p, c in self.classes.items() if c in P.EXCLUDED_CLASSES))
        for path in sorted(p.relative_to(P.ROOT).as_posix() for d in ("LICENSES", "third_party") for p in (P.ROOT / d).rglob("*")
                           if p.is_file() and p.name != "README.md" and (self.out / p.relative_to(P.ROOT)).exists()):
            self.assertEqual((self.out / path).read_bytes(), (P.ROOT / path).read_bytes(), path)

    def test_no_exported_file_names_the_private_pair(self) -> None:
        paths = [f"src/{module}/{self.NAME}.c".encode() for module in ("eboot", "sharing_main")]
        for f in sorted(p for p in self.out.rglob("*") if p.is_file()):
            rel, data = f.relative_to(self.out).as_posix(), f.read_bytes()
            self.assertFalse(any(p in data for p in paths), f"{rel} names a private source")
            self.assertNotIn(self.NAME, rel)
            if rel not in self.MAY_NAME_IT:
                self.assertNotIn(self.NAME.encode(), data, f"{rel} names the function of a private source")


class SecretFormatTests(unittest.TestCase):
    """Current GitHub, OpenAI and AWS credential formats and PGP key blocks (each fixture is assembled at run time,
    so this file holds none of them)."""
    SAMPLES = ("gh" + "o_" + "a1" * 18,                   # GitHub OAuth token
               "gh" + "s_" + "b2" * 18,                   # GitHub Actions / app installation token
               "gh" + "u_" + "c3" * 18, "gh" + "r_" + "d4" * 18,
               "sk-" + "proj-" + "Ab1_-x" * 8,           # OpenAI project key
               "sk-" + "svcacct-" + "Zz9-_y" * 8,        # OpenAI service-account key
               "AS" + "IA" + "Q7" * 8,                    # AWS temporary access key id
               "-----BEGIN PGP " + "PRIVATE KEY BLOCK-----")

    def test_prcheck_refuses_them(self) -> None:
        for sample in self.SAMPLES:
            with self.subTest(sample=sample[:8]):
                self.assertIsNotNone(hstprcheck.PRIVATE.search(f"token = {sample}"))

    def test_publish_refuses_them(self) -> None:
        for sample in self.SAMPLES:
            with self.subTest(sample=sample[:8]):
                self.assertEqual(P.private_content([("f.txt", f"x\nkey {sample}\n".encode())]), ["f.txt:2"])

    def test_ordinary_words_pass(self) -> None:
        for text in ("task-list-of-things-to-do-here", "the disk-based sk-learn style", "ASIAN_FONT_TABLE"):
            with self.subTest(text=text):
                self.assertIsNone(hstprcheck.PRIVATE.search(text))
                self.assertEqual(P.private_content([("f.txt", text.encode())]), [])


class HomeDirectoryFormTests(unittest.TestCase):
    """macOS home directories and Git for Windows' (MSYS) form of a Windows profile name the user account too
    (CONTRIBUTING.md: no paths that name your user account). Fixtures are assembled at run time."""
    PERSONAL = ("see /" + "Users/alice/hst-decomp/try", "file:///" + "Users/alice/x.c",
                "cd /c/" + "Users/alice/hst-decomp", "cd /d/" + "Users/bob/work")
    FINE = ("/" + "Users/Shared/hst", "/" + "Users/<you>/hst-decomp", "src/" + "Users/list.c",
            "https://example.invalid/" + "users/alice", "the users/alice map")

    def test_prcheck(self) -> None:
        for text in self.PERSONAL:
            with self.subTest(text=text):
                self.assertIsNotNone(hstprcheck.PRIVATE.search(text))
        for text in self.FINE:
            with self.subTest(text=text):
                self.assertIsNone(hstprcheck.PRIVATE.search(text))

    def test_publish(self) -> None:
        for text in self.PERSONAL:
            with self.subTest(text=text):
                self.assertEqual(P.private_content([("f.md", text.encode())]), ["f.md:1"])
        for text in self.FINE:
            with self.subTest(text=text):
                self.assertEqual(P.private_content([("f.md", text.encode())]), [])


class PrivateNameTests(unittest.TestCase):
    """The maintainers' repositories are not public: their names are never published (fixtures assembled at run time,
    so this published file names none)."""

    def test_a_private_repository_name_is_refused_in_any_case(self) -> None:
        private = "-" + "private"
        names = ("HST-Decomp" + private, "LBP-PSP-Decomp" + private, "nakagawa-recomp-history" + private)
        for name in names:
            for text in (name, name.lower(), name.upper(), f"Jstar269/{name}", f"jstar269/{name.upper()}.git",
                         f"see https://github.com/Jstar269/{name}/pull/5", f"(github.com/JSTAR269/{name})"):
                with self.subTest(text=text):
                    self.assertEqual(P.private_content([("f.md", f"x\n{text}\n".encode())]), ["f.md:2"])
        for text in ("https://github.com/Jstar269/some-future-tool" + private, "Jstar269/x" + private):   # any
            with self.subTest(text=text):
                self.assertEqual(P.private_content([("f.md", text.encode())]), ["f.md:1"])
        for text in ("hst-decomp", "https://github.com/Jstar269/hst-decomp/pull/92",
                     "github.com/Jstar269/nakagawa-recomp",
                     "the decomp is private work", "decomp-" + "privately", "a semi" + private + " note",
                     "keep it private", "someone/else" + private):
            with self.subTest(text=text):
                self.assertEqual(P.private_content([("f.md", text.encode())]), [])

    def test_a_commit_of_the_private_history_is_refused(self) -> None:
        for text in ("measured in private " + "commit 0123abcd", "Private " + "commits `0123ABCDEF` and"):
            self.assertEqual(P.private_content([("f.md", text.encode())]), ["f.md:1"], text)
        for text in ("a private commit is not named", "in commit 0123abcd"):
            self.assertEqual(P.private_content([("f.md", text.encode())]), [], text)


class LetterCaseTests(unittest.TestCase):
    def test_prcheck_refuses_home_directories_in_any_letter_case(self) -> None:
        # Windows paths are case-insensitive, and os.path.normcase and many tools write them lower-cased
        for text in ("see c:" + "\\users\\someone\\game", "see /mnt/c/" + "users/someone/game",
                     "see C:/" + "USERS/someone/game"):
            with self.subTest(text=text):
                self.assertIsNotNone(hstprcheck.PRIVATE.search(text))


if __name__ == "__main__":
    unittest.main()
