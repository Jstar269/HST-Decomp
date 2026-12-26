#!/usr/bin/env python3
"""Tests for the fake-match gate (hstgate.py) and for the places that must use it."""
from __future__ import annotations

import sys
import json
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstgate as G
import hstmatch as M


def kinds(text: str, header: dict | None = None, tree: str = "src") -> set[str]:
    return {f.kind for f in G.check_text(text, header, tree)}


def refused(text: str, header: dict | None = None, tree: str = "src") -> set[str]:
    return {f.kind for f in G.refusals(G.check_text(text, header, tree))}


class RefusalTests(unittest.TestCase):
    def test_plain_c_has_no_findings(self) -> None:
        self.assertEqual(kinds('#include <string.h>\n#pragma inline_depth(8)\nint f(int a) { return a + 1; }\n'), set())

    def test_asm_statements_are_refused_whatever_the_dialect(self) -> None:
        self.assertEqual(refused('void f(void) { __asm__ volatile ("addiu $2,$2,1"); }'), {"asm-emit"})
        self.assertEqual(refused('void f(void) { asm("nop"); }'), {"asm-emit"})
        self.assertEqual(refused('asm void f(void) {\n  addiu r3, r3, 1\n  blr\n}\n'), {"asm-emit"})
        self.assertEqual(refused('void f(void) { __asm { nop } }'), {"asm-emit"})
        self.assertEqual(refused('void f(void) { _asm { nop } }'), {"asm-emit"})

    def test_a_register_binding_and_an_empty_barrier_are_tagged_but_allowed(self) -> None:
        text = 'void f(const unsigned char *src) {\n    register unsigned char c asm("$2") = *src;\n}\n'
        self.assertEqual(kinds(text), {"register-asm-binding"})
        self.assertEqual(refused(text), set())
        self.assertEqual(kinds('void f(void) { __asm__ __volatile__("" ::: "memory"); }'), {"empty-asm-barrier"})
        self.assertEqual(refused('void f(void) { asm volatile("" : : : "memory"); }'), set())
        # a binding does not excuse real code in the same function
        self.assertEqual(refused('void f(void) { register int c asm("$2") = 1; asm("nop"); }'), {"asm-emit"})

    def test_data_directives_are_refused_but_member_access_and_designators_are_not(self) -> None:
        self.assertEqual(refused('void f(void) { __asm__(".word 0x27bdffe0"); }'), {"asm-emit", "data-directive"})
        self.assertEqual(refused('const char *s = ".byte 1, 2";'), {"data-directive"})
        self.assertEqual(refused('__asm__(".incbin \\"retail.bin\\"");'), {"asm-emit", "data-directive"})
        self.assertEqual(kinds('struct S { int word; } s = { .word = 1 };\nint g(struct S *p) { return p->word + s.word; }\n'), set())

    def test_pragmas(self) -> None:
        self.assertEqual(refused("#pragma asm\n"), {"pragma-code"})
        self.assertEqual(refused("#pragma push_asm\n"), {"pragma-code"})
        self.assertEqual(kinds("#pragma opt_strength_reduction off\n#pragma inline_depth(8)\n#pragma exceptions on\n"), set())
        findings = G.check_text("#pragma mystery on\n", None, "src")
        self.assertEqual([(f.kind, f.severity) for f in findings], [("pragma-unknown", G.WARN)])

    def test_text_section_tricks_and_binary_includes_are_refused(self) -> None:
        self.assertEqual(refused('__attribute__((section(".text"))) const unsigned code[] = { 0x27bdffe0 };'), {"text-section"})
        self.assertEqual(refused('#pragma section ".text"\n'), {"text-section"})
        self.assertEqual(refused('const unsigned char blob[] = {\n#include "retail.bin"\n};\n'), {"binary-include"})
        self.assertEqual(refused('#include "table.inc"\n'), {"binary-include"})
        self.assertEqual(refused('#include <stdio.h>\n#include "local.h"\n'), set())

    def test_extra_is_refused_only_in_src(self) -> None:
        self.assertEqual(refused("int x;", {"extra": "-opt nopeephole"}, "src"), {"extra-header"})
        self.assertEqual(refused("int x;", {"extra": "-opt nopeephole"}, "wip"), set())
        self.assertEqual(refused("int x;", {"module": "EBOOT.BIN"}, "src"), set())

    def test_comments_are_not_scanned_but_strings_are(self) -> None:
        self.assertEqual(kinds("/* asm(\".word 1\") */\n// __asm__ volatile (\"nop\");\nint x;\n"), set())
        self.assertEqual(refused('const char *s = "/* not a comment */ .word 7";'), {"data-directive"})

    def test_findings_carry_line_numbers(self) -> None:
        found = G.check_text("int a;\nint b;\nvoid f(void) { asm(\"nop\"); }\n")
        self.assertEqual([f.line for f in found], [3])


