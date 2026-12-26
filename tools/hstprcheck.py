#!/usr/bin/env python3
"""Checks for a contribution: what a pull request adds must be source, never game data or private material.

    python tools/hstprcheck.py [--base origin/main] [--repo .]

Compares the commits of the branch (`git diff <base>...HEAD`) with the base and refuses, for each file the branch
adds or changes:

  binary          a binary file (git sees it as binary, or it holds a NUL byte), or a name the ignore rules keep
                  out for that reason (retail modules, objects, images of discs, archives, compilers, key files)
  place           a path that is never versioned: build/, try/, keys/, Ghidra projects and caches, hst-config.json,
                  an SDK fingerprint catalogue (sdk-fingerprints-*.json, tools/hstfingerprint.py); and any path the base
                  branch's .gitignore rules keep out (added by force: maintainer-only notes, review decisions, ...; as
                  lbp-psp-decomp's tools/lbpprcheck.py)
  catalogue       a JSON file that holds such a catalogue under another name: fingerprints derive from retail code
  size            a changed file over 1 MiB (sources are a few kilobytes; nothing a contribution needs is that big);
                  for the append-only compiler log (docs/MWCC-NOTES.md) the limit applies to what is appended, and the
                  generated objdiff report (docs/objdiff-report.json, one unit per function) has a 32 MiB limit
  report          that report when its units do not add up to its module figures (tools/hstreport.py unit_problems)
  log             a changed or deleted line in that log (append only). One exception, for redaction: a line may
                  change when the new line is the old one with local path roots (`C:\\...`, `/mnt/c/...`,
                  `/home/...`) replaced by the placeholder `<private tree>` and nothing else changed (REDACTION)
  private         an added line with a personal or secret value: a home directory path (C:\\Users\\..., /home/...,
                  /mnt/c/Users/...), a private key block, a GitHub, OpenAI or AWS token
  dump            an added file with more than 16 lines that look like a disassembly listing (an address, an
                  instruction word, a mnemonic): disassembly of the game is never published
  symbols         a deleted or changed line in symbols/ (the symbol maps are append-only); deleting, renaming or
                  replacing (a symbolic link) a file of symbols/ or the log deletes all its lines and is refused too;
                  or a map that no longer loads: a line that is not `NAME = 0xADDRESS;`, a name bound to two
                  addresses, or an address name (FUN_/DAT_/LAB_/PTR_/jtbl_xxxxxxxx) bound to another address
                  (tools/hstmatch.py load_symbols)
  header          a source in src/ or wip/ whose first line is not an HSTMATCH header with module, start, end and
                  symbol, or that repeats the header further down, or whose header tools/hstmatch.py parse_header
                  refuses (a `lang=`, `extra=` or `module=` value that is not plain, which could otherwise reach the
                  maintainer's WSL shell or a path outside build/); a source in src/ without one of the provenance
                  notes CONTRIBUTING.md lists right after the header (tools/hstlint.py provenance_note: one-line
                  annotations such as a docs/DATA-TABLES.md pointer may come first). A near miss in wip/ needs the
                  header only (CONTRIBUTING.md, "Near misses")
  gate            a source the fake-match gate refuses (tools/hstgate.py: asm that emits instructions, data
                  directives, code-emitting pragmas, extra= under src/, an SDK-only GCC profile outside the SDK units), with the
                  SDK units of the base (data/sdk-gcc4-units.json), so a pull request cannot widen them for itself
  offset-cast     a source the branch adds to src/ that reaches a field through a fixed-offset pointer cast
                  (tools/hstclean.py offset_casts; owner decision 2026-11-23: new matches use typed members)
  note            a source in src/ whose note names a file of src/ or wip/ (or a draft in try/ or inputs/) that the
                  branch does not hold; and a source the branch adds whose note says "Hand-written" although a commit
                  that adds it has an Assisted-by line (CONTRIBUTING.md: the word means a person wrote it). A
                  Contributed-by line in that commit names the contributor whose own source an agent applied
  marker          a source the branch adds without the `MATCH-PENDING matching idiom:` marker although its code uses
                  `volatile` (not for a value another thread, an interrupt or the hardware changes: a comment on that
                  line says so), or is nearly the same as the source its note names, which has the marker. Library
                  sources and clones are exempt. It reads the source only, not a `volatile` in a header
  figures         a figure correction added, changed or removed in data/figure-corrections.json, or that file deleted
                  or made unreadable: the record is the one way a published figure goes down, and only the maintainer
                  appends an entry, when landing a correction they approved (docs/COMPLETION.md, "Corrections"). A
                  change that keeps the same entries (the file added with none, or reformatted) passes. And a figure
                  of a figure file the branch changes or deletes (progress.json, docs/milestones.json,
                  docs/objdiff-report.json) that is lower than the base branch's, null, gone or unreadable: the
                  never-lower guard of tools/hstrelease.py step 3, which a merged pull request never passes through

It needs no game, compiler or configuration, so it runs in CI on every pull request and before you open one. It is a
first filter: the maintainer still reviews every change and re-verifies every source with tools/hstmatch.py before
it is accepted. Exit status 1 when anything is refused.
"""
from __future__ import annotations

