#!/usr/bin/env python3
"""The clean-match rules of 2026-11-23 (AGENTS.md "Typed struct members", "No steering tricks presented as code").

    python tools/hstclean.py [--list offset-cast|match-pending|original-assembly] [--new]

A source is CLEAN when it has no fixed-offset pointer cast, its note comments carry no steering marker and it is not one of
the functions that are assembly (is_assembly: the five of tools/hstgate.py ORIGINAL_ASSEMBLY). The clean figure (tools/hstprogress.py) counts only clean sources; the byte-match figure counts every exact source and never
drops. tools/hstlint.py (refused_offset_casts) and tools/hstprcheck.py (a source the pull request adds) refuse a NEW
source with a fixed-offset cast.

FIXED-OFFSET CAST (offset_casts). In the source with comments, string and character literals removed: a cast to a
pointer type, `( <type words> *... )`, immediately applied to a parenthesised expression whose top level is a sum of
two or more terms joined by binary `+` or `-`, at least one of them an integer literal (decimal or hex, optional
suffix and unary sign) and at least one not. Examples: `*(int *)(p + 0x14)`, `(S **)((int)self + 8)`,
`*(u16 *)(p->buf + -2)`, `(int *)(base + 0x10 + i * 4)`. Not offset casts: `(int *)p + 4` (the cast applies to `p`),
`(int *)(p + i * 4)` (no literal term), `(int *)(0x08800000 + 4)` (only literals: an absolute address, another rule),
`p->field`, `((S *)p)->field`.

STEERING MARKER (pending_marker, note_comments). A note comment contains `MATCH-PENDING matching idiom:`, or, in a
note written before CUTOFF, `matching idiom:`; both, the plural `idioms:` and a capital M are matched by PENDING. The note
comments are every comment between the header line and the first code: the provenance note (tools/hstlint.py provenance_note), the
annotations before it and the comments after it. A clone carries its exemplar's note there, after its own `Clone of`
note, and many notes written before CUTOFF give their `matching idiom:` as a comment of its own after the note. A
comment further down, in the code, is not a note comment.

NEW SOURCE (new_sources). A path under src/ that git does not have in HEAD, or that a commit authored on or after
CUTOFF added (`git log --diff-filter=A`; a rename is not an addition, and a cherry-pick keeps its author date). The
answer follows the checkout's own history: the public repository's history is made of publish commits, so a source the
maintainers' tree added before CUTOFF but published after it is new there.

REFUSED (refused_offset_casts). A new source with a fixed-offset cast, except a clone whose exemplar (its `Clone of
src/...` note, followed through clones of clones) is a source that is not new: such a clone repeats code accepted
before CUTOFF, is left out of the clean figure with it and is retyped with it.
"""
from __future__ import annotations

import argparse
import functools
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import hstgate

CUTOFF = "2026-11-23"
ROOT = Path(__file__).resolve().parents[1]
PENDING = re.compile(r"[Mm]atching idioms?:")
CAST = re.compile(r"\(\s*(?:(?:const|volatile|unsigned|signed|struct|union|enum|class)\s+)*[A-Za-z_]\w*"
                  r"(?:\s+[A-Za-z_]\w*)*\s*(?:\*\s*(?:const\s*|volatile\s*)?)+\)\s*\(")
INT_LIT = re.compile(r"\(*\s*[-+]?\s*(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*\s*\)*")
_STRIP = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
_LEADING = re.compile(r"\s*(?:/\*(.*?)\*/|//([^\n]*))", re.S)
_HEADER = re.compile(r"/\*\s*HSTMATCH\s+(.*?)\*/", re.S)
_FIELD = re.compile(r"(\w+)=(\S+)")
_CLONE_OF = re.compile(r"Clone of (src/\S+) \(hstclone\.py tag ")


def strip_code(text: str) -> str:
    """`text` without comments and string or character literals (each replaced by a space)."""
    return _STRIP.sub(" ", text)


def _group(code: str, open_at: int) -> str | None:
    """The text inside the parenthesis that opens at `open_at`, or None when it never closes."""
    depth = 0
    for i in range(open_at, len(code)):
        c = code[i]
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
            if depth == 0:
                return code[open_at + 1:i]
    return None


def sum_terms(expr: str) -> list[str]:
    """The top-level terms of `expr` split at binary `+` and `-` ([expr] when there is none). `->`, `++`, `--` and a
    unary sign stay inside their term."""
    terms, depth, start, prev = [], 0, 0, ""
    i = 0
    while i < len(expr):
        c = expr[i]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif depth == 0 and c in "+-":
            nxt = expr[i + 1] if i + 1 < len(expr) else ""
            if nxt == c or (c == "-" and nxt == ">"):         # ++, --, ->
                i += 2
                prev = "x"
                continue
            if prev and (prev.isalnum() or prev in "_)]"):     # binary: it follows an operand
                terms.append(expr[start:i])
                start = i + 1
                prev = ""
                i += 1
                continue
        if not c.isspace():
            prev = c
        i += 1
    terms.append(expr[start:])
    return [t.strip() for t in terms]


def offset_casts(text: str) -> list[str]:
    """Every fixed-offset pointer cast in a source (module docstring), as `(type *)(expr)` snippets."""
    code = strip_code(text)
    found = []
    for m in CAST.finditer(code):
        inner = _group(code, m.end() - 1)
        if inner is None:
            continue
        terms = sum_terms(inner)
        if len(terms) < 2 or any(not t for t in terms):
            continue
        lits = [bool(INT_LIT.fullmatch(t)) for t in terms]
        if any(lits) and not all(lits):
            found.append(re.sub(r"\s+", " ", f"{m.group(0)}{inner})")[:120])
    return found


