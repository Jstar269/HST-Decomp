#!/usr/bin/env python3
"""Synthetic tests for the publish tool's never-lower guard, its recorded corrections and its licence-compliance gate
(hstrelease.py) and the generated figure blocks (hstprogress.py). No game bytes: every figure and document here is
made up."""
from __future__ import annotations

import contextlib
import copy
import datetime
import io
import json
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstprogress as P
import hstrelease as R


def badge(strict: float, t1: float) -> str:
    return json.dumps({"schemaVersion": 1, "label": "strict match", "message": f"{strict:.1f}% (tier 1: {t1:.1f}%)",
                       "color": "red"})


def milestones(rebuild: float = 22.1, portable: float = 14.8, reached=None, regressed=False) -> dict:
    return {"schema": "hst-decomp.milestone-record.v1", "generated": "2000-01-01", "milestones": [
        {"id": "psp-rebuild", "title": "PSP rebuild", "progress": rebuild, "detail": "x", "reached": reached,
         "regressed": regressed},
        {"id": "portable-source", "title": "Portable source", "progress": portable,
         "detail": "33 candidate spans open", "reached": None, "regressed": False}]}


def objdiff(matched: int = 400, functions: int = 10) -> dict:
    m = {"fuzzy_match_percent": matched / 40, "total_code": "4000", "matched_code": str(matched),
         "matched_functions": functions, "total_functions": 100}
    return {"measures": dict(m), "units": [{"name": "A.BIN", "measures": dict(m), "metadata": {}}]}


def published() -> dict[str, str]:
    return {"progress.json": badge(0.0, 17.1), "docs/milestones.json": json.dumps(milestones()),
            "docs/objdiff-report.json": json.dumps(objdiff())}


def fn(name: str, address: int, size: int, matched: bool = False) -> dict:
    f = {"name": name, "size": str(size), "metadata": {"virtual_address": str(address)}, "address": str(address)}
    if matched:
        f["fuzzy_match_percent"] = 100.0
    return f


def unit(doc: dict, name: str) -> dict:
    return next(u for u in doc["units"] if u["name"] == name)


def report(units: list[dict], matched: int, functions: int) -> dict:
    return {"measures": {"total_code": "1000", "matched_code": str(matched), "total_functions": 50,
                         "matched_functions": functions, "total_units": len(units)}, "units": units}


def structural() -> tuple[dict[str, str], dict[str, str]]:
    """A published report and a candidate in which FUN_10 left its not-yet-recovered unit for a source unit and
    FUN_30 (SDK class, unmatched in the public figures) left the recovered file sgxa.c for the unlisted SDK unit."""
    meta = {"module_name": "M"}
    src20 = {"name": "src/m/f_20.c", "measures": {"total_code": "12", "matched_code": "12", "total_functions": 1,
                                                  "matched_functions": 1},
             "functions": [fn("FUN_20", 0x20, 12, True)], "metadata": meta}
    old_units = [
        {"name": "M/not-yet-recovered/FUN_10", "measures": {"total_code": "8", "total_functions": 1},
         "functions": [fn("FUN_10", 0x10, 8)], "metadata": dict(meta, auto_generated=True)},
        {"name": "M/sgxa.c", "measures": {"total_code": "24", "total_functions": 2},
         "functions": [fn("FUN_28", 0x28, 8), fn("FUN_30", 0x30, 16)], "metadata": meta},
        {"name": "M/sdk-library-not-published", "measures": {"total_code": "100", "total_functions": 10},
         "metadata": dict(meta, auto_generated=True)},
        src20]
    new_units = [
        {"name": "src/m/f_10.c", "measures": {"total_code": "8", "matched_code": "8", "total_functions": 1,
                                              "matched_functions": 1},
         "functions": [fn("FUN_10", 0x10, 8, True)], "metadata": meta},
        {"name": "M/sgxa.c", "measures": {"total_code": "8", "total_functions": 1},
         "functions": [fn("FUN_28", 0x28, 8)], "metadata": meta},
        {"name": "M/sdk-library-not-published", "measures": {"total_code": "116", "total_functions": 11},
         "metadata": dict(meta, auto_generated=True)},
        src20]
    old = dict(published(), **{"docs/objdiff-report.json": json.dumps(report(old_units, 12, 1))})
    new = dict(published(), **{"docs/objdiff-report.json": json.dumps(report(new_units, 20, 2))})
    # one unit fewer, as when several matches of one source leave their units
    doc = json.loads(new["docs/objdiff-report.json"])
    doc["measures"]["total_units"] = 3
    new["docs/objdiff-report.json"] = json.dumps(doc)
    return old, new


class GuardTests(unittest.TestCase):
    def test_equal_or_higher_figures_pass(self) -> None:
        self.assertEqual(R.guard(published(), published()), [])
        higher = {"progress.json": badge(0.1, 17.2), "docs/milestones.json": json.dumps(milestones(30.0, 20.0)),
                  "docs/objdiff-report.json": json.dumps(objdiff(500, 12))}
        self.assertEqual(R.guard(published(), higher), [])

    def test_t2_and_portable_dropping_to_zero_refuse(self) -> None:
        # the 2026-10-22 near miss: a clean worktree without the ignored build and port reports
        cand = dict(published(), **{"docs/milestones.json": json.dumps(milestones(0.0, 0.0))})
        drops = R.guard(published(), cand)
        self.assertEqual(len(drops), 2)
        self.assertTrue(any("psp-rebuild.progress" in d for d in drops))
        self.assertTrue(any("portable-source.progress" in d for d in drops))

    def test_badge_and_report_drops_refuse(self) -> None:
        cand = dict(published(), **{"progress.json": badge(0.0, 17.0),
                                    "docs/objdiff-report.json": json.dumps(objdiff(399, 10))})
        drops = R.guard(published(), cand)
        self.assertIn("progress.json t1_percent: 17.1 published, now 17", drops)
        self.assertTrue(any(d.startswith("docs/objdiff-report.json matched_code:") for d in drops))
        self.assertTrue(any(d.startswith("docs/objdiff-report.json A.BIN.matched_code:") for d in drops))

    def test_null_missing_and_unparseable_figures_refuse(self) -> None:
        doc = objdiff()
        doc["measures"]["matched_code"] = None
        del doc["units"][0]["measures"]["matched_functions"]
        cand = dict(published(), **{"docs/objdiff-report.json": json.dumps(doc), "progress.json": '{"message": "?"}'})
        drops = R.guard(published(), cand)
        self.assertIn("docs/objdiff-report.json matched_code: 400 published, now null", drops)
        self.assertIn("docs/objdiff-report.json A.BIN.matched_functions: 10 published, now missing", drops)
        self.assertIn("progress.json strict_percent: 0 published, now null", drops)
        gone = {k: v for k, v in published().items() if k != "docs/milestones.json"}
        self.assertEqual(R.guard(published(), gone), ["docs/milestones.json: published, now missing"])

    def test_a_reached_milestone_cannot_be_lost_or_regress(self) -> None:
        old = {"docs/milestones.json": json.dumps(milestones(100.0, reached="2000-01-01"))}
        lost = {"docs/milestones.json": json.dumps(milestones(100.0, reached=None))}
        regressed = {"docs/milestones.json": json.dumps(milestones(100.0, reached="2000-01-01", regressed=True))}
        self.assertTrue(any("psp-rebuild.reached" in d for d in R.guard(old, lost)))
        self.assertTrue(any("psp-rebuild.not_regressed" in d for d in R.guard(old, regressed)))

    def test_detail_counts_that_fall_with_progress_are_not_figures(self) -> None:
        cand = milestones()
        cand["milestones"][1]["detail"] = "2 candidate spans open"
        self.assertEqual(R.lowered("docs/milestones.json", milestones(), cand), [])

    def test_unit_layout_changes_from_new_matches_pass(self) -> None:
        # the 2026-11-07 case: matched functions leave their not-yet-recovered units for source units, and SDK-class
        # matches leave a recovered file's unit for the unlisted SDK unit; every match figure goes up
        self.assertEqual(R.guard(*structural()), [])

    def test_a_vanished_unit_whose_function_is_not_matched_elsewhere_refuses(self) -> None:
        old, new = structural()
        doc = json.loads(new["docs/objdiff-report.json"])
        unit(doc, "src/m/f_10.c")["functions"][0]["fuzzy_match_percent"] = 99.0
        drops = R.guard(old, dict(new, **{"docs/objdiff-report.json": json.dumps(doc)}))
        self.assertTrue(any("FUN_10" in d and "not matched" in d for d in drops), drops)
        del unit(doc, "src/m/f_10.c")["functions"][0]
        drops = R.guard(old, dict(new, **{"docs/objdiff-report.json": json.dumps(doc)}))
        self.assertTrue(any("FUN_10" in d and "disappeared" in d for d in drops), drops)

    def test_a_function_the_unlisted_unit_does_not_absorb_refuses(self) -> None:
        old, new = structural()
        doc = json.loads(new["docs/objdiff-report.json"])
        unit(doc, "M/sdk-library-not-published")["measures"] = {"total_code": "100", "total_functions": 10}
        drops = R.guard(old, dict(new, **{"docs/objdiff-report.json": json.dumps(doc)}))
        self.assertTrue(any("FUN_30" in d and "disappeared" in d for d in drops), drops)
        # a function that was matched cannot vanish into the unlisted unit, which counts no matched bytes
        doc = json.loads(old["docs/objdiff-report.json"])
        unit(doc, "M/sgxa.c")["functions"][1]["fuzzy_match_percent"] = 100.0
        drops = R.guard(dict(old, **{"docs/objdiff-report.json": json.dumps(doc)}), new)
        self.assertTrue(any("FUN_30" in d and "disappeared" in d for d in drops), drops)

    def test_a_matched_figure_drop_still_refuses_beside_layout_changes(self) -> None:
        old, new = structural()
        doc = json.loads(new["docs/objdiff-report.json"])
        doc["measures"]["matched_code"] = "4"
        unit(doc, "src/m/f_20.c")["measures"]["matched_code"] = "4"
        drops = R.guard(old, dict(new, **{"docs/objdiff-report.json": json.dumps(doc)}))
        self.assertIn("docs/objdiff-report.json matched_code: 12 published, now 4", drops)
        self.assertIn("docs/objdiff-report.json src/m/f_20.c.matched_code: 12 published, now 4", drops)

    def test_a_file_never_published_has_no_baseline(self) -> None:
        self.assertEqual(R.guard({"progress.json": None, "docs/milestones.json": None,
                                  "docs/objdiff-report.json": None}, published()), [])

    def test_a_figure_that_is_not_a_finite_number_refuses(self) -> None:
        # NaN compares lower than nothing and infinity is higher than everything, so neither reads as a drop
        for value in (float("nan"), float("inf"), float("-inf")):
            with self.subTest(value):
                cand = dict(published(), **{"docs/milestones.json": json.dumps(milestones(value))})
                self.assertEqual(R.guard(published(), cand),
                                 [f"docs/milestones.json psp-rebuild.progress: now {value!r}, not a finite number "
                                  "(never a correction)"])
                # also a figure that was never published, and one from a text value
                doc = objdiff()
                doc["measures"]["new_measure"] = value
                doc["units"][0]["measures"]["matched_code"] = str(value)
                problems = R.guard(published(), dict(published(), **{"docs/objdiff-report.json": json.dumps(doc)}))
                self.assertIn(f"docs/objdiff-report.json new_measure: now {value!r}, not a finite number (never a "
                              "correction)", problems)
                self.assertIn(f"docs/objdiff-report.json A.BIN.matched_code: now {value!r}, not a finite number "
                              "(never a correction)", problems)
        self.assertEqual(R.guard({"docs/milestones.json": None}, {"docs/milestones.json": json.dumps(
            milestones(float("nan")))}), ["docs/milestones.json psp-rebuild.progress: now nan, not a finite number "
                                          "(never a correction)"])


    # as lbp-psp-decomp's tools/lbppublic.py: an item or a key given twice would let its later copy hide a drop in the
    # first, and a module's own measures (the report's categories) are figures as the totals are

    def test_a_milestone_unit_or_category_listed_twice_refuses(self) -> None:
        old = objdiff()
        old["categories"] = [{"id": "A.BIN", "measures": dict(old["measures"])}]
        pub = dict(published(), **{"docs/objdiff-report.json": json.dumps(old)})
        twice_unit = copy.deepcopy(old)
        twice_unit["units"].insert(0, copy.deepcopy(twice_unit["units"][0]))
        twice_unit["units"][0]["measures"]["matched_code"] = "0"
        twice_cat = copy.deepcopy(old)
        twice_cat["categories"].insert(0, {"id": "A.BIN", "measures": dict(old["measures"], matched_code="0")})
        ms = milestones()
        ms["milestones"].insert(0, dict(ms["milestones"][0], progress=1.0))
        for name, doc, what in (("docs/objdiff-report.json", twice_unit, "unit"),
                                ("docs/objdiff-report.json", twice_cat, "category"),
                                ("docs/milestones.json", ms, "milestone")):
            with self.subTest(what):
                problems = R.guard(pub, dict(pub, **{name: json.dumps(doc)}))
                self.assertEqual(len(problems), 1, problems)
                self.assertTrue(problems[0].startswith(f"{name}: a {what} is listed twice"), problems)

    def test_a_key_given_twice_in_a_figure_file_refuses(self) -> None:
        text = json.dumps(objdiff()).replace('"matched_code": "400"', '"matched_code": "0", "matched_code": "400"', 1)
        self.assertEqual(json.loads(text), objdiff())             # json keeps the last value: no drop is seen
        problems = R.guard(published(), dict(published(), **{"docs/objdiff-report.json": text}))
        self.assertEqual(len(problems), 1, problems)
        self.assertTrue(problems[0].startswith("docs/objdiff-report.json: the key 'matched_code' is given twice"),
                        problems)
        # and the published copy, so a later copy there cannot hide which value was published
        problems = R.guard(dict(published(), **{"docs/objdiff-report.json": text}), published())
        self.assertTrue(problems and "twice" in problems[0], problems)

    def test_a_modules_own_figure_that_drops_refuses(self) -> None:
        # one module down, another up by as much: the totals do not move, the module's figures do
        def doc(a: int, b: int) -> dict:
            d = objdiff(a + b)
            d["categories"] = [{"id": "A.BIN", "measures": {"matched_code": str(a), "total_units": 3}},
                               {"id": "B.PRX", "measures": {"matched_code": str(b), "total_units": 2}}]
            return d
        pub = dict(published(), **{"docs/objdiff-report.json": json.dumps(doc(300, 100))})
        cand = dict(pub, **{"docs/objdiff-report.json": json.dumps(doc(250, 150))})
        self.assertEqual(R.guard(pub, cand),
                         ["docs/objdiff-report.json category:A.BIN.matched_code: 300 published, now 250"])
        fewer_units = json.loads(pub["docs/objdiff-report.json"])
        fewer_units["categories"][0]["measures"]["total_units"] = 1     # a layout count, not a figure
        self.assertEqual(R.guard(pub, dict(pub, **{"docs/objdiff-report.json": json.dumps(fewer_units)})), [])
        smaller = json.loads(pub["docs/objdiff-report.json"])
        smaller["categories"][1]["measures"]["total_code"] = "100"   # a module's code total is a figure too
        pub = dict(pub, **{"docs/objdiff-report.json": json.dumps(smaller)})
        smaller["categories"][1]["measures"]["total_code"] = "90"
        self.assertEqual(R.guard(pub, dict(pub, **{"docs/objdiff-report.json": json.dumps(smaller)})),
                         ["docs/objdiff-report.json category:B.PRX.total_code: 100 published, now 90"])