import argparse
import difflib
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstclean
import hstgate
import hstlint

MATCH = "HSTMATCH"
CONFIG = "hst-config.json"
MAX_BYTES = 1 << 20
# Append-only logs (CONTRIBUTING.md, "Compiler notes"): the size limit applies to what a change appends, never to the
# whole log, which grows with every lesson and is read with tail and grep from fixed line numbers, so it stays one
# file. Changing or deleting an existing line is refused, as for symbols/.
APPEND_ONLY_LOGS = ("docs/MWCC-NOTES.md",)
# The one change an append-only line may take: a local path root (a drive letter, /mnt/<drive>/ or /home/ and the path
# characters after it) replaced by this placeholder, every other byte of the line kept (is_redaction).
REDACTION = "<private tree>"
LOCAL_ROOT = r"(?:[A-Za-z]:[\\/]|/mnt/[a-z]/|/home/)[^\s`'\"<>|()\[\]]*?"
LOCAL_PATH = re.compile(r"[A-Za-z]:[\\/]+\w|/mnt/[a-z]/\w|/home/\w")
# The objdiff progress report (tools/hstreport.py) lists every reviewed function of the two game modules, one unit per
# line, so it is several MiB. It has its own limit, and it must still add up: its units, to the module figures.
OBJDIFF_REPORT = "docs/objdiff-report.json"
REPORT_MAX_BYTES = 32 << 20
# The record of figure corrections (tools/hstrelease.py CORRECTIONS): only the maintainer adds to it
# (correction_change).
CORRECTIONS = "data/figure-corrections.json"
BINARY_SUFFIXES = {".o", ".obj", ".elf", ".bin", ".prx", ".pbp", ".iso", ".cso", ".exe", ".dll", ".so", ".a", ".zip",
                   ".7z", ".gz", ".tar", ".gzf", ".rep", ".img", ".dat", ".sfo", ".at3", ".pmf"}
NEVER = (re.compile(r"^(build|try|keys)/"), re.compile(r"^ghidra/(projects|out|cache|settings)/"),
         re.compile(r"(^|/)[^/]*keyfile[^/]*$", re.I), re.compile(rf"^{re.escape(CONFIG)}$"),
         re.compile(r"(^|/)sdk-fingerprints-[^/]*\.json$"))
