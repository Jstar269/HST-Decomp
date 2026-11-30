#!/usr/bin/env python3
"""Synthetic tests for the publish tool's never-lower guard, its recorded corrections and licence-compliance gate
(hstrelease.py) and the generated figure blocks (hstprogress.py). No game bytes: every figure and document here is
made up."""
from __future__ import annotations

import contextlib
import copy
import io
import json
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


def all_code(progress: float, t1: float = 17.1) -> dict[str, str]:
    """published() with an all-code milestone at `progress` and the tier-1 badge at `t1`."""
    doc = milestones()
    doc["milestones"].append({"id": "all-code", "title": "All code", "progress": progress, "detail": "x",
                              "reached": None, "regressed": False})
    return dict(published(), **{"progress.json": badge(0.0, t1), "docs/milestones.json": json.dumps(doc)})


ALL_CODE = "docs/milestones.json:all-code.progress"


def correction(*lower: str, pr: str = "92", reason: str = "Sony-module bytes enter the denominator") -> R.Correction:
    return R.parse_correction(pr, reason, list(lower))


class CorrectionTests(unittest.TestCase):
    """A recorded correction (#92: the all-code milestone was published too high, 42.25% corrected to 41.36%) lowers
    exactly the figures it names, for one publish, and is recorded; the default still refuses every drop."""

    def test_the_default_still_refuses_a_lower_figure(self) -> None:
        drops = R.guard(all_code(42.249397), all_code(41.355254))
        self.assertEqual(drops, ["docs/milestones.json all-code.progress: 42.2494 published, now 41.3553"])
        refused, corrected, lower = R.review(all_code(42.249397), all_code(41.355254))
        self.assertEqual((refused, corrected), (drops, []))
        self.assertEqual([d.figure for d in lower], [ALL_CODE])

    def test_a_named_figure_may_go_down(self) -> None:
        refused, corrected, _ = R.review(all_code(42.249397), all_code(41.355254), correction(ALL_CODE))
        self.assertEqual(refused, [])
        self.assertEqual([(d.figure, d.was, d.now) for d in corrected], [(ALL_CODE, 42.249397, 41.355254)])

    def test_every_other_drop_still_refuses(self) -> None:
        refused, corrected, _ = R.review(all_code(42.2, t1=17.1), all_code(41.3, t1=17.0), correction(ALL_CODE))
        self.assertEqual(refused, ["progress.json t1_percent: 17.1 published, now 17"])
        self.assertEqual([d.figure for d in corrected], [ALL_CODE])

    def test_a_named_figure_that_does_not_go_down_refuses(self) -> None:
        # a correction left on the command line cannot be reused once the lower figure is published
        for cand in (all_code(41.3), all_code(42.0)):
            with self.subTest(cand=json.loads(cand["docs/milestones.json"])["milestones"][-1]["progress"]):
                refused, corrected, _ = R.review(all_code(41.3), cand, correction(ALL_CODE))
                self.assertEqual(corrected, [])
                self.assertEqual(len(refused), 1)
                self.assertIn(f"--lower {ALL_CODE}", refused[0])
        refused, _, _ = R.review(all_code(42.2), all_code(41.3), correction(ALL_CODE, "progress.json:t1_percent"))
        self.assertEqual(len(refused), 1)
        self.assertIn("--lower progress.json:t1_percent", refused[0])

    def test_null_missing_and_moved_functions_are_never_corrected(self) -> None:
        doc = json.loads(all_code(42.2)["docs/milestones.json"])
        doc["milestones"][-1]["progress"] = None
        refused, corrected, _ = R.review(all_code(42.2), dict(all_code(42.2), **{
            "docs/milestones.json": json.dumps(doc)}), correction(ALL_CODE))
        self.assertIn("docs/milestones.json all-code.progress: 42.2 published, now null", refused)
        self.assertEqual(corrected, [])
        del doc["milestones"][-1]
        refused, _, _ = R.review(all_code(42.2), dict(all_code(42.2), **{"docs/milestones.json": json.dumps(doc)}),
                                 correction(ALL_CODE))
        self.assertIn("docs/milestones.json all-code.progress: 42.2 published, now missing", refused)
        old, new = structural()
        report_doc = json.loads(new["docs/objdiff-report.json"])
        del unit(report_doc, "src/m/f_10.c")["functions"][0]
        refused, _, _ = R.review(old, dict(new, **{"docs/objdiff-report.json": json.dumps(report_doc)}),
                                 correction("docs/objdiff-report.json:src/m/f_10.c.matched_code"))
        self.assertTrue(any("FUN_10" in d and "disappeared" in d for d in refused), refused)

    def test_the_command_line_must_name_the_pr_a_reason_and_the_figures(self) -> None:
        self.assertIsNone(R.parse_correction(None, None, None))
        c = R.parse_correction("#92", "  the all-code   denominator left out Sony-module bytes ", [ALL_CODE, ALL_CODE])
        self.assertEqual(c, R.Correction(92, "the all-code denominator left out Sony-module bytes", (ALL_CODE,)))
        bad = {"a reason without --correction": (None, "x", []),
               "a figure without --correction": (None, None, [ALL_CODE]),
               "no reason": ("92", None, [ALL_CODE]),
               "a blank reason": ("92", "  ", [ALL_CODE]),
               "a reason on two lines": ("92", "one\nCo-Authored-By: x", [ALL_CODE]),
               "no figure": ("92", "x", []),
               "a pull request that is not a number": ("main", "x", [ALL_CODE]),
               "pull request 0": ("0", "x", [ALL_CODE]),
               "an unknown figure file": ("92", "x", ["docs/other.json:all-code.progress"]),
               "no key": ("92", "x", ["progress.json"])}
        for name, argv in bad.items():
            with self.subTest(name), self.assertRaises(ValueError):
                R.parse_correction(*argv)

    def test_trailers_join_the_message_trailer_block(self) -> None:
        lines = ["Figure-Correction: #92", "Correction-Reason: x"]
        self.assertEqual(R.with_trailers("Publish HST #96", lines),
                         "Publish HST #96\n\nFigure-Correction: #92\nCorrection-Reason: x\n")
        self.assertEqual(R.with_trailers("Publish\n\nBody text.\n\nCo-Authored-By: A <a@example.invalid>\n", lines),
                         "Publish\n\nBody text.\n\nCo-Authored-By: A <a@example.invalid>\n"
                         "Figure-Correction: #92\nCorrection-Reason: x\n")
        self.assertEqual(R.with_trailers("Publish\n\nBody: one\nnot a trailer\n", lines),
                         "Publish\n\nBody: one\nnot a trailer\n\nFigure-Correction: #92\nCorrection-Reason: x\n")
        c = correction(ALL_CODE)
        _, corrected, _ = R.review(all_code(42.249397), all_code(41.355254), c)
        self.assertEqual(R.correction_trailers(c, corrected), [
            "Figure-Correction: #92", "Correction-Reason: Sony-module bytes enter the denominator",
            f"Lowered-Figure: {ALL_CODE} 42.249397 -> 41.355254"])
        self.assertTrue(all(R.TRAILER.match(ln) for ln in R.correction_trailers(c, corrected)))

    def run_main(self, argv: list[str], lowers: bool) -> tuple[int, dict[str, object], str]:
        """hstrelease.main() as an --apply with every step stubbed; the message each committing step received."""
        seen: dict[str, object] = {}

        def guard(public: Path, clean: Path, corr: R.Correction | None = None) -> list[R.Drop]:
            """Step 3 on synthetic figures: the all-code milestone goes from 42.249397 to 41.355254 when `lowers`."""
            seen["correction"] = corr
            refused, corrected, _ = R.review(all_code(42.249397), all_code(41.355254 if lowers else 42.249397), corr)
            if refused:
                raise R.Refused("\n".join(refused))
            return corrected

        stubs = {"git": lambda cwd, *a, check=True: "public\n",
                 "public_worktree": lambda repo: Path("pub"),
                 "push_preparation": lambda repo, m, apply: seen.__setitem__("full", m) or "0" * 40,
                 "clean_worktree": lambda repo, base, tmp, date: Path("clean"),
                 "reuse_check": lambda tree, what: None,
                 "never_lower": guard,
                 "commit_regenerated": lambda clean: ["docs/milestones.json"],
                 "sync": lambda public, clean, tmp, m, apply: seen.__setitem__("public", m) or (Path("synced"), []),
                 "match": lambda tree, sources, parallel: None,
                 "commit_figures": lambda repo, clean, base, date, m, paths: seen.__setitem__("figures", m)}
        err = io.StringIO()
        with contextlib.ExitStack() as stack:
            for name, stub in stubs.items():
                stack.enter_context(mock.patch.object(R, name, stub))
            stack.enter_context(mock.patch.object(sys, "argv", ["hstrelease.py", "--apply", "-m", "Publish", *argv]))
            stack.enter_context(contextlib.redirect_stdout(io.StringIO()))
            stack.enter_context(contextlib.redirect_stderr(err))
            try:
                rc = R.main()
            except SystemExit as e:
                rc = e.code
        return rc, seen, err.getvalue()

    def test_main_is_off_by_default(self) -> None:
        self.assertEqual(self.run_main([], lowers=False)[:2], (0, {"full": "Publish", "correction": None,
                                                                   "public": "Publish", "figures": "Publish"}))
        rc, seen, _ = self.run_main([], lowers=True)
        self.assertEqual(rc, 1)
        self.assertNotIn("public", seen)

    def test_main_records_the_correction_in_every_release_commit(self) -> None:
        rc, seen, err = self.run_main(["--correction", "92", "--reason", "Sony-module bytes enter the denominator",
                                       "--lower", ALL_CODE], lowers=True)
        self.assertEqual(rc, 0, err)
        self.assertEqual(seen["full"], "Publish\n\nFigure-Correction: #92\n"
                                       "Correction-Reason: Sony-module bytes enter the denominator\n")
        recorded = seen["full"] + f"Lowered-Figure: {ALL_CODE} 42.249397 -> 41.355254\n"
        self.assertEqual(seen["public"], recorded)
        self.assertEqual(seen["figures"], recorded)

    def test_main_refuses_an_incomplete_or_stale_correction(self) -> None:
        rc, seen, err = self.run_main(["--correction", "92", "--lower", ALL_CODE], lowers=True)
        self.assertEqual((rc, seen), (2, {}))
        self.assertIn("--reason", err)
        rc, seen, _ = self.run_main(["--correction", "92", "--reason", "x", "--lower", ALL_CODE], lowers=False)
        self.assertEqual(rc, 1)
        self.assertNotIn("public", seen)


