#!/usr/bin/env python3
"""Tests for the source linting tool (hstlint.py)."""
from __future__ import annotations

import io
import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstlint as L


class NormTests(unittest.TestCase):
    def test_norm_removes_comments_and_storage_specifiers(self) -> None:
        raw = "extern static const int /* comment */ DAT_00010000;"
        self.assertEqual(L.norm(raw), "int DAT_00010000;")

    def test_norm_normalizes_whitespace_and_punctuation(self) -> None:
        raw = " int  *  FUN_00010000 ( int   a ,  char * b ) "
        self.assertEqual(L.norm(raw), "int*FUN_00010000(int,char *)")

    def test_norm_drops_parameter_names_keeping_types(self) -> None:
        self.assertEqual(L.norm("void FUN_00010000(int x, void *p, struct S *s, const char *msg)"),
                         "void FUN_00010000(int,void *,struct S *,char *)")
        self.assertEqual(L.norm("int FUN_00010000(void)"), "int FUN_00010000(void)")
        self.assertEqual(L.norm("int FUN_00010000(unsigned int count)"), "int FUN_00010000(unsigned int)")

    def test_norm_array_declarations(self) -> None:
        self.assertEqual(L.norm("extern char DAT_00010000 [ 100 ] ;"), "char DAT_00010000[100];")


class PatternTests(unittest.TestCase):
    def test_note_kinds_match_expected_provenance_comments(self) -> None:
        samples = {
            "clone": "/* Clone of src/foo/bar.c (hstclone.py tag 1.0) */",
            "corrected": "/* Ghidra pseudocode (hstgen.py tag v1) corrected by hand */",
            "generated": "/* Mechanical translation of Ghidra pseudocode (hstgen.py tag v1) */",
            "library": "/* Library source: newlib */",
            "template": "/* (template instance, hsttmpl.py tag 1.0) */",
            "hand": "/* Hand-written reconstruction */",
            "agent": "/* Reconstruction by an AI agent */",
        }
        for kind, text in samples.items():
            matched_kind = next((k for k, rx in L.NOTE_KINDS if rx.search(text)), None)
            self.assertEqual(matched_kind, kind, f"Failed for kind {kind}")
        for note in ("(hstgen.py tag a1) corrected by an AI agent: a loop.", "(hstgen.py tag a1) refined by hstperm.py random mutation.",
                     "(hstgen.py tag a1), refined by hstperm.py tag p4 random mutation."):
            self.assertEqual(L.note_kind(" Ghidra pseudocode " + note), "corrected", note)
        self.assertIsNone(L.note_kind(" Ghidra pseudocode (hstgen.py tag a1) corrected by a script"))
        self.assertEqual(L.note_kind(" AI-assisted reconstruction from the disassembly; exact match verified. "), "agent")

    def test_a_note_after_an_annotation_is_found_with_either_line_ending(self) -> None:
        text = "/* HSTMATCH x */\n/* f: data/a.csv */\n/* Hand-written reconstruction; exact match verified. */\nint x;\n"
        for source in (text, text.replace("\n", "\r\n")):
            self.assertEqual(L.provenance_note(source)[0], "hand")

    def test_a_note_names_only_files_of_the_tree(self) -> None:
        tree = {"src/eboot/walk_00010000.c", "wip/walk_near_00010000.c"}
        names = L.file_names(tree)
        self.assertEqual(names, {"walk_00010000.c", "walk_near_00010000.c"})
        source = lambda note: f"/* HSTMATCH x */\n/* Hand-written reconstruction: {note} */\nint x;   /* wip/code.c */\n"
        for note in ("port of walk_00010000.c", "port of src/eboot/walk_00010000.c", "from wip/walk_near_00010000.c",
                     "asserts of collision.cpp"):          # the last one is the game's own file
            self.assertEqual(L.missing_note_files(source(note), tree, names), [], note)
        self.assertEqual(L.missing_note_files(source("from wip/gone.c, port of gone_00020000.cpp"), tree, names),
                         ["wip/gone.c", "gone_00020000.cpp"])
        library = "/* HSTMATCH x */\n/* Library source: newlib 1.13.0 src/strtol.c function f */\nint x;\n"
        self.assertEqual(L.missing_note_files(library, tree, names), [])

    def test_dupcond_regex(self) -> None:
        self.assertTrue(L.DUPCOND.search("if (x > 0) {\n  if (x > 0) {\n    foo();\n  }\n}"))
        self.assertIsNone(L.DUPCOND.search("if (x > 0) {\n  if (y > 0) {\n    foo();\n  }\n}"))

    def test_self_assign_regex(self) -> None:
        self.assertTrue(L.SELF.search("x = x;"))
        self.assertTrue(L.SELF.search("  val = val ;"))
        self.assertIsNone(L.SELF.search("x = y;"))

    def test_decl_regex(self) -> None:
        code = (
            "extern int FUN_00010000(int a);\n"
            "void FUN_00010004(void);\n"
            "extern int DAT_00020000;\n"
            "extern char *PTR_00020004[10];\n"
            "return FUN_00010000;\n"
        )
        matches = [m.group(2) for m in L.DECL.finditer(code) if m.group(1).strip() not in ("return", "else", "goto")]
        self.assertEqual(matches, ["FUN_00010000", "FUN_00010004", "DAT_00020000", "PTR_00020004"])


