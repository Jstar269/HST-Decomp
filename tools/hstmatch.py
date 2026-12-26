#!/usr/bin/env python3
"""Private HST decomp matcher: compile, link at the retail address, compare bytes exactly.
A source that compares equal but fails the fake-match gate (tools/hstgate.py: asm that emits instructions, data
directives, code-emitting pragmas, `extra=` in src/) is reported as EXACT_FAILS_GATE, never as EXACT.

Each source file starts with a header comment:
    /* HSTMATCH module=EBOOT.BIN start=0x001a4bc8 end=0x001a4c1c symbol=FUN_001a4bc8 lang=c99 */
Optional keys: rodata=0xADDR (place .rodata; data=, sdata=, sbss=, bss= and vtables= work the same way: `.vtables` is where
mwccpsp writes the virtual function tables of the classes a C++ source defines), extra="..." (experimental extra compiler flags;
a source that needs extra flags is reported as such, never as a profile match),
helpers=NAME@0xSTART-0xEND[,NAME@0xSTART-0xEND...] (same-file helpers at their OWN retail addresses, below).

Same-file helpers (`helpers=`). Retail compiled some functions in one translation unit with a `static` helper that sits
at a different, non-adjacent retail address; MWCC then schedules the caller with knowledge of the helper's body, so the
caller matches only when the helper is defined in the same source. mwccpsp emits every function in its own `.text`
section (all of them called `.text`), so such a source is linked with EACH function at its own retail address: the
matcher renames the function sections of a copy of the object (placed.o; section names only: no byte, relocation or
symbol changes, the same as `objcopy --rename-section` addressed by index) to .hst_fnN and gives each its address with
`--section-start`; the linker writes every relocation field, including the target's calls into the helper. Every
function the object defines must be the header symbol or a listed helper (UNPLACED_FUNCTION otherwise), each must be
alone in its section, and the file is EXACT only when EVERY function equals the retail bytes at its own address; a
helper that differs makes the whole file a MISMATCH. The header's start/end/symbol stay the target's: that range is
the one the source claims (the ledger counts a helper's bytes through its own one-function source).
A helper may also be a thunk the compiler wrote for a class with a virtual base, under the name it gives it:
`@112@304@__dt__9PulsePaneFv` (the base's offset in the object, the place of the correction in the base, the function).

Build: mwccpsp (decomp.me build, run with wibo in WSL) -> object; PSPDEV psp-ld links the object
with .text at `start` and defines only the object's undefined symbols from symbols/<module>.txt;
psp-objcopy extracts the bytes. The linked bytes must equal the retail bytes [start, end) exactly.
No masking: every relocated field is produced by the linker from the symbol map.

Usage: hstmatch.py [paths...]   (default: every source under src/)
"""
from __future__ import annotations

import argparse
import contextlib
import hashlib
import json
import os
import re
import shlex
import struct
import subprocess
import sys
import time
from pathlib import Path

if os.name == "nt":
    import msvcrt
else:
    import fcntl

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstconfig as CFG  # noqa: E402
import hstgate  # noqa: E402

# Machine-specific locations (campaign root, PSPDEV binutils, compiler kits) come from hst-config.json
# (see tools/hstconfig.py). They are looked up when first used, so `--help` and the local tools work
# without a configuration; `M.CAMPAIGN`, `M.PSPDEV_BIN`, `M.NATIVE`, `M.GCC_HOME` and `M.GCC_PROFILES` stay
# available to the other tools as lazy attributes.
PROFILE = {
    "build": "219",
    # Strength reduction is a per-object setting in the retail build (index-recompute loops cluster
    # in address runs, 3:1 minority): sources from those objects carry
    # `#pragma opt_strength_reduction off` themselves.
    "flags": '-c -O4,p -sdatathreshold 0',
}
# Older builds of the same compiler from the same kit, with the same flags: {cc= name: build}. For CodeWarrior's C++
# runtime only, which came to the game as a compiled library (owner decision 2026-12-25): tools/hstgate.py refuses them
# for every other function. A runtime function that build 219 reproduces too stays on build 219. 192 to 205 fit, not told
# apart: 192, 201 and 205 reproduce the whole block, 180 and 210 do not (docs/MWCC-NOTES.md, 2026-12-25).
OLDER_MWCC_BUILDS = {"mwcc205": "205"}
HEADER = re.compile(r"/\*\s*HSTMATCH\s+(.*?)\*/", re.S)
# SDK objects are GCC output: the decomp.me Sony psp-gcc kits (i386 Linux, native WSL copies under the
# configured gcc_home). Header `cc=<profile>` selects one; flags are provisional until the SDK profile is settled.
# -fno-merge-constants: GCC's mergeable literal sections (.rodata.cst4/8, .rodata.str1.4) become plain
# .rodata, which `rodata=` places; it changes section layout only, never the code (all GCC matches were
# re-verified with it).
# gcc131-O0 / gcc171-O0: unoptimized Sony SDK objects (`move s8,sp` frame pointer, every local homed in the frame,
# `j` between blocks); no -mext variant, because no known -O0 object uses ext/ins.
# gcc171n-O2 / gcc333xn-O2: the sound library, built with -fno-strict-aliasing; tools/hstgate.py refuses them outside
# that library's ranges in data/sdk-gcc4-units.json.
# gcc171a-O2: memcpy only (tools/hstgate.py). The option goes to the assembler and changes how it writes newlib's two
# assembly statements, `ulw` and `usw`; the compiler's output is that of gcc171-O2.
GCC_LIBRARY_PROFILES = {"gcc171l-O2": " -gstabs -fno-builtin", "gcc171n-O2": " -fno-strict-aliasing",
                        "gcc171a-O2": " -Wa,-march=allegrex2"}
GCC333_LIBRARY_PROFILES = {"gcc333xl-O2": " -gstabs -fno-builtin", "gcc333xb-O2": " -fno-builtin",
                           "gcc333xa-O2": " -fno-builtin -falign-loops=64",
                           "gcc333xn-O2": " -fno-strict-aliasing"}