# the format marker of tools/hstfingerprint.py catalogues and proposals (shared with lbp-psp-decomp)
FINGERPRINTS = re.compile(rb'"format"\s*:\s*"psp-decomp\.sdk-fingerprints\.')
# Home directories in any letter case (Windows paths are case-insensitive: c:\\users\\..., /mnt/c/users/...), with the
# macOS /Users/<name> and Git for Windows' /<drive>/Users/<name> at the start of an absolute path; tokens in their
# current forms (GitHub ghp_/gho_/ghu_/ghs_/ghr_ and github_pat_, OpenAI sk- and sk-proj-/sk-svcacct-/sk-admin-, AWS
# AKIA and ASIA key ids); PEM and PGP private key blocks.
PRIVATE = re.compile(r"(?i:[a-z]:[\\/]+Users[\\/]+(?!<)\w|/home/(?!<|user\b)\w|/mnt/[a-z]/Users/(?!<)\w|"
                     r"(?<![\w.~:-])/(?:[a-z]/)?Users/(?!<|(?:Shared|Default|Public|test|user|you)\b)\w)|"
                     r"-----BEGIN [A-Z ]*PRIVATE KEY(?: BLOCK)?-----|\bgh[pousr]_[A-Za-z0-9]{20}|\bgithub_pat_\w{20}|"
                     r"\bsk-(?:[A-Za-z0-9]{20}|(?:proj|svcacct|admin)-[A-Za-z0-9_-]{20})|"
                     r"\b(?:AKIA|ASIA)[0-9A-Z]{16}\b")
DUMP_LINE = re.compile(r"^\W*(0x)?[0-9a-fA-F]{6,8}:?\s+(0x)?[0-9a-fA-F]{8}\s+[a-z][a-z0-9.]{1,9}\b")
DUMP_LIMIT = 16
SHARED_VALUE = re.compile(r"(?:/\*|//).*\b(?:threads?|interrupts?|hardware)\b", re.I)
SAME_CODE = 0.9     # share of equal lines from which a source counts as a copy of the one its note names
HEADER = re.compile(rf"^/\* {MATCH} (?=.*\bmodule=\S)(?=.*\bstart=0x[0-9a-fA-F]+)(?=.*\bend=0x[0-9a-fA-F]+)"
                    r"(?=.*\bsymbol=\S).*\*/\s*$")


SYMBOL_LINE = re.compile(r"(\S+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;?")
ADDRESS_NAME = re.compile(r"(?:FUN|DAT|LAB|PTR|jtbl)_([0-9a-fA-F]{8})")


def symbol_problems(text: str) -> list[str]:
    """Why a symbol map would not load in tools/hstmatch.py load_symbols ([] when it loads): the same line rules."""
    seen: dict[str, int] = {}
    out = []
    for n, raw in enumerate(text.splitlines(), 1):
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        m = SYMBOL_LINE.fullmatch(line)
        if not m:
            out.append(f"line {n} is not `NAME = 0xADDRESS;`: {line[:60]}")
            continue
        name, value = m.group(1), int(m.group(2), 16)
        named = ADDRESS_NAME.fullmatch(name)
        if named and int(named.group(1), 16) != value:
            out.append(f"line {n}: {name} = 0x{value:08x} contradicts the address its name carries")
        if seen.setdefault(name, value) != value:
            out.append(f"line {n}: {name} is already bound to 0x{seen[name]:08x}")
    return out


def git(repo: Path, *args: str) -> str:
    return subprocess.run(["git", *args], cwd=repo, check=True, capture_output=True, text=True,
                          encoding="utf-8", errors="replace").stdout


def git_z(repo: Path, *args: str) -> list[str]:
    """The NUL-separated fields of a `git ... -z` listing. With -z git writes each path as it is, never C-quoted (a
    name with a non-ASCII byte, a quote, a backslash or a tab is "quoted\\303\\251" otherwise, which names no file);
    the bytes are decoded with surrogateescape so that the path still names the file on disk."""
    out = subprocess.run(["git", *args], cwd=repo, check=True, capture_output=True).stdout
    return out.decode("utf-8", "surrogateescape").split("\0")[:-1]


def changed_files(repo: Path, base: str) -> list[tuple[str, str]]:
    """(status, path) of every file the branch adds or modifies relative to the merge base (deletions are fine)."""
    fields = git_z(repo, "diff", "--name-status", "-z", "--no-renames", "--diff-filter=AM", f"{base}...HEAD")
    return list(zip(fields[0::2], fields[1::2]))