class ProvenanceNoteTests(unittest.TestCase):
    HEADER = "/* HSTMATCH module=EBOOT.BIN start=0x00010000 end=0x00010008 symbol=FUN_00010000 lang=c99 */\n"
    HAND = "/* Hand-written reconstruction from the disassembly; exact match verified. */"

    def test_the_note_follows_the_header_or_its_one_line_annotations(self) -> None:
        self.assertEqual(L.provenance_note(self.HEADER + self.HAND + "\nint x;\n"), ("hand", self.HAND))
        pointer = "/* CSV table reader: row count (this+8); see docs/DATA-TABLES.md */\n"
        self.assertEqual(L.provenance_note(self.HEADER + pointer + self.HAND + "\n")[0], "hand")
        self.assertEqual(L.provenance_note(self.HEADER + pointer * 3 + self.HAND + "\n"),
                         (None, pointer.strip()))                   # at most two annotations come first
        self.assertEqual(L.provenance_note(self.HEADER + "/* a\n   longer comment */\n" + self.HAND + "\n")[0], None)
        self.assertEqual(L.provenance_note(self.HEADER + "int x;\n" + self.HAND + "\n"), (None, ""))   # code first
        self.assertEqual(L.provenance_note(self.HEADER.strip()), (None, ""))

    def test_a_comment_that_only_mentions_a_kind_is_not_a_note(self) -> None:
        for comment in ("/* Template instance of src/eboot/a.cpp (a Hand-written reconstruction), written by a script */",
                        "/* Not a Hand-written reconstruction: origin unknown */",
                        "/* Restructured from a Mechanical translation of Ghidra pseudocode (hstgen.py tag a1) */",
                        "/* Adapted from the Clone of src/eboot/a.c (hstclone.py tag t1) */",
                        "/* Based on the Library source: newlib 1.14.0 libc_stdlib/abort.c function abort */"):
            self.assertEqual(L.provenance_note(self.HEADER + comment + "\nint x;\n")[0], None, comment)

    def test_the_documented_notes_keep_their_kinds(self) -> None:
        notes = {
            "hand": self.HAND,
            "corrected": "/* Ghidra pseudocode (hstgen.py tag a1) corrected by hand: a loop; exact match verified. */",
            "generated": "/* Mechanical translation of Ghidra pseudocode (hstgen.py tag a1); exact match verified. */",
            "clone": "/* Clone of src/eboot/a.c (hstclone.py tag t1): addresses substituted. */",
            "library": "/* Library source: newlib 1.14.0 libc_stdlib/abort.c function abort, preprocessed. */",
            # hsttmpl.py's destructor templates name the tool after a semicolon, on the note's second line
            "template": "/* Polymorphic class owning a polymorphic object at +0x8: delete it and\n   clear the pointer; "
                        "the base destructor (0x100) is out of line (template instance, hsttmpl.py tag t1).\n"
                        "   Names provisional. */",
        }
        for kind, note in notes.items():
            self.assertEqual(L.provenance_note(self.HEADER + note + "\nint x;\n"), (kind, note))

    def test_text_of_the_gcc_runtime_library_names_its_release_and_file(self) -> None:
        note = "/* Library source: GCC 4.0.4 gcc/config/fp-bit.c function __adddf3 (double); exact match verified. */"
        self.assertEqual(L.provenance_note(self.HEADER + note + "\nint x;\n"), ("library", note))
        self.assertIsNone(L.provenance_note(self.HEADER + "/* Library source: some other text */\nint x;\n")[0])