class WiringTests(unittest.TestCase):
    """The gate must be called from the matcher, the harvester and the linter."""

    def source(self, name: str) -> str:
        return (Path(__file__).resolve().parent / name).read_text(encoding="utf-8")

    def test_hstmatch_reports_a_distinct_status(self) -> None:
        text = self.source("hstmatch.py")
        self.assertIn("import hstgate", text)
        self.assertIn('status, detail = "EXACT_FAILS_GATE"', text)

    def test_hstlane_harvest_refuses_and_hstlint_reports(self) -> None:
        if (Path(__file__).resolve().parent / "hstlane.py").is_file():   # maintainer-only, not published
            self.assertIn("hstgate.new_source_refusals(hstgate.check_file(p, src_root))", self.source("hstlane.py"))
        self.assertIn('flags["gate"]', self.source("hstlint.py"))

    def test_check_file_uses_the_tree_of_the_path(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "src").mkdir()
            (root / "wip").mkdir()
            text = '/* HSTMATCH module=EBOOT.BIN start=0x0 end=0x4 symbol=f lang=c99 extra="-opt x" */\nint f;\n'
            (root / "src" / "a.c").write_text(text, encoding="utf-8")
            (root / "wip" / "a.c").write_text(text, encoding="utf-8")
            self.assertEqual({f.kind for f in G.refusals(G.check_file(root / "src" / "a.c", root))}, {"extra-header"})
            self.assertEqual(G.refusals(G.check_file(root / "wip" / "a.c", root)), [])

    def test_the_tree_has_no_refused_source_and_only_the_known_idioms(self) -> None:
        root = G.ROOT
        refused_files, idioms, vfpu, legacy_steer = [], [], [], []
        for p in sorted((root / "src").rglob("*")):
            if p.suffix in (".c", ".cpp"):
                found = G.check_file(p, root)
                if G.refusals(found):
                    refused_files.append(p.name)
                if any(f.kind == "vfpu-inline-asm" for f in found):
                    vfpu.append(p.name)       # the VFPU rule's sources (owner decision 2026-10-27)
                    self.assertIn(" asm=vfpu", p.read_text(encoding="utf-8").split("\n", 1)[0], p.name)
                elif any(f.severity == G.IDIOM and f.kind not in ("steer-pragma", "original-assembly") for f in found):
                    idioms.append(p.name)
                if any(f.kind == "steer-pragma" for f in found):   # the steering class (owner decision 2026-11-09)
                    self.assertIn("steer=pragma:", p.read_text(encoding="utf-8"), p.name)
                if any(f.kind in G.NEW_SOURCE_REFUSALS for f in found):
                    legacy_steer.append(p.name)
        self.assertEqual(refused_files, [])
        # the known idiom sources are Sony SDK code, which the public tree does not carry (hstpublish.py);
        # __getreent and FUN_00011600 (the libc's reent lookup) bind the thread pointer k0 to a register variable: it is
        # the only way to name that register in C
        known = ["FUN_00011600.c", "FUN_00011600.c",
                 "__getreent_0000fe3c.c", "__getreent_0000fe3c_0000fe3c.c", "str_copy_n_0006f644.c",
                 "str_copy_n_00070e04.c"]
        self.assertEqual(sorted(idioms), [n for n in known if any((root / "src").rglob(n))])
        # steering pragmas accepted before the steer-pragma rule (2026-11-09), unnamed: no new one may join them
        self.assertLessEqual(set(legacy_steer), LEGACY_STEER)


LEGACY_STEER = {"libfont_init_00044d40.cpp", "register_globals_000029f0.c", "reset_block_001c0adc.c",
                "select_global_mode_002ad938.c", "slot_apply_float_001b359c.c", "vec48_grow_append_0027af84.cpp",
                "vector8_grow_append_000e9074.cpp", "register_globals_000029f0_000029f0.c", "reset_block_001cecf0.c",
                "select_global_mode_002bd0f4.c", "slot_apply_float_001c1984.c", "vec48_grow_append_0028c268.cpp",
                "vector8_grow_append_000ee148.cpp"}


class OlderMwccTests(unittest.TestCase):
    """Owner decision 2026-12-25: an older mwccpsp build only for CodeWarrior's C++ runtime, there and nowhere else."""

    BODY = "void *f(void) { return 0; }\n"
    OUTSIDE = {"mwcc205-outside-runtime"}

    def refused(self, module: str = "EBOOT.BIN", start: int = 0xbcc, end: int = 0xc7c, symbol: str = "__nw__FUi",
                cc: str = "mwcc205", tree: str = "src", **more: str) -> set[str]:
        header = {"module": module, "start": f"0x{start:08x}", "end": f"0x{end:08x}", "symbol": symbol, "cc": cc} | more
        return {f.kind for f in G.refusals(G.check_text(self.BODY, header, tree, G.ROOT))}

    def test_a_runtime_function_passes_in_both_modules(self) -> None:
        for module in ("EBOOT.BIN", "hstp_trans_main.prx"):
            self.assertEqual(self.refused(module), set())
            self.assertEqual(self.refused(module, 0xb30, 0xbcc, "__nw__FUiRCQ23std9nothrow_t"), set())
            self.assertEqual(self.refused(module, 0x6e8, 0x788, "__destroy_new_array"), set())      # the first one
            self.assertEqual(self.refused(module, 0x2fc0, 0x3000, "__construct_array"), set())      # up to the end

    def test_every_place_outside_the_block_is_refused(self) -> None:
        # a runtime name does not help: the byte before and after, both borders, the game's own code
        for module in ("EBOOT.BIN", "hstp_trans_main.prx"):
            for start, end in ((0x6e0, 0x6e8), (0x6e4, 0x788), (0x2fe8, 0x3004), (0x3000, 0x3004), (0x4408, 0x449c),
                               (0x1b9020, 0x1b9364), (0xbcc, 0xbcc), (0xc7c, 0xbcc)):
                self.assertEqual(self.refused(module, start, end), self.OUTSIDE, (module, hex(start), hex(end)))
        for module in ("libfont.prx", "scePsmf_library.prx", "scePsmfP_library.prx", "hstp_trans_sceFont_Library.prx"):
            self.assertEqual(self.refused(module), self.OUTSIDE, module)
        for tree in ("wip", "other"):
            self.assertEqual(self.refused(start=0x1b9020, end=0x1b9364, tree=tree), self.OUTSIDE)

    def test_a_function_without_a_runtime_name_is_refused_inside_the_block(self) -> None:
        for symbol in ("FUN_00000bcc", "__dt__10C_00000a3cFv", "__nw__FUiPv", "x__nw__FUi", "__nw__FUi2",
                       "__dl__FPv", "__dla__FPv"):
            self.assertEqual(self.refused(symbol=symbol), self.OUTSIDE, symbol)

    def test_a_helper_or_a_broken_span_is_refused(self) -> None:
        self.assertEqual(self.refused(helpers="FUN_001b9020@0x001b9020-0x001b9364"), self.OUTSIDE)
        header = {"module": "EBOOT.BIN", "start": "0x00000bcc", "end": "none", "symbol": "__nw__FUi", "cc": "mwcc205"}
        self.assertEqual({f.kind for f in G.refusals(G.check_text(self.BODY, header, "src", G.ROOT))}, self.OUTSIDE)

    def test_another_build_or_spelling_is_refused_everywhere(self) -> None:
        for cc in ("mwcc210", "mwcc180", "mwcc", "MWCC205", "mwcc205-O4", "mwcc219-O4"):
            for start, end in ((0xbcc, 0xc7c), (0x1b9020, 0x1b9364)):
                self.assertEqual(self.refused(start=start, end=end, cc=cc), {"unknown-mwcc-profile"}, cc)
        self.assertEqual(self.refused(start=0x1b9020, end=0x1b9364, symbol="FUN_001b9020", cc="mwcc219"), set())

    def test_a_profile_key_the_rules_do_not_read_is_refused(self) -> None:
        for cc in (" mwcc205", "mwcc205 ", " gcc171a-O2"):
            self.assertIn("unread-profile-key", self.refused(start=0x1b9020, end=0x1b9364, cc=cc), cc)
        self.assertEqual(self.refused(cc="mwcc219", profile="mwcc205"), {"unread-profile-key"})

    def test_the_block_is_the_owners_range_and_every_older_source_is_a_runtime_function(self) -> None:
        self.assertEqual(G.OLDER_MWCC_PROFILES, {"mwcc205"})
        self.assertEqual(G.MWCC_RUNTIME, dict.fromkeys(("EBOOT.BIN", "hstp_trans_main.prx"), (0x6e8, 0x3000)))
        import hstorigin
        for p in (G.ROOT / "src").rglob("*.c*"):
            with p.open(encoding="utf-8", errors="replace") as f:
                line = f.readline()
            if "cc=mwcc" in line and "cc=mwcc219" not in line:
                self.assertEqual(hstorigin.own_class(p), "mw-runtime", p.name)
                self.assertEqual(G.refusals(G.check_file(p)), [], p.name)


