#!/usr/bin/env python3
"""Synthetic, game-free checks of the compiler profile set: tools/hstmatch.py's psp-gcc profiles (the unoptimized
gcc131-O0 / gcc171-O0 next to the optimizing ones), the toolchain lock's view of them (tools/hstproof.py
live_profiles) and the independent verifier's recipes (tools/hstxverify.py). No compiler or game file is needed.

    python tools/test_hstmatch_profiles.py [-v]
"""
from __future__ import annotations

import argparse
import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import hstgate  # noqa: E402
import hstmatch  # noqa: E402
import hstproof  # noqa: E402
import hstxverify  # noqa: E402

HOME = "/synthetic/gcc"
KIT171_B = "psp-gcc-1.7.1/lib/gcc-lib/psp/3.3.3+allegrex-2.2.2-psp-1.7.1/"
UNOPTIMIZED = {"gcc131-O0", "gcc171-O0"}
LIBRARY = {"gcc171l-O2", "gcc171n-O2", "gcc171a-O2"}
G4HOME = "/synthetic/lbp-gcc4"
GCC402X = {f"gcc402x-{o}" for o in ("O0", "O1", "O2", "O3", "Os")}
GCC404X = {f"gcc404x-{o}" for o in ("O0", "O1", "O2", "O3", "Os")}
GCC404D = {f"gcc404d-{o}" for o in ("O0", "O1", "O2", "O3", "Os")}
GCC404N = {"gcc404n-O2", "gcc404n-Os"}
GCC333X = {f"gcc333x-{o}" for o in ("O0", "O1", "O2", "O3", "Os")} | {f"gcc333x{v}-O2" for v in "abln"}
OLDER_MWCC = {"mwcc205"}
OPEN_SOURCE = GCC402X | GCC404X | GCC404D | GCC404N | GCC333X