def pending_marker(note: str) -> bool:
    """Does a note comment carry the steering marker (`MATCH-PENDING matching idiom:`, before CUTOFF
    `matching idiom:`)?"""
    return bool(PENDING.search(note))


def note_comments(text: str) -> list[str]:
    """The text of every comment between a source's header line and its first code (module docstring)."""
    _first, sep, rest = text.partition("\n")
    out: list[str] = []
    pos = 0
    while sep:
        m = _LEADING.match(rest, pos)
        if not m:
            break
        out.append(m.group(1) if m.group(1) is not None else m.group(2))
        pos = m.end()
    return out


def is_assembly(text: str) -> bool:
    """Does the source hold assembly that tools/hstgate.py allows only for the functions of ORIGINAL_ASSEMBLY?"""
    m = _HEADER.search(text[:2000])
    header = dict(_FIELD.findall(m.group(1))) if m else None
    return hstgate.original_assembly(header) is not None and any(
        f.kind == "original-assembly" for f in hstgate.check_text(text, header))


def unclean_reasons(text: str) -> list[str]:
    """Why a source is not clean ([] when it is): "offset-cast", "match-pending" and/or "original-assembly"."""
    out = []
    if offset_casts(text):
        out.append("offset-cast")
    if any(pending_marker(c) for c in note_comments(text)):
        out.append("match-pending")
    if is_assembly(text):
        out.append("original-assembly")
    return out


def clone_exemplar(text: str) -> str | None:
    """The source a clone was made from (`Clone of src/... (hstclone.py tag ...)` in its provenance note), or None for
    a source that is not a clone or names an exemplar outside src/."""
    import hstlint
    kind, note = hstlint.provenance_note(text)
    m = _CLONE_OF.search(note) if kind == "clone" else None
    if not m or ".." in m.group(1).split("/"):
        return None
    return m.group(1)


def refused_offset_casts(rel: str, text: str, new: set[str], root: Path = ROOT) -> list[str]:
    """The fixed-offset casts for which the rule refuses the source `rel` (text `text`); [] when it does not. Only a new
    source (`new`, from new_sources) is refused, and a clone only when its exemplar is new as well or cannot be read
    (module docstring, REFUSED)."""
    casts = offset_casts(text) if rel in new else []
    seen = {rel}
    exemplar = clone_exemplar(text) if casts else None
    while exemplar and exemplar not in seen:
        try:
            exemplar_text = (root / exemplar).read_text(encoding="utf-8", errors="replace")
        except OSError:
            return casts
        if exemplar not in new:
            return []
        seen.add(exemplar)
        exemplar = clone_exemplar(exemplar_text)
    return casts


@functools.lru_cache(maxsize=None)
def _cached_reasons(path: str, mtime_ns: int) -> tuple[str, ...]:
    return tuple(unclean_reasons(Path(path).read_text(encoding="utf-8", errors="replace")))


def is_clean(path: Path) -> bool:
    """Is the source at `path` clean? A missing file is not (the clean figure is never overstated)."""
    try:
        return not _cached_reasons(str(path), path.stat().st_mtime_ns)
    except OSError:
        return False


def new_sources(root: Path = ROOT, cutoff: str = CUTOFF) -> set[str] | None:
    """Paths under src/ that are new by the rule of the module docstring; None when `root` is not a git checkout."""
    def git(*args: str) -> list[str]:
        return subprocess.run(["git", "-C", str(root), *args], check=True, capture_output=True, text=True,
                              encoding="utf-8", errors="replace").stdout.splitlines()
    try:
        tracked = set(git("ls-tree", "-r", "--name-only", "HEAD", "--", "src"))
        # --since filters by committer date; keep only commits whose AUTHOR date is on or after the cutoff
        dated = git("log", "--diff-filter=A", "-M", "--name-only", "--format=@%aI",
                    f"--since={cutoff}T00:00:00", "--", "src")
    except (OSError, subprocess.CalledProcessError):
        return None
    authored, keep = set(), False
    for line in dated:
        if line.startswith("@"):
            keep = line[1:11] >= cutoff
        elif line and keep:
            authored.add(line)
    present = {p.relative_to(root).as_posix() for p in (root / "src").rglob("*") if p.suffix in (".c", ".cpp")}
    return {p for p in present if p not in tracked or p in authored}


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--list", choices=("offset-cast", "match-pending", "original-assembly"), help="print the sources with this reason")
    ap.add_argument("--new", action="store_true", help="only the sources that are new (after the cutoff)")
    args = ap.parse_args()
    new = new_sources() if args.new else None
    counts = {"offset-cast": 0, "match-pending": 0, "original-assembly": 0, "sources": 0, "clean": 0}
    for p in sorted((ROOT / "src").rglob("*")):
        if p.suffix not in (".c", ".cpp"):
            continue
        rel = p.relative_to(ROOT).as_posix()
        if new is not None and rel not in new:
            continue
        reasons = unclean_reasons(p.read_text(encoding="utf-8", errors="replace"))
        counts["sources"] += 1
        counts["clean"] += not reasons
        for r in reasons:
            counts[r] += 1
            if r == args.list:
                print(rel)
    print(counts)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
