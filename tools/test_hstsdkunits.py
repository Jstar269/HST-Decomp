#!/usr/bin/env python3
"""Synthetic tests for tools/hstsdkunits.py: the instruction test and the check of the committed units file."""
from __future__ import annotations

import io
import json
import sys
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstsdkunits as U  # noqa: E402

DOC = {"schema": U.SCHEMA, "meaning": "synthetic", "method": "synthetic",
       "modules": {"EBOOT.BIN": [{"start": "0x00001000", "end": "0x00001100", "functions": 2,
                                  "ins_functions": ["0x00001040"]}]}}


class InsFromZeroTests(unittest.TestCase):
    def test_only_ins_with_zero_source_counts(self) -> None:
        ins = (0x1F << 26) | (5 << 16) | (7 << 11) | (3 << 6) | 0x04     # ins a1,$zero,3,5
        self.assertTrue(U.ins_from_zero(ins))
        self.assertFalse(U.ins_from_zero(ins | (4 << 21)))               # ins a1,a0,3,5
        self.assertFalse(U.ins_from_zero((ins & ~0x3F) | 0x00))          # ext


class MergeTests(unittest.TestCase):
    def test_a_derived_unit_inside_an_evidence_unit_is_left_out(self) -> None:
        def unit(start: int, end: int) -> dict:
            return {"start": f"0x{start:08x}", "end": f"0x{end:08x}"}
        before, inside, across = unit(0x1000, 0x1100), unit(0x2040, 0x2080), unit(0x2f00, 0x3100)
        block = unit(0x2000, 0x3000)
        self.assertEqual(U.merge([before, inside, across], [block]), [before, block, across])


class BlockTests(unittest.TestCase):
    def test_the_library_blocks_start_and_end_with_a_function(self) -> None:
        for module, blocks in U.EVIDENCE_UNITS.items():
            funcs = U.functions(module)
            starts, ends = {s for s, _ in funcs}, {e for _, e in funcs}
            for lo, hi, _ in blocks:
                self.assertIn(lo, starts)
                self.assertIn(hi, ends)

    def test_the_committed_file_holds_the_blocks_and_nothing_inside_them(self) -> None:
        doc = json.loads(U.OUT.read_text(encoding="utf-8"))
        for module in U.MODULES:
            blocks = U.evidence_units(module)
            self.assertEqual(U.merge(doc["modules"][module], blocks), sorted(
                [u for u in doc["modules"][module] if u not in blocks] + blocks, key=lambda u: u["start"]))
            for b in blocks:
                self.assertIn(b, doc["modules"][module])


class CheckTests(unittest.TestCase):
    def run_main(self, committed: str | None) -> tuple[int, str]:
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp) / "sdk-gcc4-units.json"
            if committed is not None:
                out.write_text(committed, encoding="utf-8")
            buf = io.StringIO()
            with mock.patch.object(U, "build", return_value=DOC), mock.patch.object(U, "OUT", out), \
                    mock.patch.object(sys, "argv", ["hstsdkunits.py"]), redirect_stdout(buf):
                code = U.main()
        return code, buf.getvalue()

    def test_a_committed_file_that_matches_exits_0(self) -> None:
        code, text = self.run_main(json.dumps(DOC, indent=1) + "\n")
        self.assertIn("committed file matches", text)
        self.assertEqual(code, 0)

    def test_a_committed_file_that_differs_exits_1(self) -> None:
        code, text = self.run_main(json.dumps(dict(DOC, modules={}), indent=1) + "\n")
        self.assertIn("committed file DIFFERS", text)
        self.assertEqual(code, 1)


if __name__ == "__main__":
    unittest.main()
