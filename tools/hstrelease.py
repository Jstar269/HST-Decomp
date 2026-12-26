#!/usr/bin/env python3
"""Maintainer tool: publish the full branch to the public repository in one command.

    python tools/hstrelease.py                     dry run (the default): nothing is committed, synced or pushed
    python tools/hstrelease.py --apply -m MSG      commit on full, sync the public worktree and commit it there
    python tools/hstrelease.py --push -m MSG       --apply, then push `public` as the remote's main and verify it

Run it from the maintainers' checkout of `full`. The steps (each refuses, exit 1, on a problem):

 1. Push preparation: `bash tools/hstpushprep.sh`, then `bash tools/hstpushprep.sh stage`; commit on full when
    anything is staged (message: -m). It adds no source of its own: the search for clones is a separate order
    (`hstpushprep.sh --clones`) and its sources go through a pull request. The dry run does not run this step (it takes
    the shared lock); it names what the step would send through the promotion gate and uses the checkout's HEAD.
 2. A clean temporary git worktree of that commit (the export copies the working tree, so a lane's uncommitted work
    must not reach it), with the git-ignored inputs copied in: hst-config.json, try/build/*report.json,
    try/port-report.json and try/port-private-report.json. Without them T2/T3 and the portable-source milestone
    silently drop to 0, so a missing input refuses. Then `hstprogress.py --write` there, which also rewrites the
    generated figure blocks (hstprogress.BLOCK_FILES), and `hstprogress.py --check-readme`. Then licence
    compliance: `hstreuse.py check` there must be COMPLIANT (any PROBLEM line, a non-zero exit or a missing verdict
    refuses), so nothing is synced or committed on the public branch from a commit that is not.
 3. Never-lower guard: every figure of progress.json, docs/milestones.json and docs/objdiff-report.json is compared
    with the last published one (the public repository's main, fetched from origin when the step runs; never the
    public worktree's HEAD, which may hold an unpushed commit or lag behind, and a remote that cannot be read
    refuses); a figure that goes down or becomes null refuses, unless
    a recorded correction covers it. A correction is an entry of data/figure-corrections.json (CORRECTIONS) that the
    published copy of that file does not have yet: it names the pull request (of the public repository or of the
    maintainers'), the reason, who approved it and when,
    and each figure it lowers with its published and its corrected value. The new entries must match exactly the
    figures that go down, with those values: a drop no new entry records refuses, and so does a recorded figure
    that does not go down to that value or an approval dated after the publish date (--date) or today. The
    published entries are append-only, and a function that leaves the objdiff report (moved()) or a figure that is
    not a finite number is never a correction. There is no option that skips this step. docs/PROGRESS.md lists
    every correction (hstprogress.py renders it in step 2), and this step refuses unless its block
    progress-corrections lists exactly the recorded corrections, so the note is published with the lower figure.
 4. --apply/--push: the figure files step 2 rewrote are committed in the clean (detached, never pushed) worktree,
    because the sync refuses uncommitted changes to tracked files; any other modified tracked file refuses. Then
    `hstpublic.py sync` from the clean worktree into the public worktree (the dry run mirrors into a detached
    temporary worktree of the public HEAD instead and commits nothing), then `hstreuse.py check` on the synced public
    tree (what is pushed) must be COMPLIANT too, then `hstmatch.py` on every src/**/*.c|cpp of the public tree that
    is added or modified since the remote's main (origin/main; the public HEAD before the sync when there is none):
    every one must be EXACT, including those of an earlier run that refused or was not pushed.
 5. --apply/--push: the refreshed figure files are committed on full too (refused if full's copies changed meanwhile).
    The dry run names them after step 2.
 6. --push: `git push origin public:main`, then `git ls-remote origin main` must equal the public HEAD; prints the
    `gh run list` command for the Progress report workflow.

The public worktree is the worktree of this repository that has the `public` branch checked out (--public overrides).
The push preparation lock (try/auto.lock) is released at the end of an --apply/--push run.
"""
from __future__ import annotations

import argparse
import datetime
import json
import math
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstproof

ROOT = Path(__file__).resolve().parents[1]
FIGURE_FILES = ("progress.json", "docs/milestones.json", "docs/objdiff-report.json")
IGNORED_INPUTS = ("hst-config.json", "try/build/*report.json", "try/port-report.json", "try/port-private-report.json")
SOURCE = re.compile(r"^src/.+\.(c|cpp)$")
TRAILER = re.compile(r"^[A-Z][\w-]*: .+$")
WORKFLOW = "progress-report.yml"


def bash() -> str:
    """The shell that runs tools/hstpushprep.sh. On Windows a bare `bash` from Python resolves to WSL's
    System32\\bash.exe, where the config's Windows paths (campaign_root) do not exist and the promotion gate refuses
    (2026-10-22); use Git for Windows' bash, as the maintainers do by hand. HST_BASH overrides it."""
    if os.environ.get("HST_BASH"):
        return os.environ["HST_BASH"]
    if os.name == "nt":
        for candidate in (Path(os.environ.get("ProgramFiles", r"C:\Program Files")) / "Git" / "bin" / "bash.exe",
                          Path(shutil.which("git") or "").parent.parent / "bin" / "bash.exe"):
            if candidate.is_file():
                return str(candidate)
        raise Refused("Git for Windows' bash.exe was not found; set HST_BASH to it (WSL's bash cannot run the "
                      "push preparation with Windows config paths)")
    return "bash"


class Refused(Exception):
    pass


def git(cwd: Path, *args: str, check: bool = True) -> str:
    r = subprocess.run(["git", *args], cwd=cwd, capture_output=True, text=True, encoding="utf-8", errors="replace")
    if check and r.returncode:
        raise Refused(f"git {' '.join(args)} failed in {cwd}:\n{r.stderr.strip()}")
    return r.stdout


MATCH_CHUNK = 300   # sources per hstmatch.py call in step 4