GCC_PROFILE_NAMES = (frozenset(f"gcc{v}{x}-{o}" for v in ("131", "171") for o in ("O1", "O2", "O3", "Os")
                               for x in ("", "x"))  # gcc171x-*: Allegrex ext/ins enabled
                     | frozenset(f"gcc{v}-O0" for v in ("131", "171"))
                     # gcc171l-O2: how Sony built the C library of the 1.7.1 kit that the game links.
                     # -gstabs: a label at every source line, which keeps the assembler from filling a branch slot
                     # across a line; -fno-builtin: libc and libm call their own functions.
                     # LIBRARY code only (newlib sources): evidence in docs/GUIDE.md "Compiler profiles".
                     | frozenset(GCC_LIBRARY_PROFILES)
                     # gcc402x-*: SECONDARY profile (owner decision 2026-10-27): open-source GCC 4.0.2 + the pspdev
                     # Allegrex patch (2007 revision, -mpreferred-stack-boundary) + lbp-decomp's measured Allegrex
                     # tuning, built from GNU sources (provenance: the private compiler kit's PROVENANCE.json,
                     # "psp-gcc-4.0.2x"); it assembles with the Sony 1.3.1 kit's assembler through the kit's sony-as
                     # wrapper. Only for the functions a later Sony compiler built (duplicated epilogues, tail calls,
                     # no lhu narrowing); the gcc131/gcc171 profiles stay the defaults.
                     | frozenset(f"gcc402x-{o}" for o in ("O0", "O1", "O2", "O3", "Os"))
                     # gcc404x-*: SDK-ONLY profile (owner decision 2026-11-09): psp-gcc-4.0.4x, GCC 4.0.4 + the pspdev
                     # Allegrex patch + lbp-decomp's four measured Allegrex changes (tuning, scheduling, ins-from-zero,
                     # FPU transfer), the kit lbp-decomp adopted (its toolchain/gcc4/PROVENANCE.json, build
                     # "psp-gcc-4.0.4x"); the only profile that emits retail's `ins rt,$zero,pos,size`. tools/hstgate.py
                     # refuses it outside the Sony SDK units of data/sdk-gcc4-units.json (game code keeps mwccpsp).
                     | frozenset(f"gcc404x-{o}" for o in ("O0", "O1", "O2", "O3", "Os"))
                     # gcc404d-*: SDK-ONLY as well (2026-12-25): psp-gcc-4.0.4d, lbp-decomp's later build of the same
                     # GCC 4.0.4 (16 measured changes instead of 4). A profile of its own: gcc404x proofs stay as they are.
                     | frozenset(f"gcc404d-{o}" for o in ("O0", "O1", "O2", "O3", "Os"))
                     # gcc404n-*: gcc404d with -fno-strict-aliasing, for the display-list and model library only.
                     | frozenset(("gcc404n-O2", "gcc404n-Os"))
                     # gcc333x-*: SDK-ONLY (owner decision 2026-12-25): psp-gcc-3.3.3x, GNU GCC 3.3.3 + this project's
                     # Allegrex patch (toolchain/gcc33/). Without -mins-clear it writes the assembly of Sony's 1.7.1
                     # kit; -mins-clear adds the bit clear of the later Sony GCC 3.3 build, `ins rt,$zero,pos,size`.
                     # gcc333xl-O2 / gcc333xb-O2: the C library (newlib sources only), with and without line labels.
                     # gcc333xa-O2: the files of the C library built with -falign-loops=64 (exit, __getreent).
                     | frozenset(f"gcc333x-{o}" for o in ("O0", "O1", "O2", "O3", "Os"))
                     | frozenset(GCC333_LIBRARY_PROFILES))
GCC4_PROFILE_KIT = "gcc4_home"    # profile records of the open-source GCC profiles name their kit directory
_gcc_profiles: dict | None = None


def mwcc_build(cc: str) -> str | None:
    """The mwccpsp build of a cc= profile, or None when the profile is not mwccpsp."""
    return PROFILE["build"] if cc == "mwcc219" else OLDER_MWCC_BUILDS.get(cc)


def campaign_root() -> Path:
    return CFG.host_path("campaign_root")


def pspdev_bin() -> str:
    return CFG.wsl_path("pspdev_bin")


def native_dir() -> str:
    """WSL directory with the native-filesystem copy of wibo + builds/<build>/mwccpsp.exe."""
    return CFG.wsl_path("mwcc_native")


def gcc_home() -> str:
    return CFG.wsl_path("gcc_home")


def gcc4_home() -> str | None:
    """The gcc4_home setting, or None when it is not configured (only gcc402x/gcc404x/gcc404d/gcc333x sources need it)."""
    return CFG.get("gcc4_home") and CFG.wsl_path("gcc4_home")


def gcc_profiles() -> dict:
    global _gcc_profiles
    if _gcc_profiles is None:
        home = gcc_home()
        driver = f"{home}/psp-gcc-1.3.1/bin/psp-gcc"
        b = {"131": None, "171": f"{home}/psp-gcc-1.7.1/lib/gcc-lib/psp/3.3.3+allegrex-2.2.2-psp-1.7.1/"}
        _gcc_profiles = {f"gcc{v}{x}-{o}": {"driver": driver, "B": b[v], "flags": f"-{o} -G0 -fno-merge-constants{xf}"}
                         for v in b for o in ("O1", "O2", "O3", "Os") for x, xf in (("", ""), ("x", " -mext"))}
        _gcc_profiles.update({f"gcc{v}-O0": {"driver": driver, "B": b[v], "flags": "-O0 -G0 -fno-merge-constants"}
                              for v in b})
        _gcc_profiles.update({name: {"driver": driver, "B": b["171"], "flags": f"-O2 -G0 -fno-merge-constants{more}"}
                              for name, more in GCC_LIBRARY_PROFILES.items()})
        g4 = gcc4_home()
        _gcc_profiles.update({f"gcc402x-{o}": {"driver": f"{g4}/psp-gcc-4.0.2x/bin/psp-gcc" if g4 else None,
                                               "B": None, "kit": GCC4_PROFILE_KIT,
                                               "flags": f"-{o} -G0 -fno-merge-constants -mpreferred-stack-boundary=4"}
                              for o in ("O0", "O1", "O2", "O3", "Os")})
        _gcc_profiles.update({f"gcc404x-{o}": {"driver": f"{g4}/psp-gcc-4.0.4x/bin/psp-gcc" if g4 else None,
                                               "B": None, "kit": GCC4_PROFILE_KIT,
                                               "flags": f"-{o} -G0 -fno-merge-constants -mpreferred-stack-boundary=4"}
                              for o in ("O0", "O1", "O2", "O3", "Os")})
        _gcc_profiles.update({f"gcc404d-{o}": {"driver": f"{g4}/psp-gcc-4.0.4d/bin/psp-gcc" if g4 else None,
                                               "B": None, "kit": GCC4_PROFILE_KIT,
                                               "flags": f"-{o} -G0 -fno-merge-constants -mpreferred-stack-boundary=4"}
                              for o in ("O0", "O1", "O2", "O3", "Os")})
        for o in ("O2", "Os"):
            d = _gcc_profiles[f"gcc404d-{o}"]
            _gcc_profiles[f"gcc404n-{o}"] = d | {"flags": d["flags"] + " -fno-strict-aliasing"}
        g333 = {f"gcc333x-{o}": f"-{o}" for o in ("O0", "O1", "O2", "O3", "Os")}
        _gcc_profiles.update({name: {"driver": f"{g4}/psp-gcc-3.3.3x/bin/psp-gcc" if g4 else None,
                                     "B": None, "kit": GCC4_PROFILE_KIT,
                                     "flags": f"{o} -G0 -fno-merge-constants -mext -mins-clear"
                                              f"{GCC333_LIBRARY_PROFILES.get(name, '')}"}
                              for name, o in (g333 | dict.fromkeys(GCC333_LIBRARY_PROFILES, "-O2")).items()})
        assert set(_gcc_profiles) == GCC_PROFILE_NAMES
    return _gcc_profiles


def __getattr__(name: str):  # PEP 562: lazy module attributes (the old constants)
    getters = {"CAMPAIGN": campaign_root, "PSPDEV_BIN": pspdev_bin, "NATIVE": native_dir, "GCC_HOME": gcc_home,
               "GCC_PROFILES": gcc_profiles}
    if name in getters:
        return getters[name]()
    raise AttributeError(f"module {__name__!r} has no attribute {name!r}")


def to_wsl(path: Path) -> str:
    p = str(path.resolve()).replace("\\", "/")
    return f"/mnt/{p[0].lower()}{p[2:]}"


def build_key(path: Path) -> str:
    """The directory name of one source's build products under build/<module>/: `<folder>__<stem>__<digest>`, the
    digest being the first 10 hex digits of the SHA-1 of the source's path (relative to the checkout when inside it,
    so a lane and the main tree use the same key for the same file; absolute otherwise; case-folded on Windows).
    `<folder>__<stem>` alone gave try/gen-a1/v0/FUN_x.c and try/gen-a2/v0/FUN_x.c one directory, so each could read
    the other's text.bin. tools/hstxverify.py has its own copy (it must not import this module); the tests keep them
    equal."""
    p = Path(path).resolve()
    try:
        ident = p.relative_to(ROOT).as_posix()
    except ValueError:
        ident = p.as_posix()
    digest = hashlib.sha1(os.path.normcase(ident).encode("utf-8")).hexdigest()[:10]
    return f"{p.parent.name}__{p.stem}__{digest}"