MS = "docs/milestones.json"
OBJ = "docs/objdiff-report.json"
FIX = "data/figure-corrections.json"            # hstrelease.CORRECTIONS, spelt out so the record's place is tested too
SCHEMA = "hst-decomp.figure-corrections.v1"


def entry(*figs: tuple[str, str, float, float | None], pr: int = 7, **over) -> dict:
    """One correction entry lowering `figs` ((file, figure, old, new), ...)."""
    e = {"pr": pr, "repository": "public",
         "reason": "measurement corrected: the denominator left out bytes the definition counts",
         "approved_by": "the maintainer", "approved_on": "2000-01-02",
         "figures": [{"file": f, "figure": k, "old": old, "new": new} for f, k, old, new in figs]}
    e.update(over)
    return e


def corrections(*entries: dict) -> str:
    return json.dumps({"schema": SCHEMA, "corrections": list(entries)})


def note_of(record: str | None) -> str:
    """A docs/PROGRESS.md whose corrections block lists the entries of `record` (a data/figure-corrections.json text;
    none when it is absent or malformed), as hstprogress.py --write renders it."""
    try:
        entries = R.parse_corrections(record)
    except ValueError:
        entries = []
    return ("# P\n\n<!-- hstprogress:begin progress-corrections -->\n\n" + P.render_corrections(entries)
            + "\n\n<!-- hstprogress:end -->\n")


def note(root: Path) -> str:
    """note_of() the record in the tree `root`."""
    path = root / FIX
    return note_of(path.read_text(encoding="utf-8") if path.exists() else None)


