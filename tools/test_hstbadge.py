#!/usr/bin/env python3
"""Tests for the README badge drawings (hstbadge.py) and the licence badge's text (hstreuse.py)."""
from __future__ import annotations

import sys
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstbadge as B  # noqa: E402
import hstreuse as R  # noqa: E402


class DrawingTests(unittest.TestCase):
    def test_a_badge_is_self_contained_and_has_a_text_alternative(self) -> None:
        svg = B.draw([B.Pill("a", "1%", 1.0), B.Pill('b & "c"', "<d>", color=B.GREY)], 'x & "y"')
        root = ET.fromstring(svg)
        self.assertEqual((root.get("role"), root.get("aria-label"), root.find("{*}title").text), ("img", 'x & "y"', 'x & "y"'))
        self.assertEqual([t.text for t in root.findall("{*}text")], ["a", "1%", 'b & "c"', "<d>"])
        self.assertEqual(svg.count("http"), 1)              # the SVG namespace: nothing is loaded from anywhere

    def test_the_line_is_filled_to_the_share_and_left_out_without_one(self) -> None:
        for share in (0.0, 46.4, 100.0):
            track, filled = [float(r.get("width")) for r in ET.fromstring(B.draw([B.Pill("a", "bbbb", share)], "x")).findall("{*}rect")
                             if r.get("y") == "17"]
            self.assertAlmostEqual(filled, track * share / 100, delta=0.06)
        self.assertNotIn('y="17"', B.draw([B.Pill("a", "b")], "x"))

    def test_pills_stand_side_by_side_inside_the_drawing(self) -> None:
        root = ET.fromstring(B.draw([B.Pill("code", "1"), B.Pill("more", "22")], "x"))
        first, second = [(float(r.get("x")), float(r.get("width"))) for r in root.findall("{*}defs/{*}clipPath/{*}rect")]
        self.assertAlmostEqual(second[0], first[0] + first[1] + 6, delta=0.11)
        self.assertAlmostEqual(float(root.get("width")), second[0] + second[1], delta=0.11)


class LicenceBadgeTests(unittest.TestCase):
    def test_every_spdx_licence_is_named_most_files_first(self) -> None:
        names = R.licence_names({"MIT": 5, "CC0-1.0": 90, "GPL-3.0-or-later": 1, "LicenseRef-Newlib-OAR AND CC0-1.0": 2,
                                 "LicenseRef-Identification-Only": 1})
        self.assertEqual(names, ["CC0-1.0", "MIT", "GPL-3.0", "LicenseRef"])
        self.assertIn(">CC0-1.0 + MIT + GPL-3.0<", R.licence_badge(names))
        self.assertEqual(R.licence_alt(names), "License: CC0-1.0 + MIT + GPL-3.0; newlib-derived files keep their own notices")

    def test_two_licences(self) -> None:
        names = R.licence_names({"CC0-1.0": 3, "GPL-3.0-or-later": 2})
        self.assertEqual(R.licence_alt(names), "License: CC0-1.0 + GPL-3.0")


if __name__ == "__main__":
    unittest.main()