# Header values that reach a shell command line or a build path are checked here, so that no header can run a command
# or write outside build/: `lang` is one of the languages the compilers take, `module` is a plain file name (no path
# separator, no shell metacharacter, not `.`/`..`), and every `extra=` token is a single compiler option with no path
# and no shell metacharacter (it is still shell-quoted where it is used).
LANGS = ("c", "c99", "c++")
MODULE_NAME = re.compile(r"[A-Za-z0-9_][A-Za-z0-9_.+-]*")
EXTRA_FLAG = re.compile(r"-[A-Za-z0-9][A-Za-z0-9_+=,.:-]*")


def extra_flags(value: str, path: Path | str = "") -> list[str]:
    """The `extra=` header value as a list of compiler options; ValueError for anything that is not one."""
    try:
        tokens = shlex.split(value)
    except ValueError as e:
        raise ValueError(f"{path}: bad extra= value {value!r} ({e})") from None
    for t in tokens:
        if not EXTRA_FLAG.fullmatch(t):
            raise ValueError(f"{path}: extra= token {t!r} is not a plain compiler option")
    return tokens


def extra_args(h: dict) -> str:
    """The header's `extra=` options for a shell command line, each one quoted."""
    return " ".join(shlex.quote(t) for t in extra_flags(h.get("extra", "")))


def parse_header(path: Path) -> dict:
    m = HEADER.search(path.read_text(encoding="utf-8", errors="replace")[:2000])
    if not m:
        raise ValueError(f"{path}: missing HSTMATCH header")
    fields = dict(re.findall(r'(\w+)=("[^"]*"|\S+)', m.group(1)))
    fields = {k: v.strip('"') for k, v in fields.items()}
    for key in ("module", "start", "end", "symbol"):
        if key not in fields:
            raise ValueError(f"{path}: header lacks {key}")
    if not MODULE_NAME.fullmatch(fields["module"]):
        raise ValueError(f"{path}: module={fields['module']!r} is not a module file name")
    fields["start"] = int(fields["start"], 16)
    fields["end"] = int(fields["end"], 16)
    fields.setdefault("lang", "c++" if path.suffix == ".cpp" else "c99")
    if fields["lang"] not in LANGS:
        raise ValueError(f"{path}: lang={fields['lang']!r} is not one of {', '.join(LANGS)}")
    if "extra" in fields:
        extra_flags(fields["extra"], path)
    if "helpers" in fields:
        fields["helpers"] = parse_helpers(fields["helpers"], fields, path)
    return fields


# a function, or a thunk of a virtual base under the compiler's own name, @<offset>@<offset>@<function>: `@` in no other form
HELPER = re.compile(r"((?:@[1-9][0-9]*@[1-9][0-9]*@)?[A-Za-z_]\w*)@(0x[0-9A-Fa-f]{1,8})-(0x[0-9A-Fa-f]{1,8})")


def parse_helpers(value: str, h: dict, path: Path | str = "") -> list[tuple[str, int, int]]:
    """`helpers=NAME@0xSTART-0xEND,...` -> [(name, start, end)]: same-file functions placed at their own retail
    addresses. Ranges are word-aligned, non-empty, and overlap neither the target's range nor each other."""
    out: list[tuple[str, int, int]] = []
    for item in value.split(","):
        m = HELPER.fullmatch(item.strip())
        if not m:
            raise ValueError(f"{path}: bad helpers= entry {item!r} (want NAME@0xSTART-0xEND)")
        name, s, e = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
        if not s < e or s % 4 or e % 4:
            raise ValueError(f"{path}: helper {name} has a bad range [0x{s:08x}, 0x{e:08x})")
        out.append((name, s, e))
    spans = [(h["symbol"], h["start"], h["end"])] + out
    names = [n for n, _s, _e in spans]
    if len(set(names)) != len(names):
        raise ValueError(f"{path}: helpers= repeats a function name")
    ordered = sorted(spans, key=lambda t: t[1])
    for (n1, _s1, e1), (n2, s2, _e2) in zip(ordered, ordered[1:]):
        if s2 < e1:
            raise ValueError(f"{path}: helper ranges overlap ({n1} and {n2})")
    return out


def placed_functions(h: dict) -> list[tuple[str, int, int]]:
    """(symbol, start, end) of every function a source places: the target first, then its helpers."""
    return [(h["symbol"], h["start"], h["end"])] + list(h.get("helpers") or [])


EXTRA_SYMBOLS: list[Path] = []  # --symbols-extra: candidate entries tried for one run only


def load_symbols(module: str, include_extra: bool = True) -> dict[str, int]:
    """The symbol map of a module (symbols/<module>.txt, then the --symbols-extra files unless include_extra is
    False). A name that carries its address (FUN_/DAT_/LAB_/PTR_/jtbl_xxxxxxxx) may only be bound to that address."""
    out: dict[str, int] = {}
    for path in [ROOT / "symbols" / f"{module}.txt", *(EXTRA_SYMBOLS if include_extra else [])]:
        if not path.exists():
            continue
        for line in path.read_text(encoding="utf-8").splitlines():
            line = line.split("#", 1)[0].strip()
            if not line:
                continue
            m = re.fullmatch(r"(\S+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;?", line)
            if not m:
                raise ValueError(f"bad symbol line in {path}: {line}")
            name, value = m.group(1), int(m.group(2), 16)
            named = default_address(name)
            if named is not None and named != value:
                raise ValueError(f"symbol {name} = 0x{value:08x} in {path} contradicts the address its name carries "
                                 f"(0x{named:08x})")
            if name in out and out[name] != value:
                raise ValueError(f"conflicting symbol {name} in {path}")
            out[name] = value
    return out


def default_address(name: str) -> int | None:
    """FUN_/DAT_/LAB_ names carry their address; everything else must be in the symbol map."""
    m = re.fullmatch(r"(?:FUN|DAT|LAB|PTR|jtbl)_([0-9a-fA-F]{8})", name)
    return int(m.group(1), 16) if m else None


