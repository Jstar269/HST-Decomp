#!/usr/bin/env python3
"""The SDK units where the SDK-only GCC profiles may be used: data/sdk-gcc4-units.json.

    python tools/hstsdkunits.py [--write]

Owner decision 2026-11-09: psp-gcc-4.0.4x (GCC 4.0.4 with the pspdev Allegrex patch and lbp-decomp's four measured
Allegrex changes, among them ins-from-zero; docs/GUIDE.md "SDK compiler profiles") is accepted for Sony SDK code only.
Game code keeps mwccpsp, so tools/hstgate.py refuses a cc=gcc404x-* source whose function is not inside one of the
units listed here (`gcc404x-outside-sdk`). The same units bound the other SDK-only profiles (gcc404d-*, gcc333x*-*;
docs/GUIDE.md "Source conventions").

A unit is a maximal run of functions, in address order, none of which is game code, that contains at least one
function using Allegrex `ins rt,$zero,pos,size` (the later Sony compiler's signature, which no Sony kit emits).
EVIDENCE_UNITS lists further ranges by hand, each with its reason: SDK or library code without `ins $zero` (who wrote
the 3D library there is not known) that is proven GCC 4.0 code because sources there match only with a GCC build. Owner decision 2026-12-25: a library block that is proven as a
whole is one such range, from its first function to its last, with the small functions that both compilers give.
Derived units inside such a range are left out, because the range covers them.
A function is game code when an installed source compiles it with mwccpsp (no cc= or cc=mwcc*), or, when it has no
source, when tools/hstfamily.py predicts mwccpsp for it (try/family-predictions.json, probability at least 0.5) and it
has no `ins $zero`. The file is part of the toolchain lock (tools/hstproof.py COMPARISON_CODE): a change to it is a
gate-scope toolchain migration. Needs your decrypted modules. Without --write it prints the units and whether the
committed file still matches, and exits 1 when it does not.
"""
from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstmatch as M  # noqa: E402

ROOT = M.ROOT
OUT = ROOT / "data" / "sdk-gcc4-units.json"
SCHEMA = "hst-decomp.sdk-gcc4-units.v1"
MODULES = {"EBOOT.BIN": "eboot", "hstp_trans_main.prx": "sharing_main"}
# (start, end, reason) per module; the Sharing module holds the same objects 0x28 bytes higher
EVIDENCE_UNITS = {
    "EBOOT.BIN": [
        (0x1F860, 0x28D90, "library block (owner decision 2026-12-25), first part: libgcc from 0x1f89c, then the picture loaders "
                           "and helpers of the 3D library; 48 sources from 0x22440 on match only with GCC, none only with "
                           "mwccpsp but one 20-byte leaf that GCC also gives. It starts where the unit of libgcc starts"),
        (0x28D90, 0x42698, "library block (owner decision 2026-12-25), the 3D library (strings I3D_I3C, I3D_BIN, I3D_I3M) built "
                           "with GCC 4.0: 0x28d90, the first function, and 0x423d0, 80 bytes from the end, match only with "
                           "gcc404d-O2; sources all through the range match only with GCC. The game's own code starts at "
                           "0x429a0; what lies between is open and stays outside"),
        (0x29692C, 0x29A468, "save data and MD5 library (owner decision 2026-12-25; strings PARAM.SFO, fatms0:): 0x29692c, the "
                             "first function, and 0x29a438, the last, match gcc171-O3; 26 sources match only with GCC, none only "
                             "with mwccpsp"),
    ],
    "hstp_trans_main.prx": [
        (0x1F888, 0x28DB8, "the same library as EBOOT.BIN 0x1f860-0x28d90"),
        (0x28DB8, 0x426C0, "the same library as EBOOT.BIN 0x28d90-0x42698"),
        (0x2A5BBC, 0x2A96F8, "the same library as EBOOT.BIN 0x29692c-0x29a468 (0xf290 higher)"),
    ],
}
# The sound library, built with -fno-strict-aliasing: the only ranges where gcc171n-O2 and gcc333xn-O2 are allowed.
NO_STRICT_ALIASING = {
    "EBOOT.BIN": [(0x74840, 0x86868, "the same library as hstp_trans_main.prx 0x76000-0x88028, 0x17c0 lower")],
    "hstp_trans_main.prx": [
        (0x76000, 0x88028, "sound library: 0x819cc and 0x82424 match gcc171 only with -fno-strict-aliasing; no gcc171 "
                           "source of the range changes with the flag (2026-12-25). It holds a few mwccpsp sources of 8 "
                           "to 20 bytes, which are no proof of game code: most match gcc171 too")],
}
# The 3D library, built with GCC 4.0 and -fno-strict-aliasing: gcc404n-* is allowed only in the units inside these bounds
# (owner decision 2026-12-25). Evidence: 0x2c38c, 0x2ccdc, 0x30428 and 0x3dab4 match only with the flag. From 0x31b48 on
# no accepted GCC source changes with it; before that two do (0x2ff6c, 0x30090), so those two files keep gcc404x.
NO_STRICT_ALIASING_GCC4 = {"EBOOT.BIN": (0x28D90, 0x42698), "hstp_trans_main.prx": (0x28DB8, 0x426C0)}
HDR = re.compile(r"/\*\s*HSTMATCH\s+(.*?)\*/", re.S)