def run(cmd: list[str], cwd: Path) -> tuple[int, str]:
    """Run `cmd` and echo its output; (exit status, output)."""
    print(f"$ {' '.join(cmd)}", flush=True)
    r = subprocess.run(cmd, cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding="utf-8",
                       errors="replace")
    out = r.stdout.replace("\r\n", "\n")
    print(out, end="" if out.endswith("\n") or not out else "\n", flush=True)
    return r.returncode, out


def step(n: int, title: str) -> None:
    print(f"\n== {n}. {title}", flush=True)


# --------------------------------------------------------------------------------------------------------------
# never-lower guard

def figures(name: str, doc) -> dict[str, float | None]:
    """{figure key: value} of one figure file. Counts that may fall as work is done (the open candidate spans and
    the missing imports in the milestones' detail text) are not figures; a milestone's reached date and regressed
    flag are (a date that disappears or a flag that turns on is a drop). A milestone, category or unit listed twice
    raises ValueError: its later copy would hide a drop in the first (as lbp-psp-decomp's tools/lbppublic.py)."""
    for what, items, key in (("milestone", doc.get("milestones", []) if name == "docs/milestones.json" else [], "id"),
                             ("category", doc.get("categories", []) if name == "docs/objdiff-report.json" else [],
                              "id"),
                             ("unit", doc.get("units", []) if name == "docs/objdiff-report.json" else [], "name")):
        ids = [i.get(key) for i in items]
        if len(set(ids)) != len(ids):
            raise ValueError(f"a {what} is listed twice ({sorted({i for i in ids if ids.count(i) > 1})})")
    out: dict[str, float | None] = {}
    if name == "progress.json":
        m = re.fullmatch(r"([\d.]+)% \(tier 1: ([\d.]+)%\)", str(doc.get("message", "")))
        out["strict_percent"] = float(m.group(1)) if m else None
        out["t1_percent"] = float(m.group(2)) if m else None
    elif name == "docs/milestones.json":
        for ms in doc.get("milestones", []):
            out[f"{ms['id']}.progress"] = ms.get("progress")
            out[f"{ms['id']}.reached"] = 1.0 if ms.get("reached") else 0.0
            out[f"{ms['id']}.not_regressed"] = 0.0 if ms.get("regressed") else 1.0
    elif name == "docs/objdiff-report.json":
        # The layout of the units is not a figure: a function that becomes matched leaves its not-yet-recovered unit
        # (the unit vanishes, `total_units` falls), and an SDK-class match leaves a recovered file's unit for the
        # unlisted SDK unit (that unit's total_* fall). moved() checks instead that every such function is still
        # accounted for. The aggregate measures, each module's (category's) measures but total_units, and every
        # unit's match measures stay figures: a module's figures are published per module, and one module can fall
        # while another rises by as much, which the totals do not show.
        def measures(prefix: str, m: dict, unit: bool) -> None:
            for k, v in m.items():
                if (unit and k.startswith("total_")) or (not unit and k == "total_units"):
                    continue
                out[f"{prefix}{k}"] = None if v is None else float(v)
        measures("", doc.get("measures", {}), False)
        for cat in doc.get("categories", []):
            measures(f"category:{cat['id']}.", cat.get("measures", {}), False)
        for unit in doc.get("units", []):
            measures(f"{unit['name']}.", unit.get("measures", {}), True)
    return out


def _module(unit: dict) -> str:
    return (unit.get("metadata") or {}).get("module_name") or unit["name"].split("/", 1)[0]


def _functions(unit: dict) -> dict[str, tuple[str, int, bool]]:
    """{address: (name, size, matched)} of a unit's listed functions; matched means fuzzy_match_percent 100."""
    out = {}
    for f in unit.get("functions") or []:
        address = str((f.get("metadata") or {}).get("virtual_address", f.get("address", f["name"])))
        out[address] = (f["name"], int(f.get("size") or 0), float(f.get("fuzzy_match_percent") or 0.0) >= 100.0)
    return out


def moved(name: str, old_doc, new_doc) -> list[str]:
    """Every function listed in a published unit of the objdiff report that is no longer listed in that unit and is
    not accounted for in the candidate. Accounted for means: listed in another unit of the same module, matched, at
    least as large as before; or, for a function that was unmatched, absorbed by the module's unlisted unit (an
    auto-generated unit that lists no functions, the SDK code that is counted but not published), whose
    total_functions and total_code grow by at least the absorbed count and bytes."""
    if name != "docs/objdiff-report.json":
        return []
    old_units = {u["name"]: u for u in old_doc.get("units", [])}
    new_units = {u["name"]: u for u in new_doc.get("units", [])}
    listed: dict[tuple[str, str], tuple[str, str, int, bool]] = {}
    for u in new_units.values():
        for address, (fname, size, matched) in _functions(u).items():
            listed[(_module(u), address)] = (u["name"], fname, size, matched)
    out = []
    pending: list[tuple[str, str]] = []  # (module, description) of unmatched functions no unit lists any more
    absorbed: dict[str, list[int]] = {}
    for uname, u in old_units.items():
        still = _functions(new_units[uname]) if uname in new_units else {}
        for address, (fname, size, matched) in _functions(u).items():
            if address in still:
                continue
            where = f"{name} {uname}: function {fname} ({size} B)"
            now = listed.get((_module(u), address))
            if now is not None:
                nunit, _, nsize, nmatched = now
                if not nmatched or nsize < size:
                    out.append(f"{where} moved to {nunit} but is not matched there at {size} B or more")
            elif not matched:
                acc = absorbed.setdefault(_module(u), [0, 0])
                acc[0] += 1
                acc[1] += size
                pending.append((_module(u), where))
            else:
                out.append(f"{where} disappeared from the report (it was matched)")
    grown = {}
    for uname, u in new_units.items():
        if u.get("functions") or not (u.get("metadata") or {}).get("auto_generated"):
            continue
        before = (old_units.get(uname) or {}).get("measures", {})
        after = u.get("measures", {})
        g = grown.setdefault(_module(u), [0, 0])
        g[0] += int(after.get("total_functions") or 0) - int(before.get("total_functions") or 0)
        g[1] += int(after.get("total_code") or 0) - int(before.get("total_code") or 0)
    for module, where in pending:
        count, size = absorbed[module]
        g = grown.get(module, [0, 0])
        if g[0] < count or g[1] < size:
            out.append(f"{where} disappeared from the report (the module's unlisted units grew by {g[0]} "
                       f"functions / {g[1]} B, {count} functions / {size} B left the listed units)")
    return out