class GccProfileTests(unittest.TestCase):
    def setUp(self) -> None:
        self.addCleanup(setattr, hstmatch, "_gcc_profiles", hstmatch._gcc_profiles)
        hstmatch._gcc_profiles = None
        for name, value in (("gcc_home", HOME), ("gcc4_home", G4HOME)):
            patch = mock.patch.object(hstmatch, name, return_value=value)
            patch.start()
            self.addCleanup(patch.stop)

    def test_unoptimized_sony_gcc_profiles_are_available(self) -> None:
        profiles = hstmatch.gcc_profiles()
        self.assertEqual({n for n in profiles if n.endswith("-O0")}, UNOPTIMIZED | {"gcc402x-O0", "gcc404x-O0", "gcc404d-O0", "gcc333x-O0"})
        self.assertLessEqual(UNOPTIMIZED, hstmatch.GCC_PROFILE_NAMES)
        for name in UNOPTIMIZED:
            self.assertEqual(profiles[name]["driver"], f"{HOME}/psp-gcc-1.3.1/bin/psp-gcc")
            self.assertEqual(profiles[name]["flags"], "-O0 -G0 -fno-merge-constants")
        self.assertIsNone(profiles["gcc131-O0"]["B"])
        self.assertEqual(profiles["gcc171-O0"]["B"], f"{HOME}/{KIT171_B}")

    def test_optimizing_profiles_are_unchanged(self) -> None:
        profiles = hstmatch.gcc_profiles()
        self.assertEqual(len(profiles), 47)
        self.assertEqual(profiles["gcc171-O2"]["flags"], "-O2 -G0 -fno-merge-constants")
        self.assertEqual(profiles["gcc171x-O2"]["flags"], "-O2 -G0 -fno-merge-constants -mext")
        self.assertEqual(profiles["gcc131-Os"]["flags"], "-Os -G0 -fno-merge-constants")
        self.assertNotIn("gcc171x-O0", profiles)

    def test_library_profiles_are_the_171_kit_with_the_flags_of_their_library(self) -> None:
        profiles = hstmatch.gcc_profiles()
        self.assertLessEqual(LIBRARY, hstmatch.GCC_PROFILE_NAMES)
        for name in LIBRARY:
            self.assertEqual(profiles[name]["B"], f"{HOME}/{KIT171_B}")
        self.assertEqual(profiles["gcc171l-O2"]["flags"], "-O2 -G0 -fno-merge-constants -gstabs -fno-builtin")
        self.assertEqual(profiles["gcc171n-O2"]["flags"], "-O2 -G0 -fno-merge-constants -fno-strict-aliasing")
        self.assertEqual(profiles["gcc171a-O2"]["flags"], "-O2 -G0 -fno-merge-constants -Wa,-march=allegrex2")

    def test_the_lock_keeps_every_locked_profile_and_adds_only_the_unoptimized_ones(self) -> None:
        """The toolchain lock records the profile table (data/toolchain-manifest.json core.profiles): every profile
        the accepted proofs were made with must keep its exact record; the only difference is the two new ones."""
        live = hstproof.live_profiles()
        locked = json.loads((TOOLS.parent / "data" / "toolchain-manifest.json").read_text(encoding="utf-8"))
        locked = locked["core"]["profiles"]
        for name, rec in locked.items():
            self.assertEqual(live.get(name), rec, name)
        self.assertLessEqual(set(live) - set(locked), UNOPTIMIZED | LIBRARY | OPEN_SOURCE | OLDER_MWCC)
        self.assertEqual(live["gcc171-O0"], {"compiler": "psp-gcc", "driver": "psp-gcc-1.3.1/bin/psp-gcc",
                                             "B": KIT171_B, "flags": "-O0 -G0 -fno-merge-constants"})

    def test_mwcc205_is_an_older_build_with_the_flags_of_mwcc219(self) -> None:
        """Owner decision 2026-12-25: one older build, for the C++ runtime only (tools/hstgate.py has the limit)."""
        self.assertEqual(set(hstmatch.OLDER_MWCC_BUILDS), OLDER_MWCC)
        self.assertEqual(hstmatch.OLDER_MWCC_BUILDS, {f"mwcc{b}": b for b in hstmatch.OLDER_MWCC_BUILDS.values()})
        self.assertEqual(OLDER_MWCC, hstgate.OLDER_MWCC_PROFILES)
        live = hstproof.live_profiles()
        self.assertEqual(live["mwcc219"]["build"], "219")
        for name in OLDER_MWCC:
            self.assertEqual(live[name], live["mwcc219"] | {"build": hstmatch.OLDER_MWCC_BUILDS[name]})
        self.assertIsNone(hstmatch.mwcc_build("gcc171-O2"))
        self.assertIsNone(hstmatch.mwcc_build("mwcc210"))

    def test_the_matcher_compiles_each_mwccpsp_profile_with_its_own_build(self) -> None:
        for cc, build in ((None, "219"), ("mwcc219", "219"), ("mwcc205", "205")):
            with tempfile.TemporaryDirectory() as tmp:
                source = Path(tmp) / "f.cpp"
                source.write_text("/* synthetic */\n", encoding="utf-8")
                header = {"module": "EBOOT.BIN", "lang": "c++", "start": 0xbcc, "end": 0xc7c, "symbol": "__nw__FUi"}
                commands: list[str] = []

                def stop(lines, *args, **kwargs):
                    jobs = sorted((Path(tmp) / "build").glob("compile.*.jobs"))
                    commands.extend(j.read_text(encoding="utf-8") for j in jobs)
                    raise hstmatch.ToolFailure("no compiler runs in this test")

                (Path(tmp) / "build").mkdir()
                (Path(tmp) / "include").mkdir()
                (Path(tmp) / "include" / "empty.h").write_text("", encoding="utf-8")
                with mock.patch.object(hstmatch, "ROOT", Path(tmp)), \
                        mock.patch.object(hstmatch, "native_dir", return_value="/synthetic/mwcc"), \
                        mock.patch.object(hstmatch, "run_wsl", side_effect=stop):
                    args = argparse.Namespace(flags=None, parallel=1)
                    with self.assertRaises(hstmatch.ToolFailure):
                        hstmatch.build_and_compare(args, hstmatch.PROFILE["flags"],
                                                   [(source, header | ({"cc": cc} if cc else {}), Path(tmp) / "out")])
                self.assertEqual(len(commands), 1)
                self.assertIn(f"$N/builds/{build}/mwccpsp.exe {hstmatch.PROFILE['flags']} -lang c++", commands[0])

    def test_gcc402x_is_a_secondary_profile_with_its_own_kit(self) -> None:
        """Owner decision 2026-10-27: gcc402x-* (GCC 4.0.2 + pspdev patch + Allegrex tuning, the lbp-gcc4 kit) is a
        secondary profile: five optimisation levels, 16-byte stack alignment, the kit directory recorded by name."""
        profiles = hstmatch.gcc_profiles()
        self.assertLessEqual(GCC402X, hstmatch.GCC_PROFILE_NAMES)
        for name in GCC402X:
            o = name.split("-")[1]
            self.assertEqual(profiles[name]["driver"], f"{G4HOME}/psp-gcc-4.0.2x/bin/psp-gcc")
            self.assertIsNone(profiles[name]["B"])
            self.assertEqual(profiles[name]["flags"], f"-{o} -G0 -fno-merge-constants -mpreferred-stack-boundary=4")
        live = hstproof.live_profiles()
        self.assertEqual(live["gcc402x-O2"], {"compiler": "psp-gcc", "kit": "gcc4_home",
                                              "driver": "psp-gcc-4.0.2x/bin/psp-gcc", "B": None,
                                              "flags": "-O2 -G0 -fno-merge-constants -mpreferred-stack-boundary=4"})
        # the default profiles do not change: no record of theirs names a kit
        self.assertTrue(all("kit" not in rec for n, rec in live.items() if n not in OPEN_SOURCE))

    def test_gcc404x_is_the_sdk_only_profile_on_the_same_kit(self) -> None:
        """Owner decision 2026-11-09: gcc404x-* (psp-gcc-4.0.4x, lbp-decomp's GCC 4.0.4 kit with ins-from-zero) for
        Sony SDK code only; same kit setting and flags as gcc402x-*, its own build directory."""
        profiles = hstmatch.gcc_profiles()
        self.assertLessEqual(GCC404X, hstmatch.GCC_PROFILE_NAMES)
        for name in GCC404X:
            o = name.split("-")[1]
            self.assertEqual(profiles[name]["driver"], f"{G4HOME}/psp-gcc-4.0.4x/bin/psp-gcc")
            self.assertEqual(profiles[name]["flags"], f"-{o} -G0 -fno-merge-constants -mpreferred-stack-boundary=4")
        self.assertEqual(hstproof.live_profiles()["gcc404x-O2"]["kit"], "gcc4_home")

    def test_gcc404d_is_a_profile_of_its_own_next_to_gcc404x(self) -> None:
        """2026-12-25: gcc404d-* (psp-gcc-4.0.4d, lbp-decomp's later build) has gcc404x's flags and its own kit
        directory, so no gcc404x proof is compiled by another program than before."""
        profiles = hstmatch.gcc_profiles()
        self.assertLessEqual(GCC404D, hstmatch.GCC_PROFILE_NAMES)
        for name in GCC404D:
            self.assertEqual(profiles[name]["driver"], f"{G4HOME}/psp-gcc-4.0.4d/bin/psp-gcc")
            self.assertEqual(profiles[name]["flags"], profiles[name.replace("404d", "404x")]["flags"])

    def test_gcc404n_is_gcc404d_without_strict_aliasing(self) -> None:
        profiles = hstmatch.gcc_profiles()
        for name in GCC404N:
            base = profiles[name.replace("404n", "404d")]
            self.assertEqual(profiles[name]["driver"], base["driver"])
            self.assertEqual(profiles[name]["flags"], base["flags"] + " -fno-strict-aliasing")

    def test_gcc333x_is_this_projects_gcc_333_with_its_library_variants(self) -> None:
        """Owner decision 2026-12-25: gcc333x-* (psp-gcc-3.3.3x, toolchain/gcc33/) for Sony SDK code only."""
        profiles = hstmatch.gcc_profiles()
        self.assertLessEqual(GCC333X, hstmatch.GCC_PROFILE_NAMES)
        base = "-G0 -fno-merge-constants -mext -mins-clear"
        for name in GCC333X:
            self.assertEqual(profiles[name]["driver"], f"{G4HOME}/psp-gcc-3.3.3x/bin/psp-gcc")
            self.assertIsNone(profiles[name]["B"])
            self.assertTrue(profiles[name]["flags"].startswith(f"-{name.split('-')[1]} {base}"), name)
        self.assertEqual(profiles["gcc333x-Os"]["flags"], f"-Os {base}")
        self.assertEqual(profiles["gcc333xl-O2"]["flags"], f"-O2 {base} -gstabs -fno-builtin")
        self.assertEqual(profiles["gcc333xb-O2"]["flags"], f"-O2 {base} -fno-builtin")
        self.assertEqual(profiles["gcc333xa-O2"]["flags"], f"-O2 {base} -fno-builtin -falign-loops=64")
        self.assertEqual(profiles["gcc333xn-O2"]["flags"], f"-O2 {base} -fno-strict-aliasing")
        self.assertEqual(hstproof.live_profiles()["gcc333x-O2"], {
            "compiler": "psp-gcc", "kit": "gcc4_home", "driver": "psp-gcc-3.3.3x/bin/psp-gcc", "B": None,
            "flags": f"-O2 {base}"})

    def test_gcc402x_without_its_setting_is_refused_only_when_used(self) -> None:
        hstmatch._gcc_profiles = None
        with mock.patch.object(hstmatch, "gcc4_home", return_value=None):
            profiles = hstmatch.gcc_profiles()
            self.assertIsNone(profiles["gcc402x-O2"]["driver"])
            self.assertEqual(profiles["gcc171-O2"]["driver"], f"{HOME}/psp-gcc-1.3.1/bin/psp-gcc")
            with self.assertRaises(hstproof.ProofError):
                hstproof.live_profiles()


