#!/usr/bin/env python3
"""The single retry after a compiler crash in tools/hstpromote.py's verification run (game-free: the matcher and the
compiler are replaced by fakes; the OwnCompileShell cases run the real sh and xargs, and are skipped without WSL).

    python tools/test_hstpromote_crash.py
"""
from __future__ import annotations

import contextlib
import json
import os
import shutil
import sys
import tempfile
import time
import unittest
from pathlib import Path
from subprocess import CompletedProcess, run
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstpromote as Q  # noqa: E402
import hstproof as P  # noqa: E402

CRASH_LOG = ("terminate called after throwing an instance of 'std::filesystem::__cxx11::filesystem_error'\n"
             "  what():  filesystem error: directory iterator cannot advance: Out of memory\nAborted (core dumped)\n")


# stands in for the compiler: behaves by the source's name; keeps, next to itself, the number of its calls and the status
# files of the own compile as they were when it started
FAKE_WIBO = r"""#!/bin/sh
for a; do [ "$prev" = -o ] && obj=$a; prev=$a; done
kit=${0%/*}
cat "$kit"/../build/proof/*/own/*/compile.status > "$kit/seen-$prev"
{ pwd; ls; echo "$MWCIncludes"; [ -n "$MWCIncludes" ] && (cd "$MWCIncludes" && find . -type f | sort); } > "$kit/view-$prev"
n=$(cat "$kit/calls-$prev" 2>/dev/null || echo 0); echo $((n + 1)) > "$kit/calls-$prev"
crash() { echo "what():  filesystem error: directory iterator cannot advance: Out of memory" >&2; kill -ABRT $$; }
case $prev in
once.c) [ $n -lt 1 ] && crash ;;
twice.c) [ $n -lt 2 ] && crash ;;
left.c) printf o > "$obj"; crash ;;
left-once.c) [ $n -lt 1 ] && { printf o > "$obj"; crash; } ;;
left-other.c) [ $n -lt 1 ] && { printf o > "$obj"; crash; }; printf x > "$obj"; exit 0 ;;
exit1.c) printf o > "$obj"; exit 1 ;;
error.c) echo "Error: ';' expected"; exit 1 ;;
stop.c) exit 255 ;;
job.c) kill -KILL $PPID; exit 1 ;;
hang.c) sleep 40 ;;
touch.c) echo >> "$MWCIncludes/u.h" ;;
esac
printf o > "$obj"
"""


class Base(unittest.TestCase):
    def setUp(self) -> None:
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        (self.root / "src").mkdir()
        (self.root / "include" / "hst").mkdir(parents=True)
        (self.root / "include" / "hst" / "t.h").write_text("/* t */\n", encoding="utf-8", newline="\n")
        (self.root / "include" / "u.h").write_text("/* u */\n", encoding="utf-8", newline="\n")
        self.run_ = Q.Run(self.root, {"mwcc219": {"compiler": "mwcc", "build": "219", "flags": "-c", "lang_option": "-lang"},
                                      "gcc": {"compiler": "psp-gcc", "driver": "wibo", "flags": "-O2"}},
                          "a" * 64, {"target_digest": "b" * 64, "modules": []}, {}, 2, include=Q.M.include_hashes(self.root))
        self.calls: list[list[str]] = []
        self.roots: list[str] = []
        for p in (patch.object(Q, "say"), patch.object(Q, "WSL_RETRY_WAITS", (0, 0)), patch.object(Q.M, "native_dir", return_value="/n"),
                  patch.object(Q.M, "gcc_home", return_value="/g")):
            p.start()
            self.addCleanup(p.stop)

    def cand(self, name: str) -> SimpleNamespace:
        path = self.root / "src" / name
        path.write_text("int f;\n", encoding="utf-8")
        return SimpleNamespace(rel=f"src/{name}", path=path, sha=P.file_sha256(path),
                               header={"module": "EBOOT.BIN", "start": 0, "end": 8, "symbol": "f", "lang": "c99"})

    def proof(self, c: SimpleNamespace, own: Path) -> dict:
        """make_proof for a source the matcher found EXACT; the ELF comparison is not under test."""
        art = self.run_.build_dir(c)
        art.mkdir(parents=True, exist_ok=True)
        for n in ("obj.o", "linked.elf", "syms.ld"):
            (art / n).write_bytes(b"o")
        row = {"status": "EXACT", "module": "EBOOT.BIN", "start": Q.hx(0)}
        with patch.object(Q.P, "symbol_map", return_value={}), patch.object(Q.P, "include_closure", return_value={"headers": []}), \
                patch.object(Q.P, "deps_record", return_value={}), patch.object(Q.hstgate, "check_file", return_value=[]), \
                patch.object(self.run_, "compare", return_value=({}, [])):
            return self.run_.make_proof(c, row, own, {})


