#!/usr/bin/env python3
"""Checks of tools/hstmatch.py's behaviour when measurements overlap or the machine under it fails (no toolchain
needed). They pin down the flake in which one full measurement pass demoted a random source: two runs on the same
source shared build/<module>/<key>/, so the second run's start-up wipe deleted the first run's compile.log/obj.o and the
first run died with no status line.

    python tools/test_hstmatch_concurrency.py [-v]
"""
from __future__ import annotations

import contextlib
import errno
import io
import json
import os
import subprocess
import sys
import tempfile
import threading
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstmatch as M  # noqa: E402

HEADER = "/* HSTMATCH module=EBOOT.BIN start=0x00100000 end=0x00100010 symbol=FUN_00100000 lang=c99 */\nint x;\n"


def include_tree(root: Path) -> None:
    """A tree has an include/ directory: the compile step copies it into WSL and checks the copy."""
    (root / "include").mkdir(exist_ok=True)
    (root / "include" / "t.h").write_text("/* t */\n", encoding="utf-8")


class BuildDirLocks(unittest.TestCase):
    def test_a_second_process_cannot_take_a_held_key_and_gets_it_after_the_release(self) -> None:
        with tempfile.TemporaryDirectory() as d:
            lock_dir = Path(d) / ".locks"
            probe = ("import sys; sys.path.insert(0, sys.argv[1]); import hstmatch as M; from pathlib import Path\n"
                     "fh = open(Path(sys.argv[2]) / 'EBOOT.BIN' / 'k.lock', 'a+b')\n"
                     "sys.exit(0 if M._try_lock(fh) else 7)\n")
            tools = str(Path(__file__).resolve().parent)

            def try_from_another_process() -> int:
                return subprocess.run([sys.executable, "-c", probe, tools, str(lock_dir)]).returncode

            with M.build_dir_locks(lock_dir, ["EBOOT.BIN/k"]):
                self.assertEqual(try_from_another_process(), 7, "a held key must be refused to another process")
            self.assertEqual(try_from_another_process(), 0, "a released key must be free (no stale lock)")

    def test_the_same_key_twice_in_one_run_does_not_deadlock(self) -> None:
        with tempfile.TemporaryDirectory() as d:
            with M.build_dir_locks(Path(d), ["EBOOT.BIN/k", "EBOOT.BIN/k", "EBOOT.BIN/j"]):
                pass


class OverlappingRuns(unittest.TestCase):
    def test_overlapping_runs_on_one_source_keep_their_own_build_files(self) -> None:
        """The reproducer of the flake: run B starts while run A is between its compile and its comparison."""
        with tempfile.TemporaryDirectory() as d:
            tmp = Path(d)
            src = tmp / "src" / "t.c"
            src.parent.mkdir(parents=True)
            include_tree(tmp)
            src.write_text(HEADER, encoding="utf-8")
            build_root = tmp / "build"

            def out_dir() -> Path:      # the key depends on ROOT, which is patched while the runs are live
                return build_root / "EBOOT.BIN" / M.build_key(src)

            a_compiled, release_a = threading.Event(), threading.Event()
            calls: list[str] = []

            def fake_run_wsl(lines, name, native=None, **_kw):
                if name != "compile":
                    return
                who = "A" if not calls else "B"
                calls.append(who)
                out_dir().mkdir(parents=True, exist_ok=True)
                (out_dir() / "compile.log").write_text(f"error from {who}\n", encoding="utf-8")
                if who == "A":
                    a_compiled.set()
                    self.assertTrue(release_a.wait(30), "A was never released")

            def argv(tag: str) -> list[str]:
                return ["hstmatch.py", "--quiet", str(src), "--json", str(tmp / f"{tag}.json")]

            def run():
                M.main()        # reads sys.argv once, at its start: the test sets it before starting each thread

            with patch.dict(os.environ, {"HSTMATCH_BUILD_ROOT": str(build_root), "HST_MWCC_NATIVE": "/fake/native"}), \
                 patch.object(M, "ROOT", tmp), patch.object(M, "run_wsl", side_effect=lambda *a, **kw: fake_run_wsl(*a, **kw) or 0):
                saved_argv = sys.argv
                ta, tb = threading.Thread(target=run), threading.Thread(target=run)
                sys.argv = argv("a")
                ta.start()
                self.assertTrue(a_compiled.wait(30))
                sys.argv = argv("b")
                tb.start()
                tb.join(1.5)
                self.assertTrue(tb.is_alive(), "B must wait for A's build directory, not run over it")
                self.assertEqual((out_dir() / "compile.log").read_text(encoding="utf-8"), "error from A\n",
                                 "B wiped or rewrote A's build files while A was still running")
                release_a.set()
                ta.join(30)
                tb.join(30)
                sys.argv = saved_argv
            for tag in "ab":
                row = json.loads((tmp / f"{tag}.json").read_text(encoding="utf-8"))[0]
                self.assertEqual(row["status"], "COMPILE_FAILED")
                self.assertIn(f"error from {tag.upper()}", row["detail"])


