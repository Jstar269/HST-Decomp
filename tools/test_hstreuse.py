#!/usr/bin/env python3
"""Tests for the newlib note parsing of the licensing tool (hstreuse.py)."""
from __future__ import annotations

import io
import subprocess
import sys
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstorigin
import hstreuse as R

HEADER = "/* HSTMATCH module=EBOOT.BIN start=0x0000f040 end=0x0000f13c symbol=fflush lang=c99 cc=gcc171-O2 */\n"


class AdaptedNoteTests(unittest.TestCase):
    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        (self.root / "src" / "eboot").mkdir(parents=True)
        (self.root / "src" / "sharing_main").mkdir(parents=True)
        self.patches = [patch.object(R, "ROOT", self.root),
                        patch.object(hstorigin, "rel", lambda p, root=self.root: p.relative_to(root).as_posix())]
        for p in self.patches:
            p.start()

    def tearDown(self) -> None:
        for p in self.patches:
            p.stop()
        self.tmp.cleanup()

    def write(self, rel: str, text: str) -> Path:
        path = self.root / rel
        path.write_text(text, encoding="utf-8")
        return path

    def test_libc_note_without_release_takes_the_upstream_notice(self) -> None:
        # the form that stopped `hstreuse.py check` (2026-11-01): a two-word libc directory, no release, and no
        # copyright line in the source itself
        e = R.Entry(self.write("src/eboot/FUN_0000f040.c", HEADER + "/* Library source: newlib libc stdio fflush.c "
                               "function fflush (BSD-derived; Regents of the University of California, BSD licence), "
                               "adapted by an AI agent from the newlib source; exact match verified. */\nint fflush(void);\n"))
        self.assertEqual((e.kind, e.ver, e.function, e.upstream), ("adapted", None, "fflush", "libc/stdio/fflush.c"))
        self.assertEqual(e.expression, "LicenseRef-Newlib-UCB-Advertising-Notice")
        self.assertIn("Copyright (c) 1990, 2006 The Regents of the University of California", e.statements)

    def test_libm_note_and_unknown_file(self) -> None:
        e = R.Entry(self.write("src/eboot/FUN_0000b16c.c", HEADER + "/* Library source: newlib libm s_fabs.c function "
                               "fabs (fdlibm-derived), adapted by an AI agent. */\n"))
        self.assertEqual((e.upstream, e.expression), ("libm/math/s_fabs.c", "LicenseRef-Newlib-Sun-fdlibm"))
        with self.assertRaisesRegex(SystemExit, "no ADAPTED_NOTICES entry"):
            R.Entry(self.write("src/eboot/FUN_00000010.c", HEADER + "/* Library source: newlib libc stdio fopen.c "
                               "function fopen, adapted by an AI agent. */\n"))

    def test_clone_without_note_inherits_the_exemplar(self) -> None:
        self.write("src/eboot/FUN_000133f4.c", HEADER + "/* Library source: newlib libc stdlib rand.c function srand "
                   "(newlib, Red Hat / Cygnus licence), adapted by an AI agent. */\n")
        e = R.Entry(self.write("src/sharing_main/FUN_000133f4_000133f4.c", HEADER + "/* Clone of "
                               "src/eboot/FUN_000133f4.c (hstclone.py tag a2c3s): addresses substituted. */\n"
                               "/* Hand-written reconstruction from the disassembly. */\n"))
        self.assertEqual((e.kind, e.function, e.upstream), ("clone", "srand", "libc/stdlib/rand.c"))
        self.assertEqual(e.expression, "LicenseRef-Newlib-Red-Hat")

    def test_unreadable_note_still_stops(self) -> None:
        with self.assertRaisesRegex(SystemExit, "cannot read the newlib note"):
            R.Entry(self.write("src/eboot/FUN_00000020.c", HEADER + "/* Library source: something else */\n"))


GAME = "/* HSTMATCH module=EBOOT.BIN start=0x00100000 end=0x00100008 symbol=FUN_00100000 lang=c99 */\n"
SUN_NOTICE = ("/*\n * ====================================================\n"
              " * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.\n *\n"
              " * Developed at SunPro, a Sun Microsystems, Inc. business.\n"
              " * Permission to use, copy, modify, and distribute this\n"
              " * software is freely granted, provided that this notice\n * is preserved.\n */\n")