class CrashRetry(Base):
    def matcher(self, script: dict[str, list[tuple[str, bool]]]):
        """A fake hstmatch.py call: per source the (status, object written) of each successive call. "+crash" after the
        status: the compiler crashed after it wrote the object, and hstmatch.py went on with that object."""
        def fake(_step, cands, root, out, _log) -> int:
            self.calls.append([c.path.name for c in cands])
            self.roots.append(root.name)
            rows = []
            for c in cands:
                status, wrote = script[c.path.name].pop(0)
                d = root / c.header["module"] / Q.M.build_key(c.path)
                d.mkdir(parents=True)            # a directory of an earlier attempt is never used again
                if wrote:
                    (d / "obj.o").write_bytes(b"o")
                if status.endswith("+crash"):
                    status = status.removesuffix("+crash")
                    (d / "compile.log").write_text(CRASH_LOG, encoding="utf-8")
                rows.append({"source": c.rel, "module": c.header["module"], "start": Q.hx(0), "status": status,
                             "detail": CRASH_LOG if "CRASH" in status else ""})
            out.write_text(json.dumps(rows), encoding="utf-8")
            return 0
        return patch.object(self.run_, "run_hstmatch", side_effect=fake)

    def match(self, script: dict[str, list[tuple[str, bool]]]) -> dict[str, dict]:
        self.cands = [self.cand(n) for n in script]
        with self.matcher(script):
            return self.run_.run_matcher(self.cands)

    def refusal(self, c: SimpleNamespace, row: dict) -> str:
        with self.assertRaises(P.ProofError) as e:
            self.run_.make_proof(c, row, self.root / "no.o", {})
        return str(e.exception)

    def test_crash_then_exact_passes_and_is_recorded(self) -> None:
        rows = self.match({"a.c": [("EXACT", True)], "b.c": [("COMPILE_CRASHED", False), ("EXACT", True)]})
        self.assertEqual(self.calls, [["a.c", "b.c"], ["b.c"]])       # only the crashed source is compiled again
        self.assertEqual(self.roots, ["match", "match-retry"])
        self.assertEqual([self.run_.build_dir(c).parents[1].name for c in self.cands], self.roots)
        self.assertEqual({r["status"] for r in rows.values()}, {"EXACT"})
        self.assertEqual(list(self.run_.crash_retries), ["src/b.c"])
        rec = self.run_.crash_retries["src/b.c"][0]
        self.assertEqual((rec["stage"], rec["status"], rec["reason"]), ("matcher", "COMPILE_CRASHED", "terminate called"))

    def test_the_proof_carries_the_record_under_its_digest(self) -> None:
        c = self.cand("b.c")
        own = self.root / "own.o"
        own.write_bytes(b"o")
        (self.root / Q.OWN_STATUS).write_bytes(b"0\n")
        (self.root / Q.OWN_SOURCE).write_text(f"{c.sha}  -\n", encoding="ascii")
        plain = self.proof(c, own)
        self.run_.record_crash(c, "matcher", CRASH_LOG, self.root / "none.o")
        proof = self.proof(c, own)
        self.assertNotIn("crash_retries", plain)
        self.assertEqual(proof["crash_retries"], self.run_.crash_retries["src/b.c"])
        self.assertEqual(proof["proof_sha256"], P.proof_digest(proof))
        stripped = {k: v for k, v in proof.items() if k != "crash_retries"}
        self.assertNotEqual(P.proof_digest(stripped), proof["proof_sha256"])   # removing the record is detected

    def test_the_retry_keeps_the_first_result_file(self) -> None:
        with patch.object(Q, "CHUNK", 1):
            self.match({n: [("COMPILE_CRASHED", False), ("EXACT", True)] for n in ("a.c", "b.c")})
        got = {f.name: [r["status"] for r in json.loads(f.read_text(encoding="utf-8"))] for f in self.run_.dir.glob("*.json")}
        self.assertEqual(got, {"match-000.json": ["COMPILE_CRASHED"], "match-000-retry.json": ["EXACT"],
                               "match-001.json": ["COMPILE_CRASHED"], "match-001-retry.json": ["EXACT"]})

    def test_a_second_crash_refuses(self) -> None:
        rows = self.match({"b.c": [("COMPILE_CRASHED", False), ("COMPILE_CRASHED", False), ("EXACT", True)]})
        self.assertEqual(self.calls, [["b.c"], ["b.c"]])              # once more, never twice
        self.assertIn("COMPILE_CRASHED", self.refusal(self.cands[0], rows["src/b.c"]))

    def test_no_other_result_is_retried(self) -> None:
        others = ("MISMATCH", "COMPILE_FAILED", "MISSING_SYMBOLS", "LINK_FAILED", "EXACT_FAILS_GATE", "SECTION_MISMATCH")
        rows = self.match({f"{s.lower()}.c": [(s, s != "COMPILE_FAILED"), ("EXACT", True)] for s in others})
        self.assertEqual(len(self.calls), 1)
        self.assertEqual(self.run_.crash_retries, {})
        for c in self.cands:
            self.assertIn("mismatch", self.refusal(c, rows[c.rel]))

    def test_a_crash_after_the_object_is_retried_whatever_the_row_says(self) -> None:
        for row in ("EXACT", "MISMATCH"):
            with self.subTest(row):
                self.setUp()
                rows = self.match({"b.c": [(f"{row}+crash", True), ("EXACT", True)]})
                self.assertEqual((self.roots, rows["src/b.c"]["status"]), (["match", "match-retry"], "EXACT"))
                own = self.root / "own.o"
                own.write_bytes(b"o")
                (self.root / Q.OWN_STATUS).write_bytes(b"0\n")
                (self.root / Q.OWN_SOURCE).write_text(f"{self.cands[0].sha}  -\n", encoding="ascii")
                rec, = self.proof(self.cands[0], own)["crash_retries"]
                self.assertEqual((rec["stage"], rec["reason"], rec["object_sha256"]),
                                 ("matcher", "terminate called", P.sha256(b"o")))

    def test_a_crash_after_the_object_then_a_mismatch_refuses(self) -> None:
        rows = self.match({"b.c": [("EXACT+crash", True), ("MISMATCH", True), ("EXACT", True)]})
        self.assertEqual(len(self.calls), 2)
        self.assertIn("MISMATCH", self.refusal(self.cands[0], rows["src/b.c"]))

    def test_a_second_crash_after_the_object_refuses_an_exact_row(self) -> None:
        rows = self.match({"b.c": [("EXACT+crash", True), ("EXACT+crash", True), ("EXACT", True)]})
        self.assertEqual((len(self.calls), rows["src/b.c"]["status"]), (2, "EXACT"))
        self.assertIn("crashed after it wrote the object", self.refusal(self.cands[0], rows["src/b.c"]))

    def test_a_mismatch_after_the_retry_refuses(self) -> None:
        rows = self.match({"b.c": [("COMPILE_CRASHED", False), ("MISMATCH", True), ("EXACT", True)]})
        self.assertEqual(len(self.calls), 2)
        self.assertIn("MISMATCH", self.refusal(self.cands[0], rows["src/b.c"]))

    def own(self, logs: dict[str, list[str | None]]) -> dict[str, Path]:
        """The promoter's own compile with faked jobs: per source and call a log text, or None for an object."""
        cands = [self.cand(n) for n in logs]

        def fake(name: str, cmds: list[str], dirs: list[Path]) -> CompletedProcess:
            names = [n for cmd in cmds for n in logs if n in cmd]
            self.calls.append([name] + names)
            for n, d in zip(names, dirs):
                text = logs[n].pop(0)
                (d / "compile.log").write_text(text or "", encoding="utf-8")
                (d / Q.OWN_STATUS).write_bytes(b"0\n" if text is None else b"134\n" if text == CRASH_LOG else b"1\n")
                if text is None:
                    (d / "obj.o").write_bytes(b"o")
            return CompletedProcess([], 0, b"", b"")
        with patch.object(self.run_, "run_own_batch", side_effect=fake), patch.object(Q.P, "to_wsl", side_effect=str):
            return self.run_.run_own_compile(cands)

    def test_own_compile_retries_a_crash_once_and_nothing_else(self) -> None:
        out = self.own({"ok.c": [None], "crash.c": [CRASH_LOG, None], "error.c": ["Error: ';' expected", None],
                        "twice.c": [CRASH_LOG, CRASH_LOG, None]})
        self.assertEqual(self.calls, [["own", "ok.c", "crash.c", "error.c", "twice.c"], ["own-retry", "crash.c", "twice.c"]])
        self.assertEqual({k: p.exists() for k, p in out.items()},
                         {"src/ok.c": True, "src/crash.c": True, "src/error.c": False, "src/twice.c": False})
        self.assertEqual({k: [r["stage"] for r in v] for k, v in self.run_.crash_retries.items()},
                         {"src/crash.c": ["own-compile"], "src/twice.c": ["own-compile"]})
        self.assertEqual([p.parents[1].name for p in out.values()], ["own", "own-retry", "own", "own-retry"])
        self.assertEqual((self.run_.dir / "own" / "00001" / "compile.log").read_text(encoding="utf-8"), CRASH_LOG)

    def test_one_crash_retry_per_source_in_the_whole_run(self) -> None:
        self.match({"b.c": [("COMPILE_CRASHED", False), ("EXACT", True)]})
        out = self.own({"b.c": [CRASH_LOG, None], "c.c": [CRASH_LOG, None]})
        self.assertEqual(self.calls[2:], [["own", "b.c", "c.c"], ["own-retry", "c.c"]])
        self.assertEqual({k: [r["stage"] for r in v] for k, v in self.run_.crash_retries.items()},
                         {"src/b.c": ["matcher"], "src/c.c": ["own-compile"]})
        with self.assertRaisesRegex(P.ProofError, "produced no object"):
            self.proof(self.cands[0], out["src/b.c"])