def elf_sections(obj: bytes):
    shoff, = struct.unpack_from("<I", obj, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", obj, 0x2E)
    secs = [struct.unpack_from("<IIIIIIIIII", obj, shoff + i * shentsize) for i in range(shnum)]
    names = secs[shstrndx]
    named = []
    for s in secs:
        n = obj[names[4] + s[0]:obj.index(b"\0", names[4] + s[0])].decode()
        named.append((n, s))
    return named


def elf_symbols(obj: bytes):
    secs = [s for _, s in elf_sections(obj)]
    symtab = next(s for s in secs if s[1] == 2)
    strtab = secs[symtab[6]]
    for i in range(symtab[5] // 16):
        st_name, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", obj, symtab[4] + i * 16)
        name = obj[strtab[4] + st_name:obj.index(b"\0", strtab[4] + st_name)].decode()
        yield name, value, size, info, shndx


STT_FUNC = 2


def function_sections(obj: bytes, funcs: list[tuple[str, int, int]]) -> tuple[dict[int, tuple[str, int, int]], str]:
    """For a `helpers=` source: {.text section index: (symbol, start, end)} for every placed function, or ({}, why)
    when the object cannot be placed function by function: a function missing, defined twice, not alone at the start
    of its own section, or a non-empty .text section (a function) that the header does not place."""
    sections = elf_sections(obj)
    text = {i for i, (n, s) in enumerate(sections) if n == ".text" and s[1] == 1}
    nonempty = {i for i in text if sections[i][1][5]}
    symbols = list(elf_symbols(obj))
    out: dict[int, tuple[str, int, int]] = {}
    for f in funcs:
        hits = [(v, sh) for n, v, sz, info, sh in symbols if n == f[0] and sh in text]
        if len(hits) != 1:
            return {}, f"{f[0]} is {'not defined' if not hits else 'defined more than once'} in a .text section"
        value, sh = hits[0]
        others = sorted({n for n, v, sz, info, x in symbols if x == sh and n and n != f[0] and info & 15 == STT_FUNC})
        if value != 0 or others or sh in out:
            return {}, (f"{f[0]} shares its .text section with {', '.join(others) or 'other code'}: helpers= needs one "
                        "section per function (mwccpsp)")
        out[sh] = f
    rest = sorted(nonempty - set(out))
    if rest:
        names = sorted({n for n, v, sz, info, sh in symbols if sh in rest and n and info & 15 == STT_FUNC})
        return {}, (f"{', '.join(names) or f'{len(rest)} .text section(s)'} defined but not placed: list every function "
                    "of the file in helpers= (NAME@0xSTART-0xEND)")
    return out, ""


def rename_sections(obj: bytes, names: dict[int, str]) -> bytes:
    """A copy of the relocatable object with the sections at the given indices renamed. Only the section-name string
    table (appended anew at the end of the file) and those sections' sh_name fields change: section contents,
    relocations and symbols are untouched (objcopy --rename-section cannot address one of several `.text` sections)."""
    shoff, = struct.unpack_from("<I", obj, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", obj, 0x2E)
    hdr = lambda i: shoff + i * shentsize  # noqa: E731
    st_off, st_size = struct.unpack_from("<II", obj, hdr(shstrndx) + 16)
    table = bytearray(obj[st_off:st_off + st_size])
    out = bytearray(obj)
    for i, name in sorted(names.items()):
        if not 0 < i < shnum or i == shstrndx:
            raise ValueError(f"cannot rename section {i}")
        struct.pack_into("<I", out, hdr(i), len(table))
        table += name.encode("ascii") + b"\0"
    out += b"\0" * (-len(out) % 4)
    struct.pack_into("<II", out, hdr(shstrndx) + 16, len(out), len(table))
    out += table
    return bytes(out)


def linked_section(elf: bytes, name: str):
    """(address, contents) of the linked section `name`, or None."""
    for n, s in elf_sections(elf):
        if n == name:
            return s[3], (elf[s[4]:s[4] + s[5]] if s[1] != 8 else b"")
    return None


def word_diffs(body: bytes, target: bytes) -> list[int]:
    return [i for i in range(max(len(body), len(target)) // 4) if body[i * 4:i * 4 + 4] != target[i * 4:i * 4 + 4]]


def module_bytes(cache: dict, module: str):
    if module not in cache:
        if "_ledger" not in cache:
            campaign = campaign_root()
            cache["_ledger"] = json.loads((campaign / "ledger" / "campaign.json").read_text(encoding="utf-8-sig"))
            cache["_selection"] = json.loads((campaign / "inputs" / "revision-selection.json").read_text(encoding="utf-8-sig"))
        mod = next(m for m in cache["_ledger"]["modules"] if m["name"] == module)
        data = (Path(cache["_selection"]["roots"][mod["input"]["root"]]) / mod["input"]["path"]).read_bytes()
        seg = next(s for s in mod["load_segments"] if s["flags"] & 1)
        cache[module] = (data, seg)
    return cache[module]


PLACED_WITH_CONTENTS = (".rodata", ".data", ".sdata", ".vtables")


def target_references(obj: bytes, h: dict):
    """(undefined names, section names) that relocations INSIDE the compared function and the placed sections refer to, or
    (None, None) when that cannot be determined (then every name and section is required, as before).
    The compared function is the header symbol, over max(its size, the header span)."""
    sections = elf_sections(obj)
    names = [n for n, _ in sections]
    if ".text" not in names:
        return None, None
    symbols = list(elf_symbols(obj))
    if h.get("helpers"):
        # every function of a helpers= source is placed and compared: every .text relocation counts
        span_of = {i: (0, 1 << 32) for i, (n, s) in enumerate(sections) if n == ".text" and s[1] == 1}
    else:
        ti = names.index(".text")
        sym = next(((v, s) for n, v, s, i, sh in symbols if n == h["symbol"] and sh == ti), None)
        if sym is None:
            return None, None
        if h["end"] - h["start"] > sym[1] and sum(1 for n, s in sections if n == ".text" and s[1] == 1 and s[5]) > 1:
            # a multi-function run: the compared span runs on into the object's later .text sections (mwccpsp gives
            # every function its own), whose relocations this per-section scan does not place in the span
            return None, None
        span_of = {ti: (sym[0], sym[0] + max(sym[1], h["end"] - h["start"]))}
    # a section the header places is compared as a whole, so what it refers to counts as well: a virtual function that
    # only a placed .vtables names must have an address (as a placeholder, 0, it would equal retail's slot of a pure one)
    span_of |= {i: (0, 1 << 32) for i, (n, _s) in enumerate(sections)
                if n in PLACED_WITH_CONTENTS and n.strip(".") in h}
    ref_names, ref_sections = set(), set()
    for n, s in sections:
        if s[1] != 9 or s[7] not in span_of:  # SHT_REL applying to a compared section
            continue
        lo, hi = span_of[s[7]]
        for k in range(s[5] // 8):
            off, info = struct.unpack_from("<II", obj, s[4] + k * 8)
            if not lo <= off < hi:
                continue
            name, value, size, sinfo, shndx = symbols[info >> 8]
            if shndx == 0:
                ref_names.add(name)
            elif 0 < shndx < len(names):
                ref_sections.add(names[shndx])
    if any(s[1] == 4 and s[7] in span_of for _, s in sections):  # SHT_RELA: not produced by these compilers
        return None, None
    return ref_names, ref_sections


def placed_section_differs(h: dict, out: Path, data: bytes, seg: dict, expected: list[str]) -> str:
    """'' when every placed section with contents equals the retail bytes at its header address."""
    for sec in expected:
        key = sec.strip(".")
        blob = out / f"{key}.bin"
        if not blob.exists():
            return f"{sec} was not extracted"
        ours = blob.read_bytes()
        addr = int(h[key], 16)
        off = seg["file_offset"] + addr - seg["start"]
        if data[off:off + len(ours)] != ours:
            return f"{sec} ({len(ours)} bytes at 0x{addr:08x}) differs from retail"
    return ""


def compare_placed(h: dict, out: Path, data: bytes, seg: dict, placement: list, expected: list[str]) -> tuple[str, str, int | None]:
    """(status, detail, differing words) of a helpers= source: every function, read from its own linked section, must
    sit at its retail address and equal the retail bytes there. A section shorter than its range is followed by the
    linker's zero fill (as between any two input sections), so the rest of the range must be zero in retail too. Writes
    text.bin/target.bin for the target and helper-<name>.bin/.target.bin for each helper (tools/hstdiff.py)."""
    elf_path = out / "linked.elf"
    if not elf_path.exists():
        return "LINK_FAILED", read_log(out / "link.log", "link"), None
    elf = elf_path.read_bytes()
    where: dict[str, list[int]] = {}
    for n, v, s, i, sh in elf_symbols(elf):
        if sh != 0 and n:
            where.setdefault(n, []).append(v)
    total, parts = 0, []
    for sec, sym, start, end in placement:
        got = linked_section(elf, sec)
        if got is None or got[0] != start or where.get(sym) != [start]:
            at = f"0x{where[sym][0]:x}" if where.get(sym) else "nowhere"
            return "MISPLACED", f"{sym} linked at {at}, not at its retail address 0x{start:08x}", None
        span = end - start
        body = got[1] + bytes(max(0, span - len(got[1])))
        off = seg["file_offset"] + start - seg["start"]
        target = data[off:off + span]
        stem = "text" if sym == h["symbol"] else f"helper-{sym}"
        (out / f"{stem}.bin").write_bytes(body)
        ((out / "target.bin") if sym == h["symbol"] else (out / f"{stem}.target.bin")).write_bytes(target)
        diffs = word_diffs(body, target)
        total += len(diffs)
        if sym == h["symbol"]:
            parts.insert(0, f"{len(body)//4}/{span//4} words; {len(diffs)} differ"
                         + (f"; first at +0x{diffs[0]*4:x}" if diffs else ""))
        elif diffs:
            parts.append(f"helper {sym}@0x{start:08x}: {len(body)//4}/{span//4} words; {len(diffs)} differ; "
                         f"first at +0x{diffs[0]*4:x}")
    if total:
        return "MISMATCH", "; ".join(parts), total
    section_diff = placed_section_differs(h, out, data, seg, expected)
    if section_diff:
        return "SECTION_MISMATCH", section_diff, 0
    return "EXACT", "", 0


WSL_NOT_ANSWERING = "Wsl/Service/0x8007274c"     # "connection attempt failed": the service did not answer
WSL_CONNECT_ATTEMPTS = 3
WSL_FAILURE = re.compile(r"Wsl/[A-Za-z]+/(?:[A-Za-z]+/)?0x[0-9A-Fa-f]+|The Windows Subsystem for Linux instance has terminated")


class ToolFailure(RuntimeError):
    """The machinery under the matcher failed (wsl.exe did not answer): the run stops and reports no result, not even
    for the batches it finished. This is not a result about any source, so it is never turned into a per-source
    status."""


# Time limit of one compile job or one link line (the campaign driver, toolchain/drivers/mwcc_wibo_link.py, bounds each
# of its steps the same way). A step that runs out of time is a ToolFailure: the run stops, aloud, and its build
# directory locks are released, instead of a hung wibo/mwccpsp or WSL instance blocking this run and every run on the
# same sources forever.
STEP_TIMEOUT_SECONDS = 120
WSL_RETURN_GRACE_SECONDS = 60     # wsl.exe itself must return this long after the Linux-side limit killed the step


def step_timeout(jobs: int, parallel: int = 1) -> int:
    """Seconds allowed for `jobs` jobs run `parallel` at a time, plus one job's time for the WSL start."""
    return STEP_TIMEOUT_SECONDS * (-(-max(jobs, 1) // max(parallel, 1)) + 1)


def run_wsl(lines: list[str], name: str, native: str | None = None, timeout: int | None = None) -> int:
    # Per-process script names, so independent runs (on different sources) can overlap. `native` is exported
    # as $N for the MWCC command lines. `timeout` (seconds) bounds the step: the Linux side runs it under coreutils
    # `timeout`, which kills the step's whole process group, and wsl.exe must return within a grace period after it.
    # Returns the script's exit status; a wsl.exe failure raises ToolFailure.
    script = ROOT / "build" / f"{name}.{os.getpid()}.sh"
    prologue = ["#!/bin/sh"] + (["export N=" + native] if native else [])
    script.parent.mkdir(parents=True, exist_ok=True)
    script.write_text("\n".join(prologue + lines) + "\n", encoding="utf-8", newline="\n")
    limit = ["timeout", "-k", "10", str(timeout)] if timeout is not None else []
    try:
        for attempt in range(WSL_CONNECT_ATTEMPTS):
            started = time.monotonic()
            try:
                done = subprocess.run(["wsl.exe", "-e", *limit, "sh", to_wsl(script)], check=False,
                                      stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                      timeout=None if timeout is None else timeout + WSL_RETURN_GRACE_SECONDS)
            except subprocess.TimeoutExpired:
                raise ToolFailure(f"the {name} step did not finish within {timeout}s and wsl.exe did not return: "
                                  "no result of this run is reported") from None
            if timeout is not None and done.returncode == 124 and time.monotonic() - started >= timeout:
                raise ToolFailure(f"the {name} step did not finish within {timeout}s (a hung compiler, linker or WSL "
                                  "instance): it was stopped, and no result of this run is reported")
            # wsl.exe's own errors (service timeout, instance terminated) are UTF-16 text on its output; the compiler's
            # diagnostics go to the per-source logs, so what comes back here is wsl.exe's (and objcopy's, link step)
            err = done.stdout or b""
            text = err.decode("utf-16-le", errors="replace") if b"\0" in err[:8] else err.decode("utf-8", errors="replace")
            if text.strip():
                sys.stderr.write(text if text.endswith("\n") else text + "\n")
            if not (done.returncode in (-1, 0xFFFFFFFF) or WSL_FAILURE.search(text)):
                return done.returncode
            # Only a failure to CONNECT to the WSL service (the script never started: nothing ran, nothing to hide)
            # is waited out, aloud and a few times; any other wsl.exe failure, or the last attempt, stops the run.
            if WSL_NOT_ANSWERING in text and attempt + 1 < WSL_CONNECT_ATTEMPTS:
                wait = 10 * 3 ** attempt
                print(f"hstmatch: wsl.exe did not answer (the {name} step has not started); waiting {wait}s "
                      f"(attempt {attempt + 1}/{WSL_CONNECT_ATTEMPTS})", file=sys.stderr, flush=True)
                time.sleep(wait)
                continue
            raise ToolFailure(f"wsl.exe failed during the {name} step (exit {done.returncode}): {text.strip()[:300]}")
    finally:
        script.unlink(missing_ok=True)
    raise ToolFailure(f"wsl.exe failed during the {name} step")      # not reached: the last attempt raises above


# --------------------------------------------------------------------------------------------------------------
# Every compile reads copies on WSL's own disk. In place, wibo looks each file up in a directory of thousands of sources
# through the /mnt/c mount: 2 s for a compile that takes 0.02 s (2026-12-22), and an out-of-memory crash under load.
# A copy is compared with a recorded SHA-256 on the Linux side before any compiler runs: the include/ tree once per batch
# (the whole file list and every hash, stage_include), each source in its own job (stage_source). The expected hashes
# are those the caller gives with --expect (tools/hstpromote.py: the ones the proof and the toolchain lock record), else
# the ones of the files as Windows reads them.
STAGE_FAILED = 96                       # exit status of a batch whose copy of include/ is not the recorded tree
INCLUDE_NOT_COPIED = 95                 # and of one that could not make the copy: no compile has started
BATCH_ENDED = (0, 123)                  # xargs ran every job (123: some failed; each source's own files are judged)
INCLUDE_LOST = "include/ was not copied into WSL"
NO_TEMP = "compile job: mktemp failed"  # the whole compile.log of a job that never reached a compiler
NOT_COPIED = "compile job: the source could not be copied into WSL"
NOT_RECORDED = "compile job: the copy in WSL is not the recorded source"
STAGE_NAME = re.compile(r"[\w./+-]+")


def include_hashes(root: Path) -> dict[str, str]:
    """{path from the repository root: SHA-256} of every file below include/; an unreadable one raises."""
    def fail(error: OSError) -> None:
        raise error
    return {(Path(d) / n).relative_to(root).as_posix(): hashlib.sha256((Path(d) / n).read_bytes()).hexdigest()
            for d, _dirs, files in os.walk(root / "include", onerror=fail) for n in files}


def stage_include(run: list[str], root: Path, include: dict[str, str], manifest: Path) -> list[str]:
    """The lines of a batch script: copy include/ to $HSTINC (INCLUDE_NOT_COPIED when that fails), refuse the batch
    (STAGE_FAILED) unless its files are exactly those of `include` with those hashes, run the lines `run` and keep the exit
    status of the last one, then compare the copy once more: it must still be that tree after the last compile."""
    names = {n.removeprefix("include/"): sha for n, sha in include.items()}
    bad = [n for n in include if not n.startswith("include/") or not STAGE_NAME.fullmatch(n)]
    if bad or not include:
        raise ToolFailure(f"include/ cannot be staged: {bad[:3] or 'no file is recorded'}")
    manifest.write_text("".join(f"{names[n]}  ./{n}\n" for n in sorted(names)), encoding="ascii", newline="\n")
    m = shlex.quote(to_wsl(manifest))
    return [f"HSTINC=$(mktemp -d /tmp/hstinc.XXXXXX) || {{ echo '{INCLUDE_LOST}: mktemp failed'; exit {INCLUDE_NOT_COPIED}; }}",
            f'stop() {{ echo "include/ in WSL is not the recorded one: $1 (left $HSTINC)"; exit {STAGE_FAILED}; }}',
            f"cp -r {shlex.quote(to_wsl(root / 'include'))}/. \"$HSTINC/\" || "
            f"{{ echo \"{INCLUDE_LOST}: cp failed (left $HSTINC)\"; exit {INCLUDE_NOT_COPIED}; }}",
            "same() {",
            f"[ \"$(cd \"$HSTINC\" && find . ! -type d | LC_ALL=C sort)\" = \"$(cut -c67- {m})\" ] || "
            "stop \"a file is missing or extra$1\"",
            f"(cd \"$HSTINC\" && sha256sum --strict --status -c {m}) || stop \"a file differs$1\"", "}",
            "same ''", "export HSTINC", *run, "s=$?", "same ' after the last compile'",
            # only the listed files, by name, then the empty directories
            f"(cd \"$HSTINC\" && cut -c67- {m} | tr '\\n' '\\0' | xargs -0 rm -f --)",
            'find "$HSTINC" -depth -type d -exec rmdir {} \\;', "exit $s"]


def stage_source(src: Path, sha: str, log: str, tag: str) -> str:
    """The start of a compile job: copy `src` alone into a directory $t of its own and stop unless the copy has the hash
    `sha`. `log` is the job's compile.log, quoted; it then holds one of the messages above and nothing else is left."""
    if not STAGE_NAME.fullmatch(src.name):
        raise ToolFailure(f"{src.name}: not a name that can be staged")
    return (f"t=$(mktemp -d /tmp/{tag}.XXXXXX) || {{ echo '{NO_TEMP}' > {log}; exit 1; }}; "
            f"cp {shlex.quote(to_wsl(src))} $t/ || {{ echo \"{NOT_COPIED} (left $t)\" > {log}; exit 1; }}; "
            f"(cd $t && echo '{sha}  {src.name}' | sha256sum --strict --status -c) || "
            f"{{ echo \"{NOT_RECORDED} (left $t)\" > {log}; exit 1; }}; ")


def read_log(path: Path, step: str) -> str:
    """The last 600 characters of a step's log. A log that is not there means the step did not run (or its output was
    removed): said so, never a crash that leaves the caller with no status line at all."""
    try:
        return path.read_text(errors="replace")[-600:]
    except FileNotFoundError:
        return f"(no {path.name}: the {step} step produced no output)"


# The compiler process itself died (wibo/mwccpsp abort, out of memory) instead of reporting a diagnostic: a fact about
# the machine, not about the source. Reported as its own status so that no caller reads it as a result for the source.
COMPILER_CRASH = re.compile(r"terminate called|Aborted|core dumped|Segmentation fault|Bus error|\bKilled\b|Out of memory")


def _try_lock(fh) -> bool:
    try:
        if os.name == "nt":
            fh.seek(0)
            msvcrt.locking(fh.fileno(), msvcrt.LK_NBLCK, 1)
        else:
            fcntl.flock(fh, fcntl.LOCK_EX | fcntl.LOCK_NB)
        return True
    except OSError:
        return False


# Sources per locked batch. Each build directory lock is an open file, so a run that held every source's lock at once
# stopped with "Too many open files" past the descriptor limit (8,192 per process on Windows, often a soft limit of
# 1,024 on Linux) once `--all` covered about 15,900 sources (HST-Decomp #124). A run works through its sources in
# batches of this size and holds only the current batch's locks. tools/hstpromote.py's calls of 300 are one batch.
LOCK_BATCH = 500


@contextlib.contextmanager
def build_dir_locks(lock_dir: Path, keys: list[str]):
    """Hold an exclusive lock on every build directory key of one batch, for the batch's whole build. A build
    directory (build/<module>/<key>/) is wiped when its batch starts and read when it ends, so two overlapping runs on
    the same source used to delete each other's obj.o and logs mid-compile (one of them then failed with no status
    line). The second run now waits for the first one to finish that source's batch. The locks are OS file locks:
    they vanish with the process, so a killed run leaves nothing stale. They are taken in sorted order, and a run
    releases one batch's locks before it takes the next batch's, so two runs over overlapping sets cannot
    deadlock."""
    held = []
    try:
        for key in sorted(set(keys)):
            path = lock_dir / f"{key}.lock"
            path.parent.mkdir(parents=True, exist_ok=True)
            fh = open(path, "a+b")
            held.append(fh)
            waited = 0.0
            while not _try_lock(fh):
                if waited == 0.0:
                    print(f"hstmatch: waiting for another run that is building {key} ...", file=sys.stderr, flush=True)
                time.sleep(0.2)
                waited += 0.2
        yield
    finally:
        for fh in held:
            fh.close()      # closing releases the OS lock


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("paths", nargs="*", type=Path)
    # AGENTS.md (Shared resources): 4 at most for agents; a higher value is an explicit choice of the caller
    ap.add_argument("--parallel", type=int, default=4)
    ap.add_argument("--quiet", action="store_true")
    ap.add_argument("--json", type=Path)
    ap.add_argument("--all", action="store_true", help="rebuild every source under src/")
    ap.add_argument("--flags", help="experimental: override the profile flags (results are not profile matches)")
    ap.add_argument("--symbols-extra", type=Path, action="append", default=[],
                    help="extra 'name = 0xaddr;' entries for this run (results are not committed symbols)")
    ap.add_argument("--expect", type=Path, help="JSON {sources: {path: sha256}, include: {path: sha256}}: compile only "
                                                "copies with these hashes (default: the files as they are now)")
    args = ap.parse_args()
    args.expected = json.loads(args.expect.read_text(encoding="utf-8")) if args.expect else None
    if args.parallel < 1:
        ap.error("--parallel must be at least 1")
    EXTRA_SYMBOLS.extend(args.symbols_extra)
    flags = args.flags if args.flags is not None else PROFILE["flags"]
    if not args.paths and not args.all:
        raise SystemExit("no sources given: pass files, or --all to rebuild every source under src/ "
                         "(a full rebuild shares build/ with any concurrent run)")
    paths = args.paths or sorted(p for p in (ROOT / "src").rglob("*") if p.suffix in (".c", ".cpp"))
    jobs = []
    keys = []
    # HSTMATCH_BUILD_ROOT: a different directory for the build products (tools/hstpromote.py gives every verification
    # run a fresh one, so no artifact of an earlier run can be read); the comparison is the same
    build_root = Path(os.environ["HSTMATCH_BUILD_ROOT"]) if os.environ.get("HSTMATCH_BUILD_ROOT") else ROOT / "build"
    for p in paths:
        h = parse_header(p)
        out = build_root / h["module"] / build_key(p)
        keys.append(f"{h['module']}/{build_key(p)}")
        jobs.append((p, h, out))
    # one run at a time per build directory: the wipe below and everything after it happen under the lock, which is
    # held for one batch of LOCK_BATCH sources at a time (an empty run is one empty batch, as before)
    summary: list[dict] = []
    caches: dict = {}
    for i in range(0, max(len(jobs), 1), LOCK_BATCH):
        batch = jobs[i:i + LOCK_BATCH]
        with build_dir_locks(build_root / ".locks", keys[i:i + LOCK_BATCH]):
            for p, h, out in batch:
                out.mkdir(parents=True, exist_ok=True)
                for f in out.glob("*"):
                    f.unlink()
            summary += build_and_compare(args, flags, batch, caches)
    return report(args, flags, summary)


def expected_sha(expected: dict | None, p: Path) -> str:
    """The SHA-256 a staged copy of `p` must have: the caller's record (--expect), else the file as it is now."""
    if expected is None:
        return hashlib.sha256(p.read_bytes()).hexdigest()
    name = p.resolve().relative_to(ROOT.resolve()).as_posix()
    if name not in expected["sources"]:
        raise SystemExit(f"{name}: --expect records no hash for it")
    return expected["sources"][name]


def build_and_compare(args, flags: str, jobs: list, caches: dict | None = None) -> list[dict]:
    """Compile, link and compare one batch of sources; one summary row per source, in the order of `jobs`. `caches`
    keeps the symbol maps and retail modules read for one batch for the run's next ones."""
    caches = {} if caches is None else caches
    # 1. compile (parallel)
    cmds = []
    native = None
    for p, h, out in jobs:
        extra = extra_args(h)
        log = shlex.quote(to_wsl(out / 'compile.log'))
        obj = shlex.quote(to_wsl(out / 'obj.o'))
        cc = h.get("cc", "mwcc219")
        if cc in GCC_PROFILE_NAMES:
            g = gcc_profiles()[cc]
            if g["driver"] is None:
                raise SystemExit(f"{p}: cc={cc} needs the gcc4_home setting (hst-config.json)")
            gflags = args.flags if args.flags is not None else g["flags"]
            lang = "-x c++" if h["lang"] == "c++" else "-x c"
            bprefix = f"-B {g['B']} " if g["B"] else ""
            compiler = f"{g['driver']} {bprefix}-c {gflags} {lang}"
        elif mwcc_build(cc) is None:
            raise SystemExit(f"{p}: unknown compiler profile cc={cc}")
        else:
            native = native_dir()
            compiler = (f"MWCIncludes=$HSTINC $N/wibo $N/builds/{mwcc_build(cc)}/mwccpsp.exe {flags} "
                        f"-lang {shlex.quote(h['lang'])}")
        cmds.append(f"{stage_source(p, expected_sha(getattr(args, 'expected', None), p), log, 'hstmatch')}cd $t && "
                        f"{compiler} {extra} -o obj.o {shlex.quote(p.name)} "
                        f"> log 2>&1; cp log {log}; [ -f obj.o ] && cp obj.o {obj}; cd / && rm -rf $t")
    jobfile = ROOT / "build" / f"compile.{os.getpid()}.jobs"
    manifest = jobfile.with_suffix(".include")
    jobfile.write_text("\n".join(cmds) + "\n", encoding="utf-8", newline="\n")
    try:
        run = [f"tr '\\n' '\\0' < {shlex.quote(to_wsl(jobfile))} | xargs -0 -P {args.parallel} -n 1 sh -c"]
        if native:      # GCC sources have no include path: none of ours reaches them
            expected = getattr(args, "expected", None)
            run = stage_include(run, ROOT, expected["include"] if expected else include_hashes(ROOT), manifest)
        code = run_wsl(run, "compile", native, timeout=step_timeout(len(cmds), args.parallel))
        if code == INCLUDE_NOT_COPIED:
            raise ToolFailure(f"{INCLUDE_LOST} (see above): nothing was compiled")
        if code == STAGE_FAILED:
            raise ToolFailure("include/ in WSL is not the recorded tree (see above): no result of this run is reported")
        if code not in BATCH_ENDED:     # a killed shell: jobs may be missing, and include/ was not compared again
            raise ToolFailure(f"the compile batch did not run to its end (exit {code}): no result of this run is reported")
    finally:
        jobfile.unlink(missing_ok=True)
        manifest.unlink(missing_ok=True)
    # 2. link each object at its retail address with only the symbols it needs
    symcache: dict[str, dict[str, int]] = caches.setdefault("symbols", {})
    committed_cache: dict[str, dict[str, int]] = caches.setdefault("committed", {})   # symbols/<module>.txt alone (no --symbols-extra)
    used_extra: dict = {}     # source -> names its link took from --symbols-extra (not committed symbols)
    link = []
    results = {}
    expected_sections: dict = {}
    text_off: dict = {}
    fn_placement: dict = {}   # helpers= sources: [(linked section, symbol, start, end)], in address order
    for p, h, out in jobs:
        obj_path = out / "obj.o"
        if not obj_path.exists():
            log = read_log(out / "compile.log", "compile")
            results[p] = ("COMPILE_CRASHED" if COMPILER_CRASH.search(log) else "COMPILE_FAILED", log)
            continue
        obj = obj_path.read_bytes()
        syms = symcache.setdefault(h["module"], load_symbols(h["module"]))
        undefined = sorted({n for n, v, s, i, sh in elf_symbols(obj) if sh == 0 and n})
        # Names and sections reached only by OTHER functions of the object (a library file compiled whole)
        # cannot change the compared bytes: such names get a placeholder and such sections stay unplaced.
        ref_names, ref_sections = target_references(obj, h)
        committed = committed_cache.setdefault(h["module"], load_symbols(h["module"], include_extra=False))
        defs, missing = [], []
        for n in undefined:
            addr = syms.get(n, default_address(n))
            if addr is None and ref_names is not None and n not in ref_names:
                defs.append(f"{n} = 0x00000000;   /* not referenced by the compared function */")
                continue
            (defs.append(f"{n} = 0x{addr:08x};") if addr is not None else missing.append(n))
            if addr is not None and n not in committed and default_address(n) is None:
                used_extra.setdefault(p, []).append(n)     # linked through a --symbols-extra entry
        if missing:
            results[p] = ("MISSING_SYMBOLS", " ".join(missing))
            continue
        sections = {n: s for n, s in elf_sections(obj)}
        link_obj = obj_path
        if h.get("helpers"):
            # same-file helpers: every function at its own retail address (see the module docstring)
            cc = h.get("cc", "mwcc219")   # this source's profile (not the last one the compile loop saw)
            if mwcc_build(cc) is None:
                results[p] = ("UNPLACED_FUNCTION", f"helpers= needs one .text section per function (mwccpsp); cc={cc}")
                continue
            fsecs, why = function_sections(obj, placed_functions(h))
            if why:
                results[p] = ("UNPLACED_FUNCTION", why)
                continue
            order = sorted(fsecs, key=lambda i: fsecs[i][1])
            fn_names = {i: f".hst_fn{k}" for k, i in enumerate(order)}
            fn_placement[p] = [(fn_names[i], *fsecs[i]) for i in order]
            link_obj = out / "placed.o"
            link_obj.write_bytes(rename_sections(obj, fn_names))
            placed = [f"--section-start {fn_names[i]}=0x{fsecs[i][1]:08x}" for i in order]
        else:
            # the target need not be the object's first function (a library file compiled whole): .text is
            # placed so that the target lands at its retail address, and the rest of the object around it
            names = [n for n, _ in elf_sections(obj)]
            text_idx = names.index(".text") if ".text" in names else -1
            text_off[p] = next((v for n, v, s, i, sh in elf_symbols(obj) if n == h["symbol"] and sh == text_idx), 0)
            placed = [f"-Ttext=0x{h['start'] - text_off[p]:08x}"]
        for sec in (*PLACED_WITH_CONTENTS, ".sbss", ".bss"):
            if sec in sections and sections[sec][5]:
                key = sec.strip(".")
                if key not in h and ref_sections is not None and sec not in ref_sections:
                    continue  # unreferenced by the compared function: left where ld puts it, not compared
                if key not in h:
                    results[p] = ("UNPLACED_SECTION", f"{sec} ({sections[sec][5]} bytes) needs {key}=0x... in the header")
                    break
                placed.append(f"--section-start {sec}=0x{int(h[key], 16):08x}")
        if p in results:
            continue
        (out / "syms.ld").write_text("\n".join(defs) + "\n", encoding="utf-8", newline="\n")
        # placed sections with contents are extracted too and must equal the retail bytes at their address
        expected_sections[p] = [sec for sec in PLACED_WITH_CONTENTS if sec in sections and sections[sec][5]
                                and sec.strip(".") in h]
        pspdev = pspdev_bin()
        q = lambda path: shlex.quote(to_wsl(path))  # noqa: E731 - every path on the link lines is quoted
        extract = "".join(f" && {pspdev}/psp-objcopy -O binary -j {sec} {q(out / 'linked.elf')} "
                          f"{q(out / (sec.strip('.') + '.bin'))}" for sec in expected_sections[p])
        # helpers= sources: each function's bytes are read from its own linked section (step 3)
        text_cmd = "" if p in fn_placement else \
            f" && {pspdev}/psp-objcopy -O binary -j .text {q(out / 'linked.elf')} {q(out / 'text.bin')}"
        link.append(f"{pspdev}/psp-ld -EL -e 0x{h['start']:08x} {' '.join(placed)} -o {q(out / 'linked.elf')} "
                    f"{q(link_obj)} {q(out / 'syms.ld')} > {q(out / 'link.log')} 2>&1"
                    + text_cmd + extract)
    if link:
        run_wsl(link, "link", timeout=step_timeout(len(link)))
    # 3. compare
    cache: dict = caches.setdefault("modules", {})
    summary = []
    for p, h, out in jobs:
        rel = p.relative_to(ROOT).as_posix() if p.is_relative_to(ROOT) else str(p)
        words = None   # differing words (all compared functions), when the source linked and was compared
        if p in results:
            status, detail = results[p]
        elif p in fn_placement:
            data, seg = module_bytes(cache, h["module"])
            status, detail, words = compare_placed(h, out, data, seg, fn_placement[p], expected_sections.get(p, []))
            if status == "EXACT":
                if h.get("extra") or args.flags is not None:
                    status = "EXACT_EXTRA_FLAGS"
                gate = hstgate.refusals(hstgate.check_file(p))
                if status == "EXACT" and gate:
                    status, detail = "EXACT_FAILS_GATE", hstgate.summary(gate)
        else:
            data, seg = module_bytes(cache, h["module"])
            off = seg["file_offset"] + h["start"] - seg["start"]
            target = data[off:off + h["end"] - h["start"]]
            text = out / "text.bin"
            if not text.exists():
                status, detail = "LINK_FAILED", read_log(out / "link.log", "link")
            else:
                linked = text.read_bytes()
                elf = (out / "linked.elf").read_bytes()
                sym = [(v, s) for n, v, s, i, sh in elf_symbols(elf) if n == h["symbol"] and sh != 0]
                if not sym:
                    status, detail = "NO_SYMBOL", h["symbol"]
                elif sym[0][0] != h["start"]:
                    status, detail = "MISPLACED", f"{h['symbol']} linked at 0x{sym[0][0]:x}, not at its retail address"
                    others = sorted({n for n, v, s, i, sh in elf_symbols((out / "obj.o").read_bytes())
                                     if sh != 0 and i & 15 == STT_FUNC and n and n != h["symbol"]})
                    if others:
                        detail += (f" (the file also defines {', '.join(others[:4])}: same-file helpers go at their own "
                                   "addresses with helpers=NAME@0xSTART-0xEND)")
                else:
                    span = h["end"] - h["start"]
                    linked = linked[text_off.get(p, 0):]
                    # a multi-function run (same-file static helpers) compares the whole header span
                    body = linked[:span] if sym[0][1] < span else linked[:sym[0][1]]
                    section_diff = placed_section_differs(h, out, data, seg, expected_sections.get(p, []))
                    if body == target:
                        words = 0
                    if body == target and section_diff:
                        status, detail = "SECTION_MISMATCH", section_diff
                    elif body == target:
                        status, detail = ("EXACT_EXTRA_FLAGS" if h.get("extra") or args.flags is not None else "EXACT"), ""
                        # gate 2 of docs/COMPLETION.md: bytes pasted in as asm or data directives are not a match
                        gate = hstgate.refusals(hstgate.check_file(p))
                        if status == "EXACT" and gate:
                            status, detail = "EXACT_FAILS_GATE", hstgate.summary(gate)
                    else:
                        n = len(target) // 4
                        diffs = word_diffs(body, target)
                        words = len(diffs) if diffs else abs(len(body) - len(target)) // 4 or 1
                        status = "MISMATCH"
                        detail = f"{len(body)//4}/{n} words; {len(diffs)} differ; first at +0x{diffs[0]*4:x}" if diffs else "size differs"
                        (out / "target.bin").write_bytes(target)
        extra_syms = sorted(set(used_extra.get(p, [])))
        if extra_syms and status in ("EXACT", "EXACT_EXTRA_FLAGS") and not detail:
            # the bytes are equal only with names that are not committed symbols yet (--symbols-extra): said so
            detail = f"with uncommitted --symbols-extra entries: {' '.join(extra_syms)}"
        summary.append({"source": rel, "module": h["module"], "start": f"0x{h['start']:08x}", "status": status, "detail": detail,
                        "words_differ": words, "extra_symbols": extra_syms})
    return summary


def report(args, flags: str, summary: list[dict]) -> int:
    """Print the status lines and the totals of the whole run (after its last batch, so a run that stops on a tool
    failure prints no partial result) and write --json."""
    for s in summary:
        if not args.quiet or s["status"] != "EXACT":
            print(f"{s['status']:18s} {s['module']} {s['start']} {s['source']} {s['detail']}")
    exact = sum(1 for s in summary if s["status"] == "EXACT")
    with_extra = sum(1 for s in summary if s["status"] == "EXACT" and s["extra_symbols"])
    print(f"EXACT {exact}/{len(summary)}" + (f" (EXACT_EXTRA_FLAGS {sum(1 for s in summary if s['status'] == 'EXACT_EXTRA_FLAGS')} under --flags {flags})" if args.flags is not None else "")
          + (f" ({with_extra} of them only with uncommitted --symbols-extra entries)" if with_extra else ""))
    if args.json:
        args.json.write_text(json.dumps(summary, indent=1) + "\n", encoding="utf-8")
    return 0 if exact == len(summary) else 1


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except ToolFailure as e:
        print(f"TOOL_FAILED: {e}", file=sys.stderr)
        raise SystemExit(3)