class CorrectionTests(unittest.TestCase):
    """A published figure goes down only through a recorded correction (data/figure-corrections.json): a new entry
    whose figures are exactly the figures that drop, with their published and corrected values (HST-Decomp #92
    corrects the all-code milestone's denominator and lowers it)."""

    ALL_CODE = (MS, "psp-rebuild.progress", 22.1, 21.5)

    def lowered(self, rebuild: float = 21.5, portable: float = 14.8, **extra) -> dict[str, str]:
        return dict(published(), **{MS: json.dumps(milestones(rebuild, portable))}, **extra)

    def test_an_unrecorded_drop_is_refused(self) -> None:
        for name, fixes in (("no record", None), ("an empty record", corrections())):
            with self.subTest(name):
                cand = self.lowered()
                if fixes is not None:
                    cand[FIX] = fixes
                self.assertEqual(R.guard(published(), cand), [f"{MS} psp-rebuild.progress: 22.1 published, now 21.5"])
        problems, unrecorded, applied = R.check(published(), dict(self.lowered(), **{FIX: corrections()}))
        self.assertEqual(unrecorded, [{"file": MS, "figure": "psp-rebuild.progress", "old": 22.1, "new": 21.5}])
        self.assertEqual(applied, [])

    def test_a_recorded_drop_of_exactly_that_figure_is_accepted(self) -> None:
        fix = entry(self.ALL_CODE)
        self.assertEqual(R.guard(published(), self.lowered(**{FIX: corrections(fix)})), [])
        self.assertEqual(R.check(published(), self.lowered(**{FIX: corrections(fix)})), ([], [], [fix]))

    def test_a_recorded_drop_plus_an_unrecorded_one_is_refused(self) -> None:
        cand = self.lowered(portable=14.0, **{FIX: corrections(entry(self.ALL_CODE))})
        self.assertEqual(R.guard(published(), cand), [f"{MS} portable-source.progress: 14.8 published, now 14"])
        problems, unrecorded, applied = R.check(published(), cand)
        self.assertEqual([u["figure"] for u in unrecorded], ["portable-source.progress"])
        self.assertEqual(applied, [])
        # a drop in another figure file is no different
        cand = dict(cand, **{MS: json.dumps(milestones(21.5)), OBJ: json.dumps(objdiff(399))})
        self.assertEqual(sorted(R.guard(published(), cand)),
                         [f"{OBJ} A.BIN.fuzzy_match_percent: 10 published, now 9.975",
                          f"{OBJ} A.BIN.matched_code: 400 published, now 399",
                          f"{OBJ} fuzzy_match_percent: 10 published, now 9.975",
                          f"{OBJ} matched_code: 400 published, now 399"])

    def test_recorded_values_must_be_the_published_and_the_measured_ones(self) -> None:
        # exact: a harvest can move a figure by much less than 1e-3, so a value 1e-6 off is a stale entry too
        for name, fig in (("a stale published value", (MS, "psp-rebuild.progress", 23.0, 21.5)),
                          ("another corrected value", (MS, "psp-rebuild.progress", 22.1, 21.0)),
                          ("null for a figure that has a value", (MS, "psp-rebuild.progress", 22.1, None)),
                          ("a published value 1e-6 higher", (MS, "psp-rebuild.progress", 22.1 + 1e-6, 21.5)),
                          ("a published value 1e-6 lower", (MS, "psp-rebuild.progress", 22.1 - 1e-6, 21.5)),
                          ("a corrected value 1e-6 higher", (MS, "psp-rebuild.progress", 22.1, 21.5 + 1e-6)),
                          ("a corrected value 1e-6 lower", (MS, "psp-rebuild.progress", 22.1, 21.5 - 1e-6))):
            with self.subTest(name):
                problems = R.guard(published(), self.lowered(**{FIX: corrections(entry(fig))}))
                self.assertEqual(len(problems), 1, problems)
                self.assertIn("psp-rebuild.progress: 22.1 published, now 21.5; the correction of #7 records",
                              problems[0])
        # what JSON and float arithmetic leave of the same value is still that value
        fix = entry((MS, "psp-rebuild.progress", 22.1 + 1e-12, 21.5 - 1e-12))
        self.assertEqual(R.guard(published(), self.lowered(**{FIX: corrections(fix)})), [])

    def test_a_recorded_figure_that_does_not_go_down_is_refused(self) -> None:
        extra = (MS, "portable-source.progress", 14.8, 14.0)
        for name, cand in (("a figure that stays", self.lowered()),
                           ("no drop at all", published()),
                           ("a figure that rises", self.lowered(portable=15.0))):
            with self.subTest(name):
                fixes = corrections(entry(self.ALL_CODE, extra))
                problems = R.guard(published(), dict(cand, **{FIX: fixes}))
                self.assertTrue(any("portable-source.progress going from 14.8 to 14.0, but that figure does not go "
                                    "down" in p for p in problems), problems)

    def test_a_published_correction_never_covers_a_later_drop(self) -> None:
        fix = entry(self.ALL_CODE)
        base = self.lowered(**{FIX: corrections(fix)})      # what the corrected publish left published
        again = dict(base, **{MS: json.dumps(milestones(21.5, 14.0))})
        self.assertEqual(R.guard(base, again), [f"{MS} portable-source.progress: 14.8 published, now 14"])
        # the same figure dropping again from the same published value needs a new entry too
        same = (MS, "psp-rebuild.progress", 22.1, 21.5)
        self.assertEqual(R.guard(dict(published(), **{FIX: corrections(entry(same))}),
                                 dict(self.lowered(), **{FIX: corrections(entry(same))})),
                         [f"{MS} psp-rebuild.progress: 22.1 published, now 21.5"])
        # a new entry appended after the published one is honoured, and the published one is left alone
        later = entry((MS, "portable-source.progress", 14.8, 14.0), pr=8)
        self.assertEqual(R.check(base, dict(again, **{FIX: corrections(fix, later)})), ([], [], [later]))

    def test_published_corrections_are_append_only(self) -> None:
        fix = entry(self.ALL_CODE)
        base = self.lowered(**{FIX: corrections(fix)})
        rebuild = (MS, "psp-rebuild.progress")
        edits = {"another reason": entry(self.ALL_CODE, reason="something else"),
                 "another repository": entry(self.ALL_CODE, repository="maintainers"),
                 "another pull request": entry(self.ALL_CODE, pr=8),
                 "another approver": entry(self.ALL_CODE, approved_by="someone else"),
                 "another approval date": entry(self.ALL_CODE, approved_on="2000-01-03"),
                 "another published value": entry((*rebuild, 22.2, 21.5)),
                 "another corrected value": entry((*rebuild, 22.1, 21.4)),
                 "a corrected value 1e-6 off": entry((*rebuild, 22.1, 21.5 + 1e-6)),
                 "null for the corrected value": entry((*rebuild, 22.1, None)),
                 "another figure": entry((MS, "portable-source.progress", 22.1, 21.5)),
                 "another figure file": entry((OBJ, "psp-rebuild.progress", 22.1, 21.5)),
                 "a figure added": entry(self.ALL_CODE, (MS, "portable-source.progress", 14.8, 14.0))}
        cases = {"removed": corrections(), "file deleted": None,
                 "reordered": corrections(entry((MS, "x.progress", 2.0, 1.0), pr=8), fix),
                 **{f"changed: {k}": corrections(e) for k, e in edits.items()},
                 "changed, with a new entry after it": corrections(edits["another approver"],
                                                                   entry((MS, "x.progress", 2.0, 1.0), pr=8))}
        for name, fixes in cases.items():
            with self.subTest(name):
                cand = dict(base)
                if fixes is None:
                    del cand[FIX]
                else:
                    cand[FIX] = fixes
                problems = R.guard(base, cand)
                self.assertTrue(any("a published correction was changed or removed" in p for p in problems), problems)
        # the same entries written another way are the same record
        same = json.dumps({"corrections": [dict(reversed(list(fix.items())))], "schema": SCHEMA}, indent=2)
        self.assertEqual(R.guard(base, dict(base, **{FIX: same})), [])

    def test_two_entries_naming_one_figure_are_refused(self) -> None:
        fixes = corrections(entry(self.ALL_CODE), entry(self.ALL_CODE, pr=8))
        problems = R.guard(published(), self.lowered(**{FIX: fixes}))
        self.assertTrue(any("named by the corrections of #7 and #8" in p for p in problems), problems)

    def test_a_figure_that_becomes_null_or_disappears_can_be_recorded(self) -> None:
        doc = objdiff()
        doc["measures"]["matched_code"] = None
        del doc["units"][0]["measures"]["matched_functions"]
        fix = entry((OBJ, "matched_code", 400, None), (OBJ, "A.BIN.matched_functions", 10, None))
        cand = dict(published(), **{OBJ: json.dumps(doc), FIX: corrections(fix)})
        self.assertEqual(R.check(published(), cand), ([], [], [fix]))

    def test_a_function_leaving_the_report_is_never_a_correction(self) -> None:
        old, new = structural()
        doc = json.loads(new["docs/objdiff-report.json"])
        unit(doc, "src/m/f_10.c")["functions"][0]["fuzzy_match_percent"] = 99.0
        fixes = corrections(entry((OBJ, "src/m/f_10.c.fuzzy_match_percent", 100.0, 99.0)))
        problems = R.guard(old, dict(new, **{OBJ: json.dumps(doc), FIX: fixes}))
        self.assertTrue(any("FUN_10" in p and "not matched" in p for p in problems), problems)

    def test_malformed_entries_are_refused(self) -> None:
        good = entry(self.ALL_CODE)
        fig = good["figures"][0]
        cases = {
            "no approval": {k: v for k, v in good.items() if k != "approved_by"},
            "an empty reason": dict(good, reason="  "),
            "an empty approver": dict(good, approved_by=""),
            "an undated approval": dict(good, approved_on="soon"),
            "an impossible date": dict(good, approved_on="2000-02-30"),
            # Python 3.11+ date.fromisoformat reads these; the YYYY-MM-DD form is the rule
            "a date without dashes": dict(good, approved_on="20000102"),
            "a date in week form": dict(good, approved_on="2000-W01-1"),
            "a one-digit month": dict(good, approved_on="2000-1-02"),
            "a date with a time": dict(good, approved_on="2000-01-02T00:00:00"),
            "a date with a space": dict(good, approved_on=" 2000-01-02"),
            "a date that is a number": dict(good, approved_on=20000102),
            "an approval after today": dict(good, approved_on="2999-12-31"),
            "no pull request": dict(good, pr=None),
            "a pull request that is a flag": dict(good, pr=True),
            "pull request 0": dict(good, pr=0),
            "a negative pull request": dict(good, pr=-1),
            "a pull request that is text": dict(good, pr="92"),
            "a pull request that is a fraction": dict(good, pr=1.5),
            "a misspelt key": dict({k: v for k, v in good.items() if k != "approved_by"}, aproved_by="x"),
            "an extra key": dict(good, bypass=True),
            "no repository": {k: v for k, v in good.items() if k != "repository"},
            "an unknown repository": dict(good, repository="private"),
            "a repository in another case": dict(good, repository="Public"),
            "a repository name for a repository": dict(good, repository="hst-decomp"),
            "an empty repository": dict(good, repository=""),
            "a null repository": dict(good, repository=None),
            "a private repository's name in the reason": dict(good, reason="fixed in HST-Decomp-" + "private #5"),
            "a local path in the approver": dict(good, approved_by="C:" + "\\nk\\private"),
            "another private repository in the approver": dict(good, approved_by="Jstar269/Nakagawa-Recomp-History-"
                                                                                 + "Private #12"),
            "markup in the reason": dict(good, reason="fixed <!-- hstprogress:end --> here"),
            "a line break in the reason": dict(good, reason="fixed\nhere"),
            "markup in the approver": dict(good, approved_by="<b>the maintainer</b>"),
            "no figures": dict(good, figures=[]),
            "a figure that is not an object": dict(good, figures=[["x"]]),
            "an extra key in a figure": dict(good, figures=[dict(fig, bypass=True)]),
            "a missing key in a figure": dict(good, figures=[{k: v for k, v in fig.items() if k != "new"}]),
            "an empty figure key": dict(good, figures=[dict(fig, figure="")]),
            "a figure that does not go down": dict(good, figures=[dict(fig, new=22.1)]),
            "a figure that goes up": dict(good, figures=[dict(fig, new=30.0)]),
            "a file that is not a figure file": dict(good, figures=[dict(fig, file="README.md")]),
            "a figure without a value": dict(good, figures=[dict(fig, old=None)]),
            "a value that is text": dict(good, figures=[dict(fig, new="21.5")]),
            # true and false would match the milestones' reached and not_regressed figures (1.0 and 0.0)
            "a flag as the published value": dict(good, figures=[dict(fig, old=True, new=0.0)]),
            "a flag as the corrected value": dict(good, figures=[dict(fig, new=False)]),
            "NaN as the corrected value": dict(good, figures=[dict(fig, new=float("nan"))]),
            "infinity as the published value": dict(good, figures=[dict(fig, old=float("inf"))]),
            "minus infinity as the corrected value": dict(good, figures=[dict(fig, new=float("-inf"))]),
            "a figure listed twice": dict(good, figures=[fig, fig]),
        }
        for name, bad in cases.items():
            with self.subTest(name):
                with self.assertRaises(ValueError):
                    R.parse_corrections(corrections(bad))
                problems = R.guard(published(), self.lowered(**{FIX: corrections(bad)}))
                self.assertTrue(problems[0].startswith(f"{FIX}: correction 1"), problems)
                self.assertIn(f"{MS} psp-rebuild.progress: 22.1 published, now 21.5", problems)
        for name, doc in (("no schema", json.dumps({"corrections": []})),
                          ("another schema", json.dumps({"schema": "x", "corrections": []})),
                          ("no list", json.dumps({"schema": SCHEMA, "corrections": {}})),
                          ("not JSON", "{")):
            with self.subTest(name), self.assertRaises(ValueError):
                R.parse_corrections(doc)
        self.assertEqual(R.parse_corrections(None), [])
        self.assertEqual(R.parse_corrections(corrections(good)), [good])

    def test_a_key_given_twice_is_refused(self) -> None:
        # json keeps the last value silently, so the file a reader sees would not be the one the guard checks
        text = corrections(entry(self.ALL_CODE))
        for name, twice in (("approver", text.replace('"approved_by": "the maintainer"',
                                                       '"approved_by": "", "approved_by": "the maintainer"')),
                            ("figure value", text.replace('"new": 21.5', '"new": 22.0, "new": 21.5')),
                            ("schema", text.replace(f'"schema": "{SCHEMA}"',
                                                    f'"schema": "x", "schema": "{SCHEMA}"'))):
            with self.subTest(name):
                self.assertNotEqual(twice, text)
                with self.assertRaisesRegex(ValueError, "given twice"):
                    R.parse_corrections(twice)
                problems = R.guard(published(), self.lowered(**{FIX: twice}))
                self.assertTrue(problems[0].startswith(f"{FIX}: the key"), problems)

    def test_an_approval_is_dated_on_or_before_the_publish(self) -> None:
        fixes = corrections(entry(self.ALL_CODE))                   # approved 2000-01-02
        self.assertRaisesRegex(ValueError, "after 2000-01-01", R.parse_corrections, fixes, datetime.date(2000, 1, 1))
        self.assertEqual(len(R.parse_corrections(fixes, datetime.date(2000, 1, 2))), 1)
        problems, _, applied = R.check(published(), self.lowered(**{FIX: fixes}), datetime.date(2000, 1, 1))
        self.assertTrue(problems[0].startswith(f"{FIX}: correction 1 (#7): `approved_on` 2000-01-02 is after"),
                        problems)
        self.assertEqual(applied, [])
        self.assertEqual(R.check(published(), self.lowered(**{FIX: fixes}), datetime.date(2000, 1, 2))[0], [])

    def test_a_malformed_published_record_is_refused(self) -> None:
        # never read as empty: that would let a candidate rewrite the published entries, or re-apply one
        fix = entry(self.ALL_CODE)
        for name, bad in (("not JSON", "{"), ("another schema", json.dumps({"schema": "x", "corrections": []})),
                          ("a malformed entry", corrections(dict(fix, approved_by="")))):
            for cand_name, cand in (("no drop", dict(published(), **{FIX: corrections()})),
                                    ("a drop with its entry", self.lowered(**{FIX: corrections(fix)}))):
                with self.subTest(f"{name}, {cand_name}"):
                    problems, unrecorded, applied = R.check(dict(published(), **{FIX: bad}), cand)
                    self.assertTrue(problems and problems[0].startswith(f"{FIX} as published: "), problems)
                    self.assertEqual(applied, [])

    def test_the_committed_record_is_valid(self) -> None:
        self.assertEqual((R.CORRECTIONS, R.CORRECTIONS_SCHEMA), (FIX, SCHEMA))
        R.parse_corrections((R.ROOT / FIX).read_text(encoding="utf-8"))


