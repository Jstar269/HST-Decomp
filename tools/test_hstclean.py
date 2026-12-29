#!/usr/bin/env python3
"""Tests for the clean-match rules of 2026-11-23 (hstclean.py) and the tools that use them."""
from __future__ import annotations

import io
import json
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstclean as C
import hstlint as L
import hstprogress as P

HEADER = "/* HSTMATCH module=EBOOT.BIN start=0x{s:08x} end=0x{e:08x} symbol=FUN_{s:08x} lang=c99 */\n"
NOTE = "/* Hand-written reconstruction from the disassembly; exact match verified; names and types await human review. */\n"
CLONE = ("/* Clone of {src} (hstclone.py tag c0ffee1): addresses substituted; exact match verified; names and types "
         "await human review. */\n")
CAST_BODY = "int f(char *p) { return *(int *)(p + 4); }\n"


class OffsetCastTests(unittest.TestCase):
    def test_fixed_offset_casts_are_found(self) -> None:
        for code in ("x = *(int *)(p + 0x14);", "x = *(int*)(p+20);", "q = (S **)((int)self + 8);",
                     "y = *(u16 *)(p->buf + -2);", "z = (int *)(base + 0x10 + i * 4);",
                     "w = *(unsigned int *)(p - 4);", "v = *(const char * const *)(0x10 + p);",
                     "u = *(int *)(*(int *)(param_1 + 4) + 8);", "t = *(float *)(p + 0x1cU);",
                     "s = *(struct Foo **)(a[2] + 0x30);"):
            self.assertTrue(C.offset_casts(code), code)

    def test_other_forms_are_not_offset_casts(self) -> None:
        for code in ("x = (int *)p + 4;", "x = *(int *)(p + i * 4);", "x = *(int *)(0x08800000 + 4);",
                     "x = p->field;", "x = ((S *)p)->field;", "x = (int)(p + 4);", "f(a + 4);",
                     "x = *(int *)(p);", "x = (int *)(p->next);", "x = *(int *)(p-- );",
                     "x = sizeof(int *) + 4;", "x = (int *)(p ? q + 4 : r);"):
            self.assertEqual(C.offset_casts(code), [], code)

    def test_comments_and_strings_are_ignored(self) -> None:
        self.assertEqual(C.offset_casts('/* *(int *)(p + 4) */ // *(int *)(p + 4)\nputs("*(int *)(p + 4)");'), [])
        self.assertEqual(len(C.offset_casts("a = *(int *)(p + 4); /* x */ b = *(char *)(p + 8);")), 2)

    def test_the_pending_marker_and_its_pre_cutoff_form(self) -> None:
        self.assertTrue(C.pending_marker("/* ...; MATCH-PENDING matching idiom: dummy local */"))
        self.assertTrue(C.pending_marker("/* ...; matching idiom: duplicated condition */"))
        self.assertTrue(C.pending_marker("/* ...; matching idioms: a dummy local, a duplicated condition */"))
        self.assertTrue(C.pending_marker("/* Matching idiom: a dummy local */"))
        self.assertTrue(C.pending_marker("/* Matching idioms: a dummy local, a duplicated condition */"))
        self.assertFalse(C.pending_marker("/* Hand-written reconstruction; no matching idioms */"))

    def test_unclean_reasons_read_the_note_comments(self) -> None:
        head = HEADER.format(s=0x10000, e=0x10008)
        self.assertEqual(C.unclean_reasons(head + NOTE + "int f(S *p) { return p->n; }\n"), [])
        pending = NOTE.replace("verified;", "verified; MATCH-PENDING matching idiom: volatile local;")
        self.assertEqual(C.unclean_reasons(head + pending + "int f(void) { return 0; }\n"), ["match-pending"])
        self.assertEqual(C.unclean_reasons(head + NOTE + CAST_BODY), ["offset-cast"])
        # a comment in the code is not a note comment
        self.assertEqual(C.unclean_reasons(head + NOTE + "int f(void) {\n  /* matching idiom: x */\n  return 0;\n}\n"),
                         [])

    def test_allowed_assembly_is_never_clean(self) -> None:
        head = "/* HSTMATCH module=EBOOT.BIN start=0x%08x end=0x%08x symbol=strlen lang=c99 cc=gcc171-O2 */\n"
        body = '__asm__("strlen: jr $31\\n"\n"nop\\n");\n'
        self.assertEqual(C.unclean_reasons(head % (0x14a40, 0x14a58) + NOTE + body), ["original-assembly"])
        self.assertEqual(C.unclean_reasons(head % (0x14a40, 0x14a58) + NOTE + "int strlen(void);\n"), [])
        self.assertFalse(C.is_assembly(head % (0x20000, 0x20018) + NOTE + body))      # not one of the five: the gate refuses it
        self.assertFalse(C.is_assembly(body))

    def test_a_marker_in_a_comment_of_its_own_after_the_note_counts(self) -> None:
        # many notes written before the cutoff give the idiom as a separate comment after the note
        head = HEADER.format(s=0x10000, e=0x10008)
        text = head + NOTE + "/* matching idiom: the division is duplicated into both branches. */\nint f(void);\n"
        self.assertEqual(C.unclean_reasons(text), ["match-pending"])
        self.assertEqual(C.unclean_reasons(head + NOTE + "// matching idiom: x\nint f(void);\n"), ["match-pending"])

    def test_a_clone_carries_its_exemplars_marker(self) -> None:
        # hstclone.py puts the clone note first and keeps the exemplar's note comments after it
        head = HEADER.format(s=0x20000, e=0x20008)
        pending = NOTE.replace("verified;", "verified; matching idiom: dummy local;")
        clone = head + CLONE.format(src="src/eboot/f_00010000.c") + pending + "int f(void) { return 0; }\n"
        self.assertEqual(C.unclean_reasons(clone), ["match-pending"])
        self.assertEqual(C.clone_exemplar(clone), "src/eboot/f_00010000.c")
        self.assertIsNone(C.clone_exemplar(head + NOTE + "int f(void);\n"))
        self.assertIsNone(C.clone_exemplar(head + CLONE.format(src="src/../../x.c") + "int f(void);\n"))

    def test_note_comments_stop_at_the_code(self) -> None:
        text = HEADER.format(s=0, e=8) + "/* a */\n\n/* b\n   c */ // d\nint x; /* e */\n"
        self.assertEqual([c.strip() for c in C.note_comments(text)], ["a", "b\n   c", "d"])
        self.assertEqual(C.note_comments("no header line"), [])