class MatcherExpectation(Base):
    def test_the_matcher_gets_the_hashes_the_proof_records(self) -> None:
        c, recorded = self.cand("a.c"), dict(self.run_.include)
        c.path.write_text("int g;\n", encoding="utf-8")                                  # both changed since they were hashed
        (self.root / "include" / "u.h").write_text("/* v */\n", encoding="utf-8")
        out = self.run_.dir / "m.json"
        with patch.object(Q.P, "run_limited", return_value=CompletedProcess([], 0)) as call:
            self.run_.run_hstmatch("matcher", [c], self.run_.dir / "match", out, self.run_.dir / "m.log")
        cmd = call.call_args[0][0]
        expect = json.loads(Path(cmd[cmd.index("--expect") + 1]).read_text(encoding="utf-8"))
        self.assertEqual(expect, {"sources": {"src/a.c": c.sha}, "include": recorded})


class HeaderRecord(Base):
    """check_headers: a proof records only headers that the staged compiles could read, with the hashes they had."""

    def test_headers(self) -> None:
        c, inc = self.cand("a.c"), self.run_.include
        good = [["include/hst/t.h", inc["include/hst/t.h"]]]
        self.run_.check_headers(c, {"headers": good})
        self.run_.check_headers(c, {"headers": good, "include_tree_sha256": "0"})
        for headers, needle in (([["include/hst/t.h", "0" * 64]], "changed during the run"),
                                ([["src/own.h", "0" * 64]], "is not in include/")):
            with self.subTest(needle), self.assertRaisesRegex(P.ProofError, needle):
                self.run_.check_headers(c, {"headers": good + headers})
        (self.root / "src" / "own.h").write_text("", encoding="utf-8")
        self.run_.check_headers(c, {"headers": good})
        with self.assertRaisesRegex(P.ProofError, "headers beside it: .*own.h"):
            self.run_.check_headers(c, {"headers": good, "include_tree_sha256": "0"})


