#!/usr/bin/env python3
"""Synthetic tests for the tier ladder and the public progress files (hstprogress.py)."""
from __future__ import annotations

import hashlib
import json
import os
import re
import struct
import sys
import tempfile
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstprogress as P


def figures() -> dict:
    return {"total": {"functions": 100, "matched_functions": 10, "code_bytes": 4000, "matched_code_bytes": 400,
                      "percent_code_bytes": 10.0, "blocked_functions": 2, "blocked_code_bytes": 64},
            "near_misses": 3, "sources": 10}


def elf(sections: tuple = (), loads: tuple = ()) -> bytes:
    """A minimal ELF32 little-endian image: program headers `loads` ((p_flags, p_filesz, p_memsz) of PT_LOAD
    segments) and section headers `sections` ((sh_type, sh_flags, sh_size)); no section bodies are needed."""
    ph = b"".join(struct.pack("<8I", 1, 0, 0, 0, filesz, memsz, flags, 4) for flags, filesz, memsz in loads)
    sh = b"".join(struct.pack("<10I", 0, typ, flags, 0, 0, size, 0, 0, 4, 0) for typ, flags, size in sections)
    shoff = 0x34 + len(ph) if sections else 0
    return (b"\x7fELF" + bytes([1, 1, 1]) + bytes(9)
            + struct.pack("<HHIIIIIHHHHHH", 2, 8, 1, 0, 0x34, shoff, 0, 0x34, 32, len(loads), 40, len(sections), 0)
            + ph + sh)


PROGBITS, NOBITS, REL = 1, 8, 0x700000A0
X, A, W = 0x4, 0x2, 0x1


class DataBytesTests(unittest.TestCase):
    """data_bytes: a module's data as objdiff's report counts it (total_data: data and bss sections), never the
    relocation tables, headers or code that `image - code` also holds."""

    def test_allocated_sections_that_are_not_code_including_bss(self) -> None:
        image = elf(sections=((PROGBITS, A | X, 0x100), (PROGBITS, A, 0x40), (PROGBITS, A | W, 0x20),
                              (NOBITS, A | W, 0x30), (REL, 0, 0x50), (3, 0, 0x11)),
                    loads=((A | W | 1, 0x160, 0x190),))
        self.assertEqual(P.data_bytes(image), 0x40 + 0x20 + 0x30)       # the bss section, not the tail again

    def test_bss_without_a_section_is_the_load_segments_zero_filled_tail(self) -> None:
        """The game modules' `.bss` header has size 0, and the load segment's memory size beyond its file size holds
        the bss the PSP loader zero-fills; with no bss header at all it is the same."""
        for bss in ((NOBITS, A | W, 0),), ():
            image = elf(sections=((PROGBITS, A | X, 0x100), (PROGBITS, A | W, 0x20), (REL, 0, 0x50), *bss),
                        loads=((7, 0x120, 0x150),))
            self.assertEqual(P.data_bytes(image), 0x20 + 0x30, bss)

    def test_an_image_without_section_headers_counts_its_data_segments(self) -> None:
        image = elf(loads=((5, 0x100, 0x100), (6, 0x8, 0x20)))
        self.assertEqual(P.data_bytes(image), 0x20)
        self.assertEqual(P.data_bytes(elf(loads=((5, 0x100, 0x110),))), 0x10)

    def test_not_an_elf_image(self) -> None:
        with self.assertRaises(ValueError):
            P.data_bytes(b"\0PSP" + bytes(0x60))


class PublishableScopeTests(unittest.TestCase):
    """known_private: only what is known private leaves the publishable denominator (owner decision 2026-11-10)."""
    SGX = (0x1000, 0x2000)
    SPANS = ([0x3000], [0x3100])      # one private multi-function source covering 0x3000..0x3100

    def private(self, start: int, end: int, hit: bool = False, starts: set[int] | None = None) -> bool:
        return P.known_private(start, end, hit, self.SGX, starts or set(), self.SPANS)

    def test_sgx_block_and_private_sources_are_private(self) -> None:
        self.assertTrue(self.private(0x1800, 0x1810))
        self.assertTrue(self.private(0x3040, 0x3080))
        self.assertTrue(self.private(0x5000, 0x5010, starts={0x5000}))

    def test_a_public_source_wins_and_unattributed_code_stays_publishable(self) -> None:
        self.assertFalse(self.private(0x1800, 0x1810, hit=True))     # e.g. a newlib source inside the block
        self.assertFalse(self.private(0x4000, 0x4040))               # nothing covers it yet: counted publishable
        self.assertFalse(self.private(0x2000, 0x2010))               # the block's end is exclusive
        self.assertFalse(P.known_private(0x1800, 0x1810, False, None, set(), ([], [])))