def removed_files(repo: Path, base: str) -> list[tuple[str, str]]:
    """(status, path) of every file the branch deletes (D) or turns into another kind of file (T: a symbolic link,
    a submodule). A rename is a deletion and an addition (--no-renames)."""
    fields = git_z(repo, "diff", "--name-status", "-z", "--no-renames", "--diff-filter=DT", f"{base}...HEAD")
    return list(zip(fields[0::2], fields[1::2]))


def ignored_paths(repo: Path, base: str, paths: list[str]) -> set[str]:
    """The paths that the base branch's ignore rules (its .gitignore files) keep out: they were added by force. The
    base's rules, not the branch's, so a pull request cannot drop a rule for the files it adds; checked in an empty
    repository, so no local or global exclude file of this machine counts (as lbp-psp-decomp's lbpprcheck.py)."""
    tree = subprocess.run(["git", "ls-tree", "-r", "-z", "--name-only", base], cwd=repo, check=True,
                          capture_output=True).stdout.split(b"\0")
    rules = [n for n in tree if n == b".gitignore" or n.endswith(b"/.gitignore")]
    if not rules or not paths:
        return set()
    with tempfile.TemporaryDirectory() as tmp:
        subprocess.run(["git", "init", "-q", tmp], check=True, capture_output=True)
        for name in rules:
            blob = subprocess.run(["git", "cat-file", "blob", f"{base}:{name.decode('utf-8', 'surrogateescape')}"],
                                  cwd=repo, check=True, capture_output=True).stdout
            dest = Path(tmp, name.decode("utf-8", "surrogateescape"))
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(blob)
        (Path(tmp) / ".git" / "info" / "exclude").write_bytes(b"")
        out = subprocess.run(["git", "-c", f"core.excludesFile={Path(tmp, '.git', 'info', 'exclude')}",
                              "check-ignore", "--no-index", "-z", "--stdin"], cwd=tmp, capture_output=True,
                             input="\0".join(paths).encode("utf-8", "surrogateescape")).stdout
    return {f.decode("utf-8", "surrogateescape") for f in out.split(b"\0") if f}


def append_only(path: str) -> bool:
    return path.startswith("symbols/") or path in APPEND_ONLY_LOGS


def binary_paths(repo: Path, base: str) -> set[str]:
    fields = git_z(repo, "diff", "--numstat", "-z", "--no-renames", "--diff-filter=AM", f"{base}...HEAD")
    return {f.split("\t", 2)[2] for f in fields if f.startswith("-\t-\t")}


def hunk_lines(repo: Path, base: str, path: str, sign: str) -> list[str]:
    """The lines of the file's hunks that start with sign ("+" added, "-" removed), without it. Only lines inside a
    hunk count: a file line that starts with "++" or "--" is "+++ ..." or "--- ..." in the diff, and only the file
    headers before the first "@@" are skipped. The diff is split at newlines only (what git counts as a line), never
    at the CR, form feed or other separators str.splitlines() also splits at, so no part of a line is dropped."""
    # bytes, decoded here: text mode turns a CR into \n. --literal-pathspecs: the path names this one file, never
    # pathspec magic (":(exclude)*") or a glob ("[ab].c")
    out = subprocess.run(["git", "--literal-pathspecs", "diff", "--no-renames", "-U0", f"{base}...HEAD", "--", path],
                         cwd=repo, check=True, capture_output=True).stdout.decode("utf-8", "replace")
    lines, in_hunk = [], False
    for line in out.split("\n"):
        if line.startswith("diff --git "):
            in_hunk = False
        elif line.startswith("@@"):
            in_hunk = True
        elif in_hunk and line.startswith(sign):
            lines.append(line[1:])
    return lines


def added_lines(repo: Path, base: str, path: str) -> list[str]:
    return hunk_lines(repo, base, path, "+")