EPS = 1e-9          # two figure values closer than this are equal


def drops(name: str, old_doc, new_doc) -> list[tuple[str, float, float | None, str]]:
    """(figure key, published value, candidate value, description) of every figure of `name` that is lower in
    `new_doc` than in `old_doc`, null, or gone (the candidate value is None for both)."""
    old, new = figures(name, old_doc), figures(name, new_doc)
    out = []
    for key, was in old.items():
        if was is None:
            continue
        now = new.get(key)
        if key not in new:
            out.append((key, was, None, f"{name} {key}: {was:g} published, now missing"))
        elif now is None:
            out.append((key, was, None, f"{name} {key}: {was:g} published, now null"))
        elif now < was - EPS:
            out.append((key, was, now, f"{name} {key}: {was:g} published, now {now:g}"))
    return out


def lowered(name: str, old_doc, new_doc) -> list[str]:
    """Every figure of `name` that is lower in `new_doc` than in `old_doc`, null, or gone."""
    return [d[3] for d in drops(name, old_doc, new_doc)]


# --------------------------------------------------------------------------------------------------------------
# recorded corrections: the one way a published figure goes down (docs/COMPLETION.md, "Corrections")

CORRECTIONS = "data/figure-corrections.json"
CORRECTIONS_SCHEMA = "hst-decomp.figure-corrections.v1"
# `repository` says where pull request `pr` is: "public" (the public repository, hst-decomp; the note links it) or
# "maintainers" (the maintainers' repository, which is not public; the note names it without a link)
ENTRY_KEYS = ("pr", "repository", "reason", "approved_by", "approved_on", "figures")
REPOSITORIES = ("public", "maintainers")
FIGURE_KEYS = ("file", "figure", "old", "new")


def _number(v) -> bool:
    return isinstance(v, (int, float)) and not isinstance(v, bool) and math.isfinite(v)


def _unique_keys(pairs: list[tuple[str, object]]) -> dict:
    """json object_pairs_hook: a key given twice is refused (json keeps the last one silently, so the file a reader
    sees would not be the one the guard checks)."""
    out = {}
    for key, value in pairs:
        if key in out:
            raise ValueError(f"the key {key!r} is given twice in one object")
        out[key] = value
    return out


# markup and line breaks in an entry's texts: they go into docs/PROGRESS.md as they are, inside a generated block
MARKUP = re.compile(r"[<>\x00-\x1f\x7f]")


def _private(text: str) -> bool:
    """True when `text` holds what the publish scan refuses (hstpublish.private_content)."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import hstpublish
    return bool(hstpublish.private_content([("text", text.encode("utf-8"))]))


def parse_corrections(text: str | None, latest: datetime.date | None = None) -> list[dict]:
    """The entries of a data/figure-corrections.json text, in order (none when there is no such file). A malformed
    document or entry raises ValueError: every entry names the pull request (its number `pr`, and `repository`: one of
    REPOSITORIES), the reason, who approved it
    and the date (YYYY-MM-DD, not after `latest`, which is today when not given), and one or more figures, each with
    the FIGURE_FILES file, the figure key the guard prints, the published value (`old`) and the corrected value (`new`:
    lower, or null for a figure that is null or gone); the values are finite numbers. Nothing else is accepted, so a
    misspelt key cannot drop a field silently, and no key may be given twice. The texts hold no `<`, `>` or control
    character (they are published in docs/PROGRESS.md as they are)."""
    if text is None:
        return []
    doc = json.loads(text, object_pairs_hook=_unique_keys)
    if not isinstance(doc, dict) or doc.get("schema") != CORRECTIONS_SCHEMA or not isinstance(doc.get("corrections"),
                                                                                              list):
        raise ValueError(f"not a {CORRECTIONS_SCHEMA} document with a `corrections` list")
    latest = latest or datetime.date.today()
    entries = doc["corrections"]
    for n, e in enumerate(entries, 1):
        where = f"correction {n}"
        if not isinstance(e, dict) or set(e) != set(ENTRY_KEYS):
            have = sorted(e) if isinstance(e, dict) else type(e).__name__
            raise ValueError(f"{where} must have exactly the keys {', '.join(ENTRY_KEYS)} (has {have})")
        where = f"correction {n} (#{e['pr']})"
        if not isinstance(e["pr"], int) or isinstance(e["pr"], bool) or e["pr"] < 1:
            raise ValueError(f"{where}: `pr` must be the number of the pull request")
        if e["repository"] not in REPOSITORIES:
            raise ValueError(f"{where}: `repository` must be \"public\" (a pull request of the public repository) or "
                             "\"maintainers\" (one of the maintainers' repository, which is not public)")
        for key in ("reason", "approved_by"):
            if not isinstance(e[key], str) or not e[key].strip():
                raise ValueError(f"{where}: `{key}` must be a non-empty text")
            if MARKUP.search(e[key]):
                raise ValueError(f"{where}: `{key}` must be plain text on one line (no <, > or control character)")
            if _private(e[key]):
                raise ValueError(f"{where}: `{key}` holds private content (hstpublish.private_content: a local path, "
                                 "a token, a private repository's name); it is published as written")
        try:
            if not re.fullmatch(r"\d{4}-\d{2}-\d{2}", str(e["approved_on"])):
                raise ValueError
            approved = datetime.date.fromisoformat(e["approved_on"])
        except ValueError:
            raise ValueError(f"{where}: `approved_on` must be the approval's date, YYYY-MM-DD") from None
        if approved > latest:
            raise ValueError(f"{where}: `approved_on` {e['approved_on']} is after {latest.isoformat()} (an approval "
                             "is dated on or before the publish)")
        if not isinstance(e["figures"], list) or not e["figures"]:
            raise ValueError(f"{where}: `figures` must list the figures it lowers")
        seen = set()
        for f in e["figures"]:
            if not isinstance(f, dict) or set(f) != set(FIGURE_KEYS):
                raise ValueError(f"{where}: every figure must have exactly the keys {', '.join(FIGURE_KEYS)}")
            if f["file"] not in FIGURE_FILES:
                raise ValueError(f"{where}: {f['file']!r} is not a figure file ({', '.join(FIGURE_FILES)})")
            if not isinstance(f["figure"], str) or not f["figure"]:
                raise ValueError(f"{where}: `figure` must be the figure's key")
            if not _number(f["old"]) or not (f["new"] is None or _number(f["new"])):
                raise ValueError(f"{where}: {f['file']} {f['figure']}: `old` must be a finite number, `new` a finite "
                                 "number or null")
            if f["new"] is not None and not f["new"] < f["old"] - EPS:
                raise ValueError(f"{where}: {f['file']} {f['figure']}: {f['new']!r} is not lower than {f['old']!r} "
                                 "(a correction records a figure that goes down)")
            if (f["file"], f["figure"]) in seen:
                raise ValueError(f"{where}: {f['file']} {f['figure']} is listed twice")
            seen.add((f["file"], f["figure"]))
    return entries


def _same(recorded: float | None, measured: float | None) -> bool:
    if recorded is None or measured is None:
        return recorded is None and measured is None
    return abs(recorded - measured) <= EPS


def load_figures(text: str):
    """A figure file's document; a key given twice in one JSON object raises ValueError (json keeps the last one,
    which would hide the first value from the guard; as lbp-psp-decomp's tools/lbppublic.py)."""
    return json.loads(text, object_pairs_hook=_unique_keys)