class NeverLowerTests(unittest.TestCase):
    """Step 3 against a real public worktree: the refusal names the --lower arguments, and only a correction
    passes."""

    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        base = Path(self.tmp.name)
        self.public, self.clean = base / "public", base / "clean"
        R.git(base, "init", "-q", "-b", "public", str(self.public))
        for key, value in (("user.name", "Test"), ("user.email", "test@example.invalid"), ("commit.gpgsign", "false")):
            R.git(self.public, "config", key, value)
        for root, figs in ((self.public, all_code(42.249397)), (self.clean, all_code(41.355254))):
            for rel, text in figs.items():
                (root / rel).parent.mkdir(parents=True, exist_ok=True)
                (root / rel).write_text(text, encoding="utf-8")
        R.git(self.public, "add", "-A")
        R.git(self.public, "commit", "-q", "-m", "published")

    def test_refusal_then_correction(self) -> None:
        with contextlib.redirect_stdout(io.StringIO()), self.assertRaises(R.Refused) as refused:
            R.never_lower(self.public, self.clean)
        self.assertIn("all-code.progress: 42.2494 published, now 41.3553", str(refused.exception))
        self.assertIn(f"--correction PR --reason TEXT --lower {ALL_CODE}", str(refused.exception))
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            corrected = R.never_lower(self.public, self.clean, correction(ALL_CODE))
        self.assertEqual([d.figure for d in corrected], [ALL_CODE])
        self.assertIn("recorded correction #92 lowers 1 figure(s)", out.getvalue())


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
                 "never_lower": lambda public, clean, correction=None: calls.append("guard") or [],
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