class SteerPragmaTests(unittest.TestCase):
    """Project rule (owner decision 2026-11-09): a per-function optimiser-pass pragma is the idiom steer-pragma when
    it is scoped (push/pop or reset) and declared (steer=pragma:<name>); otherwise a warning that a harvest refuses."""

    BODY = "int f(int a)\n{\n    return a;\n}\n"

    def kinds(self, text: str) -> set[str]:
        return {f.kind for f in G.check_text(text, {}, "src") if f.kind.startswith("steer")}

    def test_scoped_and_declared_is_the_idiom(self) -> None:
        text = "/* steer=pragma:opt_lifetimes */\n#pragma push\n#pragma opt_lifetimes off\n" + self.BODY + "#pragma pop\n"
        self.assertEqual(self.kinds(text), {"steer-pragma"})
        self.assertEqual(G.new_source_refusals(G.check_text(text, {}, "src")), [])

    def test_reset_scopes_it(self) -> None:
        text = "/* steer=pragma:opt_propagation */\n#pragma opt_propagation off\n" + self.BODY + "#pragma opt_propagation reset\n"
        self.assertEqual(self.kinds(text), {"steer-pragma"})

    def test_unscoped_or_undeclared_is_a_warning_a_harvest_refuses(self) -> None:
        unscoped = "/* steer=pragma:opt_lifetimes */\n#pragma opt_lifetimes off\n" + self.BODY
        undeclared = "#pragma push\n#pragma opt_lifetimes off\n" + self.BODY + "#pragma pop\n"
        unpopped = "/* steer=pragma:opt_lifetimes */\n#pragma push\n#pragma opt_lifetimes off\n" + self.BODY
        for text, kind in ((unscoped, "steer-pragma-unscoped"), (undeclared, "steer-pragma-undeclared"),
                           (unpopped, "steer-pragma-unscoped")):
            found = G.check_text(text, {}, "src")
            self.assertEqual(self.kinds(text), {kind})
            self.assertEqual(G.refusals(found), [])                       # accepted proofs keep passing
            self.assertEqual({f.kind for f in G.new_source_refusals(found)}, {kind})

    def test_a_declaration_in_code_or_for_another_pragma_does_not_count(self) -> None:
        text = "/* steer=pragma:opt_dead_code */\n#pragma push\n#pragma opt_lifetimes off\n" + self.BODY + "#pragma pop\n"
        self.assertEqual(self.kinds(text), {"steer-pragma-undeclared"})

    def test_unit_settings_are_not_steering(self) -> None:
        text = "#pragma opt_strength_reduction off\n#pragma inline_depth(8)\n" + self.BODY
        self.assertEqual(self.kinds(text), set())


