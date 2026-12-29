# Project guide

Everything behind the [README](../README.md): what the sources are, how to set up and verify, the repository layout, conventions, tools, the publish filter and licensing.

## What the sources are

The function lists in `data/` are the reviewed boundaries of each module: 19,634 functions, with a few dozen
candidate spans still open. Runtime and static module surveys found no other game code. What counts as done, and
the tiers progress is reported in, are defined in [`COMPLETION.md`](COMPLETION.md).

- Matching proves the *compiled bytes*, not that the source is what the developers wrote. Names are mostly the
  address names from Ghidra (`FUN_0011d894`), and types are provisional. Every note line says "names and types
  await human review" until a person has reviewed the source.
  <!-- hstprogress:begin guide-source-kinds -->
- Of the 15,968 sources (measured 2026-12-29), 7,476 are address-substituted **clones** of another matched source
  (retail contains the same code many times), 834 are mechanical translations of Ghidra pseudocode, 2,040 are such
  translations corrected afterwards, 5,142 were written by AI agents from the disassembly, 136 are instances of
  container templates, and 239 are newlib library functions translated from newlib sources (59 more are clones of
  them, counted among the clones), and 101 have no known note kind.
- 298 of the sources are newlib library functions compiled with Sony's `psp-gcc` kits; 15,516 are game code compiled
  with Metrowerks `mwccpsp`, and 154 are of origin class `mw-runtime`.
  <!-- hstprogress:end -->
- Some SDK functions use the Allegrex `ins rd,$zero,...` instruction, which neither published Sony `psp-gcc` kit
  emits (nor does a current GCC in the same way); they cannot be matched until a later kit is available (see
  `docs/MWCC-NOTES.md`).
- `python tools/hstlint.py` reports how the sources read (matching idioms such as `volatile`, `goto`, duplicated
  conditions), and 3,552 symbols are declared with differing types in different sources (2026-12-28). Cleaning that up is future
  work.