class MatcherState(Base):
    """matcher_state: how far a matcher call without a result file got, by the files each source left."""

    def test_states(self) -> None:
        done, bare = {"obj.o": "o", "compile.log": ""}, {}
        cases = [("nothing at all", [bare, bare], "not started"), ("every object, clean logs", [done, done], "compiled"),
                 ("a GCC warning", [done, {**done, "compile.log": "warning: unused variable"}], "compiled"),
                 ("one source without any file", [done, bare], "result"),       # it had started, and did not finish
                 ("a log without its object", [done, {"compile.log": ""}], "result"),
                 ("a crash with its object", [done, {**done, "compile.log": CRASH_LOG}], "result"),
                 ("an error with its object", [done, {**done, "compile.log": "x.c:1: error: y"}], "result"),
                 ("a link log that says something", [done, {**done, "link.log": "undefined reference"}], "result"),
                 ("an empty link log", [done, {**done, "link.log": ""}], "compiled")]
        cands = [self.cand("a.c"), self.cand("b.c")]
        for k, (what, files, want) in enumerate(cases):
            root = self.root / f"root{k}"
            for c, names in zip(cands, files):
                d = root / c.header["module"] / Q.M.build_key(c.path)
                d.mkdir(parents=True)
                for n, text in names.items():
                    (d / n).write_text(text, encoding="utf-8")
            with self.subTest(what):
                self.assertEqual(self.run_.matcher_state(cands, root), want)