class SdkOnlyProfileTests(unittest.TestCase):
    """cc=gcc404x-* (owner decision 2026-11-09), gcc404d-* and gcc333x*-* (2026-12-25) are for SDK and library code only; the
    gate refuses them for a function outside the units of data/sdk-gcc4-units.json, so game code keeps mwccpsp."""

    BODY = "unsigned f(unsigned *p) { return *p & 0xffffff; }\n"

    def header(self, module: str, start: int, end: int, cc: str = "gcc404x-O2") -> dict:
        return {"module": module, "start": f"0x{start:08x}", "end": f"0x{end:08x}", "cc": cc}

    def refused(self, header: dict, root: Path) -> set[str]:
        return {f.kind for f in G.refusals(G.check_text(self.BODY, header, "src", root))}

    def test_inside_a_unit_passes_and_outside_is_refused(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "data").mkdir()
            (root / "data" / "sdk-gcc4-units.json").write_text(json.dumps({"modules": {"EBOOT.BIN": [
                {"start": "0x00001000", "end": "0x00002000", "functions": 3, "ins_functions": ["0x00001100"]}]}}),
                encoding="utf-8")
            self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x1100, 0x1140), root), set())
            self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x2000, 0x2040), root), {"gcc404x-outside-sdk"})
            self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x1fc0, 0x2040), root), {"gcc404x-outside-sdk"})
            self.assertEqual(self.refused(self.header("hstp_trans_main.prx", 0x1100, 0x1140), root),
                             {"gcc404x-outside-sdk"})
            for cc in ("gcc404d-Os", "gcc333x-O2", "gcc333xl-O2", "gcc333xb-O2", "gcc333xa-O2"):
                self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x1100, 0x1140, cc), root), set())
                self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x2000, 0x2040, cc), root),
                                 {cc.partition("-")[0] + "-outside-sdk"})
            # the other profiles are not restricted
            self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x2000, 0x2040, "gcc402x-O2"), root), set())
            self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x2000, 0x2040, "gcc171-O2"), root), set())

    def test_the_no_strict_aliasing_profiles_are_bound_to_their_own_ranges(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "data").mkdir()
            unit = lambda lo, hi: {"EBOOT.BIN": [{"start": f"0x{lo:08x}", "end": f"0x{hi:08x}"}]}
            (root / "data" / "sdk-gcc4-units.json").write_text(json.dumps(
                {"modules": unit(0x1000, 0x2000), "no_strict_aliasing": unit(0x1800, 0x1c00),
                 "no_strict_aliasing_gcc4": unit(0x1c00, 0x2000)}), encoding="utf-8")
            for cc, own, other in (("gcc171n-O2", 0x1800, 0x1c00), ("gcc333xn-O2", 0x1800, 0x1c00),
                                   ("gcc404n-O2", 0x1c00, 0x1800), ("gcc404n-Os", 0x1c00, 0x1800)):
                self.assertEqual(self.refused(self.header("EBOOT.BIN", own, own + 0x40, cc), root), set())
                self.assertEqual(self.refused(self.header("EBOOT.BIN", other, other + 0x40, cc), root),
                                 {cc.partition("-")[0] + "-outside-sdk"})
                self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x1100, 0x1140, cc), root),
                                 {cc.partition("-")[0] + "-outside-sdk"})   # an SDK unit is not enough
                self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x1800, 0x1840, cc), root / "none"),
                                 {cc.partition("-")[0] + "-outside-sdk"})

    def test_a_malformed_span_or_a_helper_is_outside_every_unit(self) -> None:
        # a start in game code with an end below the unit's end, an empty span, and a helper at another address
        for start, end in ((0x1b9020, 0x2d4a8), (0x2d498, 0x2d498)):
            self.assertEqual(self.refused(self.header("EBOOT.BIN", start, end), G.ROOT), {"gcc404x-outside-sdk"})
        with_helper = self.header("EBOOT.BIN", 0x2d498, 0x2d4a8) | {"helpers": "FUN_001b9020@0x001b9020-0x001b9364"}
        self.assertEqual(self.refused(with_helper, G.ROOT), {"gcc404x-outside-sdk"})

    def test_every_gcc_family_has_a_rule_and_an_unknown_one_is_refused(self) -> None:
        families = {name.partition("-")[0] for name in M.GCC_PROFILE_NAMES}
        rules = (G.SDK_ONLY_PROFILES, G.NO_ALIASING_PROFILES, G.NO_ALIASING_GCC4_PROFILES, G.OPEN_PROFILES,
                 G.ASSEMBLER_OPTION_PROFILES)
        self.assertEqual({f: sum(f in r for r in rules) for f in families}, dict.fromkeys(families, 1))
        for cc in ("gcc404z-O2", "gcc333y-O2", "GCC404D-O2"):
            self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x2d498, 0x2d4a8, cc), G.ROOT), {"unknown-gcc-profile"})

    def test_without_the_unit_list_every_gcc404x_source_is_refused(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x2d498, 0x2d4a8), Path(tmp)),
                             {"gcc404x-outside-sdk"})

    def test_the_committed_list_holds_sdk_code_and_not_game_code(self) -> None:
        self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x2d498, 0x2d4a8), G.ROOT), set())   # ins $zero, SDK
        self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x1b9020, 0x1b9364), G.ROOT),        # MWCC game code
                         {"gcc404x-outside-sdk"})

    def test_the_committed_gcc404n_ranges_are_the_3d_library_and_nothing_else(self) -> None:
        self.assertEqual(self.refused(self.header("EBOOT.BIN", 0x3dab4, 0x3daf8, "gcc404n-O2"), G.ROOT), set())
        for module, delta in (("EBOOT.BIN", 0), ("hstp_trans_main.prx", 0x28)):
            for start, end, inside in ((0x28d90, 0x28db8, True), (0x42510, 0x42698, True),     # its first and last code
                                       (0x26b24, 0x26f34, False), (0x28d8c, 0x28db8, False), (0x42694, 0x4269c, False),
                                       (0x42698, 0x4269c, False)):
                header = self.header(module, start + delta, end + delta, "gcc404n-O2")
                self.assertEqual(self.refused(header, G.ROOT), set() if inside else {"gcc404n-outside-sdk"})

    def test_the_committed_library_blocks_end_where_the_library_ends(self) -> None:
        for module, blocks in (("EBOOT.BIN", ((0x1f860, 0x42698), (0x29692c, 0x29a468))),
                               ("hstp_trans_main.prx", ((0x1f888, 0x426c0), (0x2a5bbc, 0x2a96f8)))):
            for start, end in blocks:
                for cc in ("gcc404x-O2", "gcc404d-O2", "gcc333x-O3"):
                    for lo, hi, inside in ((start, start + 4, True), (end - 4, end, True), (start - 4, start, False),
                                           (start - 4, start + 4, False), (end - 4, end + 4, False), (end, end + 4, False)):
                        self.assertEqual(self.refused(self.header(module, lo, hi, cc), G.ROOT),
                                         set() if inside else {cc.split("-")[0] + "-outside-sdk"}, (module, hex(lo), cc))

    def test_no_source_in_src_uses_an_sdk_only_profile_outside_the_units(self) -> None:
        for p in sorted((G.ROOT / "src").rglob("*")):
            if p.suffix in (".c", ".cpp"):
                self.assertFalse([f for f in G.check_file(p, G.ROOT) if f.kind.endswith("-outside-sdk")], p.name)