Not published here: reconstructions of Sony SDK code, that is, the `psp-gcc`-built SDK runtime of the two
executables and the Sony system-library modules the game loads (`libfont`, `scePsmf`, `scePsmfP`). Those functions
count as unmatched in the table above; see [Origin classes and the publish filter](#origin-classes-and-the-publish-filter).

## Requirements

The tools run on a **Windows host and drive the compilers inside WSL** (they call `wsl.exe`).

- Python 3.12 or newer (checked with 3.14; no third-party packages).
- WSL with an Ubuntu distribution.
- `libc6-i386` in WSL (`sudo apt install libc6-i386`): the Sony `psp-gcc` kits are 32-bit Linux programs.
- [wibo](https://github.com/decompals/wibo) 1.2.0, to run the Windows compiler under Linux.
- `mwccpsp.exe` 3.0.1 build 219 (the decomp.me build `219`), and build 205 for the C++ runtime.
- The decomp.me Sony `psp-gcc` 1.3.1 and 1.7.1 kits.
- PSPDEV binutils (`psp-ld`, `psp-objcopy`, `psp-objdump`) for linking at the retail address and for disassembly.
- Your own decrypted copies of the two executables (see [Setup](#setup)); `tools/hstbootstrap.py` turns them into the
  campaign directory the tools read.

Optional: newlib source trees (library reconstruction, `hstnewlib.py`), and Ghidra 12.x with a JDK 21
(`ghidra/run_commit_decompile.ps1`).

## Setup

1. Install the compilers in WSL, on the **native Linux filesystem** (the i386 `psp-gcc` cannot stat files on
   `/mnt/c`). The layout the tools expect:

   ```text
   <mwcc_native>/wibo
   <mwcc_native>/builds/219/mwccpsp.exe
   <mwcc_native>/builds/205/mwccpsp.exe
   <gcc_home>/psp-gcc-1.3.1/bin/psp-gcc
   <gcc_home>/psp-gcc-1.7.1/bin/psp-gcc
   <pspdev_bin>/psp-ld   (and psp-objcopy, psp-objdump)
   ```

   `pspdev_bin` may live on `/mnt/c`.

2. Create the campaign directory, `<campaign_root>`, from your own decrypted copies of the two executables this
   repository reconstructs (the disc is Hot Shots Tennis: Get a Grip, UCUS98701, North America, version 1.01):

   ```text
   python tools/hstbootstrap.py --out <campaign_root> --eboot <decrypted EBOOT.BIN> --sharing <decrypted DATA.PSP>
   ```

   | Module | On the disc | Decrypted size | SHA-256 of the decrypted module |
   |---|---|---|---|
   | `EBOOT.BIN` | `PSP_GAME/SYSDIR/EBOOT.BIN` | 4,178,820 | `ee39c40ee70af6bb5c76a0789898a9dc8c0a6ddcd0bd4d9d76f6200537f34bbe` |
   | `hstp_trans_main.prx` (Sharing Version) | `DATA.PSP` inside `PSP_GAME/USRDIR/bundle_data/trial/hstp_trans.pbp` | 4,952,948 | `5418712bbe4a4339cf30e5c78b486924f1d24fe313d8bf8b0d56fdc3132fe6ec` |

   The tool checks each file against these digests (a gzip-compressed image is inflated first), copies it into
   `<campaign_root>/inputs/`, and writes `ledger/campaign.json` (load segment and reviewed function boundaries,
   from `data/`) and `inputs/revision-selection.json`. It decrypts nothing, and this repository contains no
   decryption code: decrypt your own disc on your own machine with a tool of your choice, for example Nakagawa
   Recomp's `nk_decrypt` ([how to run it](https://github.com/Jstar269/nakagawa-recomp/blob/main/docs/SETUP.md#encrypted-executables)). A module you leave out is skipped, and `hstmatch.py` then cannot check that module's sources.

3. Describe your machine to the tools:

   ```text
   copy hst-config.example.json hst-config.json
   notepad hst-config.json
   python tools/hstconfig.py check
   ```

   `hst-config.json` is gitignored. Every key can instead be set with the environment variable `HST_<KEY>`
   (for example `HST_CAMPAIGN_ROOT`), which overrides the file. Keys (all documented in
   `hst-config.example.json`):

   | Key | Kind | Meaning |
   |---|---|---|
   | `campaign_root` | host | `<campaign_root>`: ledger and revision selection (needed by almost every tool) |
   | `pspdev_bin` | WSL | PSPDEV binutils directory |
   | `mwcc_native` | WSL | wibo and `builds/<build>/mwccpsp.exe` |
   | `gcc_home` | WSL | the `psp-gcc-1.3.1` and `psp-gcc-1.7.1` kits |
   | `gcc4_home` | WSL | lbp-psp-decomp's GCC 4.x builds. Used for per-file matches with `cc=gcc402x-*`, `cc=gcc404x-*` or `cc=gcc404d-*`; this repository's `psp-gcc-3.3.3x` (`toolchain/gcc33/build.sh`, `cc=gcc333x*-*`) installs next to them. Also used for the comparison-toolchain lock. |
   | `newlib_home` | WSL | newlib source trees (`hstnewlib.py` only) |
   | `newlib_obj_root` | host | built newlib objects (`hstlib.py index` only) |
   | `ext_root` | host | workspaces for external agent lanes (maintainers only; not needed to build or verify) |
   | `mwcc_builds_dir`, `wibo_exe` | host | host copies, for the digests `hstsample.py` records |
   | `nakagawa_root` | host | optional: a Nakagawa Recomp checkout (`hstmilestones.py` only) |
   | `host_clang`, `android_ndk` | host | optional paths to the host Clang executable and Android NDK root, respectively, for `hstport.py` and `hstaddr.py` |
   | `ghidra_headless`, `java_home` | host | `ghidra/run_commit_decompile.ps1` only |

   A tool asks for a key only when it needs it, so `--help` and the local tools work without a configuration; an
   unset key stops the tool with a message that names the key.

4. Create the scratch directory the report-writing tools use: `mkdir try`. (`build/` is created on demand. Both are
   gitignored.)

## Verify

```text
python tools/hstmatch.py --all                   # rebuild and compare every source under src/
python tools/hstmatch.py --all --parallel 4      # concurrent compiles (default 6; 4 recommended, AGENTS.md)
python tools/hstmatch.py src/eboot/FUN_00000000.c    # specific files
```

The result is one line per source (`--quiet` prints only the failures) and a total such as `EXACT 7761/7761`; the exit
status is 0 only when everything is EXACT. Statuses: `EXACT`, `MISMATCH` (with the number of differing words),
`COMPILE_FAILED`, `LINK_FAILED`, `MISSING_SYMBOLS`, `UNPLACED_SECTION`, `SECTION_MISMATCH`, `NO_SYMBOL`,
`MISPLACED`, `EXACT_EXTRA_FLAGS` (an experiment with `--flags` or a header `extra=`, which never counts as a
match) and `EXACT_FAILS_GATE` (the bytes match but the source fails the fake-match gate of `hstgate.py`: `asm` that emits
instructions (other than VFPU-only inline asm under the `asm=vfpu` rule, and the five functions of `ORIGINAL_ASSEMBLY`), `.word`/`.byte`/`.incbin`, code-emitting pragmas, or `extra=` in `src/`; it never counts either), and `UNPLACED_FUNCTION` (a `helpers=` source defines a function its header does not place). `--json out.json` writes the results (with `words_differ` per source). A source whose target depends on a `static` helper defined earlier in the same file lists it in the header, `helpers=NAME@0xSTART-0xEND[,...]`: mwccpsp emits every function in its own `.text` section, so each function is linked and compared at its own retail address, and the file is EXACT only when all of them match ([CONTRIBUTING.md](../CONTRIBUTING.md#same-file-static-helpers), "Same-file static helpers"); the source claims only the target's range. Build products go to `build/<module>/<dir>__<stem>__<digest>/` (the digest is a short hash of the source's path, so equally named sources in different trees never share them); a full rebuild
shares `build/` with any concurrent run, so run one at a time.

### Verify a pushed pull-request commit

With the compilers, the campaign directory and `hst-config.json` set up, check out the pull request's head commit and
run `python tools/hstmatchgate.py <full head SHA>`. The gate refuses a different HEAD and any staged, unstaged or
untracked change; gitignored local files (`hst-config.json`, `build/`, and `try/` with the whole-module build reports
that the progress figures read) may stay. Leave the checkout alone until the run finishes, and start no other
`hstmatch.py` run meanwhile.

The command prints the SHA and the path of a log in the checkout's Git directory, then returns while a detached run
continues (closing the terminal does not stop it). The run checks the checkout again after the last tool. Both trees
run `hstmatch.py --all --parallel 4`. The public tree then runs `hstprogress.py --check-readme` (the README table,
`docs/objdiff-report.json` and the generated figure blocks against the tree); the maintainers' tree, which has the
accepted ledger, runs `hstproof.py check` and `hstcov.py --proofs`. The log has one `PASS` or `FAIL` line per tool and
ends with `DONE PASS <sha>` or `DONE FAIL <sha>`; a log without that last line is incomplete. Keep the log private if
it names local paths.

## Whole-module build

`hstmatch.py` proves one function at a time. `python tools/hstbuild.py <module>` (a module name, or `all`) is the step
toward rebuilding a module from source: it takes the objects `hstmatch.py` compiled (the same profile and flags), keeps
those whose source is EXACT, and links them in place into the module's layout. Every retail byte that no source covers is
*scaffolding*: assembly (one `.word` section per unmatched function) and blobs generated from your own decrypted module
into `build/whole/<module>/`; scaffolding is tier 0 and never counts as progress. The default is the *public* build:
sources of the origin classes the public tree leaves out (the Sony SDK reconstructions) are not compiled; their bytes are
supplied from your own executable like any other scaffolding and counted separately (`scaffolding.owner_supplied_bytes`);
`--private` compiles them too.

The scaffolding is relocatable: every word a retail relocation covers has its field cleared and a `.reloc` of the same
type against a symbol defined as tile + offset, so the link writes it from the layout. The linker script places every
tile at its retail address in the retail output sections, `psp-ld -q` links, and the build then *generates* the
relocation tables (a compiled source's entries from its own object, in its own order) and the container (ELF header,
program header, section header table, `.shstrtab`), assembles the whole file and compares it with the retail module by
SHA-256. Only `.comment` is copied from the retail file (`container.bytes_from_retail`). The four Sony library modules
keep their retail container and format-B relocation table. The format and the order of the tables are described in
[RELOCATION.md](RELOCATION.md). `hstbuild.py` runs `hstmatch.py` on the sources first (`--reuse-isolation
hstmatch.json` reuses a `hstmatch.py --json` run and its `build/` directories); one run per module at a time
(`try/build/<module>.lock`).

Several sources may place the same data: each function of a class compiles the class's vtable, and a function's strings
can lie among those of another. The source with the largest section claims its data first (on a tie, the lower function
address). Another source's section that lies wholly inside a claimed one of the same kind, with equal bytes and
relocation sites, is not placed again; that source refers to the claimed copy, so each function still counts. Any other
overlap leaves the later source out (`excluded` in the report).

```text
python tools/hstbuild.py EBOOT.BIN                  # one module
python tools/hstbuild.py EBOOT.BIN --shift 0x1000   # and the shifted build (gate 5, static half)
python tools/hstbuild.py all --parallel 4           # all six
```

`--shift N` links the same objects again with N bytes of padding ahead of the code and N more ahead of the data (a
multiple of 128 for the game modules) and compares every byte with an expectation computed from the retail image and its
relocation tables alone. The report then says `shifted_build_passes`, `shifted_runtime: "not run"` (the runtime half is
for Nakagawa Recomp and the PSP), the numeric-address census and `t3_source_bytes`. `--out-dir` and `--report-dir` keep
an experiment away from the build's own files; `--mutate flip|drop|swap|addend` builds with one deliberately wrong
scaffolding relocation record (a check that the comparisons catch it). For compiled-object mutation checks,
`--mutate-scope compiled --mutate addend` changes a relocation site's in-place addend, while
`--mutate-scope compiled --mutate instruction` changes a non-relocated text word; both report the source path and
address.

Each run writes `try/build/<module>-report.json`: per section whether the link equals retail, per relocation table
whether the generated table equals retail, the container parts, the sources reproduced in place (their bytes, with
their relocation-table entries, are tier 2 for `hstprogress.py`), the sources that are EXACT alone but differ in the full
link, the sources left out and why. The exit status is 0 only when the link succeeds and the whole image equals the retail
module (with `--shift`, also when the shifted build passes); otherwise it is 1, as for `lbpbuild.py` in lbp-psp-decomp.

## Behavioural check of a near miss

A near miss is MISMATCH to `hstmatch.py` whether it computes the same results as retail or not.
`python tools/hstcheck.py wip/<file>.c` tells the two apart: after `hstmatch.py` has linked the file, it runs the
retail function and the linked candidate from the same starting states and compares what each computes. It needs the
campaign directory (`campaign_root`) for the retail module; the candidate side is the file's own build products.
lbp-psp-decomp's `tools/lbpcheck.py` is the same check, with the same random states and verdicts; it reads snapshots with
`--captured` instead of `--snapshot`.

- **States.** 200 random states by default (`--states N`, `--seed S`; state i of a seed is the same everywhere): every
  register, HI/LO, every FPU register and a 64 KiB scratch region and 64 KiB stack hold edge values (0, 1, -1,
  0x80000000, 0x7fffffff and other boundaries), pointers into the scratch region and special floats (+-0, +-1, +-inf,
  NaN, the largest and smallest normal single). The module's load segments are mapped too, so globals read their
  retail initial values. On the owner's machine, `--captured PATH` adds states captured from a real run: JSON objects
  `{"format": "psp-check-state.v1", "gpr": {"a0": "0x..."}, "fpr": {"f12": "0x..."}, "hi", "lo", "fcr31",
  "memory": [{"address": "0x...", "hex": "..."}]}` (registers by name, missing ones are 0; the memory blocks are the
  only memory besides the module). A capture holds game memory: keep it under `try/` or outside the checkout.
  `--snapshot PATH --load-address 0x...` reads Nakagawa Recomp's `nksnap` v1 files (one, or a directory) and uses each for
  the function it starts at; pointers into the module are moved from the address the run had it at. A snapshot that
  cannot be placed is counted as not checked, and the other states still decide. Equally private.
- **`helpers=` sources.** Every function the source places is checked, each with its own verdict line. With
  `--follow-calls`, a call from one to another runs the retail callee on both sides.
- **Running.** Each side runs until control leaves its bytes: a return, its first call, import or tail jump, or a
  syscall. The tool then compares how control left and where to, the registers, and every byte either side wrote, and
  names the first difference. By default it compares what a caller or callee can see: at a return the return value
  (`--returns int|int64|float|void`, default `int`), s0-s7, gp, sp, fp, ra and f20-f31; at a call the argument
  registers a0-a3, t0-t3, f12-f19 and the saved ones. Temporaries, HI/LO and the function's own stack frame are not
  compared there, because register allocation and frame layout change them without changing behaviour; `--strict`
  compares all of them.
- **Following calls.** Stopping at the first call leaves blind spots: a non-leaf function is compared only up to that
  call, and a local whose address it passes (a struct filled in for the callee) is in the uncompared frame, so a wrong
  value there is not seen. `--follow-calls` runs calls and tail jumps into the module's own code (its `.text`
  sections; import stubs, data and unmapped addresses still end the run) on both sides, so the callee's result shows
  the difference, and compares where control finally leaves: the return, or the first import, syscall or call out of
  module code at any depth. More states may then stop on something the interpreter does not model (VFPU code in a
  callee, the step budget); they are counted as not checked. A module without section headers is run without
  following, and the report says so.
- **When it cannot decide.** A candidate runs at the original's address, so when the two bodies differ in length, some
  addresses are its own code on one side and the next function, or the rest of the original, on the other. A run that
  uses such an address (a jump, a load or a store) is counted as `cannot decide`. So is a load of placed data (a
  string, a jump table) where the original has other bytes, and a stored pointer to a local when the frame layouts
  differ. One such state is enough: the verdict is then `NOT_CHECKED` or, when another state shows a difference,
  `DIFFERENT`, never one of the two `SAME` verdicts. A candidate that runs off its end where the original does not is
  `DIFFERENT`.
- **Verdicts.** `SAME_RESULTS` ("behaves like the original on N states") is a separate tier, never counted as matched:
  only EXACT counts, and no proof, ledger or progress figure reads it. `SAME_TO_CALL` is weaker: at least one state
  ended at a call (an import, or any call without `--follow-calls`), so it is the same only up to that call. The report
  names the call; code after it and locals passed to it are not compared. When one side calls an import directly and
  the other through a function of its own, the verdict is `DIFFERENT`. `DIFFERENT` names the first state and the first
  differing exit, register or address. `NOT_CHECKED` gives the reason. A state the retail side cannot finish (it leaves
  the modelled memory, runs out of steps or meets an instruction the interpreter does not model) is not checked and is
  counted by reason; one the candidate cannot finish where retail did is a difference. A division by zero on one side
  only is a difference too, even if the quotient is never used. The return type is not known here: with the default
  `--returns int`, `f0` is not compared, and the verdict line says so when it differs; then use `--returns float`.
- **Interpreter.** `tools/hstinterp.py`, project-authored from the MIPS32 ISA and the Allegrex extensions (no other
  interpreter's code), refuses by name what it does not model: the VFPU, COP0 and system instructions, division by
  zero, rounding modes other than nearest, FPU traps. Its FPU is IEEE single with round to nearest, denormals kept and
  every NaN result 0x7fc00000. `--interp nakagawa` runs both sides in Nakagawa Recomp's reference interpreter instead,
  as a separate program: build `run_elf` there (`make run_elf`) and set `HSTCHECK_RUN_ELF` to it. That interpreter
  models only RAM at 0x08000000-0x0bffffff, so the HST modules (loaded at 0) are `NOT_CHECKED` there; the unit tests
  use it to cross-check the two interpreters on synthetic code when it is available.
  Nakagawa Recomp is a separate project under GPL-3.0-or-later. None of its code is in this repository and no tool
  here imports it: `--interp nakagawa` only starts a `run_elf` that you build from your own Nakagawa checkout and
  reads its output, and the option is off unless you ask for it. That program stays under its own licence.

## Repository layout

| Path | Contents |
|---|---|
| `src/` | The exact-matched sources, by module: `eboot/` (`EBOOT.BIN`), `sharing_main/` (`hstp_trans_main.prx`). Do not edit by hand without re-running the matcher. |
| `wip/` | Near misses (within a few words of exact) with comments on what differs. Not built by `--all`, not verified. |
| `data/` | `modules.json` (each module's description, SHA-256 and load segment) and `functions-<module>.txt` (its reviewed function boundaries). `tools/hstbootstrap.py` reads both. `blocked_functions.json` lists, by address only, the reviewed functions that a documented search found unmatchable with the available toolchain; `tools/hstattempts.py` and `tools/hstqueue.py` read it. `code-owners.json` says whose code each address range of `EBOOT.BIN` is (the game's own, a compiler's library, Sony, another library, unknown), with the evidence; `tools/hstprogress.py` counts the game's own code from it. |
| `symbols/` | `symbols/<module>.txt`: `name = 0xaddr;` maps for names that are not address-named (C++ runtime, vtables, library functions). Append-only in practice. |
| `include/` | Project-authored headers: `hst/` (shared types and structs of the game sources), `stddef.h`, `stdint.h` (the only C library headers the MWCC sources see, via `MWCIncludes`) and `stdarg.h`, `float.h`, `limits.h`, which stand in for the compiler's own headers when `hstnewlib.py` preprocesses newlib sources (`-nostdinc`). |
| `tools/` | The matcher and the other tools, below. |
| `toolchain/drivers/` | `mwcc_wibo_link.py`, the build driver the private campaign pins (compile with wibo, link at the retail address, extract `.text`), and its tests. |
| `ghidra/` | The headless pseudocode export (`HstCommitDecompile.java`, `run_commit_decompile.ps1`) and the reviewed function boundaries of the two large modules. |
| `docs/` | `MWCC-NOTES.md` (append-only log of verified compiler behaviour) and `MWCC-DIGEST.md` (the same, by topic), and `OBJDIFF.md` (the objdiff project, see `hstobjdiff.py`). |
| `third_party/` | `newlib/`: newlib's own licence lists (`newlib-<release>-COPYING.NEWLIB`, verbatim) and the table of every newlib-derived source with its release, upstream file, terms and tarball SHA-256. |
| `LICENSE`, `LICENSES/`, `REUSE.toml` | The licence map: `LICENSE` is the CC0-1.0 text, `LICENSES/` holds every licence text, `REUSE.toml` assigns a licence and copyright to each path (see [Licensing](#licensing)). |
| `ORIGINS.json` | Origin class of every source (`python tools/hstorigin.py`), a snapshot: `hstpublish.py` classifies afresh. |
| `hst-config.example.json` | Template for the gitignored `hst-config.json`. |

Generated: `build/` (matcher output) and `try/` (scratch and reports), both gitignored; `reviews/decisions.jsonl`
(written by `hstreview.py`).

Sony SDK reconstructions and a few maintainer-only files are kept out of the public tree (see
[Origin classes and the publish filter](#origin-classes-and-the-publish-filter)).

## Source conventions

See [CONTRIBUTING.md](../CONTRIBUTING.md) for the full rules; the format in short.

**Header (line 1).**

```c
/* HSTMATCH module=EBOOT.BIN start=0x0011d894 end=0x0011dad8 symbol=FUN_0011d894 lang=c++ */
```

- `module`: the module the function is in (`EBOOT.BIN`, `hstp_trans_main.prx`, `libfont.prx`,
  `scePsmfP_library.prx`); `start` and `end`: the retail span, module-relative; `symbol`: the name the source
  defines for the function. All four are required.
- `lang=c99|c++` (default from the file extension).
- `cc=<profile>` selects the compiler: absent means `mwcc219` (mwccpsp build 219, `-c -O4,p -sdatathreshold 0`);
  `mwcc205` (owner decision 2026-12-25) is build 205 of the same kit with the same flags, only for a function of
  CodeWarrior's C++ runtime (0x6e8-0x3000 in both game modules, origin class `mw-runtime`) that build 219 does not
  reproduce, and the gate refuses it everywhere else; a function of that block that is near with build 219 is tried with
  every `mwccpsp` build of the kit (`tools/hstflagsweep.py`) before anybody works on it by hand.
  `gcc131-` or `gcc171-` plus `O1`, `O2`, `O3` or `Os` select a Sony `psp-gcc` kit (`gcc171x-*` adds `-mext`);
  `gcc131-O0` and `gcc171-O0` select the unoptimized builds (Sony SDK objects with a `move s8,sp` frame pointer).
  `gcc171l-O2` is for newlib sources only: it builds them as Sony built the C library of the 1.7.1 kit that the game
  links. It adds `-gstabs -fno-builtin`: a label at every source line, which keeps the assembler from filling a branch
  slot with an instruction of another line, and library functions that call each other instead of a built-in. Use it
  only for a function whose source `gcc171-O2` does not reproduce. Evidence (2026-12-24): with these two flags unchanged
  newlib 1.12.0 gives the retail words of `pow`, `powf`, `acosf`, `expf`, `fmodf` and `fread` in both modules.
  `gcc171a-O2` is for `memcpy` only (0x11090 in both game modules), and the gate refuses it for any other function. It is
  `gcc171-O2` with one option for the assembler, `-Wa,-march=allegrex2`, which gives retail's words for the two assembly
  statements in newlib's `memcpy.c`.
  `gcc171n-O2` and `gcc333xn-O2` add `-fno-strict-aliasing`. They are for the sound library only (EBOOT.BIN
  0x74840-0x86868, Sharing module 0x76000-0x88028); the gate refuses them outside the `no_strict_aliasing` ranges of
  `data/sdk-gcc4-units.json`. Evidence (2026-12-25): Sharing 0x819cc and 0x82424 match only with the flag, and no
  gcc171 source of the library changes with it. newlib is built without it (`_d2b` and `__kernel_rem_pio2` change).
  `gcc402x-O0`/`O1`/`O2`/`O3`/`Os` is a SECONDARY profile (owner decision 2026-10-27): open-source GCC 4.0.2 with the
  pspdev Allegrex patch and lbp-psp-decomp's measured Allegrex tuning (`-mpreferred-stack-boundary=4`), the kit shared
  with lbp-psp-decomp under the `gcc4_home` setting (provenance: the maintainers' `compilers/lbp-gcc4/PROVENANCE.json`,
  hashed by the toolchain lock). Use it only for functions no gcc131/gcc171 profile reproduces (later-compiler
  shapes: duplicated epilogues, tail calls, word loads where GCC 3.3 narrows).
  `gcc404x-O0`/`O1`/`O2`/`O3`/`Os` is the SDK-ONLY profile (owner decision 2026-11-09) for the Sony SDK objects that
  use Allegrex `ins rt,$zero,pos,size`, which no other profile emits (269 functions in each game module, 110,024 B
  each). It is `psp-gcc-4.0.4x`: GNU GCC 4.0.4 with the pspdev Allegrex patch (`65aaa94632-gcc-4.0.2.patch`) and
  lbp-psp-decomp's four measured Allegrex changes, `lbp-allegrex-tuning.diff` (costs), `allegrex-sched.md`
  (scheduling), `lbp-ins-from-zero-4.0.4.diff` (an `and` with a mask that clears one contiguous run of bits that
  `andi` cannot encode becomes `ins rd,$zero,pos,len`) and `lbp-allegrex-xfer-4.0.4.diff` (no FPU transfer delay),
  the kit lbp-psp-decomp adopted and the one under `gcc4_home` (flags as `gcc402x`: `-G0 -fno-merge-constants
  -mpreferred-stack-boundary=4`). Provenance: lbp-psp-decomp's `toolchain/gcc4/PROVENANCE.json`, build
  `psp-gcc-4.0.4x` (sources, patch hashes, configure line, expected hashes: `cc1` `c1e0e28bc0479600...`, `cc1plus`
  `165786919b1a23af...`); the toolchain lock hashes the kit. It is not Sony's compiler, so `tools/hstgate.py` refuses
  it (`gcc404x-outside-sdk`) for a function outside the SDK units of `data/sdk-gcc4-units.json`
  (`tools/hstsdkunits.py`: runs of non-game functions that contain an `ins $zero` function; the list is in the
  toolchain lock). The list also has ranges of library code proven to be GCC 4.0 by sources that match with nothing
  else; for the 3D library among them it is not known who wrote it. Game code keeps mwccpsp.
  `gcc404d-O0`/`O1`/`O2`/`O3`/`Os` (2026-12-25) has the same limit (SDK and library code): `psp-gcc-4.0.4d`, lbp-psp-decomp's later build of the
  same GCC 4.0.4 with 16 measured changes (its `toolchain/gcc4/PROVENANCE.json`, build `psp-gcc-4.0.4d`, adopted there by the owner with pull request 35 of the private LBP tree, 2026-12-25: `cc1`
  `cf939cf602791fc4...`, `cc1plus` `c5d12b852a620cb2...`), same flags. It is a profile of its own, so no `gcc404x` proof
  changes; try it when `gcc404x` leaves a near miss.
  `gcc404n-O2`/`Os` (2026-12-25) is `gcc404d` with `-fno-strict-aliasing`, for the 3D library only (the
  `no_strict_aliasing_gcc4` range of `data/sdk-gcc4-units.json`, EBOOT.BIN 0x28d90-0x42698). Evidence: 0x2c38c, 0x2ccdc,
  0x30428 and 0x3dab4 match only with the flag. Two sources of the range, 0x2ff6c and 0x30090, change with it and keep
  `gcc404x`; from 0x31b48 on none does.
  Owner decision 2026-12-25: the SDK-only profiles are allowed in every library block that is proven as a whole, from its
  first function to its last. The blocks are EBOOT.BIN 0x1f860-0x42698 and 0x29692c-0x29a468 and the same objects in the
  Sharing module (0x1f888-0x426c0, 0x2a5bbc-0x2a96f8); `tools/hstsdkunits.py` has the evidence for each. This says which
  compilers may be used there and nothing about the class of a source.
  `gcc333x-O0`/`O1`/`O2`/`O3`/`Os` (owner decision 2026-12-25) is SDK-ONLY: `psp-gcc-3.3.3x`, GNU GCC 3.3.3 with this
  repository's own Allegrex patch ([`toolchain/gcc33/`](../toolchain/gcc33/README.md): sources, patches, hashes,
  measurements). It is not Sony's compiler, but without `-mins-clear` it writes the same assembly as Sony's 1.7.1 kit
  for every C source matched with gcc131/gcc171 (2,272 of 2,272). The profile adds `-mext -mins-clear`; the second
  holds the two differences to the later Sony GCC 3.3 build found so far: an `and` with a mask that clears one run of
  bits becomes `ins rd,$zero,pos,len`, and the loop pass moves more constants out of loops. Use it for SDK functions with `ins $zero` whose other words look like gcc171x code
  (one epilogue, a frame of the 3.3 shape); functions with duplicated epilogues or tail calls are GCC 4.0 code.
  `gcc333xl-O2` (`-gstabs -fno-builtin`) and `gcc333xb-O2` (`-fno-builtin`) are for newlib sources only, like
  `gcc171l-O2`: the retail C library is newlib 1.12.0; double-precision files need the first, single-precision files
  the second (with line labels the assembler puts a `nop` after `mtc1`/`mfc1`). `gcc333xa-O2`
  (`-fno-builtin -falign-loops=64`) is for the two C library functions that start on a 64-byte boundary and hold a run
  of `nop` before a label on one, `exit` (0xef40) and `__getreent` (0x11600); they match only with the option.
  <!-- hstprogress:begin guide-profiles -->
  Measured 2026-12-29, the public sources use `mwcc219` (15,666 sources), `gcc171-O2` (152 sources), `gcc333xb-O2` (94
  sources), `gcc171x-O2` (24 sources), `gcc171l-O2` (16 sources), `gcc333xl-O2` (6 sources), `mwcc205` (4 sources),
  `gcc171a-O2` (2 sources), `gcc171x-O1` (2 sources) and `gcc333xa-O2` (2 sources).
  <!-- hstprogress:end -->
- `rodata=0xADDR`, `data=`, `sdata=`, `vtables=`, `bss=`, `sbss=`: where the object's sections go when the function
  refers to them; the matcher then also requires the placed `.rodata`/`.data`/`.sdata`/`.vtables` bytes to equal retail
  (`.vtables` holds the virtual function tables of the classes the source defines; retail's have no type information, so
  such a source needs `#pragma RTTI off`).
- `extra="..."`: experimental extra compiler flags; such a source is never counted as a match (none are installed).

**Note line (line 2)** records where the source came from. Exactly one of:

| Kind | Starts with | Meaning |
|---|---|---|
| hand-written | `Hand-written reconstruction from the disassembly;` | Written by a contributor from the disassembly, without an AI tool. |
| agent | `Reconstruction by an AI agent from the disassembly;` | Written by an AI agent from the disassembly; the brackets name the tool, or say that it was not recorded. `AI-assisted reconstruction ...`: a contributor and an AI tool wrote it together. |
| generated | `Mechanical translation of Ghidra pseudocode (hstgen.py tag X);` | Output of `hstgen.py`, kept only because it matched. |
| corrected | `Ghidra pseudocode (hstgen.py tag X) corrected by an AI agent: ...` | A generated source with small, listed corrections; `by hand` instead when a contributor made them, `refined by hstperm.py ...` when random mutation found them. |
| clone | `Clone of src/... (hstclone.py tag X);` | An exemplar with addresses substituted, for code that is identical apart from addresses. |
| template | `... (template instance, hsttmpl.py tag X)` | An instance of a project-authored container template (element size and offsets read from retail). |
| library | `Library source: newlib <release> <dir>/<file>.c function <name>, ...` | Upstream newlib source, preprocessed with its comments (licence headers) kept. |
| library | `Library source: GCC <release> gcc/config/<file>.c function <name>, ...` | GCC runtime (libgcc) text with its GPL notice; `REUSE.toml` gives each such file the GPL. |

`python tools/hstlint.py` rejects a missing or unknown note kind.

**Shared headers.** `include/hst/types.h` gives the fixed-width names (`u8`..`u64`, `s8`..`s64`; `bool`, `true`,
`false` in C) that replace Ghidra's per-file typedef block (`undefined4`, `uint`, ...). Structs that several sources
use live in `include/hst/<topic>.h` (include guard `HST_<TOPIC>_H`); unknown fields are named by offset (`unk14`).
Each type has one home: to change or extend a type, edit the header that owns it, and never declare it again in a
source or in a second header (a cleanup pass merges the duplicates that exist).
A header is part of the toolchain lock, so a changed header reverifies every source that includes it.
`python tools/hstread.py rank` lists the sources that read least like real source (address names, Ghidra locals,
raw offset casts). New work uses typed members and no fixed-offset casts; the earlier sources that have them stay in
the byte-match figure but are not clean ([AGENTS.md](../AGENTS.md), "Matching rules").

## Tools

| Tool | Purpose |
|---|---|
| `hstmatch.py` | The matcher: compile, link at the retail address, compare bytes exactly. |
| `hstmatchgate.py` | `<full SHA>`: refuses unless the checkout is clean and HEAD is that commit, then runs the whole match and progress check detached and logs PASS or FAIL per tool and a final `DONE PASS <sha>` or `DONE FAIL <sha>`. See [Verify a pushed pull-request commit](#verify-a-pushed-pull-request-commit). |
| `hstxverify.py` | Parse ELF artifacts with a second implementation, enforce reviewed function spans, and optionally rebuild with the pinned compiler and linker. |
| `hstbuild.py` | The whole-module build: compiles the sources as `hstmatch.py` does, scaffolds every byte no source covers from the retail module, links in retail order and compares section by section and as a whole image (`docs/COMPLETION.md`, tier 2). See [Whole-module build](#whole-module-build). |
| `hstdiff.py` | After a matcher run, print our disassembly next to retail's. |
| `hstdis.py` | Disassemble retail functions by address (`hstdis.py 0xADDR`). |
| `hstcc.py` | Compile one scratch C/C++ file with the retail MWCC flags and print its disassembly with relocations (quick probes; no header, no link; `--build` for experiments with other mwccpsp builds). |
| `hstconfig.py` | Load, list and check `hst-config.json`; the other tools read their paths through it. |
| `hstcov.py` | Exact-match coverage per module against the campaign ledger. |
| `hstobjdiff.py` | Generate an [objdiff](https://github.com/encounter/objdiff) project (`objdiff.json`, objects under `build/objdiff/`) for per-function diffs against retail and a progress report; `check` verifies it against `hstmatch.py` and `hstcov.py` (see `docs/OBJDIFF.md`). |
| `hstgate.py` | The fake-match gate (`docs/COMPLETION.md`, gate 2): refuses a source with `asm`/`__asm__` that emits instructions, assembler data directives, `#pragma asm`, hand-steered `.text` data or a non-header `#include`. It reads the source as the compiler does: line splices (backslash-newline) are applied first, and a backslash followed only by spaces or tabs before the line end is refused (`loose-line-splice`), because compilers disagree on whether it splices; a `##` paste in a `#define` whose two sides could spell `asm`, `_asm`, `__asm` or `__asm__` is refused (`asm-paste`); and every header the source includes from the repository is checked too, its refusals reported on the source's `#include` line. A `register T x asm("$N")` binding, an empty barrier and VFPU-only inline asm under the project rule (header `asm=vfpu`, an `Original inline VFPU asm:` reason line, VFPU instructions only; owner decision 2026-10-27) are allowed and tagged as idioms, and so is assembly in the five functions of its list `ORIGINAL_ASSEMBLY`, which were assembly in the original (owner decision 2026-12-25). `hstmatch.py`, `hstlint.py` and the maintainer's `hstlane.py harvest` (not in the public tree) all call it. |
| `hstlint.py` | Quality report over `src/` (note kinds, matching idioms, fixed-offset casts, conflicting declarations); exits 1 when a source fails the gate, is a new source with a fixed-offset cast (`hstclean.py`), or holds a word that `hstmatch.py` reads as a compiler crash when a warning quotes it. |
| `hstclean.py` | The clean-match rules (`docs/COMPLETION.md`, "Byte-match and clean figures"): which sources reach a field through a fixed-offset pointer cast or mark a steering trick in their note comments, and which sources are new since the rule; `--list offset-cast` or `--list match-pending` names them, `--new` only the new ones. `hstprogress.py` computes the clean figure from it; `hstlint.py` and `hstprcheck.py` refuse new sources with a fixed-offset cast. |
| `hstread.py` | Readability work: `rank` (least readable sources and address pages), `tidy` (Ghidra typedef block to `hst/types.h`), `twins` and `harvest` (port a readability edit to the source's twins; copy a lane's edits back). |
| `hstgen.py` | Translate Ghidra pseudocode into candidate C/C++ variants and install the exact ones. |
| `hstcat.py` | Classify why generated candidates mismatched (frame, register allocation, ...). |
| `hstperm.py` | Random-mutation search that turns near-miss candidates into exact ones; the operators include loop forms (for/while/do-while), compound assignment, index versus pointer arithmetic, temporaries, casts, declaration scope, `register` and field-read order. |
| `hstflagsweep.py` | Compile near-miss sources under every mwccpsp build and a set of option combinations (`--flags`, so never a profile match) and tabulate the words that still differ; a 0 is a finding about the translation unit's flags, to be checked against its neighbours. |
| `hstclone.py` | Propagate an exact source to every function whose code differs only in addresses. |
| `hstfamilies.py` | Rank unmatched clone families by total bytes (one match unlocks a whole family). |
| `hstfingerprint.py` | Cross-title SDK fingerprints: `export` writes a catalogue of the accepted matches' masked fingerprints (outside the tree), `lookup CATALOGUE...` proposes clones in this title from another PSP decomp's catalogue, such as lbp-psp-decomp's. Proposals only; see [SDK fingerprint catalogue](#sdk-fingerprint-catalogue). |
| `hsttmpl.py` | Instantiate known container templates for every element size found in retail. |
| `hstlib.py` | Find newlib functions in retail by compiled-code signature (`index`, `report`). |
| `hstnewlib.py` | Turn `hstlib.py` hits into exact library sources (preprocessed with `-nostdinc`: newlib's headers plus `include/`, no compiler header text); `--regenerate` rebuilds installed library sources and their clones from the release, file and function their notes record. |
| `hstqueue.py` | Build work batches for matching agents: near misses first (ranked by code bytes per word left), then functions an earlier lane never reached, then fresh ones; never a matched or blocked function. Near-miss items carry their lever, and `--lever` offers only near misses with given levers. |
| `hstnearmiss.py` | Re-measure the near misses in `wip/` and give each a word class (which words are wrong) and a lever: the kind of work it needs, decided from its calls, then its control flow, then whether only relocated fields differ (`body`, `structure`, `referent`, `permute`, `types`, `frame`, `expression`), with the `MWCC-DIGEST.md` sections to read. Writes `try/nearmiss-report.json` and `.md`; `hstnearperm.py` seeds only the levers a permuter can fix. |
| `hstcheck.py` | Behavioural check of a near miss: runs the retail function and the candidate `hstmatch.py` linked from the same random (and, with `--captured`, captured) states in `hstinterp.py` and reports `SAME_RESULTS` ("behaves like the original on N states", never counted as matched), `SAME_TO_CALL` (the same up to a call it names), `DIFFERENT` with the first differing register or address, or `NOT_CHECKED` with the reason. See [Behavioural check of a near miss](#behavioural-check-of-a-near-miss). |
| `hstattempts.py` | Attempt ledger (`try/attempts.json`): one status per function (`exact`, `near`, `skip`, `untouched`, `blocked`) from the batches, the lanes' progress files, `src/`, `wip/` and `data/blocked_functions.json`; `blocked` validates the blocked list. |
| `hstfamily.py` | Compiler-family predictor (Metrowerks game code versus Sony psp-gcc SDK code) for functions that have no source yet; `evaluate` reports its cross-validated accuracy, `predict` writes `try/family-predictions.json`, which `hstqueue.py --public-first` uses. |
| `hstreview.py` | Local web app (127.0.0.1) for the owner's human review of matched sources. |
| `hstsample.py` | Write the reference-function sample manifest (digests of sources, targets and toolchain). |
| `hstorigin.py` | Classify every source by origin (`game`, `newlib`, `mw-runtime`, `sony-prx`, `sony-middleware-sgx`, `gcc-unattributed`) and write `ORIGINS.json`; prints counts and bytes per class. |
| `hstbootstrap.py` | `--out DIR --eboot FILE --sharing FILE`: check your decrypted executables against `data/modules.json` and write the campaign directory (ledger and input selection) the other tools read. |
| `hstpublish.py` | `--out DIR`: copy the would-be public tree, without the Sony SDK classes and without anything gitignored, and print what was left out, the rows of held-back sources in `REUSE.toml` (an annotation that loses all its rows goes with its comment) and in `third_party/newlib/README.md` included. A tracked source that is missing from the work tree stops the export. Never touches a git remote. |
| `hstpublic.py` | Maintainers: `sync` mirrors the `hstpublish.py` tree into the public-branch worktree and commits it; `check COMMIT` (run by the pre-push hook) refuses a commit that contains a non-publishable source; `check-figures` (run by the hook for a push to main) refuses a pushed tip whose figures are lower than the main it replaces; `install-hook` installs the versioned hook. |
| `hstprogress.py` | Progress against `docs/COMPLETION.md`: the tier ladder T1-T4 and the strict headline over all six modules' bytes, the public-eligible figures, the clean figure (`hstclean.py`), toolchain-blocked and awaiting-review counts. `--write` refreshes `progress.json` (shields.io endpoint), `docs/progress.svg`, the README badges (`docs/progress-badge.svg`, `docs/license-badge.svg`, `docs/platform-badge.svg`, drawn by `hstbadge.py`), `docs/progress.csv`, `docs/objdiff-report.json` (see `hstreport.py`) and the generated figure blocks (`<!-- hstprogress:begin NAME -->` ... `<!-- hstprogress:end -->`) in `README.md`, `docs/COMPLETION.md`, `docs/PROGRESS.md` and this guide; never edit those by hand. `--check-readme` checks every block and badge. The README's first block, the game's own code (`data/code-owners.json`), counts from the accepted ledger, which only the maintainers' tree has: without it `--write` refuses and `--check-readme` prints `NOT CHECKED` for that block. |
| `hstrelease.py` | Maintainers: the whole publish in one command. Dry run by default; `--apply -m MSG` runs push preparation and commits on `full`, refreshes the figures in a clean worktree (with the git-ignored build and port reports copied in), refuses if any published figure would go down, unless a recorded correction (`data/figure-corrections.json`, [docs/COMPLETION.md "Corrections"](COMPLETION.md#corrections)) covers exactly that drop and `docs/PROGRESS.md` lists it, syncs the public worktree and re-matches its new sources; `--push` also pushes and verifies the remote. |
| `hsttu.py` | Recovers the game's translation units (its original source files) into `data/translation-units.json`: a function that loads a file-name string (the Sharing module is a debug build whose assertions name their file), its EBOOT.BIN twin (unique signatures in the same order in both modules), the functions between two of the same unit (link order), and the functions of a C++ class whose other known functions are in one unit (its exclusive virtuals and the constructors and destructors that store its vtable; never across another unit). SDK library functions never join a unit; a unit split by another refuses the write. `--check` compares the committed file. Needs your decrypted modules. |
| `hstreport.py` | Writes `docs/objdiff-report.json`, an objdiff progress report (`report.proto` version 2, JSON form) of the two game modules, from the same figures as the README table; `--check` compares it with the figures measured now. `.github/workflows/progress-report.yml` uploads it as the artifact `UCUS98701_report` for bytematch.dev and recomp.fyi. Units, in this order: the game's own source files recovered by `hsttu.py` (`<module>/<file>.cpp`, all their functions, complete when every one is matched); one unit per published source for its other matched functions (with `source_path`); one `<module>/not-yet-recovered/FUN_<address>` unit per remaining function; and one `<module>/sdk-library-not-published` unit per module that counts the SDK library code without listing it. Every function of `data/functions-<module>.txt` is in exactly one unit, so the units add up to the module figures. It carries what the tree already publishes (addresses, sizes, source paths, header names, the recovered file names), never game bytes or disassembly; data is reported per module, as unmatched. |
| `hstport.py` | `python tools/hstport.py` compiles each EBOOT and Sharing source for Windows x64/x86 and Android arm64/armv7/x64 with a host ABI overlay; writes public/private byte-weighted reports under `try/`. `--targets` narrows iteration, `--parallel` sets compiler concurrency, and `--json` prints a summary. |
| `hstreuse.py` | `check`: every tracked file is covered by exactly one effective `REUSE.toml` annotation, and the README's licence badge names the licences of the map; `newlib [--write]`: regenerate the newlib annotations and the table in `third_party/newlib/README.md`. A private source (`gcc-unattributed`) that holds parts of newlib beside other code is `mixed`: its comment before the code says both `From newlib <version>: <parts>.` and `Not from newlib: <parts>.`, and it keeps every newlib notice in full, the default one (Red Hat) included; otherwise `check` refuses it. |

Tools that install sources (`hstgen`, `hstclone`, `hsttmpl`, `hstperm`, `hstnewlib`) write into `src/`, and `hstqueue`
prepares batches for automated agents. A tool installs a source only after the matcher reports EXACT. The maintainers
also run external AI agent lanes with orchestration scripts that are kept out of the public tree.

**Changing the verdict.** The verdict depends on the comparison code (`tools/hstmatch.py`,
`hstpromote.py`, `hstproof.py`, `hstgate.py`, `hstconfig.py`), the compiler profiles and `include/`. The toolchain
lock (`data/toolchain-manifest.json`) hashes all of them, so a change there is finished only when
`python tools/hstpromote.py migrate-toolchain --reason "..."` has reverified every accepted proof under the new
toolchain and written the lock; if any proof fails, the change is wrong, not the proof. Add synthetic, game-free
tests (`tools/test_*.py`, each runnable as `python tools/test_<name>.py`).

**Starter functions.** `data/starter-issues.json` lists the functions that an open
`good first issue` offers; `tools/hstattempts.py` reserves them, so `hstqueue.py` never batches them and
`hstnearperm.py` never permutes them. To open a starter issue, add its functions to the file in the same change;
when the issue closes, remove them. `python tools/hstattempts.py starters` lists the entries that a source now
covers.

### SDK fingerprint catalogue

Hot Shots Tennis and LittleBigPlanet link the same Sony SDK libraries, so a function matched in one decomp is often
byte-identical, apart from relocations, to one in the other. `tools/hstfingerprint.py` and lbp-psp-decomp's
`tools/lbpfingerprint.py` exchange identities of matched functions in one shared format, so either project's export
can be read by the other's lookup:

```text
python tools/hstfingerprint.py export --out <private path>          # maintainers: from the accepted ledger
python tools/hstfingerprint.py lookup <the other project's catalogue> [--module EBOOT.BIN] [--json <private path>]
```

The catalogue is one JSON object:

```json
{
 "format": "psp-decomp.sdk-fingerprints.v1",
 "masking": "clone-analyse.v2",
 "project": "hst-decomp",
 "entries": [
  {"instructions": 12, "masked_sha256": "<64 hex digits>", "source": "src/eboot/<name>_<addr8>.c",
   "licence": "CC0-1.0", "module": "EBOOT.BIN", "start": "0x<addr8>", "cc": "gcc171-O2"}
 ]
}
```

- One entry per accepted proof (`tools/hstproof.py`), sorted by `masked_sha256`. `instructions` is the number of
  32-bit words in the proof's claimed range; `source`, `module`, `start` and `cc` (the effective compiler profile)
  are the proof's; `licence` is the SPDX expression of the source's effective `REUSE.toml` annotation (the last one
  whose path matches, as `hstreuse.py check` decides).
- `masked_sha256` is the SHA-256 of the masked signature computed from the retail words, each signature word written
  as four little-endian bytes, in order. Export writes the masking `clone-analyse.v2`, which is what
  `tools/hstclone.py`'s `analyse` computes (identical in lbp-psp-decomp's `lbpclone.py`), so in-title clone families
  and cross-title fingerprints are the same relation:
  - a `j`/`jal` keeps only its opcode bits;
  - a `lui` keeps its upper 16 bits (opcode and register) and marks its register as holding a high half;
  - a word whose `rs` field names such a register keeps only its upper 16 bits when its immediate is the `%lo` half:
    an ALU immediate (`addi` to `xori`), an integer or FPU load or store, `cache`, `ll`/`sc`, or a VFPU load or
    store (`lv.s`, `lvl.q`/`lvr.q`, `lv.q`, `sv.s`, `svl.q`/`svr.q`, `sv.q`);
  - every other word is kept whole: branch offsets (branch-likely too) are PC-relative, and in COP1, COP2, VFPU,
    SPECIAL2 and SPECIAL3 words the `rs` field is a format or sub-opcode, not a base register;
  - a high half ends when an instruction writes its register: an ALU immediate or integer load (`rt`), a SPECIAL or
    SPECIAL2 instruction (`rd`), `seb`/`seh`/`wsbh`/`bitrev` (`rd`), `ext`/`ins` (`rt`), `ll`/`sc` (`rt`),
    `mfc1`/`cfc1` (`rt`) or `jal` (`ra`); another `lui` replaces it.
- `clone-analyse.v1` is the masking before #88, still read. It differs in two ways: every word with a primary opcode
  of 8 or more whose `rs` names a high-half register keeps only its upper 16 bits, and fewer writes end a high half
  (any SPECIAL3 instruction ends `rd`'s, of COP1 only `mfc1` ends one, and `ll`/`sc` and `jal` end none). Some
  functions therefore have different v1 and v2 fingerprints.
- Export writes `clone-analyse.v2`. Lookup reads `clone-analyse.v1` and `clone-analyse.v2` catalogues and
  fingerprints this title's functions with each catalogue's own masking, so a mix of catalogues compares like with
  like; it refuses any other `format` or `masking`. A change to either is a new version, made in both projects
  together: `tools/testdata/clone-analyse-masking.json`, the same file in both repositories, holds synthetic
  instruction streams with their fingerprints under every masking read, and each project's tests check those
  fingerprints and the file's SHA-256.
- A lookup matches on the pair (`instructions`, `masked_sha256`) and skips functions shorter than four instructions
  (`--min-instructions`), which collide by chance.

The catalogue lists identities only and authorises no reuse. A proposed clone is a lead: port the named source with
this title's addresses, then it must pass `tools/hstmatch.py` (EXACT) and the fake-match gate, and
`tools/hstpromote.py` decides as for any source; the exemplar's licence travels with any code reused (a source under
another licence needs its own `REUSE.toml` entry). Fingerprints derive from retail code, so a catalogue (or a
proposal list) is never versioned: the tool writes only outside the repository or to a gitignored path (default
`try/sdk-fingerprints-hst-decomp.json`), `.gitignore` ignores `sdk-fingerprints-*.json`, and `tools/hstprcheck.py`
refuses one in a pull request.

## Origin classes and the publish filter

`python tools/hstorigin.py` gives every source under `src/` and `wip/` one origin class and writes them to
`ORIGINS.json` (path to class); a clone inherits the class of its exemplar. A draft under `wip/` that looks like `game` by its
own header takes the class of the accepted source at its address, or `gcc-unattributed` when the accepted sources on both
sides of it have that class; a draft with another class keeps it.

| Class | Meaning |
|---|---|
| `game` | built with `mwccpsp` outside the runtime block: the game's own code, and the library templates its files instantiate |
| `newlib` | a newlib library function (`Library source: newlib ...` note), under newlib's own terms |
| `mw-runtime` | CodeWarrior's C++ runtime, a compiled library linked at 0x6e8 to 0x3000 of both game modules: every `mwccpsp` function of that block, its three assembly helpers (0x100c, 0x25a8, 0x260c), and any function with a Metrowerks runtime name (`__ptmf_scall`, `__destroy_*`, `__construct_*`, `__nw__FUi`) |
| `sony-prx` | code of a Sony system-library module (`libfont`, `scePsmf`, `scePsmfP`), kept in `src/libfont`, `src/psmf`, `src/psmfp` and `src/sharing_font` in the maintainers' tree |
| `sony-middleware-sgx` | the SGX sound library, Sony middleware linked into both modules as one block: treated like the Sony SDK |
| `gcc-unattributed` | `psp-gcc`-built code of `EBOOT.BIN` or the Sharing module that is not newlib: treated as Sony SDK until it is attributed |

`python tools/hstorigin.py` prints the current number of sources, source bytes and retail code bytes of each class.

Fifteen accepted sources resemble a draft of October 2026 whose header does not say who or what wrote it (early draft,
tool not recorded). Found on 2026-12-25 by comparing the texts; the sources match and keep their class. In `src/eboot/`:
`dbg_add_mode_value_002796b4.c`, `init_stages_002905bc.cpp`, `screen_state_update_001cad08.cpp`,
`setup_timed_effect_001c25b0.cpp`, `power_callback_00291434.cpp`, `ctor_002291cc.cpp`, `fade_step_000f0384.c`,
`spawn_00134414.cpp`, `vec_append_fast_000d8c98.cpp`. In `src/sharing_main/`: `blend_band_check_000ada38.cpp`,
`lane_motion_band_000ac150.cpp`, `loop_flags_sync_0017c6e8.c`, `pow_blend_curve_000bd070.cpp`,
`rotate_fwd_00110120.cpp`, `sync_player_profile_001a24ac.cpp`.

`python tools/hstpublish.py --out DIR` copies the tracked files into a would-be public tree in `DIR` (a new or empty
directory), leaving out the `sony-prx`, `sony-middleware-sgx` and `gcc-unattributed` sources, the maintainer-only paths (below), anything git
tracks although `.gitignore` says it is ignored, and the names of the left-out sources in the copied `ORIGINS.json`.
It prints what it left out (`--list` names every file) and runs only the local, read-only `git ls-files`: it never
touches a git remote. The classes to leave out are the one setting `EXCLUDED_CLASSES` at the top of
`tools/hstpublish.py`. **Why:** the reconstructions of Sony SDK and system-library code are not ours to release, so
they are excluded from public releases; in a public build those functions come from the user's own copy of the game.
(Sony SDK is excluded at publish time for now; the symbol maps in `symbols/`, the function lists in `data/` and the
boundary lists in `ghidra/` are not filtered.)

`PRIVATE_PATHS`, next to `EXCLUDED_CLASSES`, lists the maintainer-only files that are never published: working research notes,
the scripts that run external agent lanes, and the maintainers' pre-push hook (`tools/hooks/pre-push`, installed
with `python tools/hstpublic.py install-hook`).

## The private campaign pipeline

The exact matches here are also recorded in a private *campaign*: a hash-bound ledger that pins the toolchain
(wibo, `mwccpsp`, the PSPDEV binutils and the Sony `psp-gcc` kits), records each module and reviewed function
boundary, and rebuilds every source in `src/` with a pinned driver (`toolchain/drivers/` holds the first one). The
campaign's scripts, toolkit and handoff notes depend on workstation paths and private evidence, so they are kept
outside this repository. The tools in `tools/` need only the two campaign files named in `hst-config.json`, which `tools/hstbootstrap.py`
writes from your own decrypted executables.

## Licensing

The repository is licensed by path, following the [REUSE](https://reuse.software/) specification: `REUSE.toml` maps
path patterns to an SPDX licence identifier and a copyright statement, and the licence texts are in
[`LICENSES/`](../LICENSES/). `python tools/hstreuse.py check` verifies that every tracked file is covered by exactly one
effective annotation.

| Paths | Licence |
|---|---|
| `src/` (except the newlib-derived sources below), `wip/`, `symbols/`: the reconstructed code | **CC0-1.0** ([`LICENSE`](../LICENSE)), a public-domain dedication |
| `tools/`, `toolchain/`, `ghidra/scripts/`, `ghidra/run_commit_decompile.ps1`, `ghidra/boundaries-*.txt`, `include/`, `docs/`, `README.md`, `CONTRIBUTING.md`, `THIRD_PARTY.md`, `hst-config.example.json`, `.gitignore`, `.gitattributes`, `REUSE.toml`, `ORIGINS.json` | **MIT** |
| The newlib-derived sources in `src/` (exactly the files `tools/hstorigin.py` classifies as `newlib`) and `third_party/` | **their own terms** (BSD-style and similar notices kept in the files) |

- The CC0 dedication covers **only the project's own contributions**. It grants no rights in the original work of Sony
  Computer Entertainment, Clap Hanz, Metrowerks (the compiler's C++ runtime and library) or anyone else in *Hot Shots
  Tennis: Get a Grip*. The sources reconstruct a copyrighted program; they are provided for research, preservation and
  interoperability, and you need your own legally obtained copy of the game.
- Third-party code is under its own terms: the newlib-derived sources keep newlib's notices (each file's licence is
  recorded in `REUSE.toml`, the texts are `LicenseRef-Newlib-*` in `LICENSES/`), and the tools that are needed but not
  included have their vendors' licences. See [THIRD_PARTY.md](../THIRD_PARTY.md) and [`REUSE.toml`](../REUSE.toml).
- Until 2026-11-23 the reconstructed code was offered under GPL-3.0-or-later. The change is the decision of the
  project's owner, the author of every commit up to that date. The revisions published before then remain available
  under GPL-3.0-or-later; CC0-1.0 applies from that date on.
- Sony SDK and system-library reconstructions are kept out of public releases (see
  [Origin classes and the publish filter](#origin-classes-and-the-publish-filter)).
- This is not legal advice.