class NeverLowerStepTests(unittest.TestCase):
    """Step 3 reads the published figures and corrections from the public remote's main, fetched when it runs (never
    from the local public branch), and the candidate ones from the clean worktree, and its refusal names the entry a
    correction would need."""

    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        base = Path(self.tmp.name)
        self.public, self.clean, self.origin = base / "public", base / "clean", base / "origin.git"
        R.git(base, "init", "-q", "--bare", str(self.origin))
        R.git(base, "init", "-q", "-b", "public", str(self.public))
        for key, value in (("user.name", "Test"), ("user.email", "test@example.invalid"), ("commit.gpgsign", "false")):
            R.git(self.public, "config", key, value)
        R.git(self.public, "remote", "add", "origin", str(self.origin))
        self.commit_public(published())

    @staticmethod
    def write(root: Path, files: dict[str, str | None]) -> None:
        for rel, text in files.items():
            if text is None:
                (root / rel).unlink(missing_ok=True)
                continue
            (root / rel).parent.mkdir(parents=True, exist_ok=True)
            (root / rel).write_text(text, encoding="utf-8")

    def commit_public(self, files: dict[str, str], push: bool = True) -> None:
        """Commit `files` on the local public branch and, unless `push` is false, publish it as the remote's main."""
        self.write(self.public, files)
        R.git(self.public, "add", "-A")
        R.git(self.public, "commit", "-q", "-m", "published")
        if push:
            R.git(self.public, "push", "-q", "origin", "public:main")

    def step(self, files: dict[str, str | None], date: str | None = None,
             first_publish: bool = False) -> tuple[str | None, str]:
        """Step 3 on the clean worktree with `files` written (None deletes). Unless `files` sets it, docs/PROGRESS.md
        lists the record the clean worktree then has, as step 2's hstprogress.py --write leaves it."""
        self.write(self.clean, files)
        if R.NOTE not in files:
            self.write(self.clean, {R.NOTE: note(self.clean)})
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            try:
                R.never_lower(self.public, self.clean, date, first_publish)
            except R.Refused as e:
                return str(e), out.getvalue()
        return None, out.getvalue()

    def test_every_correction_problem_refuses_the_step_with_or_without_a_drop(self) -> None:
        # step 3 refuses on every problem, not only on a drop no entry records (finding 1 of the PR #1 review)
        old, new = structural()
        self.commit_public(old)
        moved = json.loads(new[OBJ])
        unit(moved, "src/m/f_10.c")["functions"][0]["fuzzy_match_percent"] = 99.0
        cases = {
            "a function leaving the report, no figure drop": ({**new, OBJ: json.dumps(moved)}, "FUN_10"),
            "a figure file removed": ({**new, MS: None}, f"{MS}: published, now missing"),
            "a malformed record": ({**new, FIX: "{"}, f"{FIX}: "),
            "a stale entry, no figure drop": ({**new, FIX: corrections(entry((MS, "psp-rebuild.progress", 22.1,
                                                                              21.5)))}, "does not go down"),
        }
        for name, (files, expect) in cases.items():
            with self.subTest(name):
                refused, _ = self.step({**files, FIX: files.get(FIX)})
                self.assertIsNotNone(refused, name)
                self.assertIn(expect, refused)
                self.assertNotIn("exactly these figures", refused)       # nothing here is an unrecorded drop
        refused, _ = self.step(dict(new, **{FIX: None}))
        self.assertIsNone(refused)                                      # the same candidate without the problem

    def test_wrong_recorded_values_refuse_the_step(self) -> None:
        for name, fig in (("a stale published value", (MS, "psp-rebuild.progress", 23.0, 21.5)),
                          ("another corrected value", (MS, "psp-rebuild.progress", 22.1, 21.0)),
                          ("a corrected value 1e-6 off", (MS, "psp-rebuild.progress", 22.1, 21.5 + 1e-6))):
            with self.subTest(name):
                refused, out = self.step(dict(published(), **{MS: json.dumps(milestones(21.5)),
                                                              FIX: corrections(entry(fig))}))
                self.assertIn("the correction of #7 records", refused or "")
                self.assertNotIn("recorded correction of #7", out)

    def test_an_edited_published_entry_refuses_the_step(self) -> None:
        fix = entry(CorrectionTests.ALL_CODE)
        self.commit_public({MS: json.dumps(milestones(21.5)), FIX: corrections(fix)})
        for name, edited in (("approver", dict(fix, approved_by="someone else")), ("pull request", dict(fix, pr=8)),
                             ("published value", entry((MS, "psp-rebuild.progress", 22.2, 21.5))),
                             ("removed", None)):
            with self.subTest(name):
                refused, _ = self.step(dict(published(), **{MS: json.dumps(milestones(21.5)),
                                                            FIX: corrections(edited) if edited else corrections()}))
                self.assertIn("a published correction was changed or removed", refused or "")
        refused, _ = self.step({FIX: corrections(fix)})
        self.assertIsNone(refused)

    def test_the_note_must_list_exactly_the_recorded_corrections(self) -> None:
        # step 2 writes and checks the note; step 3 checks it again, so a lower figure is never published beside a
        # page that says no correction was recorded (finding 2 of the PR #1 review)
        fix = entry(CorrectionTests.ALL_CODE)
        drop = dict(published(), **{MS: json.dumps(milestones(21.5)), FIX: corrections(fix)})
        stale = "# P\n\n<!-- hstprogress:begin progress-corrections -->\n\nNo correction has been recorded.\n\n" \
                "<!-- hstprogress:end -->\n"
        other = entry((MS, "portable-source.progress", 14.8, 14.0), pr=8)
        cases = {"the note of an empty record": (stale, "does not list exactly the corrections"),
                 "another entry's note": (note_of(corrections(other)), "does not list exactly the corrections"),
                 "one entry too many": (note_of(corrections(fix, other)), "does not list exactly the corrections"),
                 "no block": ("# P\n\nNo correction has been recorded.\n",
                              "no hstprogress block progress-corrections"),
                 "no page": (None, f"{R.NOTE}: missing")}
        for name, (page, expect) in cases.items():
            with self.subTest(name):
                refused, out = self.step(dict(drop, **{R.NOTE: page}))
                self.assertIn(expect, refused or "")
                self.assertNotIn("recorded correction of #7", out)
        refused, _ = self.step(dict(drop, **{R.NOTE: note_of(corrections(fix))}))
        self.assertIsNone(refused)
        # without a drop the note must still be the record's
        refused, _ = self.step(dict(published(), **{FIX: corrections(), R.NOTE: note_of(corrections(fix))}))
        self.assertIn("does not list exactly the corrections", refused or "")

    def test_an_approval_after_the_publish_date_refuses_the_step(self) -> None:
        files = dict(published(), **{MS: json.dumps(milestones(21.5)),
                                     FIX: corrections(entry(CorrectionTests.ALL_CODE))})
        refused, _ = self.step(files, "2000-01-01")
        self.assertIn("`approved_on` 2000-01-02 is after 2000-01-01", refused or "")
        self.assertEqual(self.step(files, "2000-01-02")[0], None)
        self.assertEqual(self.step(files)[0], None)                     # today

    def test_an_unrecorded_drop_refuses_and_names_the_entry_it_would_need(self) -> None:
        refused, _ = self.step(dict(published(), **{MS: json.dumps(milestones(21.5))}))
        self.assertIsNotNone(refused)
        self.assertIn(f"{MS} psp-rebuild.progress: 22.1 published, now 21.5", refused)
        need = json.loads(refused[refused.index("["):])
        self.assertEqual(need, [{"file": MS, "figure": "psp-rebuild.progress", "old": 22.1, "new": 21.5}])

    def test_a_correction_committed_in_the_candidate_publishes_the_drop(self) -> None:
        fix = entry(CorrectionTests.ALL_CODE)
        refused, out = self.step(dict(published(), **{MS: json.dumps(milestones(21.5)),
                                                      FIX: corrections(fix)}))
        self.assertIsNone(refused)
        self.assertIn("recorded correction of #7 (approved 2000-01-02 by the maintainer): "
                      f"{MS} psp-rebuild.progress 22.1 to 21.5", out)
        # once published, the entry is part of the baseline and covers nothing more
        self.commit_public({MS: json.dumps(milestones(21.5)), FIX: corrections(fix)})
        refused, _ = self.step({MS: json.dumps(milestones(21.0))})
        self.assertIn(f"{MS} psp-rebuild.progress: 21.5 published, now 21", refused or "")
        refused, _ = self.step({MS: json.dumps(milestones(21.5))})
        self.assertIsNone(refused)

    # the baseline is what the public repository serves, not the local public branch: that branch may hold a commit
    # that was never pushed, or lag behind the remote
    def test_a_local_public_commit_that_lowers_a_figure_is_not_the_baseline(self) -> None:
        self.commit_public({MS: json.dumps(milestones(21.5))}, push=False)     # lowered by hand, never pushed
        refused, _ = self.step(dict(published(), **{MS: json.dumps(milestones(21.5))}))
        self.assertIn(f"{MS} psp-rebuild.progress: 22.1 published, now 21.5", refused or "")

    def test_a_local_public_branch_behind_the_remote_is_not_the_baseline(self) -> None:
        self.commit_public({MS: json.dumps(milestones(23.0))})                 # published from elsewhere ...
        R.git(self.public, "reset", "-q", "--hard", "HEAD~1")                   # ... the local branch is behind
        R.git(self.public, "update-ref", "refs/remotes/origin/main", "HEAD")    # and so is its last fetch
        refused, out = self.step(dict(published(), **{MS: json.dumps(milestones(22.5))}))
        self.assertIn(f"{MS} psp-rebuild.progress: 23 published, now 22.5", refused or "")
        refused, out = self.step(dict(published(), **{MS: json.dumps(milestones(23.0))}))
        self.assertIsNone(refused)
        self.assertIn(R.git(self.origin, "rev-parse", "--short=12", "main").strip(), out)

    def test_an_unreachable_public_remote_refuses(self) -> None:
        R.git(self.public, "remote", "set-url", "origin", str(self.origin.with_name("gone.git")))
        refused, _ = self.step(published())
        self.assertIn("cannot read the public repository's main", refused or "")

    def test_a_public_remote_without_main_refuses_unless_this_is_the_first_publish(self) -> None:
        # the public main is never deleted: a remote without one is not the public repository
        R.git(self.origin, "branch", "-m", "main", "other")
        files = dict(published(), **{MS: json.dumps(milestones(1.0))})
        refused, _ = self.step(files)
        self.assertIn("has no main", refused or "")
        refused, out = self.step(files, first_publish=True)
        self.assertIsNone(refused)
        self.assertIn(f"{MS}: never published, no baseline", out)

    def test_an_unreadable_published_commit_refuses(self) -> None:
        # never read as "no such file", which would mean no baseline
        with self.assertRaisesRegex(R.Refused, "cannot read"):
            R.texts_at(self.public, "1" * 40, (MS,))
        self.assertEqual(R.texts_at(self.public, "HEAD", ("no/such.json",)), {"no/such.json": None})
        with self.assertRaisesRegex(R.Refused, "is not a file"):
            R.texts_at(self.public, "HEAD", ("docs",))