STRCPY = ("/* HSTMATCH module=EBOOT.BIN start=0x000149a8 end=0x00014a58 symbol=strcpy lang=c99 cc=gcc171-O2 */\n"
          "/* Library source: newlib 1.14.0 libc_string/strcpy.c function strcpy, preprocessed (comments kept). */\n"
          "char *strcpy(char *d, const char *s);\n")
STRCMP = ("/* HSTMATCH module=EBOOT.BIN start=0x00014934 end=0x000149a8 symbol=strcmp lang=c99 cc=gcc171-O2 */\n"
          "/* Library source: newlib 1.14.0 libc_machine_mips/strcmp.c function strcmp, preprocessed (comments kept). */\n"
          "/*\n * Copyright (c) 2001 Red Hat, Inc.\n *\n * The authors hereby grant permission to use, copy, modify, "
          "distribute,\n * and license this software. */\nint strcmp(const char *a, const char *b);\n")
BASE_TOML = """version = 1

[[annotations]]
path = ["src/**", "wip/**"]
SPDX-FileCopyrightText = "2026 Jstar269 and contributors"
SPDX-License-Identifier = "CC0-1.0"

[[annotations]]
path = ["REUSE.toml", ".gitignore", "third_party/newlib/README.md"]
SPDX-FileCopyrightText = "2026 Jstar269 and contributors"
SPDX-License-Identifier = "MIT"

{begin}
{end}
"""


class CheckFixture(unittest.TestCase):
    """A throwaway git repository for `hstreuse.py check` (no game data: synthetic sources only)."""

    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        subprocess.run(["git", "init", "-q"], cwd=self.root, check=True)
        (self.root / "LICENSES").mkdir()
        for lid in ("CC0-1.0", "MIT", "LicenseRef-Newlib-Red-Hat", "LicenseRef-Newlib-Sun-fdlibm",
                    "LicenseRef-Newlib-COPYING-NEWLIB"):
            (self.root / "LICENSES" / f"{lid}.txt").write_text(lid + "\n", encoding="utf-8")
        (self.root / "third_party" / "newlib").mkdir(parents=True)
        (self.root / "third_party" / "newlib" / "README.md").write_text(f"{R.BEGIN_MD}\n{R.END_MD}\n", encoding="utf-8")
        (self.root / "REUSE.toml").write_text(BASE_TOML.format(begin=R.BEGIN_TOML, end=R.END_TOML), encoding="utf-8")
        (self.root / ".gitignore").write_text("", encoding="utf-8")
        classify = hstorigin.classify
        self.patches = [patch.object(R, "ROOT", self.root), patch.object(R, "REUSE_TOML", self.root / "REUSE.toml"),
                        patch.object(R, "LICENSES", self.root / "LICENSES"),
                        patch.object(R, "README", self.root / "third_party" / "newlib" / "README.md"),
                        patch.object(hstorigin, "classify", lambda root=self.root: classify(root)),
                        patch.object(hstorigin, "rel", lambda p, root=self.root: p.relative_to(root).as_posix())]
        for p in self.patches:
            p.start()

    def tearDown(self) -> None:
        for p in self.patches:
            p.stop()
        self.tmp.cleanup()

    def add(self, rel: str, text: str, track: bool = True) -> None:
        path = self.root / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")
        if track:
            subprocess.run(["git", "add", "--", rel], cwd=self.root, check=True)

    def check(self, regenerate: bool = True) -> tuple[int, str]:
        out = io.StringIO()
        with redirect_stdout(out):
            if regenerate:
                R.newlib_command(write=True)
            subprocess.run(["git", "add", "-A", "--", "REUSE.toml", "LICENSES", "third_party", ".gitignore"],
                           cwd=self.root, check=True)
            rc = R.check_command()
        return rc, out.getvalue()


