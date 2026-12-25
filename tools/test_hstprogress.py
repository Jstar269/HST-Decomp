#!/usr/bin/env python3
"""Synthetic tests for the tier ladder and the public progress files (hstprogress.py)."""
from __future__ import annotations

import json
import os
import re
import struct
import sys
import tempfile
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path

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