def ins_from_zero(word: int) -> bool:
    """Allegrex `ins rt,$zero,pos,size`: SPECIAL3 (0x1f), function 0x04, rs = $zero."""
    return word >> 26 == 0x1F and word & 0x3F == 0x04 and (word >> 21) & 0x1F == 0


def functions(module: str) -> list[tuple[int, int]]:
    rows = []
    for line in (ROOT / "data" / f"functions-{module}.txt").read_text(encoding="utf-8").splitlines():
        if line.strip() and not line.startswith("#"):
            a, b = line.split()[:2]
            rows.append((int(a, 16), int(b, 16)))
    return rows


def source_cc(module: str, funcs: list[tuple[int, int]]) -> dict[int, str]:
    starts = [s for s, _ in funcs]
    import bisect
    cover: dict[int, str] = {}
    for p in (ROOT / "src" / MODULES[module]).rglob("*"):
        if p.suffix not in (".c", ".cpp"):
            continue
        m = HDR.search(p.read_text(encoding="utf-8", errors="replace")[:2000])
        if not m:
            continue
        h = {k: v.strip('"') for k, v in re.findall(r'(\w+)=("[^"]*"|\S+)', m.group(1))}
        s, e = int(h["start"], 16), int(h["end"], 16)
        for i in range(bisect.bisect_left(starts, s), len(starts)):
            if starts[i] >= e:
                break
            cover[starts[i]] = h.get("cc", "mwcc219")
    return cover


def units(module: str, pred: dict) -> list[dict]:
    funcs = functions(module)
    cover = source_cc(module, funcs)
    data, seg = M.module_bytes({}, module)
    out: list[dict] = []
    cur = None
    for fs, fe in funcs:
        off = seg["file_offset"] + fs - seg["start"]
        raw = data[off:off + fe - fs]
        words = struct.unpack(f"<{len(raw) // 4}I", raw[:len(raw) // 4 * 4])
        ins0 = any(ins_from_zero(w) for w in words)
        cc = cover.get(fs)
        p = pred.get(f"{module}:0x{fs:08x}")
        game = (not cc.startswith("gcc")) if cc is not None else (not ins0 and p is not None and p >= 0.5)
        if game:
            cur = None
            continue
        if cur is None:
            cur = {"start": fs, "end": fe, "functions": 0, "ins_functions": []}
            out.append(cur)
        cur["end"] = fe
        cur["functions"] += 1
        if ins0:
            cur["ins_functions"].append(f"0x{fs:08x}")
    return [dict(u, start=f"0x{u['start']:08x}", end=f"0x{u['end']:08x}") for u in out if u["ins_functions"]]


def evidence_units(module: str, table: dict = EVIDENCE_UNITS) -> list[dict]:
    funcs = functions(module)
    return [{"start": f"0x{lo:08x}", "end": f"0x{hi:08x}", "functions": sum(lo <= s and e <= hi for s, e in funcs),
             "ins_functions": [], "reason": reason} for lo, hi, reason in table.get(module, [])]


def merge(derived: list[dict], evidence: list[dict]) -> list[dict]:
    """Both kinds in address order, without the derived units that lie inside an evidence unit."""
    return sorted([u for u in derived if not any(e["start"] <= u["start"] and u["end"] <= e["end"] for e in evidence)]
                  + evidence, key=lambda u: u["start"])


def build() -> dict:
    pred = json.loads((ROOT / "try" / "family-predictions.json").read_text(encoding="utf-8"))["predictions"]
    all_units = {m: merge(units(m, pred), evidence_units(m)) for m in MODULES}
    return {"schema": SCHEMA,
            "meaning": "address ranges [start, end) of SDK and library code where the SDK-only GCC profiles are allowed (tools/hstgate.py)",
            "method": "tools/hstsdkunits.py (see its docstring)",
            "modules": all_units,
            "no_strict_aliasing": {m: evidence_units(m, NO_STRICT_ALIASING) for m in MODULES},
            "no_strict_aliasing_gcc4": {m: [{"start": u["start"], "end": u["end"]} for u in all_units[m]
                                            if lo <= int(u["start"], 16) and int(u["end"], 16) <= hi]
                                        for m, (lo, hi) in NO_STRICT_ALIASING_GCC4.items()}}


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args()
    doc = build()
    for m, us in doc["modules"].items():
        print(f"{m}: {len(us)} units, {sum(u['functions'] for u in us)} functions, "
              f"{sum(len(u['ins_functions']) for u in us)} with ins $zero")
    text = json.dumps(doc, indent=1) + "\n"
    if args.write:
        OUT.write_text(text, encoding="utf-8", newline="\n")
        print(f"wrote {OUT.relative_to(ROOT).as_posix()}")
    elif OUT.exists():
        same = OUT.read_text(encoding="utf-8") == text
        print("committed file " + ("matches" if same else "DIFFERS"))
        return 0 if same else 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
