# Agent guide

Rules for coding agents (and people) in this matching decompilation of the PSP game Hot Shots Tennis: Get a Grip:
which document to read for which task, and the rules that are never relaxed.

## Read first

| Task | Read |
| --- | --- |
| Setting up, the tools, the source header keys | [docs/GUIDE.md](docs/GUIDE.md) |
| Matching a function: method, file format, note line, source quality, near misses | [CONTRIBUTING.md](CONTRIBUTING.md) |
| Compiler behaviour (saves many compiles) | [docs/MWCC-DIGEST.md](docs/MWCC-DIGEST.md), then the newest lines of the append-only log [docs/MWCC-NOTES.md](docs/MWCC-NOTES.md) |
| What counts as done, and the progress tiers | [docs/COMPLETION.md](docs/COMPLETION.md), [docs/PROGRESS.md](docs/PROGRESS.md) |
| Prompting a matching agent for one batch | [docs/LANE-PROMPT-TEMPLATE.md](docs/LANE-PROMPT-TEMPLATE.md) |
| Changing the comparison tools; opening or closing a starter issue | [docs/GUIDE.md](docs/GUIDE.md), Tools: "Changing the verdict", "Starter functions" |

The maintainers' tree also holds the external-lane brief (`docs/LANE-TASK.md`, `docs/AGENT-BRIEF.md`), kept out of
the public repository with the lane scripts and the accepted ledger (`tools/hstpublish.py`, `PRIVATE_PATHS`). Where
the brief and this file disagree, the stricter rule applies.

## Kinds of work

- **Matching** (most work): one function at a time, by the method in CONTRIBUTING.md. Experiments go in your own
  directory under `try/` (gitignored); an EXACT source goes to `src/<module dir>/`; a close attempt goes to `wip/`.
  Agents running as a lane stay inside their lane directory and follow their prompt.
- **Starter functions are for new contributors.** Agents never match, permute or install a function listed in
  `data/starter-issues.json` (an open `good first issue` offers it), not even as a helper; the issue's contributor
  does.
- **Tools.** A change to anything the toolchain lock hashes (comparison code, compiler profiles, `include/`) is
  finished only when `hstpromote.py migrate-toolchain` has reverified every accepted proof and written the lock; if
  any proof fails, the change is wrong, not the proof. Add synthetic, game-free tests.
- **Accepted ledger and the public tree** are work for the maintainer and the maintainer's own agents:
  `tools/hstpromote.py` is the only writer of `data/accepted-ledger.jsonl`, `data/accepted-journal.jsonl` and the
  two lock files. The public tree is built from the maintainers' tree by their release tooling
  (`tools/hstrelease.py`).
- **Publishing.** Only the maintainers' publish step pushes to the public repository, after every check it runs has
  passed. The maintainer's own agents may, without asking, land a pull request in the maintainers' tree once they
  have re-verified it, run `hstpromote.py migrate-toolchain`, run the publish step for any verified update (a
  harvest, a toolchain migration, a tool change, instruction or documentation files) and push branches to the
  maintainers' private backup remote. Lane agents never push, and a contributor's agent pushes only to its own fork
  for a pull request. Nobody force-pushes, rewrites published history, tags or releases. Besides the publish, the
  maintainers' pre-push hook lets a maintainer's agent push a `docs/*` topic branch, under the same name, for a pull
  request.

## Matching rules