def removed_lines(repo: Path, base: str, path: str) -> list[str]:
    return hunk_lines(repo, base, path, "-")


def is_redaction(old: str, new: str) -> bool:
    """True when new is old with one or more local path roots replaced by REDACTION and no other byte changed, and
    new names no local path any more."""
    if REDACTION not in new or LOCAL_PATH.search(new):
        return False
    pattern = LOCAL_ROOT.join(re.escape(part) for part in new.split(REDACTION))
    return re.fullmatch(pattern, old) is not None


def unredacted(removed: list[str], added: list[str]) -> list[str]:
    """The removed lines that no added line redacts (each added line redacts at most one removed line)."""
    free = list(added)
    left = []
    for old in removed:
        hit = next((i for i, new in enumerate(free) if is_redaction(old, new)), None)
        if hit is None:
            left.append(old)
        else:
            free.pop(hit)
    return left


def report_problems(data: bytes) -> list[str]:
    """Why an objdiff report is not one tools/hstreport.py wrote ([] when its units add up to its modules)."""
    import json

    import hstreport
    try:
        return hstreport.unit_problems(json.loads(data.decode("utf-8")))
    except (ValueError, KeyError, TypeError, AttributeError) as exc:
        return [f"not an objdiff report tools/hstreport.py writes ({type(exc).__name__})"]


def correction_change(repo: Path, base: str, data: bytes) -> str | None:
    """Why the pull request's data/figure-corrections.json (`data`) is not the merge base's record (None when it holds
    the same entries: unchanged, reformatted, or a new file with none). A contribution never records a correction: the
    maintainer appends the entry when landing one they approved, so a pull request cannot lower a figure for
    itself."""
    import hstrelease
    merge_base = git(repo, "merge-base", base, "HEAD").strip()
    try:
        before = hstrelease.parse_corrections(hstrelease.texts_at(repo, merge_base, (CORRECTIONS,))[CORRECTIONS])
        after = hstrelease.parse_corrections(data.decode("utf-8"))
    except hstrelease.Refused as error:
        return f"the recorded corrections cannot be compared: {error}"
    except (ValueError, UnicodeDecodeError) as exc:
        return f"not a valid record of figure corrections ({exc})"
    if after != before:
        return ("a figure correction is added, changed or removed: only the maintainer records one, when landing a "
                "correction they approved (docs/COMPLETION.md, \"Corrections\")")
    return None


def figure_drops(repo: Path, base: str, paths: set[str]) -> list[str]:
    """The never-lower guard of tools/hstrelease.py step 3 (check()) for a pull request merged on GitHub, which never
    passes through the publish step: when the branch adds, changes or deletes a figure file (`paths` holds every path
    it touches; hstrelease.FIGURE_FILES), each figure of the branch's copies is compared with the base branch as it is
    now (`base`, not the merge base: a merge replaces the base's current figures with the branch's). The record of
    corrections is the base's on both sides, because a contribution never records one (correction_change), so every
    drop is refused."""
    import hstrelease
    if not paths & set(hstrelease.FIGURE_FILES):
        return []
    names = (*hstrelease.FIGURE_FILES, CORRECTIONS)
    try:        # texts_at() fails closed: a git error is never read as a file that is not there
        published, branch = hstrelease.texts_at(repo, base, names), hstrelease.texts_at(repo, "HEAD", names)
    except hstrelease.Refused as error:
        return [f"the figures cannot be compared: {error}"]
    candidate = {name: text for name, text in branch.items() if text is not None and name != CORRECTIONS}
    if published[CORRECTIONS] is not None:
        candidate[CORRECTIONS] = published[CORRECTIONS]
    return hstrelease.check(published, candidate)[0]