class NewSourceTests(unittest.TestCase):
    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.repo = Path(self.tmp.name)
        self.git("init", "-q", "-b", "main")
        self.git("config", "user.email", "test@example.invalid")
        self.git("config", "user.name", "test")

    def tearDown(self) -> None:
        self.tmp.cleanup()

    def git(self, *args: str, date: str | None = None) -> None:
        env = dict(os.environ, GIT_AUTHOR_DATE=date, GIT_COMMITTER_DATE=date) if date else None
        subprocess.run(["git", *args], cwd=self.repo, check=True, capture_output=True, env=env)

    def add(self, rel: str, date: str) -> None:
        p = self.repo / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(f"int x_{p.stem};\n", encoding="utf-8")
        self.git("add", "-A")
        self.git("commit", "-q", "-m", rel, date=date)

    def test_new_means_added_on_or_after_the_cutoff_or_not_committed(self) -> None:
        self.add("src/old.c", "2026-11-01T12:00:00")
        self.add("src/moved.c", "2026-11-02T12:00:00")
        self.add("src/new.c", "2026-11-23T08:00:00")
        self.git("mv", "src/moved.c", "src/renamed.c")
        self.git("commit", "-q", "-m", "rename", date="2026-11-24T08:00:00")
        (self.repo / "src" / "draft.c").write_text("int d;\n", encoding="utf-8")
        self.assertEqual(C.new_sources(self.repo), {"src/new.c", "src/draft.c"})

    def test_a_cherry_pick_keeps_the_author_date(self) -> None:
        self.add("src/old.c", "2026-11-01T12:00:00")
        self.git("checkout", "-q", "-b", "side")
        self.add("src/picked.c", "2026-11-10T12:00:00")
        self.git("checkout", "-q", "main")
        self.git("cherry-pick", "side", date="2026-11-25T12:00:00")
        self.assertEqual(C.new_sources(self.repo), set())

    def test_not_a_checkout(self) -> None:
        (self.repo / ".git").rename(self.repo / "not-git")
        self.assertIsNone(C.new_sources(self.repo))

    def put(self, rel: str, s: int, note: str, body: str, date: str | None) -> None:
        p = self.repo / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(HEADER.format(s=s, e=s + 8) + note + body, encoding="utf-8", newline="\n")
        if date:
            self.git("add", "-A")
            self.git("commit", "-q", "-m", rel, date=date)

    def test_a_new_cast_is_refused_and_a_clone_of_an_older_source_is_not(self) -> None:
        old, late = "2026-11-01T12:00:00", "2026-11-30T12:00:00"
        self.put("src/eboot/old_00010000.c", 0x10000, NOTE, CAST_BODY, old)                      # accepted before
        self.put("src/sh/clone_00020000.c", 0x20000, CLONE.format(src="src/eboot/old_00010000.c") + NOTE, CAST_BODY, late)
        self.put("src/eboot/new_00030000.c", 0x30000, NOTE, CAST_BODY, late)                     # a new match: refused
        self.put("src/sh/clone_00040000.c", 0x40000, CLONE.format(src="src/eboot/new_00030000.c") + NOTE, CAST_BODY, late)
        self.put("src/sh/clone_00050000.c", 0x50000, CLONE.format(src="src/sh/clone_00020000.c") + NOTE, CAST_BODY, late)
        self.put("src/sh/clone_00060000.c", 0x60000, CLONE.format(src="src/eboot/gone.c") + NOTE, CAST_BODY, late)
        self.put("src/eboot/typed_00070000.c", 0x70000, NOTE, "int f(S *p) { return p->n; }\n", None)   # not committed
        new = C.new_sources(self.repo)
        refused = sorted(rel for rel in new
                         if C.refused_offset_casts(rel, (self.repo / rel).read_text(encoding="utf-8"), new, self.repo))
        want = ["src/eboot/new_00030000.c", "src/sh/clone_00040000.c", "src/sh/clone_00060000.c"]
        self.assertEqual(refused, want)
        self.assertEqual(C.refused_offset_casts("src/eboot/old_00010000.c", NOTE + CAST_BODY, new, self.repo), [])
        # hstlint.py reports every offset cast and fails on the refused ones only
        out = self.repo / "lint.json"
        with patch.object(L.M, "ROOT", self.repo), patch.object(sys, "argv", ["hstlint.py", "--json", str(out)]), \
                patch("sys.stdout", io.StringIO()):
            code = L.main()
        files = json.loads(out.read_text(encoding="utf-8"))["files"]
        self.assertEqual(code, 1)
        self.assertEqual(sorted(files["offset-cast-new"]), want)
        self.assertEqual(len(files["offset-cast"]), 6)

    def test_hstlint_passes_when_only_clones_of_older_sources_have_casts(self) -> None:
        self.put("src/eboot/old_00010000.c", 0x10000, NOTE, CAST_BODY, "2026-11-01T12:00:00")
        self.put("src/sh/clone_00020000.c", 0x20000, CLONE.format(src="src/eboot/old_00010000.c") + NOTE, CAST_BODY,
                 "2026-11-30T12:00:00")
        with patch.object(L.M, "ROOT", self.repo), \
                patch.object(sys, "argv", ["hstlint.py", "--json", str(self.repo / "lint.json")]), \
                patch("sys.stdout", io.StringIO()):
            self.assertEqual(L.main(), 0)