- **Skills.** Where your tool supports skills, use the lemiur matching skills (`orchestrator`, `matcher`,
  `wall-identifier`, `helper-recovery`, `permute`, `decomp-code-rules`; source:
  <https://github.com/lemiur/Game-Decompilation-Skill-For-Claude>). This file overrides their defaults.
- **Typed struct members, never fixed-offset pointer casts.** Every new match reaches a field through a member of a
  declared struct or class, never through a pointer plus a constant offset cast to another type, or it is not
  accepted. A source accepted before 2026-11-23 with such a cast stays counted in the byte-match figure (that
  figure is never lowered) but is not clean: the separate clean figure leaves it out (no tool here computes that
  figure yet), and these sources are queued for retyping.
- **One home per type.** A type that several sources use is declared in one header under `include/hst/` and nowhere
  else: edit the header that owns it; never declare it again in a source or in a second header. A cleanup pass
  merges the duplicates that exist.
- **No fakematches.** Nothing is written only to steer the compiler (the `decomp-code-rules` skill lists what is a
  fakematch and what is a genuine idiom), except a steering trick under the `MATCH-PENDING` rule below.
- **Readability from the first commit.** Names, types and structure are in place when a source is first committed,
  not left for a later clean-up.
- **Debug symbols where they exist.** Before inventing a name or a type, check debugging.games for a build of this
  game or a related title that has symbols.

## Integrity rules (never relaxed)

- **Only EXACT counts.** A source is a match only when `python tools/hstmatch.py <file>` reports `EXACT` for the
  installed file: the compiled and linked bytes equal retail with no masking. A maintainer re-verifies every
  harvested source; a claim without matcher output is not a result.
- **Real source only.** No machine code in a source: no `asm` statements that emit instructions, no
  `.word`/`.byte`/`.incbin`, no code-emitting pragmas, no data steered into `.text`, no `extra=` header or `--flags`
  result in `src/`. `tools/hstgate.py` refuses such a source (`EXACT_FAILS_GATE`). Allowed `asm`, reported as
  idioms: a `register T x asm("$N")` binding, an empty `asm("" ::: "memory")` barrier, and **inline VFPU asm
  where the original SDK or game code used it** (the same rule as the LittleBigPlanet decomp): the header says
  `asm=vfpu`, a line starting `Original inline VFPU asm:` gives the reason, and every instruction in the asm is a
  VFPU instruction (no other instruction, label or VFPU branch; the allowed operand forms and `.set` mode switches
  are in CONTRIBUTING.md "Ground rules"). Write everything else in C; one non-VFPU instruction makes it `asm-emit`
  again. The only other assembly is in the five functions of the next rule. The whole rule is docs/COMPLETION.md
  "From source, with the original toolchain".
- **Five assembly functions, and no sixth.** Outside the VFPU rule, exactly five functions may hold assembly, because
  they did in the original: `memcpy` (0x11090), `strlen` (0x14a40), `__ptmf_scall` (0x100c), `__throw` (0x260c) and
  `FUN_000025a8` (0x25a8, the jump into a catch block). They have the same addresses in `EBOOT.BIN` and
  `hstp_trans_main.prx`, and all are matched. Never write another function as assembly and never add one to
  `ORIGINAL_ASSEMBLY` in `tools/hstgate.py`: only the maintainer decides that. If a function looks like assembly in
  the original, leave it unmatched and report it.
- **Compiler profiles.** MWCC build 219 and the Sony gcc131/gcc171 kits are the defaults; `cc=gcc402x-*` (GCC 4.0.2 +
  pspdev patch + Allegrex tuning) is secondary, only for functions the defaults cannot reproduce; `cc=gcc404x-*` is
  only for the Sony SDK objects docs/GUIDE.md "Source conventions" names.
- **Older MWCC builds: C++ support code only.** The support code of CodeWarrior's C++ runtime (0x6e8-0x3000 in
  `EBOOT.BIN` and `hstp_trans_main.prx`) came to the game as a ready-made library, built with an older MWCC. Only a
  function of that code that build 219 does not reproduce may use `cc=mwcc205` (build 205). The game's own code never
  uses an older build, however close it gets, and `tools/hstgate.py` refuses it there. Another build or a wider range
  is the maintainer's decision.
- **No steering tricks presented as code.** A construct there only to steer the compiler (a duplicated condition,
  a dummy local or parameter, `volatile`, a self-assignment, a gratuitous cast, a `goto`) is allowed only as the
  only exact form found, marked `MATCH-PENDING matching idiom: <what>` in the note line; it counts in the byte-match
  figure, not the clean one, and is queued for a real fix. Without the marker it is not accepted; a note written
  before 2026-11-23 that says only `matching idiom:` means the same.
- **True notes: "by an AI agent".** Note lines must be true. When an agent wrote or corrected a source, its note says
  "by an AI agent", never "Hand-written" or "by hand": those words are for a person's own work. The brackets name the
  tool and model, or say "tool not recorded" when nothing shows which it was; never guess one. The forms are in
  CONTRIBUTING.md, "Line 2: the note". The notes that the tools write, and the notices of upstream authors, stay as
  they are.
- **Relocatable.** Name every address through a symbol (`FUN_`/`DAT_` address names, or a line appended to
  `symbols/<module>.txt`), never through a numeric constant cast to a pointer. Decode `lui`/low-half pairs with the
  sign-extended low half before naming a symbol.
- **Never edit the verdict.** Do not edit `tools/` as part of a matching change, do not edit or delete existing
  lines of `symbols/` (append only), and never hand-edit the ledger, journal or lock files.
- **Never lower a figure.** A change that would drop accepted bytes or lower a progress figure is refused, not
  worked around; `hstpromote.py` refuses a promotion that loses coverage, and only an explicit `retract` with a
  reason removes accepted bytes. A published figure goes down only through a correction of a measurement error that
  the maintainer approved and `data/figure-corrections.json` records (docs/COMPLETION.md, "Corrections");
  `tools/hstrelease.py` refuses any other drop.
- **No game material.** Never commit or send retail modules, decrypted assets, disassembly dumps of whole modules,
  keys, saves or private captures. Never upload retail bytes, disassembly or pseudocode to a public or community
  hosted tool (decomp.me, paste sites, public trackers); the model providers the owner already uses for matching
  lanes may receive the function-level disassembly and pseudocode a lane needs. This permits no other hosted tool.
  Keep machine-specific paths in the gitignored `hst-config.json`.
- **Shared resources.** Use `--parallel 4` at most for `hstmatch.py`; do not run the tools that write into `src/`
  (`hstgen`, `hstclone`, `hsttmpl`, `hstperm`, `hstnewlib`) or build batches (`hstqueue`) unless the maintainer asked;
  do not search recursively outside `src/`, `wip/`, `docs/`, `symbols/`, `include/` and your own `try/` directory.