def not_finite(name: str, doc) -> list[str]:
    """Every figure of `name` in `doc` that is NaN or infinite: never a figure, and never a correction (NaN compares
    lower than nothing, so drops() alone would let it through)."""
    return [f"{name} {key}: now {value!r}, not a finite number (never a correction)"
            for key, value in figures(name, doc).items() if value is not None and not math.isfinite(value)]


def check(published: dict[str, str | None], candidate: dict[str, str],
          latest: datetime.date | None = None) -> tuple[list[str], list[dict], list[dict]]:
    """The never-lower guard. `published` and `candidate` are {path: text} of FIGURE_FILES and CORRECTIONS (a path
    that was never published has no baseline; a candidate path that is absent does not exist); `latest` is the last
    approval date a candidate correction may carry (parse_corrections; today when not given). Returns
    (problems: every drop no new correction records, and every correction problem; refuse when not empty,
    unrecorded: {file, figure, old, new} of each figure drop that no new correction names,
    applied: the new correction entries, all of whose figures go down exactly as recorded)."""
    problems: list[str] = []
    found: dict[tuple[str, str], tuple[float, float | None, str]] = {}
    for name in FIGURE_FILES:
        try:
            if name in candidate:
                problems += not_finite(name, load_figures(candidate[name]))
            if published.get(name) is None:
                continue
            if name not in candidate:
                problems.append(f"{name}: published, now missing")
                continue
            old_doc, new_doc = load_figures(published[name]), load_figures(candidate[name])
            lower, gone = drops(name, old_doc, new_doc), moved(name, old_doc, new_doc)
        except ValueError as e:
            problems.append(f"{name}: {e}")            # never a correction: the file is fixed, not recorded
            continue
        for key, was, now, text in lower:
            if now is None or math.isfinite(now):      # a value that is not finite is refused above
                found[(name, key)] = (was, now, text)
        problems += gone                               # a function leaving the report is never a correction
    try:
        before = parse_corrections(published.get(CORRECTIONS))
    except ValueError as e:
        return (problems + [f"{CORRECTIONS} as published: {e} (the published record is never replaced)"]
                + [text for _, _, text in found.values()], [], [])
    try:
        after = parse_corrections(candidate.get(CORRECTIONS), latest)
    except ValueError as e:
        return problems + [f"{CORRECTIONS}: {e}"] + [text for _, _, text in found.values()], [], []
    if after[:len(before)] != before:
        problems.append(f"{CORRECTIONS}: a published correction was changed or removed (the published entries stay "
                        "as they are, in order; a new correction is appended)")
        return problems + [text for _, _, text in found.values()], [], []
    new = after[len(before):]
    named: dict[tuple[str, str], tuple[dict, dict]] = {}
    for e in new:
        for f in e["figures"]:
            k = (f["file"], f["figure"])
            if k in named:
                problems.append(f"{CORRECTIONS}: {k[0]} {k[1]} is named by the corrections of #{named[k][0]['pr']} "
                                f"and #{e['pr']}")
            named[k] = (e, f)
    unrecorded = []
    for k, (was, now, text) in found.items():
        hit = named.pop(k, None)
        if hit is None:
            problems.append(text)
            unrecorded.append({"file": k[0], "figure": k[1], "old": was, "new": now})
            continue
        e, f = hit
        if not (_same(f["old"], was) and _same(f["new"], now)):
            problems.append(f"{text}; the correction of #{e['pr']} records {f['old']!r} to {f['new']!r}, not "
                            f"{was!r} to {now!r}")
    for (name, key), (e, f) in named.items():
        problems.append(f"{CORRECTIONS}: the correction of #{e['pr']} records {name} {key} going from {f['old']!r} to "
                        f"{f['new']!r}, but that figure does not go down in this publish (a correction must match "
                        "exactly the figures that go down)")
    return problems, unrecorded, (new if not problems else [])


def guard(published: dict[str, str | None], candidate: dict[str, str]) -> list[str]:
    """Every reason to refuse the publish: drops of FIGURE_FILES figures from the published text to the candidate text
    that no new recorded correction covers, and correction problems (check())."""
    return check(published, candidate)[0]


NOTE, NOTE_BLOCK = "docs/PROGRESS.md", "progress-corrections"     # where every recorded correction is listed