class MainLintTests(unittest.TestCase):
    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        self.src_dir = self.root / "src"
        self.try_dir = self.root / "try"
        self.src_dir.mkdir(parents=True)
        self.try_dir.mkdir(parents=True)

    def tearDown(self) -> None:
        self.tmp.cleanup()

    def create_source(self, rel_path: str, content: str) -> Path:
        p = self.src_dir / rel_path
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(content, encoding="utf-8")
        return p

    def test_main_runs_and_generates_json_report(self) -> None:
        self.create_source("mod/sample.c",
            "/* HSTMATCH module=A.BIN start=0x0 end=0x10 symbol=FUN_00010000 lang=c99 */\n"
            "/* Hand-written reconstruction */\n"
            "int FUN_00010000(int a) {\n"
            "    volatile int x = 1;\n"
            "    x = x;\n"
            "    if (a) {\n"
            "        if (a) {\n"
            "            goto done;\n"
            "        }\n"
            "    }\n"
            "done:\n"
            "    return a;\n"
            "}\n"
        )

        out_json = self.try_dir / "report.json"
        with patch.object(L.M, "ROOT", self.root), \
             patch.object(sys, "argv", ["hstlint.py", "--json", str(out_json)]):
            stdout_buf = io.StringIO()
            with patch("sys.stdout", stdout_buf):
                code = L.main()

            self.assertEqual(code, 0)
            self.assertTrue(out_json.exists())
            report = json.loads(out_json.read_text(encoding="utf-8"))
            self.assertEqual(report["sources"], 1)
            self.assertEqual(report["flags"]["volatile"], 1)
            self.assertEqual(report["flags"]["selfassign"], 1)
            self.assertEqual(report["flags"]["dupcond"], 1)
            self.assertEqual(report["flags"]["goto"], 1)

    def test_main_detects_header_and_lang_mismatch(self) -> None:
        # File with unknown note provenance comment (header finding)
        self.create_source("mod/bad_header.c",
            "/* HSTMATCH module=A.BIN start=0x0 end=0x10 symbol=FUN_00010001 lang=c99 */\n"
            "/* Unknown provenance note */\n"
            "int FUN_00010001(void) { return 0; }\n"
        )
        # .c file claiming lang=c++
        self.create_source("mod/bad_lang.c",
            "/* HSTMATCH module=A.BIN start=0x0 end=0x10 symbol=FUN_00010002 lang=c++ */\n"
            "/* Hand-written reconstruction */\n"
            "int FUN_00010002(void) { return 0; }\n"
        )

        out_json = self.try_dir / "report.json"
        with patch.object(L.M, "ROOT", self.root), \
             patch.object(sys, "argv", ["hstlint.py", "--json", str(out_json)]):
            stdout_buf = io.StringIO()
            with patch("sys.stdout", stdout_buf):
                L.main()

            report = json.loads(out_json.read_text(encoding="utf-8"))
            self.assertIn("src/mod/bad_header.c", report["files"]["header"])
            self.assertIn("src/mod/bad_lang.c", report["files"]["lang"])

    def test_a_header_that_does_not_parse_is_a_finding_not_a_crash(self) -> None:
        # no end=, and a note of a known kind: the report lists the file under `header` instead of stopping
        self.create_source("mod/no_end.c",
            "/* HSTMATCH module=A.BIN start=0x0 symbol=FUN_00010003 lang=c99 */\n"
            "/* Hand-written reconstruction */\n"
            "extern int FUN_00010004(int);\n"
            "int FUN_00010003(void) { return 0; }\n"
        )
        self.create_source("mod/no_header.c",
            "/* Hand-written reconstruction */\n"
            "int FUN_00010005(void) { return 0; }\n"
        )
        out_json = self.try_dir / "report.json"
        with patch.object(L.M, "ROOT", self.root), \
             patch.object(sys, "argv", ["hstlint.py", "--json", str(out_json)]), \
             patch("sys.stdout", io.StringIO()):
            code = L.main()
        self.assertEqual(code, 0)
        report = json.loads(out_json.read_text(encoding="utf-8"))
        self.assertEqual(report["sources"], 2)
        self.assertEqual(sorted(report["files"]["header"]), ["src/mod/no_end.c", "src/mod/no_header.c"])

    def test_main_detects_conflicting_prototypes(self) -> None:
        self.create_source("mod/f1.c",
            "/* HSTMATCH module=A.BIN start=0x0 end=0x10 symbol=FUN_00010000 lang=c99 */\n"
            "/* Hand-written reconstruction */\n"
            "extern int FUN_00020000(int a);\n"
            "int FUN_00010000(int a) { return FUN_00020000(a); }\n"
        )
        self.create_source("mod/f2.c",
            "/* HSTMATCH module=A.BIN start=0x10 end=0x20 symbol=FUN_00010010 lang=c99 */\n"
            "/* Hand-written reconstruction */\n"
            "extern int FUN_00020000(int a, int b);\n"
            "int FUN_00010010(int a) { return FUN_00020000(a, 0); }\n"
        )

        out_json = self.try_dir / "report.json"
        with patch.object(L.M, "ROOT", self.root), \
             patch.object(sys, "argv", ["hstlint.py", "--json", str(out_json)]):
            stdout_buf = io.StringIO()
            with patch("sys.stdout", stdout_buf):
                L.main()

            report = json.loads(out_json.read_text(encoding="utf-8"))
            self.assertEqual(report["conflicting_symbols"], 1)
            self.assertIn("A.BIN:FUN_00020000", report["conflicts"])

    def test_main_show_option_and_gate_failure(self) -> None:
        # Create file that fails fake-match gate
        self.create_source("mod/gate_fail.c",
            "/* HSTMATCH module=A.BIN start=0x0 end=0x10 symbol=FUN_00010000 lang=c99 */\n"
            "/* Hand-written reconstruction */\n"
            "void FUN_00010000(void) { __asm__ volatile (\"nop\"); }\n"
        )

        out_json = self.try_dir / "report.json"
        with patch.object(L.M, "ROOT", self.root), \
             patch.object(sys, "argv", ["hstlint.py", "--json", str(out_json), "--show", "gate"]):
            stdout_buf = io.StringIO()
            with patch("sys.stdout", stdout_buf):
                code = L.main()

            self.assertEqual(code, 1)
            output = stdout_buf.getvalue()
            self.assertIn("src/mod/gate_fail.c", output)
            self.assertIn("GATE: 1 source(s) fail the fake-match gate", output)


if __name__ == "__main__":
    unittest.main()