class CheckCommandTests(CheckFixture):
    def test_fixture_is_compliant(self) -> None:
        self.add("src/eboot/FUN_00100000.c", GAME + "int f(void) { return 0; }\n")
        self.add("src/eboot/strcpy_000149a8.c", STRCPY)
        rc, out = self.check()
        self.assertEqual(rc, 0, out)

    def test_a_cc0_source_with_a_newlib_notice_is_a_problem(self) -> None:
        # upstream fdlibm text without the `Library source: newlib` note: classified game, so REUSE.toml dedicates it
        # under CC0-1.0, although the notice in the file says Sun's terms apply
        self.add("src/eboot/FUN_00100000.c", GAME + SUN_NOTICE + "float f(float x) { return x; }\n")
        rc, out = self.check()
        self.assertEqual(rc, 1, out)
        self.assertIn("src/eboot/FUN_00100000.c", out)

    def test_the_red_hat_notice_of_2001_and_a_two_part_directory(self) -> None:
        self.add("src/eboot/strcmp_00014934.c", STRCMP)
        entry = R.Entry(self.root / "src/eboot/strcmp_00014934.c")
        self.assertEqual(entry.upstream, "libc/machine/mips/strcmp.c")
        self.assertEqual(entry.expression, "LicenseRef-Newlib-Red-Hat-2001")
        self.assertEqual(entry.copyrights, ["Copyright (c) 2001 Red Hat, Inc."])

    def test_the_two_functions_that_newlib_has_as_assembly(self) -> None:
        self.add("src/eboot/strlen_00014a40.c", STRCMP.replace("strcmp", "strlen").replace("1.14.0", "1.12.0")
                 .replace("2001 Red Hat", "2001, 2002 Red Hat"))
        entry = R.Entry(self.root / "src/eboot/strlen_00014a40.c")
        self.assertEqual((entry.upstream, entry.expression, entry.copyrights),
                         ("libc/machine/mips/strlen.c", "LicenseRef-Newlib-Red-Hat-2001",
                          ["Copyright (c) 2001, 2002 Red Hat, Inc."]))
        self.add("src/eboot/memcpy_00011090.c", STRCPY.replace("strcpy", "memcpy").replace("1.14.0", "1.12.0")
                 .replace("libc_string", "libc_machine_mips"))
        entry = R.Entry(self.root / "src/eboot/memcpy_00011090.c")      # no notice of its own: newlib's default
        self.assertEqual((entry.upstream, entry.expression, entry.copyrights),
                         ("libc/machine/mips/memcpy.c", "LicenseRef-Newlib-Red-Hat", [R.RED_HAT_DEFAULT["1.12.0"]]))

    def test_the_unexpanded_berkeley_notice_gets_the_strictest_licence(self) -> None:
        text = ("/*\n * Copyright (c) 1990 Regents of the University of California.\n * All rights reserved.\n *\n"
                " * %sccs.include.redist.c%\n */\n")
        self.assertEqual(R.families(text), {
            "LicenseRef-Newlib-UCB-BSD-4-Clause": {"Copyright (c) 1990 Regents of the University of California"}})

    def test_gnu_text_needs_a_gpl_annotation(self) -> None:
        self.add("src/eboot/__adddf3_0002166c.c", GAME + "/* Copyright (C) 1994 Free Software Foundation, Inc. */\n"
                 "double f(double a) { return a; }\n")
        rc, out = self.check()
        self.assertEqual(rc, 1, out)
        self.assertIn("carries a third-party notice (GNU/FSF)", out)
        (self.root / "LICENSES" / "GPL-3.0-or-later.txt").write_text("GPL\n", encoding="utf-8")
        with (self.root / "REUSE.toml").open("a", encoding="utf-8") as f:
            f.write('\n[[annotations]]\npath = "src/eboot/__adddf3_0002166c.c"\nprecedence = "override"\n'
                    'SPDX-FileCopyrightText = "x"\nSPDX-License-Identifier = "GPL-3.0-or-later"\n')
        rc, out = self.check(regenerate=False)
        self.assertEqual(rc, 0, out)

    def test_a_later_annotation_cannot_replace_the_generated_newlib_licence(self) -> None:
        self.add("src/eboot/strcpy_000149a8.c", STRCPY)
        self.check()
        for expression in ("LicenseRef-Newlib-COPYING-NEWLIB", "CC0-1.0 OR LicenseRef-Newlib-Red-Hat"):
            toml = (self.root / "REUSE.toml").read_text(encoding="utf-8").split(R.END_TOML)[0] + R.END_TOML + "\n"
            (self.root / "REUSE.toml").write_text(
                toml + f'\n[[annotations]]\npath = "src/eboot/strcpy_000149a8.c"\nprecedence = "override"\n'
                f'SPDX-FileCopyrightText = "x"\nSPDX-License-Identifier = "{expression}"\n', encoding="utf-8")
            rc, out = self.check(regenerate=False)
            self.assertEqual(rc, 1, f"{expression}: {out}")
            self.assertIn("src/eboot/strcpy_000149a8.c", out)

    def test_untracked_scratch_sources_are_left_out(self) -> None:
        # a scratch near miss under wip/ that git does not track must not change the generated block or the verdict
        # (lbpreuse.py has done this since its port: tracked_classes)
        self.add("src/eboot/strcpy_000149a8.c", STRCPY)
        self.check()
        self.add("wip/strcpy_scratch.c", STRCPY, track=False)
        rc, out = self.check(regenerate=False)
        self.assertEqual(rc, 0, out)
        with redirect_stdout(io.StringIO()):
            R.newlib_command(write=True)
        self.assertNotIn("wip/strcpy_scratch.c", (self.root / "REUSE.toml").read_text(encoding="utf-8"))

    def test_an_annotation_without_a_licence_is_reported_not_a_crash(self) -> None:
        self.add("src/eboot/FUN_00100000.c", GAME + "int f(void) { return 0; }\n")
        self.check()
        toml = (self.root / "REUSE.toml").read_text(encoding="utf-8")
        (self.root / "REUSE.toml").write_text(
            toml + '\n[[annotations]]\npath = "src/eboot/**"\nSPDX-FileCopyrightText = "x"\n'
            'SPDX-Licence-Identifier = "CC0-1.0"\n', encoding="utf-8")
        rc, out = self.check(regenerate=False)
        self.assertEqual(rc, 1, out)
        self.assertIn("lacks SPDX-License-Identifier", out)