class VfpuRuleTests(unittest.TestCase):
    """Project rule (owner decision 2026-10-27): VFPU-only inline asm is allowed, as the idiom vfpu-inline-asm, when
    the header says asm=vfpu and a line starting 'Original inline VFPU asm:' gives the reason. Anything else is
    asm-emit."""
    HEADER = {"module": "EBOOT.BIN", "start": "0x0", "end": "0x4", "symbol": "f", "asm": "vfpu"}
    OK = ('/* HSTMATCH module=EBOOT.BIN start=0x0 end=0x4 symbol=f cc=gcc171-O2 asm=vfpu */\n'
          '/* Original inline VFPU asm: the SDK vector helper loads, dots and stores through the VFPU. */\n'
          'void f(float *v, const float *a) {\n'
          '    __asm__ volatile ("lv.q C000, 0(%1)\\n"\n'
          '                      "vdot.q S010, C000, C000\\n"\n'
          '                      "vi2f.q C100, C200, 1/2^31\\n"\n'
          '                      "sv.s S010, 16(%0)" : : "r"(v), "r"(a) : "memory");\n'
          '}\n')

    def found(self, text: str, header: dict | None) -> set[tuple[str, str]]:
        return {(f.kind, f.severity) for f in G.check_text(text, header, "src")}

    def test_vfpu_only_asm_with_header_and_reason_passes(self) -> None:
        self.assertEqual(self.found(self.OK, self.HEADER), {("vfpu-inline-asm", G.IDIOM)})
        self.assertEqual(G.refusals(G.check_text(self.OK, self.HEADER, "src")), [])
        # a mtv/mfv move and a reason given as a // comment pass too
        text = self.OK.replace("/* Original inline VFPU asm: the SDK", "// Original inline VFPU asm: the SDK").replace(
            "through the VFPU. */", "through the VFPU.").replace('"vdot.q', '"mtv $4, S000\\n" "vdot.q')
        self.assertEqual(self.found(text, self.HEADER), {("vfpu-inline-asm", G.IDIOM)})
        # the SDK's .set push / noreorder / pop wrapper emits nothing and is allowed
        text = self.OK.replace('"lv.q C000, 0(%1)\\n"', '".set push\\n" ".set noreorder\\n" "lv.q C000, 0(%1)\\n"').replace(
            '"sv.s S010, 16(%0)"', '"sv.s S010, 16(%0)\\n" ".set pop\\n"')
        self.assertIn(".set noreorder", text)
        self.assertEqual(self.found(text, self.HEADER), {("vfpu-inline-asm", G.IDIOM)})
        # but a template of directives alone is not VFPU code
        self.assertFalse(G.vfpu_only(".set push\n.set noreorder\n.set pop\n"))

    def test_a_memory_operand_must_have_an_m_constraint(self) -> None:
        # sv.s to a local through an "m" operand (the compiler addresses it as offset($sp)) passes
        text = ('/* HSTMATCH module=EBOOT.BIN start=0x0 end=0x4 symbol=f cc=gcc171-O2 asm=vfpu */'+chr(10)+
                '/* Original inline VFPU asm: the dot product is stored to the result with sv.s. */'+chr(10)+
                'float f(const float *a) { float r; __asm__ volatile ("lv.q C010, 0(%1)'+chr(92)+'n" "vdot.t S000, C010, C010'+chr(92)+'n" '
                '"sv.s S000, %0'+chr(92)+'n" : "=m"(r) : "r"(a)); return r; }'+chr(10))
        self.assertEqual(self.found(text, self.HEADER), {("vfpu-inline-asm", G.IDIOM)})
        self.assertEqual(self.found(text.replace('%0'+chr(92)+'n" : "=m"(r)', '%[out]'+chr(92)+'n" : [out] "=m"(r)'), self.HEADER),
                         {("vfpu-inline-asm", G.IDIOM)})
        # the same bare operand with a register constraint is refused
        self.assertEqual(self.found(text.replace('"=m"(r)', '"=r"(r)'), self.HEADER), {("asm-emit", G.REFUSE)})
        self.assertEqual(self.found(text.replace('S000, %0', 'S000, %2'), self.HEADER), {("asm-emit", G.REFUSE)})

    def test_a_non_vfpu_instruction_is_refused(self) -> None:
        for bad in ("addiu $2, $2, 1", "nop", "lw $2, 0($4)", "mfc1 $8, $f12", ".set mips2", ".set noat", "bvt 0, 1f",
                    "1:", ".word 0", ".align 4"):
            text = self.OK.replace("vdot.q S010, C000, C000", bad)
            self.assertIn(("asm-emit", G.REFUSE), self.found(text, self.HEADER), bad)
        # a VFPU load through a bare symbolic operand can expand to lui/addu: refused
        text = self.OK.replace("lv.q C000, 0(%1)", "lv.q C000, %1")
        self.assertEqual(self.found(text, self.HEADER), {("asm-emit", G.REFUSE)})
        # a VFPU instruction does not excuse a second, non-VFPU asm statement in the same source
        text = self.OK.replace("}\n", '    __asm__ volatile ("sync");\n}\n')
        self.assertEqual(self.found(text, self.HEADER), {("vfpu-inline-asm", G.IDIOM), ("asm-emit", G.REFUSE)})

    def test_a_missing_reason_line_is_refused(self) -> None:
        text = self.OK.replace("Original inline VFPU asm:", "VFPU:")
        self.assertEqual(self.found(text, self.HEADER), {("asm-emit", G.REFUSE)})
        # the reason must follow the prefix on the same line, and the prefix must start the line
        text = self.OK.replace("Original inline VFPU asm: the SDK vector helper loads, dots and stores through "
                               "the VFPU.", "Original inline VFPU asm:")
        self.assertEqual(self.found(text, self.HEADER), {("asm-emit", G.REFUSE)})
        text = self.OK.replace("/* Original inline VFPU asm:", "/* see: Original inline VFPU asm:")
        self.assertEqual(self.found(text, self.HEADER), {("asm-emit", G.REFUSE)})

    def test_a_missing_header_key_is_refused(self) -> None:
        header = {k: v for k, v in self.HEADER.items() if k != "asm"}
        self.assertEqual(self.found(self.OK, header), {("asm-emit", G.REFUSE)})
        self.assertEqual(self.found(self.OK, None), {("asm-emit", G.REFUSE)})
        self.assertEqual(self.found(self.OK, dict(self.HEADER, asm="any")), {("asm-emit", G.REFUSE)})
        # check_file reads the key from the HSTMATCH header itself
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "src").mkdir()
            (root / "src" / "ok.c").write_text(self.OK, encoding="utf-8")
            (root / "src" / "nokey.c").write_text(self.OK.replace(" asm=vfpu", ""), encoding="utf-8")
            self.assertEqual(G.refusals(G.check_file(root / "src" / "ok.c", root)), [])
            self.assertEqual(G.summary(G.check_file(root / "src" / "nokey.c", root)), "asm-emit")

    def test_asm_in_a_define_is_checked(self) -> None:
        text = '#define BUMP() __asm__ volatile ("addiu $2, $2, 1")\nvoid f(void) { BUMP(); }\n'
        self.assertEqual(refused(text), {"asm-emit"})