FREE_DESCRIPTORS = 600     # descriptors left free while the run below is measured
SOURCES = 700              # more sources than that: one lock file held open per source cannot fit


@contextlib.contextmanager
def few_free_descriptors(free: int):
    """Leave only `free` file descriptors to the process: every other one is taken by a duplicate held open until the
    block ends. On Windows the C runtime's table is fixed (8,192 per process); on POSIX the soft RLIMIT_NOFILE is set to
    at most 4,096 first, so that filling it stays cheap."""
    limits = None
    if os.name != "nt":
        import resource
        limits = resource.getrlimit(resource.RLIMIT_NOFILE)
        cap = 4096 if limits[1] == resource.RLIM_INFINITY else min(limits[1], 4096)
        resource.setrlimit(resource.RLIMIT_NOFILE, (cap, limits[1]))
    base = os.open(os.devnull, os.O_RDONLY)
    held: list[int] = []
    try:
        try:
            while True:
                held.append(os.dup(base))
        except OSError as e:
            if e.errno != errno.EMFILE:
                raise
        if len(held) < free:
            raise unittest.SkipTest(f"only {len(held)} descriptors are available, fewer than {free}")
        for _ in range(free):
            os.close(held.pop())
        yield
    finally:
        for fd in held:
            os.close(fd)
        os.close(base)
        if limits is not None:
            resource.setrlimit(resource.RLIMIT_NOFILE, limits)


class OpenFileLimit(unittest.TestCase):
    """HST-Decomp #124: `hstmatch.py --all` over the whole tree (about 15,900 sources) stopped with "Too many open files"
    on Windows, because the run opened every source's build-directory lock file and held all of them until it ended."""

    def test_a_run_over_more_sources_than_free_descriptors_holds_one_batch_of_locks_at_a_time(self) -> None:
        with tempfile.TemporaryDirectory() as d:
            tmp = Path(d)
            build_root = tmp / "build"
            sources = []
            for i in range(SOURCES):
                src = tmp / "src" / f"FUN_{i:05d}.c"
                src.parent.mkdir(parents=True, exist_ok=True)
                include_tree(tmp)
                src.write_text(HEADER, encoding="utf-8")
                sources.append(src)
            locks = build_root / ".locks" / "EBOOT.BIN"
            batches: list[tuple[int, set[str]]] = []

            def held_locks() -> set[str]:
                held = set()
                for path in sorted(locks.glob("*.lock")):
                    with open(path, "a+b") as fh:       # a lock another handle holds is refused to this one
                        if not M._try_lock(fh):
                            held.add(path.stem)
                return held

            real_build = M.build_and_compare

            def watched_build(args, flags, jobs, *rest):
                batches.append((len(jobs), held_locks()))
                return real_build(args, flags, jobs, *rest)

            with patch.dict(os.environ, {"HSTMATCH_BUILD_ROOT": str(build_root), "HST_MWCC_NATIVE": "/fake/native"}), \
                 patch.object(M, "ROOT", tmp), patch.object(M, "run_wsl", return_value=0), \
                 patch.object(M, "build_and_compare", side_effect=watched_build), \
                 patch.object(sys, "argv", ["hstmatch.py", "--quiet", "--json", str(tmp / "r.json"),
                                            *map(str, sources)]), \
                 contextlib.redirect_stdout(io.StringIO()):
                with few_free_descriptors(FREE_DESCRIPTORS):
                    M.main()
                keys = [M.build_key(s) for s in sources]
            rows = json.loads((tmp / "r.json").read_text(encoding="utf-8"))
            self.assertEqual([r["source"] for r in rows], [f"src/FUN_{i:05d}.c" for i in range(SOURCES)],
                             "one row per source, in the order given")
            self.assertEqual({r["status"] for r in rows}, {"COMPILE_FAILED"})
            self.assertGreater(len(batches), 1)
            done: set[str] = set()
            for n, held in batches:
                self.assertLessEqual(n, M.LOCK_BATCH)
                self.assertEqual(len(held), n, "a batch holds exactly its own sources' locks while it builds")
                self.assertFalse(held & done, "an earlier batch's locks must be released before the next is taken")
                done |= held
            self.assertEqual(done, set(keys), "every source was built under its own lock")
            self.assertEqual(held_locks(), set(), "no lock outlives the run")

    def test_the_batch_fits_a_1024_descriptor_limit_with_room_for_the_run_s_other_files(self) -> None:
        # 1,024 is a common soft limit on Linux; Windows allows 8,192
        self.assertLessEqual(M.LOCK_BATCH + 64, FREE_DESCRIPTORS)
        self.assertLessEqual(M.LOCK_BATCH, 512)