class CrashWordTests(unittest.TestCase):
    def test_words_the_matcher_reads_as_a_crash(self) -> None:
        for name, text, want in (("a.c", "int Aborted;\n", "crash-word"), ("Killed.c", "int a;\n", "crash-word"),
                                 ("a.h", "char aborted;\n", None), ("a.c", "/* Out of memory */ int a; // Bus error\n", None),
                                 ("a.c", 'char *s = "http://x Aborted";\n', "crash-word-string"),
                                 ("a.c", 'char *s = "\\"/*"; int Killed; /* " */\n', "crash-word"),
                                 ("a.c", "char c = '\"'; int Killed; char d = '\"';\n", "crash-word")):
            with self.subTest(name=name, text=text):
                self.assertEqual(L.crash_word(name, text), want)

    def test_hstlint_refuses_them_in_sources_and_headers(self) -> None:
        for rel, code, kind, status in (("src/eboot/a.c", "int Aborted;\n", "crash-word", 1), ("include/hst/a.h", "int Aborted;\n", "crash-word", 1),
                                        ("include/hst/a.h", '#define TEXT "Aborted"\n', "crash-word-string", 0)):
            with self.subTest(rel, kind=kind), tempfile.TemporaryDirectory() as tmp:
                (Path(tmp) / rel).parent.mkdir(parents=True)
                (Path(tmp) / rel).write_text(code, encoding="utf-8")
                with patch.object(L.M, "ROOT", Path(tmp)), patch("sys.stdout", io.StringIO()), \
                        patch.object(sys, "argv", ["hstlint.py", "--json", str(Path(tmp) / "lint.json")]):
                    self.assertEqual(L.main(), status)
                self.assertEqual(json.loads((Path(tmp) / "lint.json").read_text(encoding="utf-8"))["files"][kind], [rel])