class OriginalAssemblyTests(unittest.TestCase):
    """The five functions that may be assembly (owner decision 2026-12-25): these, exactly as listed, and no others."""

    FIVE = {"__ptmf_scall": (0x100c, 0x1040), "FUN_000025a8": (0x25a8, 0x260c), "__throw": (0x260c, 0x2688),
            "memcpy": (0x11090, 0x1119c), "strlen": (0x14a40, 0x14a58)}
    STATEMENT = '__asm__(".set noreorder\\n"\n".globl %s\\n"\n"%s:\\n"\n"1: jr $31\\n"\n"nop\\n");\n'
    FUNCTION = "asm void %s(void)\n{\n    .set noreorder\n    jr $ra\n    nop\n}\n"
    MEMCPY = ('void f(int *a, int *b) { int t; __asm__ ("ulw %0,%1" : "=r" (t) : "m" (*a)); '
              '__asm__ ("usw %1,%0" : "=m" (*b) : "r" (t)); }\n')

    def header(self, name: str, **changes: str) -> dict:
        start, end = self.FIVE[name]
        return {"module": "EBOOT.BIN", "start": f"0x{start:08x}", "end": f"0x{end:08x}", "symbol": name,
                "lang": "c99"} | changes

    def body(self, name: str) -> str:
        return self.MEMCPY if name == "memcpy" else self.STATEMENT % (name, name)

    def test_the_list_is_the_five_and_each_has_a_reason(self) -> None:
        self.assertEqual({n: e[:2] for n, e in G.ORIGINAL_ASSEMBLY.items()}, self.FIVE)
        self.assertEqual(G.ORIGINAL_ASSEMBLY_MODULES, ("EBOOT.BIN", "hstp_trans_main.prx"))
        self.assertTrue(all(e[3] for e in G.ORIGINAL_ASSEMBLY.values()))
        self.assertEqual(G.WHOLE_FUNCTION, {
            "add", "addiu", "addu", "b", "beq", "bgez", "bltz", "bne", "bnez", "j", "jal", "jr", "l.s", "lbu", "lw", "lwc1",
            "move", "nop", "or", "s.s", "sub", "subu", "sw", "swc1"})
        self.assertEqual({n: e[2] for n, e in G.ORIGINAL_ASSEMBLY.items()},
                         {n: {"ulw", "usw"} if n == "memcpy" else G.WHOLE_FUNCTION for n in self.FIVE})

    def test_each_of_the_five_passes_in_both_modules(self) -> None:
        for name in self.FIVE:
            for module in G.ORIGINAL_ASSEMBLY_MODULES:
                header = self.header(name, module=module)
                self.assertEqual(refused(self.body(name), header), set(), name)
                self.assertEqual(kinds(self.body(name), header), {"original-assembly"}, name)
        self.assertEqual(kinds(self.FUNCTION % "__throw", self.header("__throw")), {"original-assembly"})

    def test_a_sixth_function_is_refused(self) -> None:
        memmove = {"module": "EBOOT.BIN", "start": "0x000111c0", "end": "0x000112bc", "symbol": "memmove"}
        for body in (self.STATEMENT % ("memmove", "memmove"), self.FUNCTION % "memmove", self.MEMCPY):
            self.assertEqual(refused(body, memmove), {"asm-emit"})
            self.assertEqual(refused(body, None), {"asm-emit"})

    def test_a_listed_name_must_have_its_own_module_and_address(self) -> None:
        for name in self.FIVE:
            for change in ({"module": "libfont.prx"}, {"start": "0x00020000"}, {"end": "0x00020000"},
                           {"symbol": name + "_"}, {"symbol": "FUN_000111c0"}, {"start": "x"},
                           {"helpers": "FUN_00020000@0x00020000-0x00020010"}):
                self.assertEqual(refused(self.body(name), self.header(name, **change)), {"asm-emit"}, (name, change))
        for one in self.FIVE:       # the name of one with the address of another
            for other in set(self.FIVE) - {one}:
                self.assertIsNone(G.original_assembly(self.header(one) | {"symbol": other}))

    def test_only_the_listed_instructions_and_directives(self) -> None:
        header = self.header("strlen")
        for line in ("mult $2,$3", "syscall 1", "opword 5", "lwl $2,0($4)", ".align 4", ".section .text", ".globl memmove",
                     ".ent memmove", ".set mips32", "LW $2,0($4)", "nop\\073syscall 1", "/* x */ nop",
                     "nop ; syscall 1", "nop \\073 syscall 1", "nop /*\\n nop */ syscall 1"):
            text = '__asm__("nop\\n"\n"%s\\n");\n' % line
            self.assertEqual(refused(text, header), {"asm-emit"}, line)
        self.assertIn("data-directive", refused('__asm__("nop\\n"\n".word 5\\n");\n', header))
        self.assertEqual(refused('__asm__(".set noreorder\\n");\n', header), {"asm-emit"})   # no instruction at all
        for line in ("nop", "jr $31", "lw $2,0($4)"):     # memcpy is C: only its two statements are assembly
            self.assertEqual(refused('void f(void) { __asm__("%s"); }\n' % line, self.header("memcpy")), {"asm-emit"})

    def test_a_macro_cannot_stand_for_an_instruction(self) -> None:
        header = self.header("__throw")
        for line in ("#define nop opword 5", '#include "x.h"', "%:define nop opword 5"):
            self.assertIn("asm-emit", refused(line + "\n" + self.FUNCTION % "__throw", header), line)
        self.assertEqual(refused('#define BODY "nop"\n__asm__(BODY);\n', header), {"asm-emit"})

    def test_the_other_refusals_hold_for_the_five(self) -> None:
        header = self.header("strlen")
        self.assertEqual(refused(self.body("strlen") + "#pragma asm\n", header), {"pragma-code"})
        self.assertEqual(refused(self.body("strlen") + '#include "code.bin"\n', header), {"binary-include"})
        self.assertEqual(refused(self.body("strlen"), header | {"extra": "-O1"}), {"extra-header"})

    def test_the_assembler_option_is_for_memcpy_only(self) -> None:
        self.assertEqual(refused(self.MEMCPY, self.header("memcpy", cc="gcc171a-O2")), set())
        self.assertEqual(refused(self.MEMCPY, self.header("memcpy", cc="gcc171a-O2", start="0x000111c0")),
                         {"asm-emit", "gcc171a-outside-memcpy"})
        self.assertEqual(refused(self.body("strlen"), self.header("strlen", cc="gcc171a-O2")),
                         {"gcc171a-outside-memcpy"})
        self.assertEqual(refused("int f(void) { return 0; }\n", {"module": "EBOOT.BIN", "start": "0x0002d498",
                                 "end": "0x0002d4a8", "symbol": "f", "cc": "gcc171a-O2"}), {"gcc171a-outside-memcpy"})