def base_sdk_units(repo: Path, base: str, into: Path) -> Path:
    """A root that holds the merge base's data/sdk-gcc4-units.json (or none, when the base has none), for the gate's
    <profile>-outside-sdk rule: a pull request that widens the SDK units must not pass its own sources with them."""
    rel = hstgate.SDK_UNITS_FILE.as_posix()
    merge_base = git(repo, "merge-base", base, "HEAD").strip()
    shown = subprocess.run(["git", "show", f"{merge_base}:{rel}"], cwd=repo, capture_output=True)
    if shown.returncode == 0:
        (into / rel).parent.mkdir(parents=True, exist_ok=True)
        (into / rel).write_bytes(shown.stdout)
    return into


def gate_findings(file: Path, repo: Path, units_root: Path) -> list:
    """hstgate.check_file, with the SDK units read under units_root (the base's) instead of the pull request's.
    Project headers are still resolved in the working tree (repo): where hstgate checks the headers a source includes
    (included_findings), their refusals count here as they do in check_file."""
    text = file.read_text(encoding="utf-8", errors="replace")
    header = None
    m = re.search(r"/\*\s*HSTMATCH\s+(.*?)\*/", text[:2000], re.S)
    if m:
        header = {k: v.strip('"') for k, v in re.findall(r'(\w+)=("[^"]*"|\S+)', m.group(1))}
    found = hstgate.check_text(text, header, hstgate.tree_of(file, repo), units_root)
    included = getattr(hstgate, "included_findings", None)
    if included is not None:
        found += included(file, repo)
    return sorted(found, key=lambda f: (f.line, f.kind))


def header_problem(file: Path) -> str | None:
    """Why tools/hstmatch.py would refuse this source's header, or None. The maintainer re-verifies every source with
    hstmatch.py, which puts `lang=`, `extra=` and `module=` on a WSL command line or in a build path; its parse_header
    refuses any value that is not plain (a shell command, a path outside build/). The same check here means a pull
    request carrying such a header fails CI instead of passing it."""
    import hstmatch
    try:
        hstmatch.parse_header(file)
    except ValueError as e:
        return str(e).removeprefix(f"{file}: ")
    return None


def check(repo: Path, base: str) -> list[str]:
    with tempfile.TemporaryDirectory(prefix="hstprcheck-") as tmp:
        return _check(repo, base, base_sdk_units(repo, base, Path(tmp)))