def fig() -> dict:
    row = lambda f, m, b, mb: {"functions": f, "matched_functions": m, "code_bytes": b, "matched_code_bytes": mb}  # noqa: E731
    return {"modules": {"EBOOT.BIN": row(100, 10, 4000, 400), "hstp_trans_main.prx": row(50, 5, 1000, 50)},
            "total": dict(row(150, 15, 5000, 450), percent_code_bytes=9.0, publishable_functions=120,
                          publishable_code_bytes=3600, percent_publishable=12.5), "sources": 14, "near_misses": 3}


def ladder() -> dict:
    return P.tier_ladder(10000, 450, {"A": {"module": "A", "t2_source_bytes": {"src/a.c": 1234}}}, None)


KINDS = {"sources": 14, "kinds": {"clone": 6, "generated": 3, "corrected": 1, "hand": 2, "template": 1, "library": 1},
         "classes": {"game": 12, "newlib": 2}, "newlib_clones": 1,
         "profiles": {"mwcc219": 11, "gcc171-O2": 2, "gcc171-O0": 1}}

DOCS = {
    "README.md": "# T\n\n<!-- hstprogress:begin readme-glance -->\n\nold\n\n<!-- hstprogress:end -->\n\n"
                 "<!-- hstprogress:begin readme-progress -->\n\nold\n\n| a |\n|---|\n| 1 |\n\n"
                 "<!-- hstprogress:end -->\n\nAfter.\n",
    "docs/COMPLETION.md": "| Tier | when | Measured <!-- hstprogress:begin completion-date -->1999-01-01"
                          "<!-- hstprogress:end --> (public) |\n| --- | --- | --- |\n"
                          "| T1 | x | <!-- hstprogress:begin completion-t1 -->1% (1 B<!-- hstprogress:end -->; code) |\n"
                          "| T2 | x | <!-- hstprogress:begin completion-t2 -->2% (2 B<!-- hstprogress:end -->; all) |\n"
                          "| T3 | x | <!-- hstprogress:begin completion-t3 -->3% (3 B<!-- hstprogress:end -->; s) |\n"
                          "| T4 | x | <!-- hstprogress:begin completion-t4 -->0%<!-- hstprogress:end --> |\n",
    "docs/GUIDE.md": "- First item.\n  <!-- hstprogress:begin guide-source-kinds -->\n- old one\n- old two\n"
                     "  <!-- hstprogress:end -->\n- Last item.\n- `cc=` item.\n"
                     "  <!-- hstprogress:begin guide-profiles -->\n  old\n  <!-- hstprogress:end -->\n- After.\n",
    "docs/PROGRESS.md": "# P\n\n<!-- hstprogress:begin progress-figures -->\n\nold\n\n<!-- hstprogress:end -->\n\n"
                        "## Next\n"}