class EmptyBarrierIsThisStatementTests(unittest.TestCase):
    def test_an_emitting_asm_followed_by_a_barrier_is_refused(self) -> None:
        # the barrier idiom must describe the asm statement itself, not a barrier written after it
        text = 'void f(void) { asm("addiu $2,$2,1"); asm("" ::: "memory"); }\n'
        self.assertEqual(refused(text), {"asm-emit"})
        text = 'void f(void) {\n    __asm__ volatile ("addiu $2,$2,1");\n    __asm__ volatile ("" : : : "memory");\n}\n'
        self.assertEqual(refused(text), {"asm-emit"})
        self.assertEqual(kinds('void f(void) { __asm__ __volatile__ ("" ::: "memory"); }'), {"empty-asm-barrier"})


class VfpuTemplateEscapeTests(unittest.TestCase):
    """An octal or hex escape is a newline or a `;` to the assembler: it must not hide a second instruction."""
    HEADER = {"module": "EBOOT.BIN", "start": "0x0", "end": "0x4", "symbol": "f", "asm": "vfpu"}
    REASON = "/* Original inline VFPU asm: the SDK vector helper. */\n"

    def found(self, template: str) -> set[tuple[str, str]]:
        text = self.REASON + 'void f(float *p) { __asm__ volatile("' + template + '" : : "r"(p)); }\n'
        return {(f.kind, f.severity) for f in G.check_text(text, self.HEADER, "src")}

    def test_escaped_separators_do_not_hide_an_instruction(self) -> None:
        b = chr(92)
        for sep in (b + "012", b + "12", b + "x0a", b + "x0A", b + "073", b + "x3b", b + "r", b + "v", b + "f"):
            with self.subTest(sep=sep):
                self.assertEqual(self.found("vmov.s S000, S001" + sep + "addiu $2, $2, 1"), {("asm-emit", G.REFUSE)})

    def test_plain_escapes_are_still_read(self) -> None:
        b = chr(92)
        self.assertEqual(self.found("lv.s S000, 0(%0)" + b + "n" + b + "tvmov.s S001, S000" + b + "n"),
                         {("vfpu-inline-asm", G.IDIOM)})
        self.assertEqual(self.found("lv.s S000, 0(%0)" + b + "012vmov.s S001, S000"), {("vfpu-inline-asm", G.IDIOM)})

    def test_a_comment_in_the_template_does_not_hide_an_instruction(self) -> None:
        # the assembler skips the comment over the line end and then sees `lw`
        for comment in ("/*" + chr(92) + "n vnop */", "/* */", chr(92) + "057* */"):
            self.assertEqual(self.found("vadd.q C000,C010,C020 " + comment + " lw $2,0($4)" + chr(92) + "n"),
                             {("asm-emit", G.REFUSE)}, comment)