GCC = "/* HSTMATCH module=EBOOT.BIN start=0x00100200 end=0x00100208 symbol=FUN_00100200 lang=c99 cc=gcc333xa-O2 */\n"
PARTS = ("/* The state of each thread.\n"
         "   From newlib 1.12.0: the types and the macro _REENT_INIT_PTR (newlib/libc/include/sys/reent.h, with the types\n"
         "   it includes).\n"
         "   Not from newlib: the thread list, and the clearing of `_atexit0._next`. */\n")
CODE = "int f(void) { return 0; }\n"
REAL_LICENSES = R.LICENSES                     # CheckFixture replaces R.LICENSES


def notice(licence: str) -> str:
    """The text of LICENSES/<licence>.txt as a source carries it: a comment, with the years of newlib 1.12.0."""
    text = (REAL_LICENSES / f"LicenseRef-Newlib-{licence}.txt").read_text(encoding="utf-8")
    text = text.replace("2004, 2005 Red Hat", "2004 Red Hat")
    return "/*\n" + "".join(f" * {line}".rstrip() + "\n" for line in text.splitlines()) + " */\n"


class MixedSourceTests(CheckFixture):
    """A source with parts of newlib beside other code: accepted only in the private class and with complete terms."""
    PATH = "src/eboot/FUN_00100200.c"

    def setUp(self) -> None:
        super().setUp()
        for lid in ("Red-Hat", "Birgmeier"):
            name = f"LicenseRef-Newlib-{lid}.txt"
            (self.root / "LICENSES" / name).write_bytes((REAL_LICENSES / name).read_bytes())

    def assertRefused(self, text: str, *reasons: str) -> None:
        self.add(self.PATH, text)
        rc, out = self.check()
        self.assertEqual(rc, 1, out)
        for reason in reasons:
            self.assertRegex(out, f"PROBLEM: {self.PATH} .*{reason}")
        self.assertNotIn(self.PATH, (self.root / "REUSE.toml").read_text(encoding="utf-8"))
        self.assertNotIn(self.PATH, (self.root / "third_party/newlib/README.md").read_text(encoding="utf-8"))

    def test_a_private_source_with_both_sentences_and_whole_notices_passes(self) -> None:
        self.add(self.PATH, GCC + PARTS + notice("Red-Hat") + "typedef long a;\n" + notice("Birgmeier") + CODE)
        self.add("src/eboot/FUN_00100000.c", GAME + CODE)
        self.add("src/eboot/FUN_00100100.c", GCC + CODE)                    # the same class without newlib text
        rc, out = self.check()
        self.assertEqual(rc, 0, out)
        toml = (self.root / "REUSE.toml").read_text(encoding="utf-8")
        self.assertIn('path = [\n  "src/eboot/FUN_00100200.c",\n]\nprecedence = "override"\nSPDX-FileCopyrightText = [\n'
                      '  "Copyright (c) 1993 Martin Birgmeier",\n'
                      '  "Copyright (c) 1994, 1997, 2001, 2002, 2003, 2004 Red Hat Incorporated",\n'
                      '  "2026 Jstar269 and contributors",\n]\nSPDX-License-Identifier = '
                      '"LicenseRef-Newlib-Red-Hat AND LicenseRef-Newlib-Birgmeier AND CC0-1.0"\n', toml)
        self.assertEqual(toml.count("FUN_001"), 1)
        self.assertIn(f"| `{self.PATH}` | mixed | 1.12.0 | `newlib/libc/include/sys/reent.h` | only the parts its comment "
                      "names | Red-Hat, Birgmeier |", (self.root / "third_party/newlib/README.md").read_text(encoding="utf-8"))

    def test_the_default_notice_alone_is_enough_when_the_file_has_no_other(self) -> None:
        self.add(self.PATH, GCC + PARTS + notice("Red-Hat") + CODE)
        rc, out = self.check()
        self.assertEqual(rc, 0, out)
        self.assertIn('"LicenseRef-Newlib-Red-Hat AND CC0-1.0"', (self.root / "REUSE.toml").read_text(encoding="utf-8"))

    def test_a_public_class_is_refused(self) -> None:
        self.assertRefused(GAME + PARTS + notice("Red-Hat") + notice("Birgmeier") + CODE, "carries a third-party notice")

    def test_without_both_sentences_it_is_refused(self) -> None:
        both = "no comment before the code has both"
        first, second = PARTS.index("   From newlib"), PARTS.index("   Not from newlib")
        for name, parts in {
                "no first": PARTS[:first] + PARTS[second:], "no second": PARTS[:second] + "*/\n",
                "no first list": PARTS[:first] + "   From newlib 1.12.0: .\n" + PARTS[second:],
                "first list missing": PARTS[:first] + "   From newlib 1.12.0:\n" + PARTS[second:],
                "no second list": PARTS[:second] + "   Not from newlib: . */\n",
                "second list none": PARTS[:second] + "   Not from newlib: none. */\n",
                "no release": PARTS.replace("newlib 1.12.0:", "newlib:"),
                "two comments": PARTS[:second] + "*/\n/*" + PARTS[second:], "after the code": CODE + PARTS}.items():
            with self.subTest(name):
                self.assertRefused(GCC + parts + notice("Red-Hat") + notice("Birgmeier") + CODE,
                                   "carries a third-party notice", both)
        self.assertRefused(GCC + PARTS.replace("1.12.0", "1.11.0") + notice("Red-Hat") + CODE, "no default notice")
        self.assertRefused(GCC + PARTS.replace("newlib/libc/include/sys/reent.h", "reent") + notice("Red-Hat") + CODE,
                           "names no upstream file")

    def test_a_shortened_notice_is_refused(self) -> None:
        red_hat, birgmeier = notice("Red-Hat"), notice("Birgmeier")
        for name, notices, licence in (
                ("birgmeier without its end", red_hat + birgmeier.replace(" * to anyone/anything when using this software.\n", ""),
                 "Birgmeier"),
                ("birgmeier copyright line only", red_hat + "/* Copyright (c) 1993 Martin Birgmeier */\n", "Birgmeier"),
                ("red hat without a condition", red_hat.replace(" *     prior written permission.\n", "") + birgmeier, "Red-Hat"),
                ("red hat copyright line only", f"/* {R.RED_HAT_DEFAULT['1.12.0']}. */\n" + birgmeier, "Red-Hat"),
                ("red hat of another release", red_hat.replace("2003, 2004 Red", "2003 Red") + birgmeier, "Red-Hat"),
                ("no red hat", birgmeier, "Red-Hat")):
            with self.subTest(name):
                self.assertNotEqual(notices, red_hat + birgmeier)
                self.assertRefused(GCC + PARTS + notices + CODE, f"the notice LicenseRef-Newlib-{licence} is not there in full")
        # no notice at all: nothing but the sentence says that newlib's terms apply
        self.assertRefused(GCC + PARTS + CODE, "the notice LicenseRef-Newlib-Red-Hat is not there in full")

    def test_another_projects_notice_is_refused(self) -> None:
        self.assertRefused(GCC + PARTS + notice("Red-Hat") + "/* Copyright (C) 1994 Free Software Foundation, Inc. */\n" + CODE,
                           "it carries another notice .GNU/FSF.")

    def test_every_licence_text_is_found_whole_in_a_comment_with_other_years(self) -> None:
        for licence in R.ID_ORDER:
            with self.subTest(licence), patch.object(R, "LICENSES", REAL_LICENSES):
                text = notice(licence.removeprefix("LicenseRef-Newlib-")).replace("1990", "1990, 2006")
                self.assertTrue(any(R.whole_notice(licence).search(c) for c in R.comment_words(text)))


if __name__ == "__main__":
    unittest.main()