class BlockTests(unittest.TestCase):
    def render(self, date: str = "2000-02-03") -> dict[str, str]:
        return P.render_blocks(fig(), ladder(), KINDS, date)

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
        self.assertIn("| **Functions matched** (T1) | **10.0%** | 15 of the 150 game functions. |", glance)
        self.assertIn("| **Publishable code matched** (T1) | **12.5%** | 450 of the 3,600 code bytes", glance)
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
        self.assertIn("| Code matched, publishable scope (known Sony SDK and SGX code left out) | "
                      "450 B (15 functions) | 3,600 B (120 functions) | 12.500% |", figures)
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
        self.assertEqual(missing, [n for n in b if n not in ("readme-glance", "readme-progress")])
        self.assertTrue(readme.startswith("# T\n\n<!-- hstprogress:begin readme-glance -->\n\n| | Progress |"))
        self.assertIn("<!-- hstprogress:begin readme-progress -->\n\n**14 exact", readme)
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

    def test_text_outside_blocks_and_unknown_blocks_are_untouched(self) -> None:
        text = "a <!-- hstprogress:begin other -->keep<!-- hstprogress:end --> b"
        self.assertEqual(P.rewrite_blocks(text, self.render())[0], text)

    def test_write_then_check_every_block(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for rel, text in DOCS.items():
                (root / rel).parent.mkdir(parents=True, exist_ok=True)
                (root / rel).write_text(text, encoding="utf-8")
            render = lambda d: P.render_blocks(fig(), ladder(), KINDS, d)          # noqa: E731
            self.assertEqual(len(P.compare_blocks(render, root)), 9)    # every block but the date, which is checked as itself
            self.assertEqual(sorted(P.write_blocks(render("2000-02-03"), root)),
                             ["README.md", "docs/COMPLETION.md", "docs/GUIDE.md", "docs/PROGRESS.md"])
            self.assertEqual(P.compare_blocks(render, root), [])
            self.assertEqual(P.write_blocks(render("2000-02-03"), root), [])     # nothing left to rewrite
            # a later day is not a difference by itself (each block is checked with the date it shows) ...
            self.assertEqual(P.compare_blocks(lambda d: P.render_blocks(fig(), ladder(), KINDS, d), root), [])
            # ... but a changed figure is, and a removed block is reported by name
            more = copy.deepcopy(KINDS)
            more["kinds"]["hand"] += 1
            diffs = P.compare_blocks(lambda d: P.render_blocks(fig(), ladder(), more, d), root)
            self.assertEqual(diffs, ["docs/GUIDE.md: block guide-source-kinds differs from the figures measured now"])
            (root / "docs/GUIDE.md").write_text("- no block\n", encoding="utf-8")
            self.assertEqual(P.compare_blocks(render, root), ["docs/GUIDE.md: no hstprogress block guide-source-kinds",
                                                          "docs/GUIDE.md: no hstprogress block guide-profiles"])
            with self.assertRaises(SystemExit):
                P.write_blocks(render("2000-02-03"), root)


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