@unittest.skipUnless(os.name == "nt" and shutil.which("wsl.exe"), "needs WSL, called from Windows (the promoter compiles there)")
class OwnCompileShell(Base):
    """The promoter's own compile through the real run_wsl_script, sh and xargs; only the compiler is a fake."""

    def compile(self, *names: str, cc: str = "mwcc219") -> dict[str, SimpleNamespace]:
        (self.root / "native").mkdir(exist_ok=True)
        (self.root / "native" / "wibo").write_text(FAKE_WIBO, encoding="utf-8", newline="\n")
        cands = {n: self.cand(n) for n in names}
        for c in cands.values():
            c.header["cc"] = cc
        home = P.to_wsl(self.root / "native")
        with patch.object(Q.M, "native_dir", return_value=home), patch.object(Q.M, "gcc_home", return_value=home):
            self.out = self.run_.run_own_compile(list(cands.values()))
        return cands

    def calls_of(self, name: str) -> int:
        f = self.root / "native" / f"calls-{name}"
        return int(f.read_text(encoding="utf-8")) if f.exists() else 0

    def test_one_crash_passes_and_every_other_source_still_compiles(self) -> None:
        cands = self.compile("once.c", "ok.c", "ok2.c", "ok3.c")
        self.assertEqual([self.calls_of(n) for n in cands], [2, 1, 1, 1])
        proofs = {n: self.proof(c, self.out[c.rel]) for n, c in cands.items()}
        self.assertEqual([r["stage"] for r in proofs["once.c"]["crash_retries"]], ["own-compile"])
        self.assertEqual([n for n, p in proofs.items() if "crash_retries" in p], ["once.c"])

    def test_two_crashes_and_a_diagnostic_refuse_only_their_own_source(self) -> None:
        cands = self.compile("twice.c", "error.c", "ok.c")
        self.assertEqual([self.calls_of(n) for n in cands], [2, 1, 1])      # the crash once more, the diagnostic never
        for n in ("twice.c", "error.c"):
            with self.assertRaisesRegex(P.ProofError, "own-compile"):
                self.proof(cands[n], self.out[f"src/{n}"])
        self.proof(cands["ok.c"], self.out["src/ok.c"])

    def test_an_ordinary_error_with_the_matching_object_is_refused_and_not_retried(self) -> None:
        cands = self.compile("exit1.c")
        obj = self.out["src/exit1.c"]
        self.assertEqual(obj.read_bytes(), b"o")                    # the same bytes as the matcher's object
        self.assertEqual((self.calls_of("exit1.c"), self.run_.crash_retries), (1, {}))
        with self.assertRaisesRegex(P.ProofError, "exited with 1 although it wrote an object"):
            self.proof(cands["exit1.c"], obj)

    def test_a_crash_after_the_matching_object_then_a_clean_match_passes(self) -> None:
        for cc in ("mwcc219", "gcc"):
            with self.subTest(cc):
                self.setUp()
                cands = self.compile("left-once.c", "ok.c", cc=cc)
                obj = self.out["src/left-once.c"]
                self.assertEqual((self.calls_of("left-once.c"), self.calls_of("ok.c")), (2, 1))
                self.assertEqual((obj.parents[1].name, self.run_.own_exit(obj)), ("own-retry", 0))
                rec, = self.proof(cands["left-once.c"], obj)["crash_retries"]
                self.assertEqual((rec["stage"], rec["object_sha256"]), ("own-compile", P.sha256(b"o")))
                self.assertNotIn("crash_retries", self.proof(cands["ok.c"], self.out["src/ok.c"]))

    def test_a_crash_after_the_matching_object_then_another_object_is_refused(self) -> None:
        cands = self.compile("left-other.c")
        self.assertEqual(self.calls_of("left-other.c"), 2)
        with self.assertRaisesRegex(P.ProofError, "differs from the one the recorded profile produces"):
            self.proof(cands["left-other.c"], self.out["src/left-other.c"])

    def test_two_crashes_after_the_matching_object_are_refused(self) -> None:
        cands = self.compile("left.c")
        obj = self.out["src/left.c"]
        self.assertEqual((self.calls_of("left.c"), obj.read_bytes(), len(self.run_.crash_retries["src/left.c"])), (2, b"o", 1))
        with self.assertRaisesRegex(P.ProofError, "exited with 134 although it wrote an object"):
            self.proof(cands["left.c"], obj)

    def test_a_gcc_job_keeps_the_status_of_the_compiler(self) -> None:
        cands = self.compile("ok.c", "exit1.c", "twice.c", cc="gcc")     # not the status of the job's cleanup
        self.proof(cands["ok.c"], self.out["src/ok.c"])
        self.assertEqual(list(self.run_.crash_retries), ["src/twice.c"])
        with self.assertRaisesRegex(P.ProofError, "exited with 1 although it wrote an object"):
            self.proof(cands["exit1.c"], self.out["src/exit1.c"])
        with self.assertRaisesRegex(P.ProofError, "produced no object"):
            self.proof(cands["twice.c"], self.out["src/twice.c"])

    def test_a_missing_or_unreadable_status_is_refused(self) -> None:
        cands = self.compile("ok.c")
        obj = self.out["src/ok.c"]
        status = obj.with_name(Q.OWN_STATUS)
        self.assertEqual(status.read_bytes(), b"0\n")
        self.proof(cands["ok.c"], obj)
        for bad in (b"", b"0", b"zero\n", b"0\n0\n", b"\xff\n", None):
            with self.subTest(bad):
                if bad is None:
                    status.unlink()
                else:
                    status.write_bytes(bad)
                with self.assertRaisesRegex(P.ProofError, "no readable exit status"):
                    self.proof(cands["ok.c"], obj)

    def test_a_crash_without_a_status_is_not_retried(self) -> None:
        real = self.run_.run_own_batch

        def lose_status(name: str, cmds: list[str], dirs: list[Path]) -> CompletedProcess:
            r = real(name, cmds, dirs)
            for d in dirs:
                (d / Q.OWN_STATUS).unlink()
            return r
        with patch.object(self.run_, "run_own_batch", side_effect=lose_status):
            cands = self.compile("once.c")
        self.assertEqual((self.calls_of("once.c"), self.run_.crash_retries), (1, {}))
        with self.assertRaisesRegex(P.ProofError, "own-compile"):
            self.proof(cands["once.c"], self.out["src/once.c"])

    def test_a_compiler_that_exits_255_refuses_its_own_source(self) -> None:
        cands = self.compile("stop.c", "ok.c")
        self.assertEqual((self.calls_of("stop.c"), self.run_.own_exit(self.out["src/stop.c"])), (1, 255))
        with self.assertRaisesRegex(P.ProofError, "produced no object"):
            self.proof(cands["stop.c"], self.out["src/stop.c"])
        self.proof(cands["ok.c"], self.out["src/ok.c"])

    def test_a_job_that_exits_255_stops_the_run(self) -> None:
        real = self.run_.own_jobs
        with patch.object(self.run_, "own_jobs", side_effect=lambda *a: [real(*a)[0] + "; exit 255", *real(*a)[1:]]), \
                self.assertRaisesRegex(P.ProofError, r"own compile: the script failed \(124\)"):
            self.compile("ok.c", "ok2.c")

    def test_a_killed_job_shell_stops_the_run(self) -> None:
        with self.assertRaisesRegex(P.ProofError, r"own compile: the script failed \(125\)"):
            self.compile("job.c", "ok.c")
        self.assertEqual((self.run_.dir / "own" / "00000" / Q.OWN_STATUS).read_bytes(), b"started\n")   # it stays

    def test_the_compiler_sees_only_checked_copies(self) -> None:
        self.compile("ok.c")
        cwd, *view = (self.root / "native" / "view-ok.c").read_text(encoding="utf-8").split()
        self.assertRegex(cwd, r"^/tmp/hstproof\.\w+$")
        self.assertEqual(set(view[:-3]), {"log", "ok.c"})                      # its own source, and the open log
        self.assertRegex(view[-3], r"^/tmp/hstinc\.\w+$")
        self.assertEqual(view[-2:], ["./hst/t.h", "./u.h"])
        self.assertEqual(run(["wsl.exe", "-e", "ls", "-d", cwd, view[-3]], capture_output=True, check=False).stdout, b"")

    def with_cp(self, cp: str) -> contextlib.AbstractContextManager:
        """Every `cp` of the batch runs the shell text `cp` ($REAL is the real one)."""
        fake = self.root / "fakebin"
        fake.mkdir(exist_ok=True)
        (fake / "cp").write_text(f"#!/bin/sh\nREAL=/bin/cp\n{cp}\n", encoding="utf-8", newline="\n")
        real = Q.M.stage_include
        path = f"export PATH={P.to_wsl(fake)}:$PATH"
        return patch.object(Q.M, "stage_include", side_effect=lambda lines, *a: [path, *real(lines, *a)])

    def test_a_source_copy_that_differs_is_refused_and_not_repeated(self) -> None:
        for what, cp in (("a short copy", '"$REAL" "$@"; case "$1" in */bad.c) printf int > "$2/bad.c" ;; esac'),
                         ("an empty copy", 'case "$1" in */bad.c) : > "$2/bad.c" ;; *) exec "$REAL" "$@" ;; esac')):
            with self.subTest(what):
                self.setUp()
                with self.with_cp(cp):
                    cands = self.compile("bad.c", "ok.c")
                self.assertEqual((self.calls_of("bad.c"), self.calls_of("ok.c")), (0, 1))
                self.assertEqual((self.run_.wsl_retries, self.run_.crash_retries), ({}, {}))
                with self.assertRaisesRegex(P.ProofError, "the copy in WSL is not the recorded source"):
                    self.proof(cands["bad.c"], self.out["src/bad.c"])
                self.proof(cands["ok.c"], self.out["src/ok.c"])
                self.assertEqual(len(self.run_.left_in_wsl), 1)

    def test_a_source_that_changed_since_it_was_hashed_is_refused(self) -> None:
        real = self.cand

        def changed(name: str) -> SimpleNamespace:
            c = real(name)
            c.path.write_text("int g;\n", encoding="utf-8")
            return c
        for cc in ("mwcc219", "gcc"):
            with self.subTest(cc), patch.object(self, "cand", side_effect=changed):
                self.run_.dir = self.root / "build" / "proof" / cc
                cands = self.compile("ok.c", cc=cc)
                self.assertEqual(self.calls_of("ok.c"), 0)
                with self.assertRaisesRegex(P.ProofError, "not the recorded source"):
                    self.proof(cands["ok.c"], self.out["src/ok.c"])

    def test_a_copy_of_include_that_is_not_the_recorded_tree_refuses_the_run(self) -> None:
        inc = self.run_.include
        for what, record, needle in (("a recorded file is missing", {**inc, "include/v.h": "0" * 64}, "missing or extra"),
                                     ("a file is not recorded", {"include/u.h": inc["include/u.h"]}, "missing or extra"),
                                     ("a file differs", {**inc, "include/u.h": "0" * 64}, "a file differs")):
            with self.subTest(what):
                self.run_.dir = self.root / "build" / "proof" / what.replace(" ", "-")
                self.run_.include = record
                with self.assertRaisesRegex(P.ProofError, needle) as cm:
                    self.compile("ok.c")
                self.assertEqual((cm.exception.code, self.calls_of("ok.c")), ("stage", 0))

    def test_a_bad_copy_of_include_refuses_the_run(self) -> None:
        for what, cp, needle in (("it fails twice", 'case "$1" in -r) exit 1 ;; esac\nexec "$REAL" "$@"', "cp failed"),
                                 ("a short file", '"$REAL" "$@"; case "$1" in -r) : > "$3/u.h" ;; esac', "a file differs"),
                                 ("a lost file", '"$REAL" "$@"; case "$1" in -r) mv "$3/u.h" "$3/../hst-lost.$$" ;; esac',
                                  "missing or extra")):
            with self.subTest(what):
                self.setUp()
                with self.with_cp(cp), self.assertRaisesRegex(P.ProofError, needle) as cm:
                    self.compile("ok.c")
                self.assertEqual((cm.exception.code, self.calls_of("ok.c")), ("stage", 0))

    def test_a_failed_copy_of_include_is_repeated_once_and_recorded(self) -> None:
        once = 'case "$1" in -r) [ -e "$0.failed" ] || { : > "$0.failed"; exit 1; } ;; esac\nexec "$REAL" "$@"'
        with self.with_cp(once):
            cands = self.compile("ok.c")
        self.assertEqual(self.calls_of("ok.c"), 1)
        rec, = self.proof(cands["ok.c"], self.out["src/ok.c"])["wsl_retries"]
        self.assertEqual((rec["step"], rec["attempt"], rec["error"]), ("own compile", 1, Q.INCLUDE_ERROR))
        self.assertRegex(" ".join(self.run_.left_in_wsl), r"^/tmp/hstinc\.\w+$")       # named, not deleted

    def test_a_copy_of_include_that_changes_during_the_compiles_refuses_the_run(self) -> None:
        with self.assertRaisesRegex(P.ProofError, "a file differs after the last compile") as cm:
            self.compile("ok.c", "touch.c")
        self.assertEqual((cm.exception.code, self.calls_of("ok.c"), self.run_.wsl_retries), ("stage", 1, {}))

    def test_a_fault_of_the_shared_staging_helper_does_not_pass(self) -> None:
        real = Q.M.stage_source
        with patch.object(Q.M, "stage_source", side_effect=lambda *a: real(*a).replace("sha256sum --strict --status -c", "cat > note")), \
                self.with_cp('"$REAL" "$@"; case "$1" in */ok.c) echo >> "$2/ok.c" ;; esac'):
            cands = self.compile("ok.c", "ok2.c")
        self.assertEqual((self.calls_of("ok.c"), self.out["src/ok.c"].read_bytes()), (1, b"o"))     # the matcher's object
        with self.assertRaisesRegex(P.ProofError, "the file its compiler read is not the recorded source"):
            self.proof(cands["ok.c"], self.out["src/ok.c"])
        self.proof(cands["ok2.c"], self.out["src/ok2.c"])
        hashed = self.out["src/ok2.c"].with_name(Q.OWN_SOURCE)
        for bad in (b"", b"\xff", None):
            hashed.unlink() if bad is None else hashed.write_bytes(bad)
            with self.subTest(bad), self.assertRaisesRegex(P.ProofError, "not the recorded source"):
                self.proof(cands["ok2.c"], self.out["src/ok2.c"])

    def test_gcc_sources_need_no_include_tree(self) -> None:
        self.run_.include = {}
        cands = self.compile("ok.c", cc="gcc")
        self.proof(cands["ok.c"], self.out["src/ok.c"])

    def test_started_is_written_before_the_compiler_runs(self) -> None:
        for cc in ("gcc", "mwcc219"):
            with self.subTest(cc):
                self.run_.dir = self.root / "build" / "proof" / f"run-{cc}"
                self.compile("ok.c", cc=cc)
                seen = (self.root / "native" / "seen-ok.c").read_text(encoding="utf-8").splitlines()
                self.assertEqual(seen[-1], "started")           # the lines before it: the other profile's finished run
                self.assertEqual(self.out["src/ok.c"].with_name(Q.OWN_STATUS).read_bytes(), b"0\n")

    def test_without_the_status_file_no_compiler_runs(self) -> None:
        real = self.run_.run_own_batch

        def blocked(name: str, cmds: list[str], dirs: list[Path]) -> CompletedProcess:
            (dirs[0] / Q.OWN_STATUS).mkdir()                    # the write of "started" fails
            return real(name, cmds, dirs)
        for cc in ("mwcc219", "gcc"):
            with self.subTest(cc), patch.object(self.run_, "run_own_batch", side_effect=blocked):
                self.run_.dir = self.root / cc
                cands = self.compile("ok.c", cc=cc)
                self.assertEqual((self.calls_of("ok.c"), self.out["src/ok.c"].exists()), (0, False))
                self.assertEqual(self.run_.crash_retries, {})
                with self.assertRaisesRegex(P.ProofError, "produced no object"):
                    self.proof(cands["ok.c"], self.out["src/ok.c"])

    def test_a_batch_that_hangs_ends_with_a_refusal(self) -> None:
        began = time.monotonic()
        with patch.object(Q, "OWN_STALL", 6), patch.object(Q, "OWN_POLL", 0.2), \
                self.assertRaisesRegex(P.ProofError, "own compile: job 2 of 2 did not end within 6s.*not repeated") as cm:
            self.compile("ok.c", "hang.c")
        self.assertEqual(cm.exception.code, "wsl-timeout")
        self.assertLess(time.monotonic() - began, 30)

    def test_a_source_that_is_never_copied_is_refused_and_its_folders_are_listed(self) -> None:
        said: list[str] = []
        real = self.run_.own_jobs

        def gone(cands: list, dirs: list[Path]) -> list[str]:
            cands[0].path.unlink(missing_ok=True)
            return real(cands, dirs)
        with patch.object(self.run_, "own_jobs", side_effect=gone), patch.object(Q, "WSL_RETRY_WAITS", (0, 0)):
            cands = self.compile("no.c", "ok.c", cc="gcc")
        self.assertEqual([(r["step"], r["attempt"], r["error"]) for r in self.run_.wsl_retries["src/no.c"]],
                         [("own compile, source not copied", n, "copy failed") for n in (1, 2)])
        self.assertNotIn("src/ok.c", self.run_.wsl_retries)
        with self.assertRaisesRegex(P.ProofError, "could not be copied into WSL"):
            self.proof(cands["no.c"], self.out["src/no.c"])
        left = self.run_.left_in_wsl
        self.assertEqual(len(set(left)), 3)
        self.assertEqual(run(["wsl.exe", "-e", "rmdir", *left], check=False).returncode, 0)     # they exist, and are empty
        with patch.object(Q, "say", side_effect=said.append), patch.object(self.run_, "precheck"), \
                patch.object(self.run_, "run_matcher", return_value={}), \
                patch.object(self.run_, "run_own_compile", return_value=self.out):
            self.run_.verify(list(cands.values()))
        self.assertIn(f"  temporary folders left in WSL: {', '.join(left)}", said)


if __name__ == "__main__":
    unittest.main()