class MachineFailures(unittest.TestCase):
    def run_main(self, fake_run_wsl) -> list[dict]:
        with tempfile.TemporaryDirectory() as d:
            tmp = Path(d)
            src = tmp / "t.c"
            include_tree(tmp)
            src.write_text(HEADER, encoding="utf-8")
            with patch.dict(os.environ, {"HSTMATCH_BUILD_ROOT": str(tmp / "build"), "HST_MWCC_NATIVE": "/fake/native"}), \
                 patch.object(M, "ROOT", tmp), patch.object(M, "run_wsl", side_effect=lambda *a, **kw: fake_run_wsl(*a, **kw) or 0), \
                 patch.object(sys, "argv", ["hstmatch.py", "--quiet", str(src), "--json", str(tmp / "r.json")]):
                M.main()
            return json.loads((tmp / "r.json").read_text(encoding="utf-8"))

    def test_a_step_that_left_no_log_is_a_status_not_a_traceback(self) -> None:
        rows = self.run_main(lambda lines, name, native=None, **_kw: None)
        self.assertEqual(rows[0]["status"], "COMPILE_FAILED")
        self.assertIn("no compile.log", rows[0]["detail"])

    def test_a_batch_that_did_not_run_to_its_end_has_no_result(self) -> None:
        # a killed shell leaves the objects of the jobs that ran, and include/ was not compared after them
        for code in (1, 124, 137):
            steps = []

            def fake(lines, name, native=None, **_kw):
                steps.append(name)
                return code
            with self.subTest(code), self.assertRaisesRegex(M.ToolFailure, rf"did not run to its end \(exit {code}\)"):
                self.run_main(fake)
            self.assertEqual(steps, ["compile"])                            # nothing is linked
        rows = self.run_main(lambda lines, name, native=None, **_kw: 123)   # a job failed: judged by its own files
        self.assertEqual(rows[0]["status"], "COMPILE_FAILED")

    def test_a_compiler_that_died_is_not_reported_as_a_compile_error(self) -> None:
        def fake(lines, name, native=None, **_kw):
            if name == "compile":
                d = next(Path(os.environ["HSTMATCH_BUILD_ROOT"]).glob("EBOOT.BIN/*"))
                (d / "compile.log").write_text("terminate called after throwing an instance of 'std::filesystem_error'\n"
                                               "  what():  directory iterator cannot advance: Out of memory\n"
                                               "Aborted (core dumped)\n", encoding="utf-8")
        self.assertEqual(self.run_main(fake)[0]["status"], "COMPILE_CRASHED")

    def test_a_wsl_service_failure_stops_the_run(self) -> None:
        text = ("A connection attempt failed.\r\nError code: Wsl/Service/0x8007274c\r\n").encode("utf-16-le")
        done = subprocess.CompletedProcess([], 4294967295, stdout=text)
        with tempfile.TemporaryDirectory() as d, patch.object(M, "ROOT", Path(d)), \
                patch("subprocess.run", return_value=done) as run, patch.object(M.time, "sleep") as sleep:
            with self.assertRaises(M.ToolFailure) as caught:
                M.run_wsl(["true"], "compile")
            self.assertIn("0x8007274c", str(caught.exception))
            self.assertEqual(run.call_count, M.WSL_CONNECT_ATTEMPTS)     # waited out aloud, then stopped
            self.assertEqual(sleep.call_count, M.WSL_CONNECT_ATTEMPTS - 1)
            self.assertEqual(list((Path(d) / "build").glob("*.sh")), [], "the script must be removed")

    def test_an_instance_that_terminated_is_not_retried(self) -> None:
        text = "The Windows Subsystem for Linux instance has terminated.\r\n".encode("utf-16-le")
        done = subprocess.CompletedProcess([], 1, stdout=text)
        with tempfile.TemporaryDirectory() as d, patch.object(M, "ROOT", Path(d)),                 patch("subprocess.run", return_value=done) as run, patch.object(M.time, "sleep"):
            with self.assertRaises(M.ToolFailure):
                M.run_wsl(["true"], "compile")
            self.assertEqual(run.call_count, 1)

    def test_a_service_that_answers_on_the_second_attempt_runs_the_step_once(self) -> None:
        down = subprocess.CompletedProcess([], 4294967295, stdout="Error code: Wsl/Service/0x8007274c".encode("utf-16-le"))
        up = subprocess.CompletedProcess([], 0, stdout=b"")
        with tempfile.TemporaryDirectory() as d, patch.object(M, "ROOT", Path(d)),                 patch("subprocess.run", side_effect=[down, up]) as run, patch.object(M.time, "sleep"):
            M.run_wsl(["true"], "compile")
            self.assertEqual(run.call_count, 2)

    def test_a_failing_compiler_is_not_a_wsl_failure(self) -> None:
        done = subprocess.CompletedProcess([], 123, stdout=b"")
        with tempfile.TemporaryDirectory() as d, patch.object(M, "ROOT", Path(d)), patch("subprocess.run", return_value=done):
            M.run_wsl(["false"], "compile")      # xargs exits 123 when a compile fails: that is a result, not an outage


if __name__ == "__main__":
    unittest.main()