class LadderTests(unittest.TestCase):
    def test_t2_comes_only_from_build_reports_and_only_for_the_chosen_sources(self) -> None:
        reports = {"EBOOT.BIN": {"module": "EBOOT.BIN", "t2_source_bytes": {"src/a.c": 100, "src/b.c": 50}}}
        every = P.tier_ladder(1000, 300, reports, None)
        self.assertEqual((every["t1_bytes"], every["t2_bytes"], every["t3_bytes"], every["t4_bytes"]), (300, 150, 0, 0))
        public = P.tier_ladder(1000, 300, reports, {"src/a.c"})
        self.assertEqual(public["t2_bytes"], 100)
        self.assertEqual(public["t1_percent"], 30.0)
        self.assertEqual(public["strict_percent"], 0.0)            # nothing is estimated: the strict tier is 0 until T3 exists
        scratch = {"EBOOT.BIN": {"module": "EBOOT.BIN", "t2_source_bytes": {"src/a.c": 100, "try/f1sample/b.c": 70, "wip/c.c": 5}}}
        self.assertEqual(P.tier_ladder(1000, 300, scratch, None)["t2_bytes"], 100)      # only accepted sources under src/
        none = P.tier_ladder(1000, 300, {}, None)
        self.assertEqual(none["t2_bytes"], 0)

    def test_t3_comes_only_from_a_shifted_build_that_passed(self) -> None:
        rep = {"module": "EBOOT.BIN", "t2_source_bytes": {"src/a.c": 100, "src/b.c": 50},
               "t3_source_bytes": {"src/a.c": 100, "try/x.c": 9}, "shifted_build_passes": True}
        self.assertEqual(P.tier_ladder(1000, 300, {"EBOOT.BIN": rep}, None)["t3_bytes"], 100)
        self.assertEqual(P.tier_ladder(1000, 300, {"EBOOT.BIN": rep}, {"src/b.c"})["t3_bytes"], 0)
        failed = dict(rep, shifted_build_passes=False)
        self.assertEqual(P.tier_ladder(1000, 300, {"EBOOT.BIN": failed}, None)["t3_bytes"], 0)

    def test_build_reports_ignores_files_that_are_not_reports(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            d = Path(tmp)
            (d / "EBOOT.BIN-report.json").write_text(json.dumps({"module": "EBOOT.BIN", "build_mode": "public", "t2_source_bytes": {"x": 4}}), encoding="utf-8")
            (d / "EBOOT.BIN-private-report.json").write_text(json.dumps({"module": "EBOOT.BIN", "build_mode": "private", "t2_source_bytes": {"x": 9}}), encoding="utf-8")
            (d / "bad-report.json").write_text("{not json", encoding="utf-8")
            (d / "other-report.json").write_text(json.dumps({"module": "m"}), encoding="utf-8")
            self.assertEqual(list(P.build_reports(d)), ["EBOOT.BIN"])
            self.assertEqual(P.build_reports(d)["EBOOT.BIN"]["t2_source_bytes"], {"x": 4})                      # public by default
            self.assertEqual(P.build_reports(d, "private")["EBOOT.BIN"]["t2_source_bytes"], {"x": 9})
            os.utime(d / "EBOOT.BIN-report.json", (946857600, 946857600))                  # 2000-01-03 UTC
            self.assertEqual(P.build_reports(d)["EBOOT.BIN"]["built"], "2000-01-03")       # no date: the file's
            (d / "EBOOT.BIN-report.json").write_text(json.dumps({"module": "EBOOT.BIN", "build_mode": "public", "t2_source_bytes": {"x": 4}, "built": "1999-12-31"}), encoding="utf-8")
            self.assertEqual(P.build_reports(d)["EBOOT.BIN"]["built"], "1999-12-31")       # the report's own date
        self.assertEqual(P.build_reports(Path(tmp) / "missing"), {})


def own_figures(matched: int, functions: int, unpublished: int = 0) -> dict:
    """Figures as count_own gives them, every function 10 bytes and different from the others."""
    return {"functions": functions, "matched_functions": matched, "code_bytes": 10 * functions,
            "matched_code_bytes": 10 * matched, "unpublished_functions": unpublished,
            "unpublished_code_bytes": 10 * unpublished, "once_functions": functions, "once_matched_functions": matched,
            "once_code_bytes": 10 * functions, "once_matched_code_bytes": 10 * matched}


def own(game: int = 7229, helpers: int = 14) -> dict:
    return {"module": "EBOOT.BIN", "changed_sources": 0, "game": own_figures(game, 7229, 18),
            "with_helpers": own_figures(game + helpers, 7251, 18 + helpers), "program": own_figures(game + helpers + 2501, 9804),
            "unknown": {P.HELPERS: own_figures(helpers, 22, helpers), "3D library": own_figures(1114, 1154, 1114)}}


class OwnCodeTests(unittest.TestCase):
    """The game's own code: data/code-owners.json, the count over it and the README's first block."""

    def setUp(self) -> None:
        self.module, self.ranges = P.owner_ranges()
        text = (P.ROOT / "data" / f"functions-{self.module}.txt").read_text(encoding="utf-8")
        self.functions = [tuple(int(x, 16) for x in line.split()[:2]) for line in text.splitlines()
                          if line.strip() and not line.startswith("#")]

    def owner(self, address: int) -> str:
        return next(r["owner"] for r in self.ranges if r["start"] <= address < r["end"])

    def test_every_function_of_the_main_program_lies_in_exactly_one_range(self) -> None:
        self.assertEqual(self.module, "EBOOT.BIN")
        self.assertEqual(P.range_problems(self.ranges, self.functions), [])
        self.assertEqual((self.ranges[0]["start"], self.ranges[-1]["end"]), (self.functions[0][0], self.functions[-1][1]))
        starts = {s for s, _e in self.functions}
        for r in self.ranges:
            self.assertIn(r["start"], starts)
            self.assertTrue(r["evidence"].strip().endswith("."), r["name"])
        self.assertEqual([r["owner"] for r in self.ranges if r["name"] == P.HELPERS], ["unknown"])

    def test_a_split_function_a_gap_an_overlap_and_an_unknown_owner_are_found(self) -> None:
        r = lambda start, end, owner="game": {"start": start, "end": end, "owner": owner, "name": "x"}    # noqa: E731
        functions = [(0, 8), (8, 16), (16, 24)]
        self.assertEqual(P.range_problems([r(0, 8), r(8, 24)], functions), [])
        self.assertIn("lies whole in 0 ranges", P.range_problems([r(0, 12), r(12, 24)], functions)[0])
        self.assertIn("next range starts at 0x10", P.range_problems([r(0, 8), r(16, 24)], functions)[0])
        self.assertIn("lies whole in 2 ranges", P.range_problems([r(0, 16), r(8, 24)], functions)[-1])
        self.assertIn("lies whole in 0 ranges", P.range_problems([r(0, 16)], functions)[0])
        self.assertIn("unknown owner", P.range_problems([r(0, 24, "mine")], functions)[0])

    def test_the_ranges_agree_with_what_the_tree_already_knows(self) -> None:
        """The source files the program names, the runtime and sound blocks and the GCC-built library units."""
        import hstgate
        import hstorigin
        units = json.loads((P.ROOT / "data" / "translation-units.json").read_text(encoding="utf-8"))["modules"][self.module]
        for unit in units:
            want = "library" if unit["name"].startswith("sgx") else "game"
            self.assertEqual({self.owner(int(a, 16)) for a, _why in unit["functions"]}, {want}, unit["name"])
        inside = lambda block: {self.owner(s) for s, _e in self.functions if block[0] <= s < block[1]}     # noqa: E731
        self.assertEqual(inside(hstgate.MWCC_RUNTIME[self.module]), {"compiler"})
        self.assertEqual(inside(hstorigin.SGX_BLOCKS[self.module]), {"library"})
        for unit in json.loads((P.ROOT / "data" / "sdk-gcc4-units.json").read_text(encoding="utf-8"))["modules"][self.module]:
            self.assertNotIn("game", inside((int(unit["start"], 16), int(unit["end"], 16))), unit["start"])

    def test_identical_functions_count_once_and_unpublished_sources_are_named(self) -> None:
        code = {0: b"same" * 2, 8: b"same" * 2, 16: b"open" * 2, 24: b"held" * 2, 32: b"span" * 2}
        row = lambda path, start, end: {"path": path, "start": start, "end": end, "module": "M"}           # noqa: E731
        proofs = {("M", 0): row("a.c", 0, 8), ("M", 24): row("b.c", 24, 40)}       # one source holds the last two
        f = P.count_own([(s, s + 8) for s in code], proofs, {"b.c"}, lambda s, e: code[s])
        self.assertEqual((f["matched_functions"], f["functions"], f["matched_code_bytes"], f["code_bytes"]), (3, 5, 24, 40))
        self.assertEqual((f["once_matched_functions"], f["once_functions"]), (3, 4))      # 8 has the bytes of 0
        self.assertEqual((f["once_matched_code_bytes"], f["once_code_bytes"]), (24, 32))
        self.assertEqual((f["unpublished_functions"], f["unpublished_code_bytes"]), (2, 16))
        self.assertEqual(P.count_own([(0, 8)], {}, set(), lambda s, e: code[s])["matched_functions"], 0)
        half = P.count_own([(0, 8)], {("M", 0): row("a.c", 0, 4)}, set(), lambda s, e: code[s])
        self.assertEqual(half["matched_functions"], 0)       # a proof of only its first half

    def test_a_lost_proof_a_missing_source_and_a_changed_one_lower_the_figure(self) -> None:
        import hstproof
        starts = (0, 8, 16, 24)
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "data").mkdir()
            (root / "data" / "functions-M.txt").write_text("".join(f"{s:08x} {s + 8:08x}\n" for s in starts), encoding="utf-8")
            ranges = [{"start": hex(a), "end": hex(b), "owner": o, "name": n, "evidence": "x."}
                      for a, b, o, n in ((0, 24, "game", "game code"), (24, 32, "unknown", P.HELPERS))]
            (root / P.OWNERS).write_text(json.dumps({"module": "M", "ranges": ranges}), encoding="utf-8")
            proofs = []
            for s in starts:
                (root / f"{s}.c").write_bytes(b"int f%d;" % s)
                proofs.append({"module": "M", "source": f"{s}.c", "start": hex(s), "end": hex(s + 8),
                               "source_sha256": hashlib.sha256(b"int f%d;" % s).hexdigest()})

            def measured(accepted: list[dict]) -> tuple[int, int, int]:
                with mock.patch.multiple(hstproof, accepted_proofs=lambda module, root: accepted,
                                         load_target_manifest=lambda path: {},
                                         image_range=lambda module, s, e, manifest, executable: bytes([s] * (e - s))):
                    own = P.measure_own({f"{s}.c": "game" for s in starts}, root)
                self.assertEqual((own["game"]["functions"], own["program"]["functions"]), (3, 4))
                return own["game"]["matched_functions"], own["program"]["matched_functions"], own["changed_sources"]

            self.assertEqual(measured(proofs), (3, 4, 0))
            self.assertEqual(measured(proofs[1:]), (2, 3, 0))
            (root / "0.c").unlink()
            self.assertEqual(measured(proofs), (2, 3, 1))
            (root / "8.c").write_bytes(b"int g;")
            self.assertEqual(measured(proofs), (1, 2, 2))
            ranges[0]["end"] = ranges[1]["start"] = "0x14"
            (root / P.OWNERS).write_text(json.dumps({"module": "M", "ranges": ranges}), encoding="utf-8")
            with self.assertRaises(SystemExit) as stop:
                measured(proofs)
            self.assertIn("lies whole in 0 ranges", str(stop.exception))

    def test_the_block_says_100_only_when_every_function_is_matched(self) -> None:
        text = P.render_own(own(), None)
        self.assertIn("**The game's own code: 100% matched** (7,229 functions)", text)
        self.assertIn("22 small math functions (14 matched), ", text)
        self.assertIn("the figure is 99.9%.", text)
        self.assertIn("Most of this code isn't published here: 1,128 of the matched functions.", text)
        self.assertIn("No person has reviewed the sources yet.", text)
        self.assertIn("a person has reviewed 3 of the published sources.", P.render_own(own(), 3))
        self.assertIn("This isn't the whole program. The other 2,575 functions are", text)
        self.assertIn("and 60 of them aren't matched yet.", text)
        self.assertNotIn("yet", P.render_own(dict(own(), program=own_figures(9804, 9804)), 3))
        self.assertIn("the figure is 100% too.", P.render_own(own(helpers=22), None))
        text = P.render_own(own(game=7228, helpers=22), None)
        self.assertIn("**The game's own code: 99.9% matched** (7,228 of 7,229 functions)", text)
        self.assertNotIn("Every function", text)
        self.assertNotIn("100%", text)
        twin = dict(own_figures(7228, 7229), once_matched_code_bytes=72290)      # the open one has a matched twin
        self.assertEqual((P.once_share(twin), P.once_share(own_figures(5, 5))), ("99.9%", "100%"))

    def test_the_readme_shows_the_functions_of_these_ranges(self) -> None:
        """On the files as they are, without the ledger, so every pull request's checks run it."""
        block = P.blocks_in((P.ROOT / "README.md").read_text(encoding="utf-8"))["readme-own"]
        size = lambda wanted: f"{sum(wanted(s) for s, _e in self.functions):,}"                           # noqa: E731
        shown = re.search(r"matched\*\* \((?:[\d,]+ of )?([\d,]+) functions\)", block)
        self.assertEqual(shown.group(1), size(lambda s: self.owner(s) == "game"))
        for r in self.ranges:
            count, name = size(lambda s: r["start"] <= s < r["end"]), re.escape(P.README_NAMES.get(r["name"], r["name"]))
            named = rf"{count} {name} \([\d,]+ matched\)" if r["name"] == P.HELPERS else rf"{name} \([\d,]+ of {count} matched\)"
            (self.assertRegex if r["owner"] == "unknown" else self.assertNotRegex)(block, named)
        self.assertIn(f"The other {size(lambda s: self.owner(s) != 'game')} functions", block)
        self.assertEqual("own code: 100% matched" in block, " of " not in shown.group(0))

    def test_a_block_that_cannot_be_measured_is_not_compared_and_a_wrong_one_is_found(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            for rel, names in P.BLOCK_FILES.items():
                (Path(tmp) / rel).parent.mkdir(parents=True, exist_ok=True)
                (Path(tmp) / rel).write_text("".join(f"<!-- hstprogress:begin {n} -->x<!-- hstprogress:end -->\n" for n in names),
                                             encoding="utf-8")
            blocks = {n: "x" for names in P.BLOCK_FILES.values() for n in names}
            self.assertEqual(P.compare_blocks(lambda d: {**blocks, "readme-own": None}, Path(tmp)), [])
            self.assertEqual(P.compare_blocks(lambda d: {**blocks, "readme-own": "y"}, Path(tmp)),
                             ["README.md: block readme-own differs from the figures measured now"])


class OutputTests(unittest.TestCase):
    def test_badge_is_a_shields_endpoint_with_the_strict_figure_first(self) -> None:
        b = P.badge(P.tier_ladder(1000, 150, {}, None))
        self.assertEqual(b["schemaVersion"], 1)
        self.assertEqual(b["color"], "red")
        self.assertTrue(b["message"].startswith("0.0%"))
        self.assertIn("tier 1: 15.0%", b["message"])

    def test_no_figure_reads_100_before_every_byte_is_matched(self) -> None:
        """99.96 % rounds to 100.0 with one decimal and 99.9996 % to 100.000 with three; a published share shows 100
        only when nothing is left (the README glance, the module table, the badge and the objdiff report)."""
        import hstreport
        sizes = [0x4000] * 351 + [0x20]                        # one 32-byte function of 5,750,816 bytes left
        funcs, at = [], 0
        for size in sizes:
            funcs.append({"start": at, "end": at + size})
            at += size
        led = {"modules": [{"name": "EBOOT.BIN", "functions": funcs}]}
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "src").mkdir()
            (root / "src" / "a.c").write_text(f"/* HSTMATCH module=EBOOT.BIN start=0x0 end={funcs[-2]['end']:#x} "
                                              "symbol=FUN_00000000 lang=c99 */\n/* Hand-written. */\n",
                                              encoding="utf-8")
            fig = P.measure(["EBOOT.BIN"], root=root, classes={"src/a.c": "game"}, led=led)
        t = fig["total"]
        self.assertEqual((t["code_bytes"] - t["matched_code_bytes"], t["functions"] - t["matched_functions"]), (32, 1))
        ladder = P.tier_ladder(t["code_bytes"], t["matched_code_bytes"],
                               {"A": {"module": "A", "t2_source_bytes": {"src/a.c": t["code_bytes"] - 1}}}, None)
        kinds = {"licences": ["CC0-1.0"], "sources": 1, "kinds": {"hand": 1}, "classes": {"game": 1}, "newlib_clones": 0,
                 "profiles": {"mwcc219": 1}}
        blocks = P.render_blocks(fig, ladder, kinds, "2000-01-01")
        self.assertNotIn("100.0%", blocks["readme-glance"])
        self.assertIn("| **Code matched** (T1) | **99.9%**", blocks["readme-glance"])
        self.assertNotIn("100.000", blocks["readme-progress"] + blocks["progress-figures"] + blocks["completion-t1"])
        self.assertIn("99.999 %", blocks["readme-progress"])
        self.assertNotIn("100.0", P.badge(ladder)["message"])
        self.assertEqual(hstreport.pct(t["matched_code_bytes"], t["code_bytes"]), 99.999)
        self.assertEqual(hstreport.pct(10, 10), 100.0)        # complete is 100
        done = dict(t, matched_code_bytes=t["code_bytes"], matched_functions=t["functions"], percent_code_bytes=100.0,
                    percent_publishable=100.0)
        full = P.render_blocks({**fig, "total": done}, ladder, kinds, "2000-01-01")["readme-glance"]
        self.assertIn("| **Code matched** (T1) | **100.0%**", full)

    def test_the_glance_shows_only_figures_comparable_with_other_projects(self) -> None:
        """The README's summary headlines the code and functions matched over every function of the game's program
        files, Sony SDK code included (what objdiff reports and other decompilations headline). The publishable-scope
        share, which leaves Sony SDK code out of the total, is not in it; docs/PROGRESS.md keeps it, labelled as not
        comparable, and the tier-2 row says it is the project's own measure."""
        fig = {"modules": {"EBOOT.BIN": {"functions": 100, "matched_functions": 10, "code_bytes": 4000,
                                         "matched_code_bytes": 400}},
               "total": dict(figures()["total"], publishable_functions=80, publishable_code_bytes=3000,
                             percent_publishable=13.333, clean_functions=5, clean_code_bytes=200,
                             percent_clean=2.5),
               "near_misses": 3, "sources": 10}
        ladder = P.tier_ladder(8000, 400, {}, None)
        kinds = {"licences": ["CC0-1.0"], "sources": 1, "kinds": {"hand": 1}, "classes": {"game": 1}, "newlib_clones": 0,
                 "profiles": {"mwcc219": 1}}
        blocks = P.render_blocks(fig, ladder, kinds, "2000-01-01")
        glance = blocks["readme-glance"]
        self.assertNotIn("Publishable", glance)
        self.assertNotIn("13.3%", glance)
        self.assertNotIn("Clean code matched", glance)   # the project's own measure, like the publishable share
        self.assertIn("| **Code matched** (T1) | **10.0%** | 400 of the 4,000 code bytes", glance)
        self.assertIn("Sony SDK code included", glance)
        self.assertIn("not comparable with other projects' figures", glance.split("**Built from source**")[1])
        row = next(r for r in blocks["progress-figures"].splitlines() if "publishable scope" in r)
        self.assertIn("not comparable", row)
        self.assertIn("13.333%", row)

    def test_the_progress_badge_draws_the_headline_figures(self) -> None:
        figs = P.headline(figures()["total"])
        root = ET.fromstring(P.badge_svgs(figs)[P.BADGE_FILE])
        self.assertEqual((root.get("role"), root.get("aria-label"), root.find("{*}title").text), ("img", *[P.badge_alt(figs)] * 2))
        self.assertEqual([t.text for t in root.findall("{*}text")], ["code matched", figs[0][1], "functions", figs[1][1]])
        lines = [float(r.get("width")) for r in root.findall("{*}rect") if r.get("y") == "17"]      # track, filled, twice
        for (_name, value), track, filled in zip(figs, lines[::2], lines[1::2]):
            self.assertAlmostEqual(filled / track, float(value.rstrip("%")) / 100, places=2)

    def test_a_badge_that_differs_is_found(self) -> None:
        fig, names = figures(), ["CC0-1.0", "MIT"]
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "docs").mkdir()
            self.assertEqual(len(P.compare_badges(fig, names, root)), 3)
            files = P.write_badges(fig, names, root)
            self.assertEqual((len(files), P.compare_badges(fig, names, root)), (3, []))
            self.assertRegex(P.compare_badges(fig, ["MIT"], root)[0], "license-badge.svg differs")
            for rel in files:
                text = (root / rel).read_text(encoding="utf-8")
                (root / rel).write_text(text.replace("<title>", "<title>x"), encoding="utf-8", newline="\n")
                self.assertRegex(P.compare_badges(fig, names, root)[0], f"{Path(rel).name} differs")
                (root / rel).write_text(text, encoding="utf-8", newline="\n")

    def test_the_readme_row_shows_the_figures_and_licences_of_this_tree(self) -> None:
        """On the files as they are, without the ledger, so every pull request's checks run it."""
        readme = (P.ROOT / "README.md").read_text(encoding="utf-8")
        table = re.findall(r"^\| \*\*(Code matched|Functions matched)\*\* \(T1\) \| \*\*([\d.]+%)\*\* \|", readme, re.M)
        self.assertEqual([name for name, _v in table], ["Code matched", "Functions matched"])
        names = P.hstreuse.tree_licences()
        self.assertEqual(P.blocks_in(readme)["readme-badge"], P.badge_row(table, names))
        for rel, text in {**P.badge_svgs(table), P.hstreuse.LICENCE_BADGE: P.hstreuse.licence_badge(names)}.items():
            self.assertEqual((P.ROOT / rel).read_text(encoding="utf-8"), text, rel)
        self.assertNotRegex(readme, r"!\[[^\]]*\]\(https://(bytematch\.dev|img\.shields\.io)")

    def test_visuals_are_well_formed_and_account_for_every_byte(self) -> None:
        import hstviz as V
        rows = [{"date": "2026-10-20", "source": "readme:x", "percent_code_bytes": "24.055"},
                {"date": "2026-10-21", "source": "readme:y", "percent_code_bytes": "24.489"},
                {"date": "2026-10-21", "source": "hstprogress", "percent_code_bytes": "24.569", "strict_percent": "0.000"}]
        funcs = [(0x0, 0x40, "matched"), (0x40, 0x60, "blocked"), (0x80, 0xc0, "todo")]
        by_state = dict.fromkeys(V.STATE_KEYS, 0)
        for a, b, st in funcs:
            by_state[st] += b - a
        by_state["data"] = 0x100 - sum(b - a for a, b, _ in funcs)
        g = {"private": False, "ladder": P.tier_ladder(0x100, 0x40, {}, None), "date": "2026-10-21", "sources": 1,
             "scope": {"scope_bytes": 0x100}, "rows": rows,
             "modules": {"EBOOT.BIN": {"image": 0x100, "by_state": by_state, "funcs": funcs, "segments": [(0, 0x100)]}}}
        for text in (V.dashboard(g), V.address_map(g), V.history(g)):
            self.assertTrue(ET.fromstring(text).tag.endswith("svg"))
        self.assertIn("Blocked by the toolchain  <tspan class=\"t3 num\">32 B", V.dashboard(g))
        self.assertEqual(V.history(g).count("<circle"), 2)          # one point per day; the live row replaces the seed
        # each map cell takes the state with most bytes; bytes outside functions are data, and a tie goes to the function
        self.assertEqual(V.cell_states(funcs, 0, 0x100, 4), ["matched", "blocked", "todo", "data"])

    def test_old_rows_keep_their_columns_and_sort_seeds_before_live_rows(self) -> None:
        rows = [{"date": "2026-10-21", "source": "hstprogress"}, {"date": "2026-10-21", "source": "readme:2be034d"},
                {"date": "2026-10-20", "source": "readme:68bfc7a"}]
        self.assertEqual([r["source"] for r in sorted(rows, key=P.row_order)], ["readme:68bfc7a", "readme:2be034d", "hstprogress"])
        self.assertEqual(P.COLUMNS[:10], ["date", "source", "matched_functions", "total_functions", "matched_code_bytes",
                                          "total_code_bytes", "percent_code_bytes", "near_misses", "blocked_functions",
                                          "blocked_code_bytes"])


if __name__ == "__main__":
    unittest.main()