class CleanFigureTests(unittest.TestCase):
    def test_assembly_counts_as_matched_but_not_as_c_and_not_as_clean(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "src").mkdir()
            head = "/* HSTMATCH module=EBOOT.BIN start=0x%08x end=0x%08x symbol=%s lang=c99 cc=gcc171-O2 */\n" + NOTE
            (root / "src" / "a.c").write_text(head % (0x14a40, 0x14a58, "strlen") + '__asm__("strlen: jr $31\\n"\n"nop\\n");\n',
                                              encoding="utf-8")
            (root / "src" / "b.c").write_text(head % (0x20000, 0x20028, "g") + "int g(void) { return 0; }\n", encoding="utf-8")
            led = {"modules": [{"name": "EBOOT.BIN", "functions": [{"start": 0x14a40, "end": 0x14a58},
                                                                   {"start": 0x20000, "end": 0x20028}]}]}
            fig = P.measure(["EBOOT.BIN"], root=root, classes={"src/a.c": "newlib", "src/b.c": "game"}, led=led)
            t = fig["total"]
            self.assertEqual((t["matched_functions"], t["matched_code_bytes"]), (2, 64))
            self.assertEqual((t["assembly_functions"], t["assembly_code_bytes"]), (1, 24))
            self.assertEqual((t["clean_functions"], t["clean_code_bytes"]), (1, 40))
            blocks = P.render_blocks(fig, P.tier_ladder(1000, 64, {}, None),
                                     {"licences": ["CC0-1.0"], "sources": 2, "kinds": {"hand": 2}, "classes": {"game": 1},
                                      "newlib_clones": 0, "profiles": {"mwcc219": 2}}, "2026-12-25")
            self.assertIn("except in 1 functions (24 bytes) that are assembly because the original is", blocks["readme-glance"])
            self.assertNotIn("whose C or C++ source", blocks["readme-glance"])
            row = next(r for r in blocks["progress-figures"].splitlines() if "matched as C or C++" in r)
            self.assertIn("| 40 B (1 functions) | 64 B (2 functions) | 62.500% |", row)

    def test_the_clean_figure_counts_only_clean_sources_and_the_byte_figure_all(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "src").mkdir()
            pending = NOTE.replace("verified;", "verified; MATCH-PENDING matching idiom: x;")
            sources = {0x10000: (NOTE, "int f(S *p) { return p->n; }\n"),                            # clean
                       0x10010: (NOTE, CAST_BODY),                                                   # offset cast
                       0x10020: (pending, "int f(void) { return 0; }\n"),                           # MATCH-PENDING
                       0x10030: (NOTE + "/* matching idiom: dummy local */\n", "int f(void);\n")}   # pre-cutoff form
            classes = {}
            for s, (note, body) in sources.items():
                rel = f"src/FUN_{s:08x}.c"
                (root / rel).write_text(HEADER.format(s=s, e=s + 0x10) + note + body, encoding="utf-8")
                classes[rel] = "game"
            led = {"modules": [{"name": "EBOOT.BIN", "functions": [{"start": s, "end": s + 0x10} for s in sources]
                                + [{"start": 0x10040, "end": 0x10050}]}]}
            fig = P.measure(["EBOOT.BIN"], root=root, classes=classes, led=led)
            t = fig["total"]
            self.assertEqual((t["matched_code_bytes"], t["clean_code_bytes"], t["code_bytes"]), (64, 16, 80))
            self.assertEqual((t["matched_functions"], t["clean_functions"]), (4, 1))
            self.assertEqual((t["percent_code_bytes"], t["percent_clean"]), (80.0, 20.0))
            row = P.today_row(fig, P.tier_ladder(1000, 64, {}, None), "2026-11-23")
            self.assertEqual((row["clean_code_bytes"], row["clean_percent"]), (16, "20.000"))
            blocks = P.render_blocks(fig, P.tier_ladder(1000, 64, {}, None),
                                     {"licences": ["CC0-1.0"], "sources": 4, "kinds": {"hand": 4}, "classes": {"game": 4}, "newlib_clones": 0,
                                      "profiles": {"mwcc219": 4}}, "2026-11-23")
            self.assertEqual(blocks["completion-clean"], "20.000% (16 of 80 B")
            self.assertNotIn("Clean code matched", blocks["readme-glance"])   # not comparable: only the full table
            self.assertIn("| Clean code matched, both game modules (no fixed-offset casts, no MATCH-PENDING) | "
                          "16 B (1 functions) | 80 B", blocks["progress-figures"])


if __name__ == "__main__":
    unittest.main()
