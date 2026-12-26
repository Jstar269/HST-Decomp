#!/usr/bin/env python3
"""Quality report over the exact sources in src/ (they all match; this is about how they read).

    python tools/hstlint.py [--json try/lint-report.json] [--show KIND]

Checks:
  header      malformed HSTMATCH header, header not on the first line, or missing/unknown second-line
              provenance note
  lang        file extension disagrees with the header's lang= (.c is lang=c99, .cpp is lang=c++)
  dupcond     `if (X)` immediately nested inside `if (X)` (a matching idiom)
  volatile    `volatile` qualifier
  selfassign  `x = x;`
  goto        `goto` statements
  crash-word  a word tools/hstmatch.py reads as a compiler crash (COMPILER_CRASH: "Aborted", "Killed", ...) in the code or
              the name of a source or header: refused (exit 1), because a harmless warning that quotes it would make the
              promoter refuse a good source every time. Inside a string literal, which may be the game's own text, it is
              only reported (crash-word-string)
  idiom-noted note line declares a "matching idiom"
  offset-cast a fixed-offset pointer cast (tools/hstclean.py offset_casts): reported for every source; such a source
              is not clean (it stays in the byte-match figure, not in the clean figure)
  offset-cast-new  an offset-cast source that is new (added on or after 2026-11-23, tools/hstclean.py new_sources;
              a clone only when its exemplar is new too, hstclean.refused_offset_casts): refused (exit 1); every new
              match reaches fields through typed members
  gate        the fake-match gate of tools/hstgate.py (asm that emits instructions, .word/.byte/.incbin, code-emitting
              pragmas, extra= headers); gate-idiom lists the sources with an allowed use of asm or a steering pragma
  protos      functions/globals declared with different types in different sources (whole-tree
              consistency: a unified decomp needs one declaration per symbol)
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstgate
import hstmatch as M

# The note kinds the campaign importer accepts (campaign reports/import_hst_sources_v15.py KIND_PATTERNS; keep
# them identical): a note the importer cannot classify keeps the source out of the ledger.
NOTE_KINDS = (("clone", re.compile(r"Clone of src/\S+ \(hstclone\.py tag [\w./-]+\)")),
              ("corrected", re.compile(r"Ghidra pseudocode \(hstgen\.py tag [^)]+\) corrected by (?:hand|an AI agent)\b"
                                      r"|Ghidra pseudocode \(hstgen\.py tag [^)]+\),? refined by hstperm\.py\b")),
              ("generated", re.compile(r"Mechanical translation of Ghidra pseudocode \(hstgen\.py tag [\w./-]+\)")),
              ("library", re.compile(r"Library source: (?:newlib|GCC \d+\.\d+\.\d+) ")),
              ("template", re.compile(r"[^.;]*\(template instance, hsttmpl\.py tag [\w./-]+\)")),
              ("hand", re.compile(r"Hand-written reconstruction\b")),
              ("agent", re.compile(r"(?:Reconstruction by an AI agent|AI-assisted reconstruction)\b")))
# One-line comments that may sit between the header and the note: the docs/DATA-TABLES.md pointers added to the
# sources that load a data table ("/* LoadAiShotTable: data/...; see docs/DATA-TABLES.md */").
ANNOTATIONS_BEFORE_NOTE = 2
# A file a note names: a path below one of the folders sources come from, or a name that ends in a function's address.
# Names of the game's own source files (from its asserts) and newlib paths are neither.
NOTE_FILE = re.compile(r"(?:src|wip|try|inputs)/(?:[\w.-]+/)*[\w.-]+\.(?:cpp|c)\b"
                       r"|(?<![\w/.-])(?:[\w-]+/)*\w+_[0-9a-f]{8}\.(?:cpp|c)\b")
LEADING_COMMENT = re.compile(r"[ \t]*(?:\r?\n)?[ \t]*/\*(.*?)\*/", re.S)


def note_kind(comment: str) -> str | None:
    """The NOTE_KINDS kind of a comment's text, or None. A note starts with its kind's words (CONTRIBUTING.md and
    docs/GUIDE.md, "Starts with"), so a comment that only mentions them later ("Template instance of src/... (a
    Hand-written reconstruction)") is not that kind. A template note starts with its own description and names
    hsttmpl.py further on, so that kind may stand anywhere in the comment."""
    body = comment.lstrip()
    return next((k for k, rx in NOTE_KINDS if (rx.search(body) if k == "template" else rx.match(body))), None)


def provenance_note(text: str) -> tuple[str | None, str]:
    """(kind, comment) of a source's provenance note (CONTRIBUTING.md, "Line 2: the note"): the comment right after the
    header line, or, after at most ANNOTATIONS_BEFORE_NOTE one-line annotation comments, the first one of a NOTE_KINDS
    kind. (None, the comment after the header or "") when there is none. The one rule hstlint.py, hstprcheck.py and
    hstprogress.py share."""
    _first, sep, rest = text.partition("\n")
    if not sep:
        return None, ""
    pos, seen = 0, []
    for _ in range(ANNOTATIONS_BEFORE_NOTE + 1):
        m = LEADING_COMMENT.match(rest, pos)
        if not m:
            break
        seen.append(m.group(0).strip())
        kind = note_kind(m.group(1))
        if kind:
            return kind, m.group(0).strip()
        if "\n" in m.group(1):                  # an annotation is one line; a longer comment is not one
            break
        pos = m.end()
    return None, seen[0] if seen else ""


def file_names(tree: set[str]) -> set[str]:
    """The names of the files in `tree` without their folders, for missing_note_files."""
    return {p.rsplit("/", 1)[-1] for p in tree}


def missing_note_files(text: str, tree: set[str], names: set[str]) -> list[str]:
    """The files the note comments of a source name (NOTE_FILE) that `tree`, the paths of the repository, does not hold;
    `names` is file_names(tree). A path may leave out src/ or wip/; a bare name may stand for a file in any folder. Library notes name upstream files
    and are not looked at."""
    import hstclean
    if provenance_note(text)[0] == "library":
        return []
    found = dict.fromkeys(m.group(0) for c in hstclean.note_comments(text) for m in NOTE_FILE.finditer(c))
    return [q for q in found if not (q in tree or f"src/{q}" in tree or f"wip/{q}" in tree
                                     or ("/" not in q and q in names))]


DUPCOND = re.compile(r"if\s*\(([^()\n]*(?:\([^()\n]*\)[^()\n]*)*)\)\s*\{\s*\n?\s*if\s*\(\1\)")
SELF = re.compile(r"(?<![\w.>])(\w+)\s*=\s*\1\s*;")
DECL = re.compile(r"^(?:extern\s+)?(?:\"C\"\s+)?([A-Za-z_][\w\s\*]*?)\s*\b((?:FUN|DAT|PTR)_[0-9a-fA-F]{8})\b\s*(\([^;{]*\)|\[[^\]]*\])?\s*;",
                  re.M)


def norm(s: str) -> str:
    s = re.sub(r"/\*.*?\*/", "", s)
    s = re.sub(r"\b(extern|static|const)\b", "", s)
    s = re.sub(r"\s+", " ", s).strip()
    s = re.sub(r"\s*([*(),\[\]])\s*", r"\1", s)
    # drop parameter names: keep types only (last identifier in each comma part when >1 token)
    m = re.match(r"(.*)\((.*)\)$", s)
    if m:
        parts = []
        for p in m.group(2).split(","):
            toks = re.findall(r"[A-Za-z_]\w*|\*+|\.\.\.|\[\]", p)
            if len(toks) > 1 and re.match(r"[A-Za-z_]", toks[-1]) and toks[-1] not in (
                    "int", "char", "short", "long", "float", "double", "void", "unsigned", "signed"):
                toks = toks[:-1]
            parts.append(" ".join(toks))
        s = f"{m.group(1)}({','.join(parts)})"
    return s


COMMENT_OR_STRING = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'', re.S)


def crash_word(name: str, text: str) -> str | None:
    """The check that a word read as a compiler crash falls under, or None: "crash-word" in the file's name or its code,
    "crash-word-string" in a string literal only. Comments are left out."""
    if M.COMPILER_CRASH.search(name + "\n" + COMMENT_OR_STRING.sub(" ", text)):
        return "crash-word"
    strings = "\n".join(m for m in COMMENT_OR_STRING.findall(text) if m.startswith('"'))
    return "crash-word-string" if M.COMPILER_CRASH.search(strings) else None


def main() -> int:
    import hstclean   # here, not at the top: tools that import NOTE_KINDS or provenance_note (hstlane.py) need only those
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--json", type=Path, default=M.ROOT / "try" / "lint-report.json")
    ap.add_argument("--show", help="print the files flagged with this check")
    args = ap.parse_args()
    flags = defaultdict(list)
    kinds = defaultdict(int)
    gate_kinds = defaultdict(int)
    decls = defaultdict(lambda: defaultdict(list))
    new = hstclean.new_sources(M.ROOT) or set()
    tree = {p.relative_to(M.ROOT).as_posix() for d in ("src", "wip") for p in (M.ROOT / d).rglob("*") if p.is_file()}
    names = file_names(tree)
    for p in sorted((M.ROOT / "src").rglob("*")):
        if p.suffix not in (".c", ".cpp"):
            continue
        rel = p.relative_to(M.ROOT).as_posix()
        try:
            text = p.read_text(encoding="utf-8")
        except FileNotFoundError:  # renamed by a concurrent agent while scanning
            continue
        lines = text.splitlines()
        h = None
        try:
            h = M.parse_header(p)
            if not lines[0].startswith("/* HSTMATCH ") and rel not in flags["header"]:
                flags["header"].append(rel)
            if (h["lang"] == "c++") != (p.suffix == ".cpp"):
                flags["lang"].append(rel)
        except Exception:  # noqa: BLE001 - any parse failure is a finding
            flags["header"].append(rel)
        gate = hstgate.check_file(p)
        for f in gate:
            gate_kinds[f.kind] += 1
        if hstgate.refusals(gate):
            flags["gate"].append(rel)
        if any(f.severity == hstgate.IDIOM for f in gate):
            flags["gate-idiom"].append(rel)
        kind, note = provenance_note(text)
        if kind is None and rel not in flags["header"]:
            flags["header"].append(rel)
        kinds[kind or "unknown"] += 1
        if missing_note_files(text, tree, names):
            flags["note-file"].append(rel)
        if "matching idiom" in note:
            flags["idiom-noted"].append(rel)
        if hstclean.offset_casts(text):
            flags["offset-cast"].append(rel)
            if hstclean.refused_offset_casts(rel, text, new, M.ROOT):
                flags["offset-cast-new"].append(rel)
        if word := crash_word(p.name, text):
            flags[word].append(rel)
        body = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
        if DUPCOND.search(body):
            flags["dupcond"].append(rel)
        if re.search(r"\bvolatile\b", body):
            flags["volatile"].append(rel)
        if SELF.search(body):
            flags["selfassign"].append(rel)
        if re.search(r"\bgoto\b", body):
            flags["goto"].append(rel)
        if kind == "clone" or h is None:
            continue  # clones repeat their exemplar's declarations; a header that does not parse is flagged above
        module = h["module"]
        for m in DECL.finditer(body):
            ret, name, tail = m.group(1), m.group(2), m.group(3) or ""
            if ret.strip() in ("return", "else", "goto"):
                continue
            decls[(module, name)][norm(f"{ret}{tail}")].append(rel)
    for p in sorted((M.ROOT / "include").rglob("*")):
        if p.is_file() and (word := crash_word(p.name, p.read_text(encoding="utf-8", errors="replace"))):
            flags[word].append(p.relative_to(M.ROOT).as_posix())
    conflicts = {f"{mod}:{name}": {sig: files for sig, files in sigs.items()}
                 for (mod, name), sigs in decls.items() if len(sigs) > 1}
    report = {"sources": sum(kinds.values()), "note_kinds": dict(kinds), "gate_findings": dict(gate_kinds),
              "flags": {k: len(v) for k, v in flags.items()},
              "declared_symbols": len(decls), "conflicting_symbols": len(conflicts),
              "files": {k: v for k, v in flags.items()}, "conflicts": conflicts}
    args.json.parent.mkdir(parents=True, exist_ok=True)
    args.json.write_text(json.dumps(report, indent=1), encoding="utf-8")
    print(json.dumps({k: report[k] for k in ("sources", "note_kinds", "flags", "declared_symbols",
                                               "conflicting_symbols")}, indent=1))
    if args.show:
        for f in flags.get(args.show, []):
            print(f)
    if flags.get("gate"):
        print(f"GATE: {len(flags['gate'])} source(s) fail the fake-match gate (python tools/hstgate.py --all)")
    if flags.get("offset-cast-new"):
        print(f"OFFSET CASTS: {len(flags['offset-cast-new'])} new source(s) reach a field through a fixed-offset cast; "
              "use typed members (--show offset-cast-new)")
    if flags.get("crash-word"):
        print(f"CRASH WORDS: {len(flags['crash-word'])} file(s) hold a word that is read as a compiler crash when a warning "
              "quotes it; rename it (--show crash-word)")
    if flags.get("note-file"):
        print(f"NOTE FILES: {len(flags['note-file'])} source(s) name a file in their note that is not in the tree "
              "(--show note-file)")
    return 1 if any(flags.get(k) for k in ("gate", "offset-cast-new", "crash-word", "note-file")) else 0


if __name__ == "__main__":
    raise SystemExit(main())