def _check(repo: Path, base: str, units_root: Path) -> list[str]:
    refusals: list[str] = []
    tree: set[str] = set()
    names: set[str] = set()
    binaries = binary_paths(repo, base)
    for status, path in removed_files(repo, base):
        if append_only(path):     # deleting, renaming or replacing the file deletes every line of it
            refusals.append(f"{'symbols' if path.startswith('symbols/') else 'log':<8} {path}: "
                            + ("deleted or renamed" if status == "D" else "replaced by another kind of file")
                            + " (append only)")
        elif path == CORRECTIONS:
            refusals.append(f"figures  {path}: deleted or replaced (only the maintainer changes the record of figure "
                            "corrections)")
    changed = changed_files(repo, base)
    for problem in figure_drops(repo, base, {path for _, path in changed + removed_files(repo, base)}):
        refusals.append(f"figures  {problem} (a published figure never goes down in a contribution)")
    ignored = ignored_paths(repo, base, [path for _, path in changed])
    for status, path in changed:
        file = repo / path
        try:
            path.encode("utf-8")
        except UnicodeEncodeError:
            shown = path.encode("utf-8", "surrogateescape").decode("utf-8", "backslashreplace")
            refusals.append(f"name     {shown}: a file name must be UTF-8")
            continue
        if Path(path).suffix.lower() in BINARY_SUFFIXES or path in binaries:
            refusals.append(f"binary   {path}: binary files and game data are never added")
            continue
        if any(p.search(path) for p in NEVER):
            refusals.append(f"place    {path}: this path is never versioned")
            continue
        if path in ignored:
            refusals.append(f"place    {path}: the ignore rules (.gitignore) keep this path out; it was added by force")
            continue
        data = file.read_bytes() if file.is_file() else b""
        if path == CORRECTIONS:
            problem = correction_change(repo, base, data)
            if problem:
                refusals.append(f"figures  {path}: {problem}")
        if path in APPEND_ONLY_LOGS and status == "M":
            if unredacted(removed_lines(repo, base, path), added_lines(repo, base, path)):
                refusals.append(f"log      {path}: existing lines changed or deleted (append only)")
            grown = sum(len(line.encode("utf-8")) + 1 for line in added_lines(repo, base, path))
            if grown > MAX_BYTES:
                refusals.append(f"size     {path}: {grown:,} bytes appended (limit {MAX_BYTES:,})")
                continue
        elif path == OBJDIFF_REPORT:
            if len(data) > REPORT_MAX_BYTES:
                refusals.append(f"size     {path}: {len(data):,} bytes (limit {REPORT_MAX_BYTES:,})")
                continue
            problems = report_problems(data)
            if problems:
                refusals.append(f"report   {path}: {problems[0]}")
        elif len(data) > MAX_BYTES:
            refusals.append(f"size     {path}: {len(data):,} bytes (limit {MAX_BYTES:,})")
            continue
        if b"\0" in data:
            refusals.append(f"binary   {path}: holds NUL bytes")
            continue
        if path.lower().endswith(".json") and FINGERPRINTS.search(data):
            refusals.append(f"catalogue {path}: an SDK fingerprint catalogue (derived from retail code) is never versioned")
            continue
        added = added_lines(repo, base, path)
        for line in added:
            if PRIVATE.search(line):
                refusals.append(f"private  {path}: an added line holds a personal path or a secret: "
                                f"{line.strip()[:80]}")
                break
        # a listing with CR (or other non-newline) separators is one line to git: count each of its parts
        dump = sum(1 for line in added for part in line.splitlines() if DUMP_LINE.match(part))
        if dump > DUMP_LIMIT:
            refusals.append(f"dump     {path}: {dump} added lines look like a disassembly listing")
        if path.startswith("symbols/") and status == "M" and removed_lines(repo, base, path):
            refusals.append(f"symbols  {path}: existing lines changed or deleted (append only)")
        elif path.startswith("symbols/") and path.endswith(".txt"):
            problems = symbol_problems(data.decode("utf-8", "replace"))
            if problems:
                refusals.append(f"symbols  {path}: the map no longer loads: {problems[0]}")
        if re.match(r"(?s)^(src|wip)/.*\.(c|cpp)$", path):     # (?s): a newline in a name does not end `.*`
            text = data.decode("utf-8", "replace")
            lines = text.split("\n")
            if not HEADER.match(lines[0]):
                refusals.append(f"header   {path}: line 1 is not a {MATCH} header with module, start, end, symbol")
            elif any(ln.lstrip().startswith(f"/* {MATCH} ") for ln in lines[1:]):
                refusals.append(f"header   {path}: a second {MATCH} header after line 1")
            elif (problem := header_problem(file)) is not None:
                refusals.append(f"header   {path}: {problem}")
            elif path.startswith("src/") and hstlint.provenance_note(text)[0] is None:
                refusals.append(f"header   {path}: no provenance note CONTRIBUTING.md lists right after the header")
            if path.startswith("src/"):
                tree = tree or branch_paths(repo)
                names = names or hstlint.file_names(tree)
                refusals.extend(note_problems(repo, base, status, path, text, tree, names))
            casts = hstclean.offset_casts(text) if status == "A" and path.startswith("src/") else []
            if casts:
                refusals.append(f"offset-cast {path}: a new source with a fixed-offset pointer cast ({casts[0]}); "
                                "use typed struct members")
            found = hstgate.refusals(gate_findings(file, repo, units_root))
            if found:
                refusals.append(f"gate     {path}: " + "; ".join(str(f) for f in found)[:200])
    return refusals


def branch_paths(repo: Path) -> set[str]:
    """The files of src/ and wip/ the branch holds."""
    return set(git_z(repo, "ls-tree", "-r", "-z", "--name-only", "HEAD", "--", "src", "wip"))