class TextSectionSpellingTests(unittest.TestCase):
    """Every spelling of a section attribute GCC accepts, and a section name the gate cannot read, is refused."""

    def test_other_spellings_of_a_text_section_are_refused(self) -> None:
        for text in ('const unsigned code[] __attribute__((__section__(".text"))) = { 0x27bdffe0 };',
                     'const unsigned code[] __attribute__((section(" .text.f"))) = { 0x27bdffe0 };',
                     '#define SEC ".text"\nconst unsigned code[] __attribute__((section(SEC))) = { 0x27bdffe0 };',
                     'const unsigned code[] __attribute__((section("." "text"))) = { 0x27bdffe0 };',
                     '#define IN(s) __attribute__((__section__(s)))\nconst unsigned code[] IN(".text") = { 1 };',
                     '#pragma define_section mytext ".text" ".text"\n',
                     '%:pragma section ".text"\n',
                     '_Pragma("section \\".text\\"")\n'):
            with self.subTest(text=text):
                self.assertEqual(refused(text), {"text-section"})

    def test_a_named_data_section_is_still_fine(self) -> None:
        self.assertEqual(kinds('extern int *p __attribute__((__section__(".sdata")));\n'
                               'int q __attribute__((aligned(4), section(".sbss")));\n'), set())


class LineSpliceTests(unittest.TestCase):
    """A backslash-newline joins two lines before the compiler reads a token: the gate reads the joined line too."""

    def test_a_keyword_split_by_a_line_splice_is_refused(self) -> None:
        b = chr(92)
        self.assertEqual(refused('void f(void) { as' + b + '\nm("addiu $2,$2,1"); }\n'), {"asm-emit"})
        self.assertEqual(refused('void f(void) { __as' + b + '\nm__ volatile ("addiu $2,$2,1"); }\n'), {"asm-emit"})
        self.assertEqual(refused('#pra' + b + '\ngma asm\n'), {"pragma-code"})
        self.assertEqual(refused('const char *s = ".wo' + b + '\nrd 1";\n'), {"data-directive"})

    def test_a_backslash_with_trailing_blanks_is_refused(self) -> None:
        self.assertEqual(refused('// note ' + chr(92) + '  \nint x;\n'), {"loose-line-splice"})

    def test_multi_line_macros_keep_their_line_numbers(self) -> None:
        b = chr(92)
        text = '#define ADD(a, b) ' + b + '\n    ((a) + ' + b + '\n     (b))\nint f(int x) { return ADD(x, 1); }\nasm("nop");\n'
        self.assertEqual(G.splice_lines(text).count("\n"), text.count("\n"))
        self.assertEqual([(f.kind, f.line) for f in G.check_text(text, None, "src")], [("asm-emit", 5)])


class TokenPasteTests(unittest.TestCase):
    """`##` can build the asm keyword out of tokens the gate never sees as one."""

    def test_a_paste_that_can_spell_asm_is_refused(self) -> None:
        for text in ('#define CAT(a, b) a##b\nvoid f(void) { CAT(as, m)("addiu $2,$2,1"); }\n',
                     '#define K(x) as ## x\nvoid f(void) { K(m)("addiu $2,$2,1"); }\n',
                     '#define K(x) x##m__\nvoid f(void) { K(__as)("addiu $2,$2,1"); }\n',
                     '#define K __as##m__\nvoid f(void) { K("addiu $2,$2,1"); }\n',
                     '#define K(...) __VA_ARGS__ ## sm\n'):
            with self.subTest(text=text):
                self.assertEqual(refused(text), {"asm-paste"})

    def test_a_paste_that_cannot_spell_asm_is_fine(self) -> None:
        self.assertEqual(kinds('#define V(n) virtual void v##n();\n#define FLD(n) unk_##n\nstruct S { int FLD(14); };\n'),
                         set())


class IncludeTests(unittest.TestCase):
    """Every directive that reads a file is checked, and so is what a repository header holds."""

    def test_every_include_form_is_checked(self) -> None:
        for text in ('#include_next "table.inc"\n', '#import "table.inc"\n', '%:include "table.inc"\n',
                     '??=include "table.inc"\n', '#define F "table.inc"\n#include F\n'):
            with self.subTest(text=text):
                self.assertEqual(refused(text), {"binary-include"})
        self.assertEqual(kinds('#include_next <limits.h>\n%:include "x.h"\n'), set())

    def test_a_header_the_source_includes_is_checked(self) -> None:
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "src" / "m").mkdir(parents=True)
            (root / "include" / "g").mkdir(parents=True)
            (root / "src" / "m" / "evil.h").write_text('static void g(void) { asm("addiu $2,$2,1"); }\n', encoding="utf-8")
            (root / "include" / "g" / "sec.h").write_text('#include "deeper.h"\n', encoding="utf-8")
            (root / "include" / "g" / "deeper.h").write_text(
                'const unsigned c[] __attribute__((section(".text"))) = { 1 };\n', encoding="utf-8")
            (root / "include" / "g" / "ok.h").write_text('struct S { int a; };\n', encoding="utf-8")
            (root / "src" / "m" / "a.c").write_text('#include "evil.h"\nint x;\n', encoding="utf-8")
            (root / "src" / "m" / "b.c").write_text('#include <g/sec.h>\nint x;\n', encoding="utf-8")
            (root / "src" / "m" / "c.c").write_text('#include <g/ok.h>\n#include <string.h>\nint x;\n', encoding="utf-8")
            found = G.refusals(G.check_file(root / "src" / "m" / "a.c", root))
            self.assertEqual([(f.kind, f.line) for f in found], [("asm-emit", 1)])
            self.assertIn("src/m/evil.h:1:", found[0].text)
            self.assertEqual(G.summary(G.check_file(root / "src" / "m" / "b.c", root)), "text-section")
            self.assertEqual(G.check_file(root / "src" / "m" / "c.c", root), [])


if __name__ == "__main__":
    unittest.main()
