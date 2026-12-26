# GCC 3.3.3 with an Allegrex patch

`psp-gcc-3.3.3x`, the compiler of the profiles for the C library and SDK code `gcc333x-*`, `gcc333xl-O2`, `gcc333xb-O2`, `gcc333xa-O2` and
`gcc333xn-O2` (owner decision 2026-12-25; which source may use them: [docs/GUIDE.md](../../docs/GUIDE.md), "Source conventions").

**Why.** Part of the Sony SDK code in the game was built by a GCC 3.3 newer than the 1.7.1 kit: it clears a run of bits
with Allegrex `ins rd,$zero,pos,size`, which no Sony kit we have can emit. This build reproduces the 1.7.1 kit from
the GNU source and adds that instruction behind an option. The same option moves more constants out of loops, as that
compiler does (`_strtod_r`, `__svfscanf_r`).

**What was measured** (2026-12-25, `cmp.py`). The build in use (`cc1` 416af00b): every C source matched with a
gcc131/gcc171 profile, 2,272 of 2,272, gives the same assembly as Sony's kit with the profile's own flags. The build
before it (`cc1` 3b98858e), which differs only in what `-mins-clear` does: the same 2,272, also with `-mext` added on
both sides, and the 541 newlib 1.12.0 files that Sony's kit compiles. Those two runs were not repeated.
It is not Sony's compiler: `-mins-clear` was inferred from the game, so `tools/hstgate.py` limits the profiles to the SDK
units. Known gap: where newlib writes `++*s++` (`_dtoa_r`) or `*p++ = *fp->_p++` (`__svfscanf_r`), retail
has the code of a source that takes the value or the pointer first; those two sources say so in their note.

## Files

- `PROVENANCE.json`: the source tarball (URL, size, SHA-256, signature), the owner's decisions, patch and build
  hashes, the measurement rounds.
- `build.sh`: verify, unpack, patch, configure, build, install. `sh build.sh psp-gcc-3.3.3x` builds the kit into
  `$HOME/lbp-gcc4` (the default `gcc4_home`); `sh build.sh stock` builds unpatched GCC 3.3.3, the baseline of round 1.
- `cmp.py`: compiles proven sources with a Sony kit and with a candidate and compares the assembly.
- `patches/10-allegrex.diff` (written for this project; licence: `REUSE.toml`): the target. Instructions (`seb`/`seh`,
  `min`/`max`, `movz`/`movn`, `ext`/`ins`, `madd`/`msub`), costs, scheduling, stack and data alignment, `.comm`, the
  Sony option names, and `-mins-clear`.
- `patches/host/`: fixes to build 2004 sources with a current GCC on a 64-bit host. Sony's `cc1` is an i386 program and
  the width of `HOST_WIDE_INT` changes the generated code, so `build.sh` sets it to 32 bits and
  `02-hwi32-on-lp64.diff` makes that work (floating-point constants would otherwise be cut or merged).

The kit is C only, without libgcc: the matching tools compile single objects. The assembler is the Sony 1.3.1 kit's.
