# What 100% means

The goal of this project is a source tree from which the game's executables can be rebuilt, byte for byte, with
the original compilers, and then changed, relocated and rebuilt into whatever the owner wants. "100%" is defined here
once, at its strictest, so that no later requirement can lower a published percentage: every gate below is part of
the definition from the start, and the scope never shrinks.

## Scope (the denominator)

- **Modules:** every code module of the disc that the campaign ledger tracks: `EBOOT.BIN`, `hstp_trans_main.prx`
  (Sharing Version) and the four Sony modules the game ships and loads (`libfont.prx`, `scePsmf_library.prx`,
  `scePsmfP_library.prx`, `hstp_trans_sceFont_Library.prx`).
- **Bytes:** every byte of each decrypted module: code, initialised data, read-only data, small data, the size and
  placement of zero-initialised data, relocation tables, module info, and the import and export tables. The
  container encryption of the retail files is not part of the program and is not a target.
- **Nothing is removed from the denominator** because it is hard: a function the available toolchain cannot
  reproduce (`data/blocked_functions.json`) stays counted as not done until a toolchain or an explanation is found.
- Game data files on the disc (textures, models, audio, scripts) are inputs the build reads from the owner's own
  copy; they are not reconstructed here.

## Gates (a byte counts only when all of them hold)

1. **Exact.** The full module build reproduces the byte; a module is complete only when its whole rebuilt image has
   the same SHA-256 as the decrypted retail module.
2. **From source, with the original toolchain.** The byte comes from C or C++ compiled with the recorded profile
   (`mwccpsp` 3.0.1 build 219, or the identified Sony `psp-gcc` kit; for code a later Sony compiler built, the
   secondary `gcc402x` profile adopted by the owner on 2026-10-27, an open-source GCC 4.0.2 build with the pspdev
   Allegrex patch and measured Allegrex tuning whose provenance the toolchain lock records; and, for SDK and library
   code only, the `gcc404x` profile adopted by the owner on 2026-11-09, lbp-psp-decomp's GCC 4.0.4 build with the same
   kind of measured Allegrex changes including ins-from-zero, which the gate refuses outside the listed SDK units; under
   the same gate rule `gcc404d`, the later build of that compiler, and `gcc333x`, this repository's GCC 3.3.3 build
   with a measured Allegrex patch, owner decision 2026-12-25; and, only for CodeWarrior's C++ runtime at 0x6e8-0x3000
   of both game modules, which came to the game as a compiled library, the older build 205 of `mwccpsp` from the same kit
   (`mwcc205`, owner decision 2026-12-25), which the gate refuses everywhere else)
   and recorded per-file settings, or from
   hand-written assembly only where the original was assembly. Never: retail bytes included as binary, machine code
   pasted into a source (`asm` statements that emit instructions, `.word`/`.byte` emission), object or byte patching,
   post-link fix-ups, changes to the verifier, skipped comparisons, or experimental flags (`extra=`).
   Assembly is allowed in two cases. The first (owner decision 2026-12-25) is five functions, the same in both game
   modules, that were assembly in the original: `memcpy` and `strlen`, in newlib's own text, and three helpers of the
   CodeWarrior C++ runtime (`__ptmf_scall`, `__throw` and the jump into a catch block at 0x25a8), written for this
   project. `hstgate.ORIGINAL_ASSEMBLY` lists each by module, address and name, with the reason and the instructions it
   may use; `hstgate.py` reports them as the idiom `original-assembly` and refuses assembly in any other function. They
   count as matched, but not as C or C++ and not as clean.
   The second (owner decision 2026-10-27, the rule lbp-psp-decomp also adopted): inline VFPU assembly where the
   original SDK or game code used it. The PSP compilers emit almost no VFPU instructions, so that code was
   written as inline `asm` and is reconstructed as such. It is allowed only in a source whose header says
   `asm=vfpu`, with a line starting `Original inline VFPU asm:` giving the reason, and only when every
   instruction in the asm is a VFPU instruction with explicit `offset(base)` memory operands or `"m"` operands
   for locals and parameters (plus the SDK's
   `.set push`/`noreorder`/`pop` mode switches, which emit nothing; the owner approved both of these extensions on
   2026-10-27); `hstgate.py`
   reports it as the idiom `vfpu-inline-asm` and refuses anything else. All code around it is C.
   A named steering class (owner decision 2026-11-09): a per-function optimiser pragma that the original compiler
   documents (`hstgate.STEER_PRAGMAS`: `opt_lifetimes`, `opt_dead_assignments`, `opt_propagation`, ...) may make
   one function byte-identical when no natural source matches. It is scoped to that function (`#pragma push` /
   `#pragma pop`, or a later `#pragma <name> reset`) and the source's note names it, `steer=pragma:<name>`;
   `hstgate.py` reports it as the idiom `steer-pragma`, a lane harvest refuses a steering pragma written any other
   way, and `tools/hststeer.py` lists and counts every such source (including the 13 sources accepted before the
   rule, whose pragmas are unscoped and unnamed). When one pragma explains several functions of a translation unit,
   it becomes that unit's setting instead.