def fake_reuse(root: Path, body: str) -> Path:
    """A tree whose tools/hstreuse.py is the given stand-in script (no game bytes, no real check)."""
    (root / "tools").mkdir(parents=True, exist_ok=True)
    (root / "tools" / "hstreuse.py").write_text("import sys\n" + body, encoding="utf-8")
    return root


class ReuseGateTests(unittest.TestCase):
    """The publish refuses unless `hstreuse.py check` is COMPLIANT (the 2026-11-07 publish shipped four newlib-derived
    sources without their licence annotation because the check was only printed)."""

    def gate(self, body: str) -> str | None:
        with tempfile.TemporaryDirectory() as d, contextlib.redirect_stdout(io.StringIO()):
            tree = fake_reuse(Path(d), body)
            try:
                R.reuse_check(tree, "the synthetic tree")
            except R.Refused as e:
                return str(e)
        return None

    def test_compliant_passes(self) -> None:
        self.assertIsNone(self.gate("print('tracked files: 3; covered: 3')\nprint('hstreuse check: COMPLIANT')\n"))

    def test_problems_refuse_with_their_lines(self) -> None:
        refused = self.gate("print('PROBLEM: src/a/sinf.c is newlib-derived but its effective annotation has no "
                            "newlib licence')\nprint('PROBLEM: the generated newlib block of REUSE.toml is stale')\n"
                            "print('hstreuse check: 2 problem(s)')\nsys.exit(1)\n")
        self.assertIsNotNone(refused)
        self.assertIn("not COMPLIANT in the synthetic tree", refused)
        self.assertIn("PROBLEM: src/a/sinf.c is newlib-derived but its effective annotation has no newlib licence",
                      refused)
        self.assertIn("PROBLEM: the generated newlib block of REUSE.toml is stale", refused)

    def test_fails_closed(self) -> None:
        cases = {"a problem with exit 0": "print('PROBLEM: x')\nprint('hstreuse check: COMPLIANT')\n",
                 "a non-zero exit": "print('hstreuse check: COMPLIANT')\nsys.exit(1)\n",
                 "no verdict": "print('tracked files: 0')\n",
                 "a crash": "raise RuntimeError('REUSE.toml unreadable')\n",
                 "a verdict that is only quoted": "print('expected hstreuse check: COMPLIANT, got 1 problem(s)')\n"}
        for name, body in cases.items():
            with self.subTest(name):
                self.assertIsNotNone(self.gate(body))
        self.assertIn("REUSE.toml unreadable", self.gate(cases["a crash"]))

    def run_main(self, refuse_in: str | None) -> tuple[int, list[str]]:
        """hstrelease.main() as a dry run with every step stubbed; the order in which the steps ran."""
        calls: list[str] = []

        def reuse(tree: Path, what: str) -> None:
            calls.append(f"reuse:{tree.name}")
            if tree.name == refuse_in:
                raise R.Refused("hstreuse.py check is not COMPLIANT")

        stubs = {"git": lambda cwd, *a, check=True: "public\n",
                 "public_worktree": lambda repo: Path("pub"),
                 "push_preparation": lambda repo, m, apply: calls.append("prep") or "0" * 40,
                 "clean_worktree": lambda repo, base, tmp, date: calls.append("clean") or Path("clean"),
                 "never_lower": lambda public, clean, date, first_publish: calls.append("guard"),
                 "sync": lambda public, clean, tmp, m, apply: calls.append("sync") or (Path("synced"), []),
                 "match": lambda tree, sources, parallel: calls.append("match"),
                 "push": lambda public: calls.append("push"),
                 "reuse_check": reuse}
        with contextlib.ExitStack() as stack:
            for name, stub in stubs.items():
                stack.enter_context(mock.patch.object(R, name, stub))
            stack.enter_context(mock.patch.object(sys, "argv", ["hstrelease.py"]))
            stack.enter_context(contextlib.redirect_stdout(io.StringIO()))
            stack.enter_context(contextlib.redirect_stderr(io.StringIO()))
            return R.main(), calls

    def test_main_checks_the_clean_and_the_synced_tree(self) -> None:
        self.assertEqual(self.run_main(None), (0, ["prep", "clean", "reuse:clean", "guard", "sync", "reuse:synced",
                                                   "match"]))

    def test_a_non_compliant_commit_is_never_synced(self) -> None:
        self.assertEqual(self.run_main("clean"), (1, ["prep", "clean", "reuse:clean"]))

    def test_a_non_compliant_public_tree_is_never_matched_or_pushed(self) -> None:
        self.assertEqual(self.run_main("synced"), (1, ["prep", "clean", "reuse:clean", "guard", "sync",
                                                       "reuse:synced"]))

class PushPreparationTests(unittest.TestCase):
    """A publish adds no source of its own, and the dry run names what --apply would do."""

    SCRIPT = R.ROOT / "tools" / "hstpushprep.sh"            # maintainer-only: not in the public tree

    def setUp(self) -> None:
        tmp = tempfile.TemporaryDirectory(ignore_cleanup_errors=True)
        self.addCleanup(tmp.cleanup)
        self.repo = Path(tmp.name) / "repo"
        (self.repo / "tools").mkdir(parents=True)
        (self.repo / "src" / "eboot").mkdir(parents=True)

    def prepare(self, *args: str) -> tuple[int, str]:
        """hstpushprep.sh in an empty tree, with a `python` that only writes down its arguments."""
        shutil.copyfile(self.SCRIPT, self.repo / "tools" / "hstpushprep.sh")
        fake = self.repo / "bin"
        fake.mkdir()
        (fake / "python").write_text('#!/bin/sh\necho "$@" >> "$CALLS"\n', encoding="utf-8", newline="\n")
        (fake / "python").chmod(0o755)
        calls = self.repo / "calls.txt"
        calls.touch()
        script = 'export PATH="$PWD/bin:$PATH" CALLS="$PWD/calls.txt"; exec bash tools/hstpushprep.sh "$@"'
        r = subprocess.run([R.bash(), "-c", script, "prep", *args], cwd=self.repo, capture_output=True, text=True,
                           timeout=120)
        return r.returncode, calls.read_text(encoding="utf-8")

    @unittest.skipUnless(SCRIPT.is_file(), "maintainer-only script")
    def test_clones_are_searched_only_on_request(self) -> None:
        code, calls = self.prepare()
        self.assertEqual(code, 0)
        self.assertIn("tools/hstorigin.py", calls)          # the script ran to its checks
        self.assertNotIn("hstclone.py", calls)

    @unittest.skipUnless(SCRIPT.is_file(), "maintainer-only script")
    def test_the_option_runs_the_four_clone_passes(self) -> None:
        self.assertEqual(self.prepare("--clones")[1].count("tools/hstclone.py"), 4)

    @unittest.skipUnless(SCRIPT.is_file(), "maintainer-only script")
    def test_an_unknown_argument_is_refused_before_anything_runs(self) -> None:
        self.assertEqual(self.prepare("--clone"), (2, ""))

    def test_a_publish_never_asks_for_the_clone_search(self) -> None:
        commands: list[list[str]] = []
        with (mock.patch.object(R, "run", lambda cmd, cwd: commands.append(cmd) or (0, "")),
              mock.patch.object(R, "git", lambda cwd, *a, check=True: "full\n"),
              mock.patch.object(R.subprocess, "run", lambda *a, **k: subprocess.CompletedProcess(a, 0)),
              contextlib.redirect_stdout(io.StringIO())):
            R.push_preparation(self.repo, "message", True)
        self.assertEqual([c[1:] for c in commands], [["tools/hstpushprep.sh"], ["tools/hstpushprep.sh", "stage"]])

    def test_the_dry_run_names_every_source_the_gate_would_get(self) -> None:
        (self.repo / "src" / "eboot" / "no_proof.c").write_text("int a;\n", encoding="utf-8")
        ledger = mock.Mock(by_source=lambda: {"src/eboot/proved.c": {}})
        (self.repo / "src" / "eboot" / "proved.c").write_text("int b;\n", encoding="utf-8")
        out = io.StringIO()
        with (mock.patch.object(R, "git", lambda cwd, *a, check=True:
                                " M src/eboot/changed.c\n" if a[0] == "status" else "full\n"),
              mock.patch.object(R.hstproof, "load_ledger", lambda *a, **k: ledger), contextlib.redirect_stdout(out)):
            R.push_preparation(self.repo, None, False)
        text = out.getvalue()
        self.assertIn("would send 2 new, changed or unproved source(s)", text)
        self.assertIn("\n  src/eboot/changed.c\n  src/eboot/no_proof.c\n", text)
        self.assertNotIn("src/eboot/proved.c", text)