def note_problems(candidate: dict[str, str]) -> list[str]:
    """Why the candidate docs/PROGRESS.md (candidate[NOTE]) does not list exactly the candidate's recorded corrections
    ([] when its block progress-corrections is what hstprogress.render_corrections makes of the record). Step 2's
    `hstprogress.py --write` renders that block and `--check-readme` checks it; step 3 checks the result itself, so a
    lower figure is never published beside a note that does not record it."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import hstprogress
    try:
        entries = parse_corrections(candidate.get(CORRECTIONS))
    except ValueError:
        return []                                       # check() refuses a malformed record
    if NOTE not in candidate:
        return [f"{NOTE}: missing (it lists every recorded correction)"]
    have = hstprogress.blocks_in(candidate[NOTE]).get(NOTE_BLOCK)
    if have is None:
        return [f"{NOTE}: no hstprogress block {NOTE_BLOCK} (it lists every recorded correction)"]
    if have != hstprogress.render_corrections(entries):
        return [f"{NOTE}: block {NOTE_BLOCK} does not list exactly the corrections recorded in {CORRECTIONS} "
                "(python tools/hstprogress.py --write renders it from the record)"]
    return []


# --------------------------------------------------------------------------------------------------------------
# steps

def public_worktree(repo: Path) -> Path:
    path = None
    for line in git(repo, "worktree", "list", "--porcelain").splitlines():
        if line.startswith("worktree "):
            path = Path(line[len("worktree "):])
        elif line == "branch refs/heads/public" and path is not None:
            return path
    raise Refused("no worktree of this repository has the public branch checked out (pass --public)")


def unproved_sources(repo: Path) -> set[str]:
    """The sources under src/ that no line of the accepted ledger names (none when there is no ledger)."""
    data = repo / "data"
    try:
        ledger = hstproof.load_ledger(data / hstproof.LEDGER_PATH.name, data / hstproof.JOURNAL_PATH.name, required=False)
    except hstproof.ProofError as e:
        raise Refused(f"the accepted ledger does not load: {e}") from e
    return set(hstproof.tree_sources(repo)) - set(ledger.by_source()) if ledger else set()


def push_preparation(repo: Path, message: str | None, apply: bool) -> str:
    """Step 1; the commit to publish."""
    branch = git(repo, "rev-parse", "--abbrev-ref", "HEAD").strip()
    if not apply:
        changed = [ln[3:] for ln in git(repo, "status", "--porcelain", "--untracked-files=all", "--", "src").splitlines()
                   if ln.strip()]
        would = sorted(set(changed) | unproved_sources(repo))
        print(f"dry run: push preparation skipped (it takes try/auto.lock); on {branch}, --apply would send "
              f"{len(would)} new, changed or unproved source(s) through the promotion gate and commit those it accepts"
              + "".join(f"\n  {p}" for p in would))
        return git(repo, "rev-parse", "HEAD").strip()
    if branch != "full":
        raise Refused(f"{repo} has {branch} checked out, not full")
    rc, out = run([bash(), "tools/hstpushprep.sh"], repo)
    if "PROMOTION REFUSED" in out:
        raise Refused("the promotion gate refused (see try/pp-promote.log); nothing was staged")
    rc, out = run([bash(), "tools/hstpushprep.sh", "stage"], repo)
    if rc:
        raise Refused(f"push preparation `stage` failed (exit {rc})")
    scan = out.split("\nNUL:", 1)[1] if "\nNUL:" in out else ""
    hits = [ln for ln in scan.splitlines() if ln.strip() and ln.strip() not in ("CRLF:", "PATTERNS:")]
    if hits:
        raise Refused("the staged-blob scan found NUL bytes, CRLF line ends or private patterns:\n  "
                      + "\n  ".join(hits[:10]) + "\n(the index is left staged for review)")
    if subprocess.run(["git", "diff", "--cached", "--quiet"], cwd=repo).returncode:
        subprocess.run(["git", "commit", "-q", "-F", "-"], cwd=repo, input=message, text=True, check=True)
        print(git(repo, "log", "-1", "--oneline").strip())
    else:
        print("nothing staged; publishing HEAD")
    return git(repo, "rev-parse", "HEAD").strip()


def clean_worktree(repo: Path, commit: str, tmp: Path, date: str) -> Path:
    """Step 2; the clean worktree, its figures written and checked."""
    clean = tmp / "full"
    git(repo, "worktree", "add", "--detach", str(clean), commit)
    print(f"clean worktree of {commit[:12]} at {clean}")
    copied = []
    for pattern in IGNORED_INPUTS:
        found = sorted(repo.glob(pattern))
        if not found:
            raise Refused(f"git-ignored input {pattern} is missing in {repo}; without it the published figures drop")
        for src in found:
            rel = src.relative_to(repo)
            (clean / rel).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(src, clean / rel)
            copied.append(rel.as_posix())
    print(f"copied {len(copied)} git-ignored input(s): {', '.join(copied)}")
    rc, _ = run([sys.executable, "tools/hstprogress.py", "--write", "--date", date], clean)
    if rc:
        raise Refused(f"hstprogress.py --write failed (exit {rc})")
    rc, _ = run([sys.executable, "tools/hstprogress.py", "--check-readme"], clean)
    if rc:
        raise Refused("hstprogress.py --check-readme found a difference after --write (a figure block is missing?)")
    return clean


# what `hstprogress.py --write` rewrites in step 2: the figure files (progress.json, the CSV, the drawings,
# docs/milestones.json, the objdiff report) and the files with generated figure blocks (hstprogress.BLOCK_FILES)
FIGURE_OUTPUT = re.compile(r"^(progress\.json|docs/progress[\w-]*\.(svg|csv)|docs/milestones\.json|"
                           r"docs/(license|platform)-badge\.svg|docs/objdiff-report\.json)$")


def figure_outputs() -> set[str]:
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import hstprogress
    return set(hstprogress.BLOCK_FILES)


def regenerated(clean: Path) -> list[str]:
    """The tracked files that step 2 rewrote in the clean worktree."""
    return [ln[3:] for ln in git(clean, "status", "--porcelain", "--untracked-files=no").splitlines() if ln.strip()]


def commit_regenerated(clean: Path) -> list[str]:
    """Step 4, before the sync: commit, in the clean (detached) worktree, the files that step 2's `hstprogress.py
    --write` rewrote there, and return their paths. `hstpublic.py sync` refuses a tree with uncommitted changes to
    tracked files, so without this commit a release whose figures change stops at the sync (#123). Only figure
    outputs are committed: any other modified tracked file refuses here, as the sync would."""
    paths = regenerated(clean)
    if not paths:
        return []
    blocks = figure_outputs()
    other = [p for p in paths if not (FIGURE_OUTPUT.match(p) or p in blocks)]
    if other:
        raise Refused(f"the clean worktree has changes step 2 does not write: {', '.join(other)}")
    git(clean, "add", "--", *paths)
    git(clean, "commit", "-q", "-m", "Figures regenerated by tools/hstrelease.py step 2 (temporary commit, not pushed)",
        "--", *paths)
    print(f"committed the {len(paths)} regenerated figure file(s) in the clean worktree: {', '.join(paths)}")
    return paths


REUSE_VERDICT = "hstreuse check: COMPLIANT"


def reuse_check(tree: Path, what: str) -> None:
    """Steps 2 and 4: `tools/hstreuse.py check` of `tree` (its own copy, which checks the files git tracks there) must
    pass. Fails closed: a PROBLEM line, a non-zero exit or a missing COMPLIANT verdict refuses."""
    rc, out = run([sys.executable, "tools/hstreuse.py", "check"], tree)
    problems = [ln for ln in out.splitlines() if ln.startswith("PROBLEM:")]
    verdict = any(ln.strip() == REUSE_VERDICT for ln in out.splitlines())
    if rc or problems or not verdict:
        detail = problems or [f"exit {rc}, no '{REUSE_VERDICT}' line; last output:"] + out.splitlines()[-10:]
        raise Refused(f"hstreuse.py check is not COMPLIANT in {what}:\n  " + "\n  ".join(detail)
                      + "\nFix the licence annotations (REUSE.toml; `hstreuse.py newlib --write` for the generated "
                        "newlib block) on full before publishing.")
    print(f"licence compliance: {what} is COMPLIANT")


PUBLIC_REMOTE = "origin"       # the public repository (step 6 pushes `public` to its main)


def remote_main(repo: Path, remote: str = PUBLIC_REMOTE, first_publish: bool = False) -> str | None:
    """The commit the public repository's main is now, fetched from `remote` into refs/remotes/<remote>/main: the
    baseline of the never-lower guard. Never the local public branch (it may hold a commit that was never pushed, or
    lag behind the remote) and never a remote-tracking ref an earlier fetch left (the remote may have moved since: a
    pull request merged there, a push from another clone). A remote that cannot be read refuses: the guard never runs
    without its baseline. A remote with no main refuses too (the public main exists and cannot be deleted, so a missing
    one means `remote` is not the public repository), unless `first_publish` says this is the first publish; then the
    result is None (nothing published)."""
    ref = f"refs/remotes/{remote}/main"
    env = dict(os.environ, GIT_TERMINAL_PROMPT="0")       # a remote that asks for a password is unreadable here
    r = subprocess.run(["git", "ls-remote", remote, "refs/heads/main"], cwd=repo, capture_output=True, text=True,
                       encoding="utf-8", errors="replace", env=env)
    if r.returncode:
        raise Refused(f"cannot read the public repository's main from the remote {remote!r} (the never-lower guard "
                      f"compares with it):\n{r.stderr.strip()}")
    if not r.stdout.strip():
        if first_publish:
            return None
        raise Refused(f"the remote {remote!r} has no main: it is not the public repository (whose main is never "
                      "deleted), or this is the first publish (--first-publish)")
    r = subprocess.run(["git", "fetch", "-q", "--no-tags", remote, f"+refs/heads/main:{ref}"], cwd=repo,
                       capture_output=True, text=True, encoding="utf-8", errors="replace", env=env)
    if r.returncode:
        raise Refused(f"cannot read the public repository's main from the remote {remote!r} (the never-lower guard "
                      f"compares with it):\n{r.stderr.strip()}")
    return git(repo, "rev-parse", "--verify", f"{ref}^{{commit}}").strip()


def texts_at(repo: Path, commit: str | None, names) -> dict[str, str | None]:
    """{name: the file's text in `commit`, None when the commit has no such path (or there is no commit)}. Fails
    closed: an unreadable commit or object, or a path that is not a file there (a directory, a submodule), raises
    Refused, never None, since None on the published side means no baseline."""
    out: dict[str, str | None] = {}
    for name in names:
        if not commit:
            out[name] = None
            continue
        r = subprocess.run(["git", "ls-tree", "-z", commit, "--", name], cwd=repo, capture_output=True)
        if r.returncode:
            raise Refused(f"cannot read {name} in {commit}:\n{r.stderr.decode('utf-8', 'replace').strip()}")
        entries = [e for e in r.stdout.split(b"\0") if e]
        if not entries:
            out[name] = None
            continue
        meta, path = entries[0].split(b"\t", 1)
        mode, kind, sha = meta.decode().split()
        if kind != "blob" or len(entries) != 1 or path.decode("utf-8", "replace") != name:
            raise Refused(f"{name} in {commit} is not a file ({mode} {kind})")
        r = subprocess.run(["git", "cat-file", "blob", sha], cwd=repo, capture_output=True, text=True,
                           encoding="utf-8")
        if r.returncode:
            raise Refused(f"cannot read {name} in {commit}:\n{r.stderr.strip()}")
        out[name] = r.stdout
    return out


def never_lower(public: Path, clean: Path, date: str | None = None, first_publish: bool = False) -> None:
    """Step 3. `date`: the publish date (--date); a new correction approved after it, or after today, refuses. The
    published figures and corrections are those of the public repository's main as the remote serves it now
    (remote_main), not those of the public worktree's HEAD; `first_publish` (--first-publish) lets a remote with no
    main stand for nothing published."""
    base = remote_main(public, first_publish=first_publish)
    published = texts_at(public, base, (*FIGURE_FILES, CORRECTIONS))
    candidate = {name: (clean / name).read_text(encoding="utf-8") for name in (*FIGURE_FILES, CORRECTIONS, NOTE)
                 if (clean / name).exists()}
    for name in FIGURE_FILES:
        if published[name] is None:
            print(f"  {name}: never published, no baseline")
    latest = min(datetime.date.fromisoformat(date), datetime.date.today()) if date else None
    problems, unrecorded, applied = check(published, candidate, latest)
    problems += note_problems(candidate)
    if problems:
        msg = ("a published figure would go down, or its correction is not in order (never lower a published "
               "figure):\n  " + "\n  ".join(problems)
               + "\nCheck the git-ignored inputs (try/build/*report.json, try/port*-report.json) and the sources "
                 "before publishing.")
        if unrecorded:
            msg += ("\nOnly if the lower figures correct a measurement error: the maintainer approves the correction "
                    f"and it is committed on full as a new entry of {CORRECTIONS} (docs/COMPLETION.md, "
                    "\"Corrections\") with pr, repository, reason, approved_by, approved_on and exactly these "
                    "figures:\n"
                    + json.dumps(unrecorded, indent=1))
        raise Refused(msg)
    for e in applied:
        print(f"recorded correction of #{e['pr']} (approved {e['approved_on']} by {e['approved_by']}): "
              + "; ".join(f"{f['file']} {f['figure']} {f['old']!r} to {f['new']!r}" for f in e["figures"]))
    print(f"no figure of {', '.join(FIGURE_FILES)} is lower than the published one "
          f"({PUBLIC_REMOTE} main {base[:12] if base else 'not published yet'})"
          + (f" except the {sum(len(e['figures']) for e in applied)} recorded in {CORRECTIONS}" if applied else ""))


def published_base(public: Path, fallback: str) -> str:
    """The commit that step 4 matches the public tree's sources against: the remote's main as this repository last
    pushed or fetched it (origin/main), else `fallback`. Not the public HEAD alone: an --apply that refused after its
    sync, or that was never pushed, leaves a commit on the public branch whose sources the remote does not have yet,
    and the next run must match them too. A stale origin/main only makes step 4 match more."""
    sha = git(public, "rev-parse", "-q", "--verify", "refs/remotes/origin/main^{commit}", check=False).strip()
    return sha or fallback


def sync(public: Path, clean: Path, tmp: Path, message: str | None, apply: bool) -> tuple[Path, list[str]]:
    """Step 4 (the sync); the public tree and the src sources it adds or modifies."""
    if apply:
        before = git(public, "rev-parse", "HEAD").strip()
        rc, _ = run([sys.executable, str(clean / "tools" / "hstpublic.py"), "sync", "--worktree", str(public),
                     "-m", message], clean)
        if rc:
            raise Refused(f"hstpublic.py sync failed (exit {rc})")
        changed = git(public, "diff", "--name-only", "--diff-filter=AM", published_base(public, before),
                      "HEAD").splitlines()
        return public, [p for p in changed if SOURCE.match(p)]
    tree = tmp / "public"
    git(public, "worktree", "add", "--detach", str(tree), "HEAD")
    shutil.copyfile(clean / "hst-config.json", tree / "hst-config.json")
    out = tmp / "export"
    rc, _ = run([sys.executable, str(clean / "tools" / "hstpublish.py"), "--out", str(out)], clean)
    if rc:
        raise Refused(f"hstpublish.py failed (exit {rc})")
    sys.path.insert(0, str(clean / "tools"))
    import hstpublic
    hstpublic.mirror(out, tree)
    git(tree, "add", "-A")
    if hstpublic.check_tree(tree, None):
        raise Refused("the exported tree contains a non-publishable source")
    status = git(tree, "diff", "--cached", "--name-status", "HEAD").splitlines()
    counts: dict[str, int] = {}
    for line in status:
        counts[line[0]] = counts.get(line[0], 0) + 1
    print(f"dry run: the sync would change {len(status)} file(s) in {public} "
          f"({', '.join(f'{k} {v}' for k, v in sorted(counts.items())) or 'nothing'}); mirrored into {tree}, not committed")
    for line in status:
        if not SOURCE.match(line.split("\t")[-1]):
            print(f"  {line}")
    changed = git(tree, "diff", "--cached", "--name-only", "--diff-filter=AM",
                  published_base(public, "HEAD")).splitlines()
    return tree, [p for p in changed if SOURCE.match(p)]


def match(tree: Path, sources: list[str], parallel: int) -> None:
    """Step 4 (the check): every added or modified public source is EXACT."""
    if not sources:
        print("no added or modified src/ source in the public tree")
        return
    print(f"hstmatch.py on {len(sources)} added or modified public source(s)")
    status: dict[str, str] = {}
    failed: list[str] = []
    # chunks keep each command line under Windows' 32,767-character limit (WinError 206 with thousands of paths)
    for k in range(0, len(sources), MATCH_CHUNK):
        part = sources[k:k + MATCH_CHUNK]
        rc, out = run([sys.executable, "tools/hstmatch.py", "--quiet", "--parallel", str(parallel), *part], tree)
        for line in out.splitlines():
            parts = line.replace("\\", "/").split()
            if len(parts) >= 4 and parts[3] in part:
                status[parts[3]] = parts[0]
        m = re.search(r"^EXACT (\d+)/(\d+)", out, re.M)
        if rc or not m or int(m.group(1)) != len(part) or int(m.group(2)) != len(part):
            failed.append(out[-500:])
    bad = [f"{p}: {status[p]}" for p in sources if status.get(p, "EXACT") != "EXACT"]
    if failed or bad:
        raise Refused("not every added or modified public source is EXACT:\n  " + "\n  ".join(bad or failed))
    print(f"all {len(sources)} EXACT")


def commit_figures(repo: Path, clean: Path, base: str, date: str, message: str, paths: list[str]) -> None:
    """Step 5: the figure files --write refreshed in the clean worktree (`paths`, from commit_regenerated), committed
    on full."""
    if not paths:
        print("no figure file changed; nothing to commit on full")
        return
    if subprocess.run(["git", "diff", "--quiet", base, "--", *paths], cwd=repo).returncode:
        raise Refused(f"full's copies of {', '.join(paths)} changed since {base[:12]}; the figures were published but "
                      "not committed on full (commit them from the clean worktree by hand)")
    for rel in paths:
        shutil.copyfile(clean / rel, repo / rel)
    trailers = [ln for ln in message.strip().splitlines() if TRAILER.match(ln)]
    msg = f"Refresh progress figures for {date}\n\nWritten by tools/hstrelease.py in a clean worktree of {base[:12]}."
    if trailers:
        msg += "\n\n" + "\n".join(trailers)
    subprocess.run(["git", "commit", "-q", "-F", "-", "--", *paths], cwd=repo, input=msg, text=True, check=True)
    print(git(repo, "log", "-1", "--oneline").strip())


def push(public: Path) -> None:
    """Step 6."""
    env = dict(os.environ)
    if "GIT_CONFIG_COUNT" not in env and shutil.which("gh"):   # non-interactive credentials through the GitHub CLI
        env.update(GIT_CONFIG_COUNT="1", GIT_CONFIG_KEY_0="credential.helper",
                   GIT_CONFIG_VALUE_0="!gh auth git-credential")
    print("$ git push origin public:main", flush=True)
    if subprocess.run(["git", "push", "origin", "public:main"], cwd=public, env=env).returncode:
        raise Refused("git push failed")
    head = git(public, "rev-parse", "HEAD").strip()
    remote = git(public, "ls-remote", "origin", "main").split()
    if not remote or remote[0] != head:
        raise Refused(f"origin main is {remote[0] if remote else 'missing'}, not the public HEAD {head}")
    print(f"origin main = public HEAD = {head}")
    url = git(public, "remote", "get-url", "origin").strip()
    slug = re.search(r"github\.com[:/](.+?)(?:\.git)?$", url)
    print("Progress report workflow:\n  gh run list "
          + (f"--repo {slug.group(1)} " if slug else "") + f"--workflow {WORKFLOW} --limit 3")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument("--dry-run", action="store_true", help="the default: nothing is committed, synced or pushed")
    mode.add_argument("--apply", action="store_true", help="commit on full and sync the public worktree; no push")
    mode.add_argument("--push", action="store_true", help="--apply, then push public to origin main")
    ap.add_argument("-m", "--message", help="commit message for full and the public branch (needed with --apply/--push)")
    ap.add_argument("--public", type=Path, help="the public worktree (default: the worktree with `public` checked out)")
    ap.add_argument("--date", default=datetime.date.today().isoformat(), help="date of the figures (default today)")
    ap.add_argument("--first-publish", action="store_true",
                    help="step 3: the public remote has no main yet (refused otherwise: nothing to compare with)")
    ap.add_argument("--parallel", type=int, default=12, help="hstmatch.py concurrency")
    ap.add_argument("--keep", action="store_true", help="keep the temporary worktrees for inspection")
    args = ap.parse_args()
    apply = args.apply or args.push
    if apply and not args.message:
        ap.error("--apply and --push need -m MESSAGE")
    repo = ROOT
    tmp = Path(tempfile.mkdtemp(prefix="hstrelease-"))
    public = None
    lock = repo / "try" / "auto.lock"
    prepared = False        # push preparation ran: it takes try/auto.lock and leaves it to the caller
    print(f"hstrelease: {'PUSH' if args.push else 'APPLY' if apply else 'DRY RUN'} from {repo}, figures dated {args.date}")
    try:
        public = (args.public or public_worktree(repo)).resolve()
        if git(public, "symbolic-ref", "--short", "HEAD").strip() != "public":
            raise Refused(f"{public} does not have the public branch checked out")
        print(f"public worktree {public} at {git(public, 'log', '-1', '--oneline').strip()}")
        step(1, "push preparation and commit on full")
        prepared = apply
        base = push_preparation(repo, args.message, apply)
        print(f"commit to publish: {git(repo, 'log', '-1', '--oneline', base).strip()}")
        step(2, "clean worktree, git-ignored inputs, hstprogress.py --write and --check-readme, hstreuse.py check")
        clean = clean_worktree(repo, base, tmp, args.date)
        reuse_check(clean, "the clean worktree")
        if not apply:
            paths = regenerated(clean)
            print(f"dry run: --apply would commit {len(paths)} figure file(s) on full and publish them: "
                  f"{', '.join(paths) or 'none'}")
        step(3, "never-lower guard against the published figures and the recorded corrections")
        never_lower(public, clean, args.date, args.first_publish)
        step(4, "sync the public tree, check its licence compliance and match its new sources")
        figures = commit_regenerated(clean) if apply else []
        tree, sources = sync(public, clean, tmp, args.message, apply)
        reuse_check(tree, "the synced public tree")
        match(tree, sources, args.parallel)
        if apply:
            step(5, "commit the refreshed figures on full")
            commit_figures(repo, clean, base, args.date, args.message, figures)
        if args.push:
            step(6, "push and verify the remote")
            push(public)
        print("\nhstrelease: " + ("pushed" if args.push else "applied; push with --push (or git push origin public:main)"
                                  if apply else "dry run passed; nothing was committed, synced or pushed"))
        return 0
    except Refused as e:
        print(f"\nREFUSED: {e}", file=sys.stderr)
        return 1
    finally:
        for wt_repo, path in ((public, tmp / "public"), (repo, tmp / "full")):
            if path.exists() and wt_repo is not None and not args.keep:
                git(wt_repo, "worktree", "remove", "--force", str(path), check=False)
        if args.keep:
            print(f"kept {tmp}")
        else:
            shutil.rmtree(tmp, ignore_errors=True)
        if prepared and lock.is_dir():
            lock.rmdir()
            print("released try/auto.lock")


if __name__ == "__main__":
    raise SystemExit(main())