3. **In its place in the whole module.** The source is compiled in its translation unit and linked in link order as
   part of the module build. Today's function-at-a-time matches (`tools/hstmatch.py`) are a necessary step, counted
   in tier 1 below, not the goal.
4. **Data is source too.** Initialised and read-only data are defined in source (or are the pools the compiler
   generates from it), not binary blobs.
5. **Relocatable.** No numeric addresses in source: every reference is symbolic. A shifted build (padding inserted
   ahead of the code and the data, then rebuilt) still loads and runs a documented scenario, which proves the tree
   can be modified.
6. **Reproducible.** A clean checkout plus the owner's own disc builds every module with documented commands; no
   Ghidra project or private cache is needed.
7. **Reviewed.** Every source has passed human review (names and types); no placeholder `FUN_`/`DAT_` names remain
   in reviewed code, and no symbol is declared with conflicting types in different files.

## Tiers (how progress is reported)

The headline figure is **strict**: bytes passing all seven gates over all in-scope bytes. Because the gates and the
scope are fixed, it can only rise; a published figure goes down only through a recorded correction of a measurement
error ([Corrections](#corrections)). The tiers below explain where the remaining work is; each is a share of the same
denominator.

| Tier | A byte is in this tier when | Measured <!-- hstprogress:begin completion-date -->2026-12-27<!-- hstprogress:end --> (public sources) |
| --- | --- | --- |
| T1 | its function matches exactly in isolation (`hstmatch.py`) | <!-- hstprogress:begin completion-t1 -->56.163% (5,209,544 B<!-- hstprogress:end -->; code only, matched one function at a time; data is not counted in this tier) |
| T2 | it is reproduced by the whole-module build from source (gates 1-4, 6) | <!-- hstprogress:begin completion-t2 -->75.604% (7,012,892 B<!-- hstprogress:end -->; code, data and relocation-table bytes the whole-module build produces from source, so it can exceed T1; retail-derived scaffolding is never counted; current public build reports, both game-module images identical and all generated relocation tables equal) |
| T3 | T2, and the shifted build passes (gate 5) | <!-- hstprogress:begin completion-t3 -->75.420% (6,995,828 B<!-- hstprogress:end -->; shifted static checks and numeric-address scans passed for counted sources; shifted runtime not run) |
| T4 = strict | T3, and the source is reviewed (gate 7) | <!-- hstprogress:begin completion-t4 -->0.000% (0 B)<!-- hstprogress:end --> |

**Byte-match and clean figures** (owner decision 2026-11-23). The byte-match figure is tier 1's code figure over the
functions of the two game modules (the README's "Code matched"): every exact source counts and it never drops. The
clean figure has the same denominator and counts a function's code bytes only when a clean source covers it:
<!-- hstprogress:begin completion-clean -->73.844% (4,255,700 of 5,763,080 B<!-- hstprogress:end -->). A source is not clean when it
reaches a field through a fixed-offset pointer cast or when its note comments (the comments between the header and
the code) mark a steering trick (`MATCH-PENDING matching idiom: <what>`, or `matching idiom:` in a note written before
2026-11-23). `tools/hstclean.py` defines both precisely. A fixed-offset cast is a cast to a pointer type applied
directly to a parenthesised sum whose terms include at least one integer literal and at least one other term
(`*(int *)(p + 0x14)`, `(S **)((int)self + 8)`, `(int *)(base + 0x10 + i * 4)`); `(int *)p + 4`, `(int *)(p + i * 4)`
and a sum of literals only are not. Sources accepted before 2026-11-23 with such casts stay in the byte-match figure
and are queued for retyping. A source added on or after that date with one is refused: `tools/hstprcheck.py`
`offset-cast` refuses every such source a pull request adds, and `tools/hstlint.py` `offset-cast-new` every such source
of the tree except a clone (`tools/hstclone.py`) of a source accepted before that date, which repeats that source's
code and is retyped with it.

Current figures are drawn in [`progress.svg`](progress.svg) and [`progress-map.svg`](progress-map.svg) and computed by
`python tools/hstprogress.py` (the denominator is every byte of the six decrypted module images).

The public repository excludes the Sony SDK reconstructions (see `README.md`), so it reports its own public-eligible
figures beside these; they are never presented as the strict figure.

## Milestones (capabilities on the way)

The strict figure is the goal; the milestones say what the source tree can already do. Each one is reached only when
its own criterion fully holds; `data/milestones.json` defines them, `tools/hstmilestones.py` measures them, and the
first date each reached 100% is kept in `milestones.json` (a later drop is shown as REGRESSED, never hidden).
[`progress-milestones.svg`](progress-milestones.svg) draws them.
[`PORTING.md`](PORTING.md) records the measured host-source portability milestone.

| # | Milestone | Reached when |
| --- | --- | --- |
| 1 | Every byte classified | every function boundary and region of the six modules is reviewed; no open candidate span |
| 2 | Game code matched | every function of `EBOOT.BIN` and the Sharing Version matches (tier 1) |
| 3 | All code matched | every function of all six modules matches (tier 1) |
| 4 | PSP rebuild | the two executables are rebuilt byte for byte from source; Sony's library modules come from the owner's disc |
| 5 | Moddable PSP rebuild | the same builds still load and run when relocated (tier 3) |
| 6 | Every module rebuilt | all six modules are rebuilt from source; no original binary is needed |
| 7 | Portable source | every source of the two executables compiles for 32- and 64-bit Windows and Android with a host compiler |
| 8 | Platform layer | every PSP system function the game imports has a complete host implementation in Nakagawa Recomp's runtime |
| 9 | Plays on Windows, hybrid | a native Windows build (matched functions from source, the rest from Nakagawa Recomp) completes the documented scenario |
| 10 | Plays on Windows from source | the same, with every function from this source |
| 11 | Plays on Android, hybrid | as 9, on Android |
| 12 | Plays on Android from source | as 10, on Android |
| 13 | Strict 100% | every gate above holds for every byte of the six modules |

Nakagawa Recomp covers what this source cannot yet (owner decision, 2026-10-21): its runtime is the platform layer and
its recompiled code fills unmatched functions in the hybrid builds. What either project learns is shared as verified
facts; game-derived code never moves into Nakagawa Recomp.

Public figures follow the public tree: Sony code kept out of this repository is not counted in the public milestones'
denominators (it stays in the strict scope), and a public PSP rebuild may take that code from the owner's own
executable. The work order puts the files that belong in this repository first.

## Corrections

The definition above is never changed to lower a figure, but a tool can measure it wrongly, for example by leaving out
of a denominator bytes that this page counts. The honest figure is then lower than the published one. It is published
only as a recorded correction:

- the maintainer approves the correction (usually on the pull request that fixes the measurement);
- the maintainer appends an entry to [`data/figure-corrections.json`](../data/figure-corrections.json) when landing
  the correction, with the number of the pull request that corrects the measurement (`pr`) and where it is
  (`repository`: `public` for the public repository, hst-decomp, and the note links it; `maintainers` for the
  maintainers' repository, which is not public, and the note names it without a link), the `reason` (plain text), who
  approved it (`approved_by`) and when (`approved_on`, YYYY-MM-DD, not after the publish), and every figure it
  lowers: the figure file, the figure's key as the publish step names it, the published value (`old`) and the
  corrected value (`new`, or null for a figure that no longer has a value). A contributor's pull request never
  changes the record: `tools/hstprcheck.py` refuses an entry added, changed or removed;
- the publish step (`tools/hstrelease.py`, step 3) compares every figure with the published one. The entries that are
  not published yet must match exactly the figures that go down, with those values; any other drop, and any recorded
  figure that does not go down to its recorded value, refuses the publish. Published entries are never changed or
  removed, and no option skips the check;
- [`PROGRESS.md`](PROGRESS.md#corrections) lists every correction, and the publish step refuses unless it lists
  exactly the recorded ones, so the note is published with the lower figure.

A function that disappears from the objdiff report is never a correction, nor is a figure that is not a finite number.
Neither is a drop caused by missing inputs or lost sources: those are fixed, not recorded.

## What 100% cannot mean

The original source text, comments and most names are not in the executables. A complete reconstruction compiles to
the same bytes and behaves the same; its names, types and structure are the project's best reconstruction, which is
why gate 7 requires human review.