def fig() -> dict:
    row = lambda f, m, b, mb: {"functions": f, "matched_functions": m, "code_bytes": b, "matched_code_bytes": mb}  # noqa: E731
    return {"modules": {"EBOOT.BIN": row(100, 10, 4000, 400), "hstp_trans_main.prx": row(50, 5, 1000, 50)},
            "total": dict(row(150, 15, 5000, 450), percent_code_bytes=9.0, publishable_functions=120,
                          publishable_code_bytes=3600, percent_publishable=12.5, clean_functions=12,
                          clean_code_bytes=300, percent_clean=6.0), "sources": 14, "near_misses": 3}


def ladder() -> dict:
    return P.tier_ladder(10000, 450, {"A": {"module": "A", "t2_source_bytes": {"src/a.c": 1234}}}, None)


def own() -> dict:
    """The figures of the game's own code (hstprogress.measure_own)."""
    row = lambda f, m, b, mb: {**dict.fromkeys(("functions", "once_functions"), f), "matched_functions": m,      # noqa: E731
                               "once_matched_functions": m, **dict.fromkeys(("code_bytes", "once_code_bytes"), b),
                               **dict.fromkeys(("matched_code_bytes", "once_matched_code_bytes"), mb),
                               "unpublished_functions": 0, "unpublished_code_bytes": 0}
    return {"module": "EBOOT.BIN", "changed_sources": 0, "game": row(60, 8, 2000, 350), "with_helpers": row(62, 9, 2100, 360),
            "program": row(80, 11, 4000, 500),
            "unknown": {P.HELPERS: row(2, 1, 100, 10), "3D library": row(9, 0, 900, 0)}}


KINDS = {"licences": ["CC0-1.0", "MIT"], "sources": 14, "kinds": {"clone": 6, "generated": 3, "corrected": 1, "hand": 2, "template": 1, "library": 1},
         "classes": {"game": 12, "newlib": 2}, "newlib_clones": 1,
         "profiles": {"mwcc219": 11, "gcc171-O2": 2, "gcc171-O0": 1}}

DOCS = {
    "README.md": "# T\n\n<!-- hstprogress:begin readme-glance -->\n\nold\n\n<!-- hstprogress:end -->\n\n"
                 "<!-- hstprogress:begin readme-own -->\n\nold\n\n<!-- hstprogress:end -->\n\n"
                 "<!-- hstprogress:begin readme-progress -->\n\nold\n\n| a |\n|---|\n| 1 |\n\n"
                 "<!-- hstprogress:end -->\n\nAfter.\n\n<!-- hstprogress:begin readme-badge -->\nold\n<!-- hstprogress:end -->\n",
    "docs/COMPLETION.md": "| Tier | when | Measured <!-- hstprogress:begin completion-date -->1999-01-01"
                          "<!-- hstprogress:end --> (public) |\n| --- | --- | --- |\n"
                          "| T1 | x | <!-- hstprogress:begin completion-t1 -->1% (1 B<!-- hstprogress:end -->; code) |\n"
                          "| T2 | x | <!-- hstprogress:begin completion-t2 -->2% (2 B<!-- hstprogress:end -->; all) |\n"
                          "| T3 | x | <!-- hstprogress:begin completion-t3 -->3% (3 B<!-- hstprogress:end -->; s) |\n"
                          "| T4 | x | <!-- hstprogress:begin completion-t4 -->0%<!-- hstprogress:end --> |\n\n"
                          "Clean: <!-- hstprogress:begin completion-clean -->0% (0 of 0 B<!-- hstprogress:end -->).\n",
    "docs/GUIDE.md": "- First item.\n  <!-- hstprogress:begin guide-source-kinds -->\n- old one\n- old two\n"
                     "  <!-- hstprogress:end -->\n- Last item.\n- `cc=` item.\n"
                     "  <!-- hstprogress:begin guide-profiles -->\n  old\n  <!-- hstprogress:end -->\n- After.\n",
    "docs/PROGRESS.md": "# P\n\n<!-- hstprogress:begin progress-figures -->\n\nold\n\n<!-- hstprogress:end -->\n\n"
                        "## Next\n\n<!-- hstprogress:begin progress-corrections -->\n\nold\n\n"
                        "<!-- hstprogress:end -->\n"}