def steers_with_volatile(text: str) -> bool:
    """Does the code use `volatile` on a line without a comment that says a thread, an interrupt or the hardware changes
    the value? `asm volatile` is something else."""
    code = re.sub(r"\b(?:__)?asm(?:__)?\s+(?:__)?volatile", "asm",
                  re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S))
    return any(re.search(r"\bvolatile\b", c) and not SHARED_VALUE.search(line)
               for c, line in zip(code.split("\n"), text.split("\n")))


def code_lines(text: str) -> list[str]:
    """The lines of a source without comments, spacing and addresses, to compare a copy with its original."""
    code = re.sub(r"(?:0x|(?<=_))[0-9a-fA-F]{6,8}\b", "#", re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S))
    return [" ".join(line.split()) for line in code.split("\n") if line.strip()]


def marked(text: str) -> bool:
    return any(hstclean.pending_marker(c) for c in hstclean.note_comments(text))


def marked_original(repo: Path, path: str, text: str, tree: set[str]) -> str | None:
    """A marked source that the note of `path` names and whose code is nearly the same, or None."""
    for m in hstlint.NOTE_FILE.finditer(hstlint.provenance_note(text)[1]):
        name = m.group(0)
        for other in sorted(p for p in tree if p.startswith("src/") and p != path
                            and (p == name or p.endswith("/" + name))):
            original = (repo / other).read_text(encoding="utf-8", errors="replace")
            if marked(original) and difflib.SequenceMatcher(None, code_lines(text), code_lines(original),
                                                            autojunk=False).ratio() >= SAME_CODE:
                return other
    return None


def note_problems(repo: Path, base: str, status: str, path: str, text: str, tree: set[str],
                  names: set[str]) -> list[str]:
    """The refusals `note` and `marker` for a source of src/ (module docstring)."""
    out = [f"note     {path}: the note names {name}, which is not in the tree"
           for name in hstlint.missing_note_files(text, tree, names)[:1]]
    kind = hstlint.provenance_note(text)[0]
    if status != "A":
        return out
    trailers = lambda key: kind == "hand" and git(repo, "log", "--diff-filter=A", "--no-renames",
                                                  f"--format=%(trailers:key={key},valueonly)", f"{base}..HEAD", "--", path).strip()
    if trailers("Assisted-by") and not trailers("Contributed-by"):
        out.append(f'note     {path}: "Hand-written" means a person wrote it, but the commit has an Assisted-by line; '
                   'write "Reconstruction by an AI agent", or name the contributor who wrote it in a Contributed-by line')
    if kind not in ("library", "clone") and not marked(text):
        if steers_with_volatile(text):
            out.append(f"marker   {path}: `volatile` without `MATCH-PENDING matching idiom:` in the note")
        elif original := marked_original(repo, path, text, tree):
            out.append(f"marker   {path}: {original} has the `MATCH-PENDING matching idiom:` marker, this copy does not")
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--base", default="origin/main", help="the branch the pull request goes into (default origin/main)")
    ap.add_argument("--repo", type=Path, default=Path(__file__).resolve().parents[1],
                    help="the checkout to check (default: this one)")
    args = ap.parse_args()
    repo = args.repo.resolve()
    try:
        git(repo, "rev-parse", "--verify", "--quiet", f"{args.base}^{{commit}}")
    except subprocess.CalledProcessError:
        raise SystemExit(f"no commit {args.base!r} to compare with: fetch it first (git fetch origin main), or pass "
                         "--base with the branch your pull request goes into")
    files = changed_files(repo, args.base)
    refusals = check(repo, args.base)
    for r in refusals:
        print("REFUSED " + r)
    print(f"{len(files)} added or changed file(s) against {args.base}: "
          + ("OK" if not refusals else f"{len(refusals)} refusal(s)"))
    return 1 if refusals else 0


if __name__ == "__main__":
    raise SystemExit(main())