class IndependentVerifierProfileTests(unittest.TestCase):
    def test_same_profile_set_as_the_matcher(self) -> None:
        with mock.patch.object(hstmatch, "gcc_home", return_value=HOME), \
                mock.patch.object(hstmatch, "gcc4_home", return_value=G4HOME), \
                mock.patch.object(hstmatch, "_gcc_profiles", None):
            matcher = hstmatch.gcc_profiles()
            verifier = hstxverify.gcc_profiles("$HOME/hst-gcc", "$HOME/lbp-gcc4")
            self.assertEqual(set(verifier), set(matcher))
            for name, rec in matcher.items():
                self.assertEqual(verifier[name]["flags"], rec["flags"], name)

    @unittest.skipUnless(sys.platform == "win32", "the recipe maps Windows drive paths to WSL")
    def test_unoptimized_compile_recipe(self) -> None:
        cmd = hstxverify.compile_command(Path("C:/x/sample.c"), Path("C:/x/o.o"), Path("C:/x/log"),
                                         {"profile": "gcc171-O0", "lang": "c99"}, "$HOME/hst-mwcc",
                                         Path("C:/x/include"), "$HOME/hst-gcc")
        self.assertIn("-B $HOME/hst-gcc/psp-gcc-1.7.1/lib/gcc-lib/psp/", cmd)
        self.assertIn("-c -O0 -G0 -fno-merge-constants -x c ", cmd)

    @unittest.skipUnless(sys.platform == "win32", "the recipe maps Windows drive paths to WSL")
    def test_gcc402x_compile_recipe(self) -> None:
        with mock.patch.object(hstxverify.CFG, "get", return_value="$HOME/lbp-gcc4"):
            cmd = hstxverify.compile_command(Path("C:/x/sample.c"), Path("C:/x/o.o"), Path("C:/x/log"),
                                             {"profile": "gcc402x-O2", "lang": "c99"}, "$HOME/hst-mwcc",
                                             Path("C:/x/include"), "$HOME/hst-gcc")
        self.assertIn("$HOME/lbp-gcc4/psp-gcc-4.0.2x/bin/psp-gcc -c -O2 -G0 -fno-merge-constants "
                      "-mpreferred-stack-boundary=4 -x c ", cmd)
        self.assertNotIn("-B ", cmd)


if __name__ == "__main__":
    unittest.main()