class BlockTests(unittest.TestCase):
    def render(self, date: str = "2000-02-03") -> dict[str, str]:
        return P.render_blocks(fig(), ladder(), KINDS, date, own=own())

    def test_render_matches_the_published_formats(self) -> None:
        b = self.render()
        self.assertIn("**14 exact sources** (15 functions) and 3 near misses, measured 2000-02-03", b["readme-progress"])
        self.assertIn("| `EBOOT.BIN` | 10 / 100 | 400 / 4,000 | 10.000 % |", b["readme-progress"])
        self.assertIn("| `hstp_trans_main.prx` (Sharing Version) | 5 / 50 | 50 / 1,000 | 5.000 % |", b["readme-progress"])
        self.assertTrue(b["readme-progress"].endswith("| **Both** | 15 / 150 | 450 / 5,000 | 9.000 % |"))
        self.assertEqual((b["completion-date"], b["completion-t1"], b["completion-t2"], b["completion-t4"]),
                         ("2000-02-03", "4.500% (450 B", "12.340% (1,234 B", "0.000% (0 B)"))
        glance = b["readme-glance"]
        self.assertIn("| **Code matched** (T1) | **9.0%** | 450 of the 5,000 code bytes", glance)
        self.assertIn("| **Functions matched** (T1) | **10.0%** | 15 of the 150 functions of the same two files. |",
                      glance)
        self.assertEqual(b["completion-clean"], "6.000% (300 of 5,000 B")
        self.assertNotIn("Publishable", glance)          # not comparable: docs/PROGRESS.md shows it, labelled
        self.assertIn("| **Built from source** (T2) | **12.3%** |", glance)
        self.assertTrue(glance.endswith("That figure is 0.0%. Measured 2000-02-03 from the maintainer's private ledger of accepted proofs by "
                                       "`tools/hstprogress.py`, which needs that ledger."))
        built = P.tier_ladder(10000, 450, {"A": {"module": "A", "t2_source_bytes": {"src/a.c": 1234},
                                                 "built": "2000-01-31"}}, None)
        dated = P.render_blocks(fig(), built, KINDS, "2000-02-03")["readme-glance"]
        self.assertTrue(dated.endswith("Measured 2000-02-03 from the maintainer's private ledger of accepted proofs by `tools/hstprogress.py`, which "
                                       "needs that ledger; built from source by "
                                       "the whole-module build of 2000-01-31."))
        self.assertEqual(P.DATE.search(dated).group(0), "2000-02-03")     # --check-readme reads the first date
        guide = b["guide-source-kinds"]
        self.assertTrue(guide.startswith("- Of the 14 sources (measured 2000-02-03), 6 are address-substituted"))
        self.assertIn("(1 more are clones of them", guide.replace("\n  ", " "))
        self.assertIn("- 2 of the sources are newlib library functions", guide)
        self.assertIn("all others are game code", guide.replace("\n  ", " "))
        self.assertTrue(all(len(line) <= 118 for line in guide.splitlines()))
        self.assertEqual(b["guide-profiles"], "  Measured 2000-02-03, the public sources use `mwcc219` (11 sources), "
                                              "`gcc171-O2` (2 sources) and `gcc171-O0` (1\n  source).")
        figures = b["progress-figures"]
        self.assertTrue(figures.startswith("Measured 2000-02-03 from the public sources: 14 exact sources and 3 near"))
        self.assertIn("| Code matched, both game modules | 450 B (15 functions) | 5,000 B (150 functions) | 9.000% |",
                      figures)
        self.assertIn("| Clean code matched, both game modules (no fixed-offset casts, no MATCH-PENDING) | "
                      "300 B (12 functions) | 5,000 B (150 functions) | 6.000% |", figures)
        self.assertIn("| Code matched, publishable scope (known Sony SDK and SGX code left out of the total; not "
                      "comparable with other projects' figures) | 450 B (15 functions) | 3,600 B (120 functions) | "
                      "12.500% |", figures)
        self.assertIn("| `EBOOT.BIN` code | 400 B (10 functions) | 4,000 B (100 functions) | 10.000% |", figures)
        self.assertIn("| Tier 2: whole-module build | 1,234 B | the six modules in scope, 10,000 B | 12.340% |", figures)
        self.assertTrue(figures.endswith("| Tier 4: strict (reviewed) | 0 B | the six modules in scope, 10,000 B | 0.000% |"))

    def test_unexpected_classes_and_kinds_are_named_not_hidden(self) -> None:
        kinds = copy.deepcopy(KINDS)
        kinds["classes"]["mw-runtime"] = 1
        kinds["kinds"]["unknown"] = 2
        guide = P.render_blocks(fig(), ladder(), kinds, "2000-02-03")["guide-source-kinds"].replace("\n  ", " ")
        self.assertIn("12 are game code compiled with Metrowerks `mwccpsp`, and 1 are of origin class `mw-runtime`", guide)
        self.assertIn("and 2 have no known note kind", guide)

    def test_rewrite_keeps_the_layout_of_each_block(self) -> None:
        b = self.render()
        readme, missing = P.rewrite_blocks(DOCS["README.md"], b)
        self.assertEqual(missing, [n for n in b if n not in ("readme-badge", "readme-own", "readme-glance", "readme-progress")])
        self.assertTrue(readme.startswith("# T\n\n<!-- hstprogress:begin readme-glance -->\n\n| | Progress |"))
        self.assertIn("<!-- hstprogress:begin readme-progress -->\n\n**14 exact", readme)
        self.assertTrue(readme.endswith("](#hst-decomp)\n<!-- hstprogress:end -->\n"))
        self.assertIn("After.\n\n<!-- hstprogress:begin readme-badge -->\n[![Code matched: 9.0%, functions matched: 10.0%]"
                      "(docs/progress-badge.svg)](docs/PROGRESS.md)\n[![CodeQL on main](https://github.com/", readme)
        self.assertIn("9.000 % |\n\n<!-- hstprogress:end -->\n\nAfter.\n", readme)      # the table ends before the marker
        completion, _ = P.rewrite_blocks(DOCS["docs/COMPLETION.md"], b)
        self.assertIn("| T1 | x | <!-- hstprogress:begin completion-t1 -->4.500% (450 B<!-- hstprogress:end -->; code) |",
                      completion)
        self.assertIn("Measured <!-- hstprogress:begin completion-date -->2000-02-03<!-- hstprogress:end --> (public)",
                      completion)
        guide, _ = P.rewrite_blocks(DOCS["docs/GUIDE.md"], b)
        self.assertTrue(guide.startswith("- First item.\n  <!-- hstprogress:begin guide-source-kinds -->\n- Of the 14"))
        self.assertIn("`mwccpsp`.\n  <!-- hstprogress:end -->\n- Last item.\n", guide)          # one list, no gap
        self.assertTrue(guide.endswith("<!-- hstprogress:begin guide-profiles -->\n  Measured 2000-02-03"
                                       ", the public sources use `mwcc219` (11 sources), `gcc171-O2` (2 sources) and "
                                       "`gcc171-O0` (1\n  source).\n  <!-- hstprogress:end -->\n- After.\n"))
        progress, _ = P.rewrite_blocks(DOCS["docs/PROGRESS.md"], b)
        self.assertIn("<!-- hstprogress:begin progress-figures -->\n\nMeasured 2000-02-03", progress)
        self.assertIn("0.000% |\n\n<!-- hstprogress:end -->\n\n## Next\n", progress)       # the table ends before the marker
        again, _ = P.rewrite_blocks(guide, b)
        self.assertEqual(again, guide)                                                      # idempotent
        self.assertEqual(P.blocks_in(guide)["guide-source-kinds"], b["guide-source-kinds"])
        self.assertEqual(P.blocks_in(readme)["readme-progress"], b["readme-progress"])

    def test_the_progress_page_lists_every_recorded_correction(self) -> None:
        self.assertEqual(self.render()["progress-corrections"], "No correction has been recorded.")
        fixes = [entry((MS, "all-code.progress", 42.95304199322121, 41.9), pr=92,
                       reason="Measurement corrected: the all-code milestone left all Sony-module bytes out of its "
                              "denominator."),
                 entry((OBJ, "matched_code", 2385864, None), (OBJ, "A.BIN.fuzzy_match_percent", 10.0, 9.5), pr=95)]
        text = P.render_blocks(fig(), ladder(), KINDS, "2000-02-03", fixes)["progress-corrections"]
        self.assertTrue(all(len(line) <= 118 for line in text.splitlines()), text)
        items = text.replace("\n  ", " ").split("\n")
        self.assertEqual(items, [
            "- [#92](https://github.com/Jstar269/hst-decomp/pull/92), approved by the maintainer on 2000-01-02: "
            "Measurement corrected: the all-code milestone left all Sony-module bytes out of its denominator. Lowered: "
            "`docs/milestones.json` `all-code.progress` from 42.953 to 41.9.",
            "- [#95](https://github.com/Jstar269/hst-decomp/pull/95), approved by the maintainer on 2000-01-02: "
            "measurement corrected: the denominator left out bytes the definition counts. Lowered: "
            "`docs/objdiff-report.json` `matched_code` from 2,385,864 to no value; `docs/objdiff-report.json` "
            "`A.BIN.fuzzy_match_percent` from 10 to 9.5."])

    def test_a_public_pull_request_is_linked_and_a_maintainers_one_never(self) -> None:
        # `pr` alone was ambiguous: a correction approved on a maintainers' pull request must not credit the public
        # pull request with the same number (second review of #1, finding 1)
        public = entry((MS, "a.progress", 2.0, 1.0), pr=92)
        private = entry((MS, "b.progress", 2.0, 1.0), pr=5, repository="maintainers")
        items = P.render_corrections([public, private]).replace("\n  ", " ").split("\n")
        self.assertTrue(items[0].startswith("- [#92](https://github.com/Jstar269/hst-decomp/pull/92), approved by "),
                        items[0])
        self.assertTrue(items[1].startswith("- Pull request 5 of the maintainers' repository (not public), approved "
                                            "by the maintainer on 2000-01-02: "), items[1])
        for text in ("](", "http", "github", "#5", "/pull/"):
            self.assertNotIn(text, items[1])
        self.assertEqual(R.parse_corrections(corrections(public, private)), [public, private])

    def test_a_small_drop_never_reads_as_two_equal_values(self) -> None:
        # 6 significant digits unless the two values would print the same; then as many as tell them apart
        text = P.render_corrections([entry((MS, "all-code.progress", 26.16012, 26.16009)),
                                     entry((OBJ, "matched_code", 400, 399.9999999), (OBJ, "x", 2.5, None), pr=8)])
        text = text.replace("\n  ", " ")
        self.assertIn("`all-code.progress` from 26.16012 to 26.16009.", text)
        self.assertIn("`matched_code` from 400 to 399.9999999;", text)
        self.assertIn("`x` from 2.5 to no value.", text)

    def test_the_corrections_block_is_written_and_checked_from_the_record(self) -> None:
        fixes = [entry((MS, "all-code.progress", 42.9, 41.9), pr=92)]
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for rel, text in DOCS.items():
                (root / rel).parent.mkdir(parents=True, exist_ok=True)
                (root / rel).write_text(text, encoding="utf-8")
            self.assertEqual(P.corrections(root), [])                              # no record: nothing to list
            (root / FIX).parent.mkdir(parents=True, exist_ok=True)
            (root / FIX).write_text(corrections(*fixes), encoding="utf-8")
            self.assertEqual(P.corrections(root), fixes)
            P.write_blocks(P.render_blocks(fig(), ladder(), KINDS, "2000-02-03", P.corrections(root), own()), root)
            page = (root / "docs/PROGRESS.md").read_text(encoding="utf-8")
            self.assertIn("<!-- hstprogress:begin progress-corrections -->\n\n- [#92](https://github.com/Jstar269/"
                          "hst-decomp/pull/92), approved by", page)
            self.assertTrue(page.endswith("from 42.9 to 41.9.\n\n<!-- hstprogress:end -->\n"), page)
            self.assertEqual(P.compare_blocks(lambda d: P.render_blocks(fig(), ladder(), KINDS, d, fixes, own()), root), [])
            self.assertEqual(P.compare_blocks(lambda d: P.render_blocks(fig(), ladder(), KINDS, d, own=own()), root),
                             ["docs/PROGRESS.md: block progress-corrections differs from the figures measured now"])
            (root / FIX).write_text(corrections(dict(fixes[0], approved_by="")), encoding="utf-8")
            with self.assertRaises(SystemExit) as stop:
                P.corrections(root)
            self.assertIn("approved_by", str(stop.exception))

    def test_text_outside_blocks_and_unknown_blocks_are_untouched(self) -> None:
        text = "a <!-- hstprogress:begin other -->keep<!-- hstprogress:end --> b"
        self.assertEqual(P.rewrite_blocks(text, self.render())[0], text)

    def test_write_then_check_every_block(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for rel, text in DOCS.items():
                (root / rel).parent.mkdir(parents=True, exist_ok=True)
                (root / rel).write_text(text, encoding="utf-8")
            render = lambda d: P.render_blocks(fig(), ladder(), KINDS, d, own=own())          # noqa: E731
            self.assertEqual(len(P.compare_blocks(render, root)), 13)   # every block but the date, which is checked as itself
            self.assertEqual(sorted(P.write_blocks(render("2000-02-03"), root)),
                             ["README.md", "docs/COMPLETION.md", "docs/GUIDE.md", "docs/PROGRESS.md"])
            self.assertEqual(P.compare_blocks(render, root), [])
            self.assertEqual(P.write_blocks(render("2000-02-03"), root), [])     # nothing left to rewrite
            # a later day is not a difference by itself (each block is checked with the date it shows) ...
            self.assertEqual(P.compare_blocks(lambda d: P.render_blocks(fig(), ladder(), KINDS, d, own=own()), root), [])
            # ... but a changed figure is, and a removed block is reported by name
            more = copy.deepcopy(KINDS)
            more["kinds"]["hand"] += 1
            diffs = P.compare_blocks(lambda d: P.render_blocks(fig(), ladder(), more, d, own=own()), root)
            self.assertEqual(diffs, ["docs/GUIDE.md: block guide-source-kinds differs from the figures measured now"])
            (root / "docs/GUIDE.md").write_text("- no block\n", encoding="utf-8")
            self.assertEqual(P.compare_blocks(render, root), ["docs/GUIDE.md: no hstprogress block guide-source-kinds",
                                                          "docs/GUIDE.md: no hstprogress block guide-profiles"])
            with self.assertRaises(SystemExit):
                P.write_blocks(render("2000-02-03"), root)


class ProgressMainTests(unittest.TestCase):
    """Release step 2 runs `hstprogress.py --write` and `--check-readme`: both render the corrections block from the
    record (finding 2 of the PR #1 review: with the record ignored, the block said "No correction has been recorded."
    beside the lower figure)."""

    FIXES = [entry((MS, "all-code.progress", 42.9, 41.9), pr=92)]
    own = own()

    def blocks(self, *argv: str) -> dict[str, dict[str, str]]:
        """{"check": the blocks --check-readme compares, "write": the blocks --write writes} of one hstprogress.main()
        run, every measurement and output stubbed with the synthetic figures above."""
        import hstreport
        import hstviz
        seen: dict[str, dict[str, str]] = {}
        public6 = dict(fig(), source_rows={})
        steps = ladder()                        # before tier_ladder is stubbed: ladder() calls it

        def compare(render, root=None) -> list[str]:
            seen["check"] = render("2000-02-03")
            return []

        def write(blocks, root=None) -> list[str]:
            seen["write"] = blocks
            return []

        stubs = [(P, "ledger", lambda: {"modules": [{"name": "EBOOT.BIN"}]}),
                 (P.hstorigin, "classify", lambda root: ({}, [])),
                 (P, "measure", lambda *a, **k: public6),
                 (P, "measure_own", lambda classes: self.own),
                 (P, "scope", lambda led=None: {"scope_bytes": 10000}),
                 (P, "build_reports", lambda *a, **k: {}),
                 (P, "tier_ladder", lambda *a, **k: steps),
                 (P, "print_figures", lambda *a: None),
                 (P, "source_kinds", lambda classes, root=None: KINDS),
                 (P, "corrections", lambda root=None: self.FIXES),
                 (P, "compare_readme", lambda f: []),
                 (P, "compare_blocks", compare),
                 (P, "write_blocks", write),
                 (P, "compare_badges", lambda f, n: []),
                 (P, "write_badges", lambda f, n: [P.BADGE_FILE]),
                 (P, "csv_rows", lambda: []),
                 (P, "today_row", lambda *a: {}),
                 (P, "write_csv", lambda rows: None),
                 (P, "JSON_PATH", mock.Mock()),
                 (P, "badge", lambda lad: {}),
                 (hstviz, "write", lambda: []),
                 (hstreport, "inputs_from", lambda *a: ()),
                 (hstreport, "differences", lambda *a: []),
                 (hstreport, "write", lambda *a: P.ROOT / OBJ)]
        with contextlib.ExitStack() as stack:
            for owner, name, stub in stubs:
                stack.enter_context(mock.patch.object(owner, name, stub))
            stack.enter_context(mock.patch.object(sys, "argv", ["hstprogress.py", *argv]))
            stack.enter_context(contextlib.redirect_stdout(io.StringIO()))
            self.assertEqual(P.main(), 0)
        return seen

    def test_write_and_check_render_the_record(self) -> None:
        want = P.render_corrections(self.FIXES)
        self.assertTrue(want.startswith("- [#92]"), want)
        self.assertEqual(self.blocks("--check-readme")["check"]["progress-corrections"], want)
        self.assertEqual(self.blocks("--write", "--date", "2000-02-03")["write"]["progress-corrections"], want)

    def test_write_and_check_render_the_games_own_code(self) -> None:
        want = P.render_own(own(), None)
        self.assertIn("**The game's own code: 17.5% matched** (8 of 60 functions)", want)
        self.assertEqual(self.blocks("--check-readme")["check"]["readme-own"], want)
        self.assertEqual(self.blocks("--write", "--date", "2000-02-03")["write"]["readme-own"], want)

    def test_without_the_accepted_ledger_write_refuses_and_the_check_leaves_the_block_out(self) -> None:
        self.own = None
        self.assertIsNone(self.blocks("--check-readme")["check"]["readme-own"])
        with self.assertRaises(SystemExit) as stop:
            self.blocks("--write")
        self.assertIn("needs the accepted ledger", str(stop.exception))


class CleanWorktreeTests(unittest.TestCase):
    """Step 2 rewrites the figures and generated blocks (--write) and then checks them (--check-readme); a difference
    refuses before step 3."""

    def run_step(self, failing: str | None = None) -> tuple[list[list[str]], str | None]:
        calls: list[list[str]] = []

        def run(cmd: list[str], cwd: Path) -> tuple[int, str]:
            calls.append(cmd[1:])
            return (1 if failing in cmd else 0), ""

        with tempfile.TemporaryDirectory() as d:
            repo = Path(d) / "repo"
            for rel in ("hst-config.json", "try/build/eboot-report.json", "try/port-report.json",
                        "try/port-private-report.json"):
                (repo / rel).parent.mkdir(parents=True, exist_ok=True)
                (repo / rel).write_text("{}\n", encoding="utf-8")
            with mock.patch.object(R, "git", lambda *a, **k: ""), mock.patch.object(R, "run", run), \
                    contextlib.redirect_stdout(io.StringIO()):
                try:
                    R.clean_worktree(repo, "0" * 40, Path(d) / "tmp", "2000-02-03")
                except R.Refused as e:
                    return calls, str(e)
        return calls, None

    def test_the_figures_are_written_then_checked(self) -> None:
        write = ["tools/hstprogress.py", "--write", "--date", "2000-02-03"]
        check = ["tools/hstprogress.py", "--check-readme"]
        self.assertEqual(self.run_step(), ([write, check], None))
        calls, refused = self.run_step("--check-readme")
        self.assertEqual(calls, [write, check])
        self.assertIn("--check-readme found a difference", refused or "")
        self.assertEqual(self.run_step("--write")[0], [write])


FAKE_SYNC = """import shutil, subprocess, sys
from pathlib import Path
wt = Path(sys.argv[sys.argv.index("--worktree") + 1])
msg = sys.argv[sys.argv.index("-m") + 1]
export = Path(__file__).resolve().parents[1] / "export"
for f in export.rglob("*"):
    if f.is_file():
        (wt / f.relative_to(export)).parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(f, wt / f.relative_to(export))
subprocess.run(["git", "add", "-A"], cwd=wt, check=True)
if subprocess.run(["git", "diff", "--cached", "--quiet"], cwd=wt).returncode:
    subprocess.run(["git", "commit", "-q", "-m", msg], cwd=wt, check=True)
"""


class SyncSourceTests(unittest.TestCase):
    """Step 4 matches every public source that the remote's main does not have yet, not only the ones this run's sync
    added: a run that refused after its sync left that commit on the public branch, unpushed and unmatched."""

    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        base = Path(self.tmp.name)
        self.origin, self.public, self.clean = base / "origin.git", base / "repo" / "public", base / "repo" / "clean"
        self.work = base / "work"                       # the run's temporary directory (tmp in hstrelease.main)
        self.work.mkdir()
        self.git(base, "init", "-q", "--bare", str(self.origin))
        self.git(base, "init", "-q", "-b", "public", str(self.public))
        for key, value in (("user.name", "Test"), ("user.email", "test@example.invalid"), ("commit.gpgsign", "false")):
            self.git(self.public, "config", key, value)
        (self.public / "README.md").write_text("x\n", encoding="utf-8")
        self.git(self.public, "add", "-A")
        self.git(self.public, "commit", "-q", "-m", "first")
        self.git(self.public, "remote", "add", "origin", str(self.origin))
        self.git(self.public, "push", "-q", "origin", "public:main")
        (self.clean / "tools").mkdir(parents=True)
        (self.clean / "tools" / "hstpublic.py").write_text(FAKE_SYNC, encoding="utf-8")

    @staticmethod
    def git(cwd: Path, *args: str) -> str:
        return R.git(cwd, *args)

    def export(self, rel: str, text: str) -> None:
        path = self.clean / "export" / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")

    def sources(self) -> list[str]:
        with contextlib.redirect_stdout(io.StringIO()):
            return R.sync(self.public, self.clean, self.work, "msg", True)[1]

    def test_sources_a_refused_run_left_unpushed_are_matched_again(self) -> None:
        self.export("src/eboot/a.c", "int a;\n")
        self.assertEqual(self.sources(), ["src/eboot/a.c"])
        # step 4 refused (a source was not EXACT): nothing was pushed, and the public branch keeps the sync's commit
        self.export("docs/x.md", "y\n")
        self.assertEqual(self.sources(), ["src/eboot/a.c"])
        self.assertEqual(self.sources(), ["src/eboot/a.c"])            # a run that syncs nothing new
        self.git(self.public, "push", "-q", "origin", "public:main")
        self.export("src/eboot/b.c", "int b;\n")
        self.assertEqual(self.sources(), ["src/eboot/b.c"])            # pushed sources are not matched again

    def test_the_dry_run_matches_unpushed_sources_too(self) -> None:
        self.export("src/eboot/a.c", "int a;\n")
        self.assertEqual(self.sources(), ["src/eboot/a.c"])          # an --apply whose step 4 refused
        (self.clean / "hst-config.json").write_text("{}\n", encoding="utf-8")
        fake = mock.Mock(mirror=lambda out, tree: None, check_tree=lambda tree, commit: 0)
        with mock.patch.dict(sys.modules, {"hstpublic": fake}), mock.patch.object(R, "run", return_value=(0, "")), \
                mock.patch.object(sys, "path", list(sys.path)), contextlib.redirect_stdout(io.StringIO()):
            tree, sources = R.sync(self.public, self.clean, self.work, None, False)
        self.git(self.public, "worktree", "remove", "--force", str(tree))
        self.assertEqual(sources, ["src/eboot/a.c"])

    def test_without_a_remote_main_the_sync_base_is_used(self) -> None:
        self.git(self.public, "update-ref", "-d", "refs/remotes/origin/main")
        self.export("src/eboot/a.c", "int a;\n")
        self.assertEqual(self.sources(), ["src/eboot/a.c"])
        self.assertEqual(self.sources(), [])


class RegeneratedFiguresTests(unittest.TestCase):
    """#123: step 2 rewrites the figure files in the clean worktree, and hstpublic.py sync refuses a tree with
    uncommitted changes to tracked files, so a release whose figures changed stopped at the sync."""

    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        base = Path(self.tmp.name)
        self.repo, self.clean = base / "repo", base / "clean"
        R.git(base, "init", "-q", "-b", "full", str(self.repo))
        for key, value in (("user.name", "Test"), ("user.email", "test@example.invalid"), ("commit.gpgsign", "false")):
            R.git(self.repo, "config", key, value)
        for rel in ("progress.json", "docs/milestones.json", "README.md", "tools/x.py"):
            (self.repo / rel).parent.mkdir(parents=True, exist_ok=True)
            (self.repo / rel).write_text("old\n", encoding="utf-8")
        R.git(self.repo, "add", "-A")
        R.git(self.repo, "commit", "-q", "-m", "base")
        R.git(self.repo, "worktree", "add", "-q", "--detach", str(self.clean), "HEAD")
        self.addCleanup(R.git, self.repo, "worktree", "remove", "--force", str(self.clean))

    def write(self, rel: str) -> None:
        (self.clean / rel).write_text("new\n", encoding="utf-8")

    def sync_refusal(self) -> str:
        """The message hstpublic.sync stops with on the clean worktree; past its dirty-tree check it stops at once on
        a public worktree that does not exist."""
        import hstpublic
        with mock.patch.object(hstpublic, "ROOT", self.clean), self.assertRaises(SystemExit) as stop:
            hstpublic.sync(Path(self.tmp.name) / "no-public", "msg")
        return str(stop.exception)

    def test_a_release_whose_figures_changed_reaches_the_sync(self) -> None:
        for rel in ("progress.json", "docs/milestones.json", "README.md"):     # what hstprogress.py --write rewrites
            self.write(rel)
        self.assertIn("refusing to sync", self.sync_refusal())                # #123 without the commit
        with contextlib.redirect_stdout(io.StringIO()):
            paths = R.commit_regenerated(self.clean)
        self.assertEqual(sorted(paths), ["README.md", "docs/milestones.json", "progress.json"])
        self.assertIn("is not a git worktree", self.sync_refusal())           # past the dirty-tree check
        self.assertEqual((self.clean / "progress.json").read_text(encoding="utf-8"), "new\n")
        self.assertEqual((self.repo / "progress.json").read_text(encoding="utf-8"), "old\n")   # full is untouched

    def test_any_other_modified_tracked_file_is_still_refused(self) -> None:
        self.write("progress.json")
        self.write("tools/x.py")
        with self.assertRaises(R.Refused) as refused:
            R.commit_regenerated(self.clean)
        self.assertIn("tools/x.py", str(refused.exception))
        self.assertIn("refusing to sync", self.sync_refusal())                # nothing was committed
        self.assertNotEqual(R.git(self.clean, "status", "--porcelain", "--untracked-files=no").strip(), "")

    def test_nothing_changed_commits_nothing(self) -> None:
        head = R.git(self.clean, "rev-parse", "HEAD")
        self.assertEqual(R.commit_regenerated(self.clean), [])
        self.assertEqual(R.git(self.clean, "rev-parse", "HEAD"), head)


if __name__ == "__main__":
    unittest.main()
