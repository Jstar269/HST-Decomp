#!/usr/bin/env python3
"""Progress against docs/COMPLETION.md: the tier ladder T1-T4, the strict headline, and the public-eligible figures.

    python tools/hstprogress.py                  print the figures (nothing is written)
    python tools/hstprogress.py --write          write progress.json, today's row of docs/progress.csv and the visuals
                                                 (docs/progress*.svg, drawn by tools/hstviz.py) and
                                                 docs/objdiff-report.json (tools/hstreport.py: the objdiff report recomp.fyi reads)
    python tools/hstprogress.py --check-readme   compare the public code figure with the table in README.md and with
                                                 docs/objdiff-report.json, and every generated figure block (below)
                                                 with the figures measured now (exit 1 on a difference)
    python tools/hstprogress.py --private        also print the all-sources figures (they include unpublished Sony SDK
                                                 reconstructions and are never written to a file)
    python tools/hstprogress.py --proofs         count tier 1 from the accepted ledger (tools/hstproof.py) instead of
                                                 the sources present in src/

SCOPE (the denominator; it never shrinks). Every byte of the decrypted image of every module the campaign ledger tracks
(six modules): `scope_bytes`. Two smaller views of the same modules are printed for reference: the file-backed bytes of
the load segments (the part of the image that is mapped, what docs/COMPLETION.md's "about 20.6 %" was measured against)
and the bytes of the ledger's reviewed functions (what the README table counts). Functions that the toolchain cannot
reproduce (data/blocked_functions.json) stay in the denominator; they are shown as their own count.

TIERS (each a share of `scope_bytes`):

  T1  code bytes of functions with an exact source in src/ (isolation match, tools/hstmatch.py): a function counts when
      a source covers its start or a multi-function source's span, like tools/hstcov.py. Data is not matched yet, so T1
      is code only. Public files show the public-eligible T1 (origin classes tools/hstpublish.py keeps); the all-sources
      T1 includes the Sony SDK reconstructions and is printed with --private only.
  T2  bytes reproduced by the whole-module build from source: read from try/build/<module>-report.json written by
      tools/hstbuild.py (only bytes of compiled sources whose in-place link bytes equal retail count; scaffolding never
      counts). 0 while no such report exists.
  T3  T2 and the shifted build passes (gate 5): t3_source_bytes of build reports whose shifted build passed.
  T4  = STRICT headline: T3 and the source is human reviewed (gate 7): 0 until T3 exists. Nothing is estimated.

CLEAN FIGURE (owner decision 2026-11-23). Beside the T1 code figure (the byte-match figure, which never drops): the code
bytes of the same functions counted only when a CLEAN source covers them (tools/hstclean.py: no fixed-offset pointer
cast, no `MATCH-PENDING matching idiom:` or pre-2026-11-23 `matching idiom:` in the note comments, no assembly). Same
denominator as the byte-match figure, so clean <= byte-match; the gap is the retyping lane's queue.

ASSEMBLY (owner decision 2026-12-25). The five functions that tools/hstgate.py allows as assembly (ORIGINAL_ASSEMBLY) count
as matched, never as C or C++ and never as clean: README.md and docs/PROGRESS.md give their number and bytes.

THE GAME'S OWN CODE. data/code-owners.json says whose code each address range of EBOOT.BIN is, with the evidence. The
README's first block (`readme-own`) counts the ranges of the game itself: always from the accepted ledger, whatever
--proofs says, and only proofs whose source is unchanged in this tree; identical functions count once (by their raw
bytes) in its percentage. It counts matched functions whose source is not published too: the console line gives them for
every range, the block those of unknown origin.
Without the accepted ledger (the public tree) --check-readme cannot check this block and says so, and --write refuses.

GENERATED FIGURE BLOCKS. The published figures in README.md (the progress table and the line above it),
docs/COMPLETION.md (the measured date and the T1-T4 figures), docs/GUIDE.md (the source-kind breakdown, from the
note line of every public source and its origin class, and the compiler profiles the sources' headers select) and
docs/PROGRESS.md (the full figure table, and every figure correction recorded in data/figure-corrections.json, the
only way tools/hstrelease.py publishes a lower figure) sit between `<!-- hstprogress:begin NAME -->` and
`<!-- hstprogress:end -->`; --write rewrites them and --check-readme checks every one. Do not edit them by hand.

docs/progress.csv keeps one row per day and source. The first rows were seeded from the figures the README showed
("readme:<commit>"); they are tier-1, public-eligible, code-byte figures over the two game modules' functions and stay
as they were (the columns up to `blocked_code_bytes`); newer rows add the scope and tier columns.
"""
from __future__ import annotations

import argparse
import csv
import datetime
import functools
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstattempts as A
import hstclean
import hstgate
import hstmatch as M
import hstorigin
import hstpublish
import hstreuse
from hstbadge import GREY, Pill, draw

ROOT = M.ROOT
CSV_PATH = ROOT / "docs" / "progress.csv"
JSON_PATH = ROOT / "progress.json"
BUILD_DIR = ROOT / "try" / "build"
COLUMNS = ["date", "source", "matched_functions", "total_functions", "matched_code_bytes", "total_code_bytes",
           "percent_code_bytes", "near_misses", "blocked_functions", "blocked_code_bytes",
           "scope_bytes", "t1_public_bytes", "t1_public_percent", "t2_bytes", "t3_bytes", "t4_bytes", "strict_percent",
           "clean_code_bytes", "clean_percent"]
AWAITING = re.compile(r"await human review", re.I)


ASSEMBLY_STARTS = {entry[0] for entry in hstgate.ORIGINAL_ASSEMBLY.values()}


def share(part: int, whole: int, digits: int = 3) -> float:
    """100 * part / whole rounded to `digits` decimals, but never 100 while part < whole: 99.9996 % of the bytes is
    shown as 99.999, not 100.000 (a figure reads as complete only when it is)."""
    if not whole:
        return 0.0
    value = round(100 * part / whole, digits)
    return min(value, round(100 - 10 ** -digits, digits)) if part < whole else value


def shown(value: float, complete: bool, digits: int = 1) -> str:
    """`value` (a percentage) as text with `digits` decimals, never "100.0" unless `complete`."""
    text = f"{value:.{digits}f}"
    return f"{100 - 10 ** -digits:.{digits}f}" if not complete and float(text) >= 100 else text


def public_modules() -> list[str]:
    doc = json.loads((ROOT / "data" / "modules.json").read_text(encoding="utf-8"))
    return [m["name"] for m in doc["modules"]]


def ledger() -> dict:
    return json.loads((M.CAMPAIGN / "ledger" / "campaign.json").read_text(encoding="utf-8-sig"))


SHF_ALLOC, SHF_EXECINSTR, SHT_NOBITS, PT_LOAD, PF_X = 0x2, 0x4, 8, 1, 0x1


def data_bytes(image: bytes) -> int:
    """The data of a decrypted module image as objdiff counts it (its report's total_data: the sizes of the data and
    bss sections, so the figure is comparable with other decompilations' reports): every allocated section that is
    not executable (initialised, read-only and small data, the module info, the import and export tables, zero-
    initialised data), plus the zero-filled tail of the load segments (memory size beyond file size) when no
    zero-initialised section describes it, as in the game modules, whose `.bss` section header has size 0 while the
    load segment's memory size holds the bss. Relocation tables,
    headers and the executable sections are not data. An image without section headers (some Sony modules) counts
    its non-executable load segments' memory size and the zero-filled tail of the executable ones (read-only data
    inside an executable segment cannot be told apart there, so such a figure is a lower bound)."""
    if image[:4] != b"\x7fELF" or len(image) < 0x34:
        raise ValueError("not an ELF32 image")
    phoff, shoff = struct.unpack_from("<II", image, 0x1C)
    phentsize, phnum, shentsize, shnum = struct.unpack_from("<HHHH", image, 0x2A)
    loads = [p for p in (struct.unpack_from("<8I", image, phoff + i * phentsize) for i in range(phnum))
             if p[0] == PT_LOAD]
    tail = sum(p[5] - p[4] for p in loads if p[5] > p[4])          # (p_memsz - p_filesz) of each load segment
    if shoff and shnum:
        sections = [struct.unpack_from("<10I", image, shoff + i * shentsize) for i in range(shnum)]
        data = [s for s in sections if s[2] & SHF_ALLOC and not s[2] & SHF_EXECINSTR]
        return sum(s[5] for s in data) + (0 if any(s[1] == SHT_NOBITS and s[5] for s in data) else tail)
    return sum(p[5] for p in loads if not p[6] & PF_X) + sum(p[5] - p[4] for p in loads if p[6] & PF_X and p[5] > p[4])


def scope(led: dict | None = None) -> dict:
    """Denominators of the six ledger modules: decrypted image bytes (the strict scope), file-backed load-segment bytes,
    reviewed-function code bytes, and data bytes as objdiff counts them (data_bytes)."""
    led = led or ledger()
    cache: dict = {}
    out = {"modules": {}, "scope_bytes": 0, "segment_bytes": 0, "function_bytes": 0}
    for m in led["modules"]:
        data, _seg = M.module_bytes(cache, m["name"])
        row = {"image_bytes": len(data),
               "segment_bytes": sum(s["file_end"] - s["file_offset"] for s in m["load_segments"]),
               "function_bytes": sum(f["end"] - f["start"] for f in m["functions"]),
               "functions": len(m["functions"]), "data_bytes": data_bytes(data)}
        out["modules"][m["name"]] = row
        out["scope_bytes"] += row["image_bytes"]
        out["segment_bytes"] += row["segment_bytes"]
        out["function_bytes"] += row["function_bytes"]
    return out


def known_private(start: int, end: int, public_hit: bool, sgx_block: tuple[int, int] | None,
                  private_starts: set[int], private_spans: tuple[list[int], list[int]]) -> bool:
    """Is a function known to be code the public repository does not carry (owner decision 2026-11-10: the public
    figure counts only publishable source)? Only what is known: a function inside the SGX middleware block
    (hstorigin.SGX_BLOCKS) or covered by a source of an origin class hstpublish.EXCLUDED_CLASSES keeps private. A
    function a public source covers is publishable whatever its address; one nothing covers yet, outside the SGX block,
    stays publishable until a source attributes it (so the figure is never overstated)."""
    if public_hit:
        return False
    if sgx_block and sgx_block[0] <= start < sgx_block[1]:
        return True
    return start in private_starts or A.covered_by_span(private_spans[0], private_spans[1], start, end)


def measure(modules: list[str] | None = None, root: Path = ROOT, include_excluded: bool = False,
            classes: dict[str, str] | None = None, led: dict | None = None, from_proofs: bool = False) -> dict:
    """Matched functions and code bytes over `modules` (default: the two game modules of data/modules.json).
    `include_excluded` also counts the origin classes the public tree leaves out. `from_proofs` counts only the ranges
    of the accepted ledger (tools/hstproof.py: proofs from verification runs, each byte once) instead of every source
    present in src/."""
    modules = modules or public_modules()
    led = led or ledger()
    if classes is None:
        classes, _warnings = hstorigin.classify(root)
    keep = lambda cls: include_excluded or cls not in hstpublish.EXCLUDED_CLASSES      # noqa: E731
    src: dict[tuple[str, int], dict] = {}
    private: dict[tuple[str, int], dict] = {}     # sources of the excluded classes (for the publishable scope)
    wip_public = 0
    awaiting = 0
    for rel, cls in classes.items():
        if not keep(cls):
            if rel.startswith("src/") and not from_proofs:
                h = M.parse_header(root / rel)
                private[(h["module"], h["start"])] = {"start": h["start"], "end": h["end"], "module": h["module"]}
            continue
        path = root / rel
        h = M.parse_header(path)
        if rel.startswith("wip/"):
            wip_public += 1
            continue
        if h["module"] not in modules:
            continue
        src[(h["module"], h["start"])] = {"path": rel, "start": h["start"], "end": h["end"], "module": h["module"]}
        head = path.read_text(encoding="utf-8", errors="replace")[:1500].split("\n", 2)
        if len(head) > 1 and AWAITING.search(head[1]):
            awaiting += 1
    if from_proofs:
        import hstproof
        src = {(p["module"], int(p["start"], 16)): {"path": p["source"], "start": int(p["start"], 16),
                                                    "end": int(p["end"], 16), "module": p["module"]}
               for p in hstproof.accepted_proofs(root=root)
               if p["module"] in modules and p["source"] in classes and keep(classes[p["source"]])}
        private = {(p["module"], int(p["start"], 16)): {"start": int(p["start"], 16), "end": int(p["end"], 16),
                                                        "module": p["module"]}
                   for p in hstproof.accepted_proofs(root=root)
                   if p["module"] in modules and p["source"] in classes and not keep(classes[p["source"]])}
    clean = {k: v for k, v in src.items() if hstclean.is_clean(root / v["path"])}
    assembly = {k for k, v in src.items() if k[1] in ASSEMBLY_STARTS and (root / v["path"]).is_file()
                and hstclean.is_assembly((root / v["path"]).read_text(encoding="utf-8", errors="replace"))}
    blocked = A.load_blocked(root / "data" / "blocked_functions.json")
    per_module = {}
    total = {"functions": 0, "matched_functions": 0, "code_bytes": 0, "matched_code_bytes": 0,
             "blocked_functions": 0, "blocked_code_bytes": 0, "publishable_functions": 0, "publishable_code_bytes": 0,
             "clean_functions": 0, "clean_code_bytes": 0, "assembly_functions": 0, "assembly_code_bytes": 0}
    for m in led["modules"]:
        if m["name"] not in modules:
            continue
        starts, maxend = A.exact_spans(src, m["name"])
        exact_starts = {s for (mod, s) in src if mod == m["name"]}
        clean_spans = A.exact_spans(clean, m["name"])
        clean_starts = {s for (mod, s) in clean if mod == m["name"]}
        priv_spans = A.exact_spans(private, m["name"])
        priv_starts = {s for (mod, s) in private if mod == m["name"]}
        sgx = hstorigin.SGX_BLOCKS.get(m["name"])
        row = {"functions": 0, "matched_functions": 0, "code_bytes": 0, "matched_code_bytes": 0,
               "blocked_functions": 0, "blocked_code_bytes": 0, "blocked_matched": 0,
               "publishable_functions": 0, "publishable_code_bytes": 0, "clean_functions": 0, "clean_code_bytes": 0,
               "assembly_functions": 0, "assembly_code_bytes": 0}
        for f in m["functions"]:
            size = f["end"] - f["start"]
            hit = f["start"] in exact_starts or A.covered_by_span(starts, maxend, f["start"], f["end"])
            row["functions"] += 1
            row["code_bytes"] += size
            if not known_private(f["start"], f["end"], hit, sgx, priv_starts, priv_spans):
                row["publishable_functions"] += 1
                row["publishable_code_bytes"] += size
            if hit:
                row["matched_functions"] += 1
                row["matched_code_bytes"] += size
                if f["start"] in clean_starts or A.covered_by_span(*clean_spans, f["start"], f["end"]):
                    row["clean_functions"] += 1
                    row["clean_code_bytes"] += size
                if (m["name"], f["start"]) in assembly:
                    row["assembly_functions"] += 1
                    row["assembly_code_bytes"] += size
            if (m["name"], f["start"]) in blocked:
                if hit:
                    row["blocked_matched"] += 1     # a blocked entry that has a source: the list is stale
                else:
                    row["blocked_functions"] += 1
                    row["blocked_code_bytes"] += size
        per_module[m["name"]] = row
        for k in total:
            total[k] += row[k]
    total["percent_code_bytes"] = share(total["matched_code_bytes"], total["code_bytes"])
    total["percent_clean"] = share(total["clean_code_bytes"], total["code_bytes"])
    total["percent_publishable"] = share(total["matched_code_bytes"], total["publishable_code_bytes"])
    return {"modules": per_module, "total": total, "sources": len(src), "near_misses": wip_public,
            "provenance_notes_awaiting_review": awaiting, "human_reviewed": reviewed_count(src, root),
            "blocked_entries": len(blocked), "source_rows": src}


OWNERS = Path("data") / "code-owners.json"
OWNER_KINDS = ("game", "compiler", "sony", "library", "unknown")
HELPERS = "vector helpers"       # the range of unknown origin that the figure is also given with
# what the README calls the ranges of unknown origin
README_NAMES = {HELPERS: "small math functions", "3D library": "the 3D library",
                "save data and start-up": "the save data and start-up code"}


def owner_ranges(root: Path = ROOT) -> tuple[str, list[dict]]:
    """(module, ranges) of data/code-owners.json, the addresses as numbers."""
    doc = json.loads((root / OWNERS).read_text(encoding="utf-8"))
    return doc["module"], [dict(r, start=int(r["start"], 16), end=int(r["end"], 16)) for r in doc["ranges"]]


def range_problems(ranges: list[dict], functions: list[tuple[int, int]]) -> list[str]:
    """Why `ranges` do not put every function into exactly one range ([] when they do)."""
    out = [f"{r['start']:#x}: unknown owner {r['owner']!r}" for r in ranges if r["owner"] not in OWNER_KINDS]
    out += [f"{a['end']:#x}: the next range starts at {b['start']:#x}" for a, b in zip(ranges, ranges[1:])
            if a["end"] != b["start"]]
    for start, end in functions:
        inside = sum(r["start"] <= start and end <= r["end"] for r in ranges)
        if inside != 1:
            out.append(f"the function {start:#x}-{end:#x} lies whole in {inside} ranges, not in one")
    return out


def count_own(functions: list[tuple[int, int]], proofs: dict, unpublished: set[str], read) -> dict:
    """Figures of `functions` ([start, end) pairs). `proofs`: {(module, start): row} as measure()'s sources, of one
    module; `unpublished`: the sources among them that the public tree leaves out; `read(start, end)`: the original
    bytes. The `once` figures count identical functions once: their bytes are equal, so a source of one is a source
    of all."""
    module = next(iter(proofs))[0] if proofs else ""
    spans = A.exact_spans(proofs, module)
    public = {k: v for k, v in proofs.items() if v["path"] not in unpublished}
    public_spans = A.exact_spans(public, module)
    out = dict.fromkeys(("functions", "matched_functions", "code_bytes", "matched_code_bytes", "unpublished_functions",
                         "unpublished_code_bytes"), 0)
    routines: dict[bytes, bool] = {}
    for start, end in functions:
        hit = A.covered_by_span(*spans, start, end)      # the whole function, not only its start
        code = read(start, end)
        routines[code] = routines.get(code, False) or hit
        out["functions"] += 1
        out["code_bytes"] += end - start
        if hit:
            out["matched_functions"] += 1
            out["matched_code_bytes"] += end - start
            if not A.covered_by_span(*public_spans, start, end):
                out["unpublished_functions"] += 1
                out["unpublished_code_bytes"] += end - start
    return {**out, "once_functions": len(routines), "once_matched_functions": sum(routines.values()),
            "once_code_bytes": sum(map(len, routines)),
            "once_matched_code_bytes": sum(len(code) for code, hit in routines.items() if hit)}


def measure_own(classes: dict[str, str], root: Path = ROOT) -> dict | None:
    """The figures of the game's own code (`game`), of it with the vector helpers (`with_helpers`), of the whole module
    (`program`) and of every range of unknown origin (`unknown`: {name: figures}); None without the accepted ledger."""
    import hstproof
    module, ranges = owner_ranges(root)
    accepted = hstproof.accepted_proofs(module, root=root)
    if not accepted:
        return None
    functions = hstproof.read_functions_file(root / "data" / f"functions-{module}.txt")
    if problems := range_problems(ranges, functions):
        raise SystemExit(f"{OWNERS.as_posix()}: " + "; ".join(problems[:5]))
    proofs, changed = {}, 0
    for p in accepted:
        path = root / p["source"]
        if path.is_file() and hashlib.sha256(path.read_bytes()).hexdigest() == p["source_sha256"]:
            start, end = int(p["start"], 16), int(p["end"], 16)
            proofs[(module, start)] = {"path": p["source"], "start": start, "end": end, "module": module}
        else:
            changed += 1
    unpublished = {v["path"] for v in proofs.values() if classes.get(v["path"]) in (None, *hstpublish.EXCLUDED_CLASSES)}
    manifest = hstproof.load_target_manifest(root / "data" / hstproof.TARGET_PATH.name)

    def count(wanted) -> dict:
        chosen = [r for r in ranges if wanted(r)]
        return count_own([f for f in functions if any(r["start"] <= f[0] < r["end"] for r in chosen)], proofs, unpublished,
                         lambda start, end: hstproof.image_range(module, start, end, manifest, True))
    return {"module": module, "changed_sources": changed, "game": count(lambda r: r["owner"] == "game"),
            "with_helpers": count(lambda r: r["owner"] == "game" or r["name"] == HELPERS),
            "program": count(lambda r: True),
            "unknown": {r["name"]: count(lambda x, r=r: x is r) for r in ranges if r["owner"] == "unknown"}}


def once_share(f: dict) -> str:
    """The share of the code bytes with identical functions counted once: "100%" only when every function is matched."""
    if f["matched_functions"] == f["functions"]:
        return "100%"
    return shown(100 * f["once_matched_code_bytes"] / f["once_code_bytes"], False) + "%"


def render_own(own: dict, reviewed: int | None) -> str:
    """The README's first block, in words for somebody who knows the game and not compilers. The owner approved the wording
    (2026-12-29): change only what the counts change."""
    g, helpers = own["game"], own["unknown"][HELPERS]
    complete = g["matched_functions"] == g["functions"]
    whose = "in the main program that is certainly the game's own has" if complete else "in the main program that are certainly the game's own have"
    first = (("Every function" if complete else f"{g['matched_functions']:,} of the {g['functions']:,} functions")
             + f" {whose} source code that compiles to exactly the original bytes.")
    program = own["program"]
    others = program["functions"] - g["functions"]
    still_open = others - (program["matched_functions"] - g["matched_functions"])
    whole = (f"This isn't the whole program. The other {others:,} functions are libraries by Sony and others, or code whose "
             "author we don't know" + (f", and {still_open:,} of them aren't matched yet" if still_open else "")
             + ". The Sharing Version isn't counted here either.")
    listed = [f"{f['functions']:,} {README_NAMES[n]} ({f['matched_functions']:,} matched)" if n == HELPERS else
              f"{README_NAMES.get(n, n)} ({f['matched_functions']:,} of {f['functions']:,} matched)" for n, f in own["unknown"].items()]
    held = sum(f["unpublished_functions"] for f in own["unknown"].values())
    matched = sum(f["matched_functions"] for f in own["unknown"].values())
    too = " too" if complete and helpers["matched_functions"] == helpers["functions"] else ""
    hidden = (f" {'Most' if 2 * held > matched else 'Some'} of this code isn't published here: {held:,} of the matched functions."
              if held else "")
    return "\n".join([
        f"**The game's own code: {once_share(g)} matched** ({g['matched_functions']:,}"
        + ("" if complete else f" of {g['functions']:,}") + " functions)",
        "",
        first + (f" So far a person has reviewed {reviewed:,} of the published sources." if reviewed else
                 " No person has reviewed the sources yet."),
        "",
        whole,
        "",
        "Left out because we don't know for certain who wrote them: " + ", ".join(listed[:-1]) + ", and " + listed[-1]
        + f". If the math functions are the game's own too, the figure is {once_share(own['with_helpers'])}{too}." + hidden,
        "",
        "The percentage is by size, with identical functions counted once. The table below covers all the code of both program "
        "files, with the libraries by Sony and others."])


def reviewed_count(src: dict, root: Path) -> int | None:
    """Sources with an accepted decision that still matches their text; None when no decision log exists."""
    log = root / "reviews" / "decisions.jsonl"
    if not log.exists():
        return None
    latest: dict[str, dict] = {}
    for line in log.read_text(encoding="utf-8").splitlines():
        if line.strip():
            d = json.loads(line)
            latest[d["path"]] = d
    n = 0
    for row in src.values():
        d = latest.get(row["path"])
        text = (root / row["path"]).read_text(encoding="utf-8")
        if d and d.get("decision") == "accepted" and d.get("sha256") == hashlib.sha256(text.encode("utf-8")).hexdigest():
            n += 1
    return n


def build_reports(build_dir: Path = BUILD_DIR, mode: str = "public") -> dict[str, dict]:
    """{module: report} from tools/hstbuild.py (try/build/<module>[-private]-report.json) of one build mode, "public" (the
    default: the Sony SDK origin classes are supplied from the owner's executable) or "private"; {} when none exists."""
    out = {}
    if build_dir.is_dir():
        for p in sorted(build_dir.glob("*-report.json")):
            try:
                doc = json.loads(p.read_text(encoding="utf-8"))
            except ValueError:
                continue
            if isinstance(doc, dict) and "module" in doc and isinstance(doc.get("t2_source_bytes"), dict)                     and doc.get("build_mode", "private") == mode:
                # the build's date: the report's own (tools/hstbuild.py writes it), else the day the file was written
                doc.setdefault("built", datetime.datetime.fromtimestamp(p.stat().st_mtime, datetime.timezone.utc)
                               .strftime("%Y-%m-%d"))
                out[doc["module"]] = doc
    return out


def tier_ladder(scope_bytes: int, t1_bytes: int, reports: dict[str, dict], public_paths: set[str] | None,
                review_all: bool = False) -> dict:
    """The ladder over one denominator. `public_paths` restricts T2 to those sources (None = every source)."""
    t2 = t3 = 0
    for report in reports.values():
        for path, nbytes in report["t2_source_bytes"].items():
            if path.startswith("src/") and (public_paths is None or path in public_paths):   # accepted sources only
                t2 += nbytes
        if report.get("shifted_build_passes") is True:          # T3: only from a shifted build that passed
            for path, nbytes in (report.get("t3_source_bytes") or {}).items():
                if path.startswith("src/") and (public_paths is None or path in public_paths):
                    t3 += nbytes
    built = max((r["built"] for r in reports.values() if r.get("built")), default=None)
    return {"scope_bytes": scope_bytes, "t1_bytes": t1_bytes, "t2_bytes": t2, "t3_bytes": t3, "t4_bytes": 0,
            "t2_built": built,
            "t1_percent": share(t1_bytes, scope_bytes), "t2_percent": share(t2, scope_bytes),
            "t3_percent": share(t3, scope_bytes), "t4_percent": 0.0, "strict_percent": 0.0}


# --------------------------------------------------------------------------------------------------------------
# history and public files

def csv_rows() -> list[dict]:
    if not CSV_PATH.exists():
        return []
    with CSV_PATH.open(encoding="utf-8", newline="") as fh:
        return list(csv.DictReader(fh))


def row_order(r: dict) -> tuple:
    return (r["date"], 0 if r["source"].startswith("readme") else 1)


def write_csv(rows: list[dict]) -> None:
    with CSV_PATH.open("w", encoding="utf-8", newline="") as fh:
        w = csv.DictWriter(fh, fieldnames=COLUMNS, lineterminator="\n")
        w.writeheader()
        for r in sorted(rows, key=row_order):
            w.writerow({k: r.get(k, "") for k in COLUMNS})


def today_row(fig: dict, ladder: dict, date: str) -> dict:
    t = fig["total"]
    return {"date": date, "source": "hstprogress", "matched_functions": t["matched_functions"],
            "total_functions": t["functions"], "matched_code_bytes": t["matched_code_bytes"],
            "total_code_bytes": t["code_bytes"], "percent_code_bytes": f"{t['percent_code_bytes']:.3f}",
            "near_misses": fig["near_misses"], "blocked_functions": t["blocked_functions"],
            "blocked_code_bytes": t["blocked_code_bytes"], "scope_bytes": ladder["scope_bytes"],
            "t1_public_bytes": ladder["t1_bytes"], "t1_public_percent": f"{ladder['t1_percent']:.3f}",
            "t2_bytes": ladder["t2_bytes"], "t3_bytes": ladder["t3_bytes"], "t4_bytes": ladder["t4_bytes"],
            "strict_percent": f"{ladder['strict_percent']:.3f}", "clean_code_bytes": t["clean_code_bytes"],
            "clean_percent": f"{t['percent_clean']:.3f}"}


def badge(ladder: dict) -> dict:
    s = ladder["strict_percent"]
    color = "red" if s < 10 else "orange" if s < 25 else "yellow" if s < 50 else "yellowgreen" if s < 75 else "brightgreen"
    return {"schemaVersion": 1, "label": "strict match",
            "message": f"{shown(s, s >= 100)}% (tier 1: "
                       f"{shown(ladder['t1_percent'], ladder['t1_bytes'] >= ladder['scope_bytes'])}%)", "color": color}


# The README's first row. Our own drawings (hstbadge.py): the figures of the table below it, the licences of the licence
# map (hstreuse.py, which also checks that file) and the platform. Two badges come from outside on purpose: GitHub's own
# state of the CodeQL workflow on main, and the REUSE service's verdict, whose worth is that someone else gives it.
BADGE_FILE, PLATFORM_FILE = "docs/progress-badge.svg", "docs/platform-badge.svg"
REPO = "https://github.com/Jstar269/hst-decomp"


def headline(total: dict) -> list[tuple[str, str]]:
    """(name, percentage) of the README's two headline figures: its glance table, its badge and the badge's text
    alternative all show these."""
    t = total
    return [("Code matched", shown(t["percent_code_bytes"], t["matched_code_bytes"] >= t["code_bytes"]) + "%"),
            ("Functions matched", shown(100 * t["matched_functions"] / t["functions"], t["matched_functions"] >= t["functions"]) + "%")]


def badge_alt(figures: list[tuple[str, str]]) -> str:
    (code, code_share), (functions, functions_share) = figures
    return f"{code}: {code_share}, {functions.lower()}: {functions_share}"


def badge_svgs(figures: list[tuple[str, str]]) -> dict[str, str]:
    """{path: text} of the drawings this tool writes; `figures` as headline() gives them."""
    pills = [Pill(label, value, float(value.rstrip("%"))) for label, (_name, value) in zip(("code matched", "functions"), figures)]
    return {BADGE_FILE: draw(pills, badge_alt(figures)),
            PLATFORM_FILE: draw([Pill("PSP", "UCUS98701", color=GREY)], "Platform: PSP, UCUS98701")}


def badge_row(figures: list[tuple[str, str]], licences: list[str]) -> str:
    """The generated README row: every badge with its text alternative and its link."""
    return "\n".join([
        f"[![{badge_alt(figures)}]({BADGE_FILE})](docs/PROGRESS.md)",
        f"[![CodeQL on main]({REPO}/actions/workflows/codeql.yml/badge.svg?branch=main)]"
        f"({REPO}/actions/workflows/codeql.yml?query=branch%3Amain)",
        "[![REUSE status](https://api.reuse.software/badge/github.com/Jstar269/hst-decomp)]"
        "(https://api.reuse.software/info/github.com/Jstar269/hst-decomp)",
        f"[![{hstreuse.licence_alt(licences)}]({hstreuse.LICENCE_BADGE})](#license)",
        f"[![Platform: PSP, UCUS98701]({PLATFORM_FILE})](#hst-decomp)"])


def write_badges(fig: dict, licences: list[str], root: Path = ROOT) -> list[str]:
    files = {**badge_svgs(headline(fig["total"])), hstreuse.LICENCE_BADGE: hstreuse.licence_badge(licences)}
    for rel, text in files.items():
        (root / rel).write_text(text, encoding="utf-8", newline="\n")
    return list(files)


def compare_badges(fig: dict, licences: list[str], root: Path = ROOT) -> list[str]:
    files = {**badge_svgs(headline(fig["total"])), hstreuse.LICENCE_BADGE: hstreuse.licence_badge(licences)}
    return [f"{rel} is missing" if not (root / rel).is_file() else f"{rel} differs from the figures and licences of this tree"
            for rel, text in files.items() if not (root / rel).is_file() or (root / rel).read_text(encoding="utf-8") != text]


def compare_readme(fig: dict) -> list[str]:
    """Differences between the public code figure and the README's progress table ('' list when they agree)."""
    text = (ROOT / "README.md").read_text(encoding="utf-8")
    m = re.search(r"\*\*Both\*\* \| ([\d,]+) / ([\d,]+) \| ([\d,]+) / ([\d,]+) \| ([\d.]+) %", text)
    if not m:
        return ["README.md has no '**Both**' progress row"]
    num = lambda s: int(s.replace(",", ""))    # noqa: E731
    t = fig["total"]
    want = (t["matched_functions"], t["functions"], t["matched_code_bytes"], t["code_bytes"])
    got = (num(m.group(1)), num(m.group(2)), num(m.group(3)), num(m.group(4)))
    out = [f"README {name}: {g:,}, measured {w:,}" for name, g, w in zip(
        ("matched functions", "functions", "matched code bytes", "code bytes"), got, want) if g != w]
    if f"{t['percent_code_bytes']:.3f}" != m.group(5):
        out.append(f"README share {m.group(5)} %, measured {t['percent_code_bytes']:.3f} %")
    return out


# --------------------------------------------------------------------------------------------------------------
# generated figure blocks: `<!-- hstprogress:begin NAME -->` ... `<!-- hstprogress:end -->` in the public documents.
# --write rewrites every block from the figures measured now; --check-readme compares every block (with the date the
# block already shows, so a block is not stale only because a day has passed).

BLOCK = re.compile(r"<!-- hstprogress:begin ([\w-]+) -->(.*?)<!-- hstprogress:end -->", re.S)
BLOCK_FILES = {"README.md": ("readme-badge", "readme-own", "readme-glance", "readme-progress"),
               "docs/COMPLETION.md": ("completion-date", "completion-t1", "completion-t2", "completion-t3",
                                      "completion-t4", "completion-clean"),
               "docs/GUIDE.md": ("guide-source-kinds", "guide-profiles"),
               "docs/PROGRESS.md": ("progress-figures", "progress-corrections")}
HEADER_CC = re.compile(r"\bcc=(\S+)")
DATE = re.compile(r"\d{4}-\d{2}-\d{2}")
PULL = "https://github.com/Jstar269/hst-decomp/pull/"


def corrections(root: Path = ROOT) -> list[dict]:
    """The recorded figure corrections (data/figure-corrections.json, read and checked by hstrelease.parse_corrections);
    a malformed file stops the tool."""
    import hstrelease
    path = root / hstrelease.CORRECTIONS
    try:
        return hstrelease.parse_corrections(path.read_text(encoding="utf-8") if path.exists() else None)
    except ValueError as e:
        raise SystemExit(f"{hstrelease.CORRECTIONS}: {e}") from None


def render_corrections(entries) -> str:
    """The docs/PROGRESS.md list of every recorded correction, in the order recorded: a pull request of the public
    repository is linked, one of the maintainers' repository (not public) is named without a link."""
    if not entries:
        return "No correction has been recorded."

    def value(v, digits: int) -> str:
        return "no value" if v is None else f"{int(v):,}" if float(v).is_integer() else f"{v:.{digits}g}"

    def values(old, new) -> str:
        """`from OLD to NEW` with 6 significant digits, or as many more as it takes for a real drop never to read
        as two equal values (17 tell any two different doubles apart)."""
        for digits in range(6, 18):
            shown = value(old, digits), value(new, digits)
            if shown[0] != shown[1]:
                break
        return f"from {shown[0]} to {shown[1]}"
    items = []
    for e in entries:
        lowered = "; ".join(f"`{f['file']}` `{f['figure']}` {values(f['old'], f['new'])}" for f in e["figures"])
        who = (f"[#{e['pr']}]({PULL}{e['pr']})" if e["repository"] == "public" else
               f"Pull request {e['pr']} of the maintainers' repository (not public)")      # never a link
        items.append(wrap(f"{who}, approved by {e['approved_by']} on {e['approved_on']}: "
                          f"{e['reason'].strip().rstrip('.')}. Lowered: {lowered}."))
    return "\n".join(items)


def source_kinds(classes: dict[str, str], root: Path = ROOT) -> dict:
    """Public sources in src/ by note kind (hstlint.provenance_note) and by origin class; clones of newlib functions
    are counted separately; and by compiler profile (the header's cc=, absent meaning mwcc219)."""
    import hstlint
    kinds: dict[str, int] = {}
    by_class: dict[str, int] = {}
    profiles: dict[str, int] = {}
    newlib_clones = 0
    for rel, cls in classes.items():
        if cls in hstpublish.EXCLUDED_CLASSES or not rel.startswith("src/"):
            continue
        text = (root / rel).read_text(encoding="utf-8", errors="replace")
        lines = text.split("\n", 2)
        kind = hstlint.provenance_note(text)[0] or "unknown"
        kinds[kind] = kinds.get(kind, 0) + 1
        by_class[cls] = by_class.get(cls, 0) + 1
        cc = HEADER_CC.search(lines[0])
        profile = cc.group(1).rstrip("*/").strip() if cc else "mwcc219"
        profiles[profile] = profiles.get(profile, 0) + 1
        if kind == "clone" and cls == "newlib":
            newlib_clones += 1
    return {"licences": hstreuse.tree_licences(), "sources": sum(kinds.values()), "kinds": kinds, "classes": by_class, "newlib_clones": newlib_clones,
            "profiles": profiles}


def wrap(text: str, first: str = "- ", rest: str = "  ", width: int = 118) -> str:
    import textwrap
    return "\n".join(textwrap.wrap(text, width, initial_indent=first, subsequent_indent=rest, break_on_hyphens=False))


def render_blocks(fig: dict, ladder: dict, kinds: dict, date: str, fixes=(), own: dict | None = None) -> dict[str, str | None]:
    """{block name: text} for every block of BLOCK_FILES; `fixes`: the recorded figure corrections (corrections());
    `own`: measure_own(), without which the block `readme-own` is None (it cannot be measured here)."""
    t = fig["total"]
    names = {"EBOOT.BIN": "`EBOOT.BIN`", "hstp_trans_main.prx": "`hstp_trans_main.prx` (Sharing Version)"}
    rows = [f"| {names.get(n, f'`{n}`')} | {r['matched_functions']:,} / {r['functions']:,} | "
            f"{r['matched_code_bytes']:,} / {r['code_bytes']:,} | "
            f"{share(r['matched_code_bytes'], r['code_bytes']):.3f} % |"
            for n, r in fig["modules"].items()]
    readme = "\n".join([
        f"**{fig['sources']:,} exact sources** ({t['matched_functions']:,} functions) and {fig['near_misses']:,} near "
        f"misses, measured {date} with `python tools/hstcov.py`",
        "and counted in code bytes:",
        "",
        "| Module | Matched / functions | Matched / code bytes | Share of bytes |",
        "|---|---|---|---|",
        *rows,
        f"| **Both** | {t['matched_functions']:,} / {t['functions']:,} | {t['matched_code_bytes']:,} / {t['code_bytes']:,} | "
        f"{t['percent_code_bytes']:.3f} % |"])
    # The plain-language summary at the top of the README, laid out as lbp-psp-decomp's (tools/lbppublish.py): the
    # two tier-1 figures (code and functions matched, the comparable ones: exact matches over every
    # function of the game's program files, Sony SDK code included), how much of the disc's program files the whole
    # build reproduces (tier 2, the project's own measure, dated by its build), then the project's stricter figure.
    # The publishable-scope share leaves Sony SDK code out of the total, so it is not comparable with other projects'
    # figures: docs/PROGRESS.md shows it, labelled so, and the glance does not.
    built = ladder.get("t2_built")
    assembly, assembly_bytes = t.get("assembly_functions", 0), t.get("assembly_code_bytes", 0)
    counted = ("whose C or C++ source compiles, function by function, to the game's exact bytes. |" if not assembly else
               "whose source compiles, function by function, to the game's exact bytes. The source is C or C++, except in "
               f"{assembly} functions ({assembly_bytes:,} bytes) that are assembly because the original is. |")
    (code_name, code_share), (functions_name, functions_share) = headline(t)
    glance = "\n".join([
        "| | Progress | What it counts |",
        "|---|---|---|",
        f"| **{code_name}** (T1) | **{code_share}** | "
        f"{t['matched_code_bytes']:,} of the {t['code_bytes']:,} code bytes of the game's two program files "
        "(`EBOOT.BIN` and the Sharing Version), Sony SDK code included, are in functions " + counted,
        f"| **{functions_name}** (T1) | **{functions_share}** | "
        f"{t['matched_functions']:,} of the {t['functions']:,} functions of the same two files. |",
        f"| **Built from source** (T2) | **{shown(ladder['t2_percent'], ladder['t2_bytes'] >= ladder['scope_bytes'])}%** | "
        "The share of every byte of the six program files on the disc (code, data and relocation tables) that the "
        "whole build reproduces, byte for byte, from this source. This is the project's own measure, not comparable "
        "with other projects' figures. |",
        "",
        "Code and functions matched are the figures to compare with other matching decompilations: objdiff's matched "
        "code and functions, exact matches "
        "only, over every function of the game's program files, including the Sony SDK code this repository does not "
        "publish ([how they compare](docs/PROGRESS.md#comparing-with-other-decompilations)). The project's own finish "
        "line is stricter: the whole build must also work when moved to another address, and every source must be "
        f"reviewed by a person. That figure is {ladder['strict_percent']:.1f}%. Measured {date} from the maintainer's "
        "private ledger of accepted proofs by `tools/hstprogress.py`, which needs that ledger"
        + (f"; built from source by the whole-module build of {built}." if built and built != date else ".")])
    k, c = kinds["kinds"], kinds["classes"]
    by_people = f", {k['hand']:,} by a person" if k.get("hand") else ""
    unknown = f", and {k['unknown']:,} have no known note kind" if k.get("unknown") else ""
    breakdown = wrap(
        f"Of the {kinds['sources']:,} sources (measured {date}), {k.get('clone', 0):,} are address-substituted "
        f"**clones** of another matched source (retail contains the same code many times), {k.get('generated', 0):,} "
        f"are mechanical translations of Ghidra pseudocode, {k.get('corrected', 0):,} are such translations "
        f"corrected afterwards, {k.get('agent', 0):,} were written by AI agents from the disassembly{by_people}, "
        f"{k.get('template', 0):,} are instances of container templates, and {k.get('library', 0):,} are newlib library functions translated from newlib sources "
        f"({kinds['newlib_clones']:,} more are clones of them, counted among the clones){unknown}.")
    others = {cls: n for cls, n in sorted(c.items()) if cls not in ("game", "newlib")}
    rest = ("all others are game code compiled with Metrowerks `mwccpsp`" if not others else
            f"{c.get('game', 0):,} are game code compiled with Metrowerks `mwccpsp`, and "
            + ", ".join(f"{n:,} are of origin class `{cls}`" for cls, n in others.items()))
    compilers = wrap(f"{c.get('newlib', 0):,} of the sources are newlib library functions compiled with Sony's "
                     f"`psp-gcc` kits; {rest}.")
    tier = lambda n: f"{ladder[f't{n}_percent']:.3f}% ({ladder[f't{n}_bytes']:,} B"      # noqa: E731
    used = sorted(kinds["profiles"].items(), key=lambda kv: (-kv[1], kv[0]))
    named = [f"`{cc}` ({n:,} source{'s' if n != 1 else ''})" for cc, n in used]
    profiles = wrap(f"Measured {date}, the public sources use "
                    + (", ".join(named[:-1]) + " and " + named[-1] if len(named) > 1 else "".join(named)) + ".",
                    first="  ", rest="  ")
    scope = f"the six modules in scope, {ladder['scope_bytes']:,} B"
    module_rows = [f"| {names.get(n, f'`{n}`')} code | {r['matched_code_bytes']:,} B ({r['matched_functions']:,} "
                   f"functions) | {r['code_bytes']:,} B ({r['functions']:,} functions) | "
                   f"{share(r['matched_code_bytes'], r['code_bytes']):.3f}% |" for n, r in fig["modules"].items()]
    figures = "\n".join([
        f"Measured {date} from the public sources: {fig['sources']:,} exact sources and {fig['near_misses']:,} near "
        "misses.",
        "",
        "| Figure | Matched | Of | Share |",
        "|---|---|---|---|",
        f"| Code matched, both game modules | {t['matched_code_bytes']:,} B ({t['matched_functions']:,} functions) | "
        f"{t['code_bytes']:,} B ({t['functions']:,} functions) | {t['percent_code_bytes']:.3f}% |",
        *module_rows,
        *([f"| Code matched as C or C++, both game modules (without the {assembly} functions that are assembly because the "
           f"original is) | {t['matched_code_bytes'] - assembly_bytes:,} B ({t['matched_functions'] - assembly:,} "
           f"functions) | {t['code_bytes']:,} B ({t['functions']:,} functions) | "
           f"{share(t['matched_code_bytes'] - assembly_bytes, t['code_bytes']):.3f}% |"] if assembly else []),
        f"| Clean code matched, both game modules (no fixed-offset casts, no MATCH-PENDING{', no assembly' if assembly else ''}) | "
        f"{t['clean_code_bytes']:,} B ({t['clean_functions']:,} functions) | {t['code_bytes']:,} B "
        f"({t['functions']:,} functions) | {t['percent_clean']:.3f}% |",
        f"| Code matched, publishable scope (known Sony SDK and SGX code left out of the total; not comparable with "
        f"other projects' figures) | {t['matched_code_bytes']:,} B "
        f"({t['matched_functions']:,} functions) | {t['publishable_code_bytes']:,} B ({t['publishable_functions']:,} "
        f"functions) | {t['percent_publishable']:.3f}% |",
        *(f"| Tier {n}: {label} | {ladder[f't{n}_bytes']:,} B | {scope} | {ladder[f't{n}_percent']:.3f}% |"
          for n, label in ((1, "function matches"), (2, "whole-module build"), (3, "shifted build"),
                           (4, "strict (reviewed)")))])
    return {"readme-badge": badge_row(headline(t), kinds["licences"]),
            "readme-own": render_own(own, fig.get("human_reviewed")) if own else None, "readme-glance": glance, "readme-progress": readme, "completion-date": date,
            "completion-t1": tier(1), "completion-t2": tier(2), "completion-t3": tier(3),
            "completion-t4": tier(4) + ")", "completion-clean": f"{t['percent_clean']:.3f}% ({t['clean_code_bytes']:,} of {t['code_bytes']:,} B", "guide-source-kinds": breakdown + "\n" + compilers,
            "guide-profiles": profiles, "progress-figures": figures, "progress-corrections": render_corrections(fixes)}


def blocks_in(text: str) -> dict[str, str]:
    """{name: content} of every block in `text`, the content without the line breaks that frame a multi-line block."""
    out = {}
    for m in BLOCK.finditer(text):
        inner = m.group(2)
        if "\n" in inner:
            inner = inner.split("\n", 1)[1].rsplit("\n", 1)[0].strip("\n")
        out[m.group(1)] = inner
    return out


def rewrite_blocks(text: str, blocks: dict[str, str]) -> tuple[str, list[str]]:
    """`text` with the content of every named block replaced; and the names of `blocks` it has no block for.
    A block whose markers are on their own lines stays multi-line, framed by an empty line when it was (so a table
    inside it ends before the end marker), and the end marker keeps its indentation (markers indented under a list
    item keep the list one list); an inline block stays inline."""
    seen = set()

    def sub(m: re.Match) -> str:
        name, inner = m.group(1), m.group(2)
        if name not in blocks:
            return m.group(0)
        seen.add(name)
        if "\n" in inner:
            indent = inner.rsplit("\n", 1)[1]
            gap = "\n\n" if inner.startswith("\n\n") else "\n"
            body = gap + blocks[name] + gap + (indent if not indent.strip() else "")
        else:
            body = blocks[name]
        return f"<!-- hstprogress:begin {name} -->{body}<!-- hstprogress:end -->"

    return BLOCK.sub(sub, text), [n for n in blocks if n not in seen]


def write_blocks(blocks: dict[str, str], root: Path = ROOT) -> list[str]:
    """Rewrite the blocks of BLOCK_FILES; the relative paths written. A missing block is an error."""
    written = []
    for rel, names in BLOCK_FILES.items():
        path = root / rel
        text = path.read_text(encoding="utf-8")
        new, missing = rewrite_blocks(text, {n: blocks[n] for n in names})
        if missing:
            raise SystemExit(f"{rel} has no hstprogress block {', '.join(missing)}")
        if new != text:
            path.write_text(new, encoding="utf-8", newline="\n")
            written.append(rel)
    return written


def compare_blocks(render, root: Path = ROOT) -> list[str]:
    """Differences between the blocks of BLOCK_FILES and `render(date)` ({name: text}), each block rendered with the
    date it shows (today's when it shows none). A block rendered as None cannot be measured here and is not compared."""
    out = []
    for rel, names in BLOCK_FILES.items():
        have = blocks_in((root / rel).read_text(encoding="utf-8"))
        for name in names:
            if name not in have:
                out.append(f"{rel}: no hstprogress block {name}")
                continue
            d = DATE.search(have[name])
            want = render(d.group(0) if d else datetime.date.today().isoformat())[name]
            if want is not None and have[name] != want:
                out.append(f"{rel}: block {name} differs from the figures measured now")
    return out


def print_figures(fig: dict, sc: dict, ladder: dict, reports: dict) -> None:
    print("Public code figure (what the README table shows: public-eligible sources, the two game modules' reviewed functions)")
    for name, r in fig["modules"].items():
        print(f"  {name:22} {r['matched_functions']:6,} / {r['functions']:<6,} fns  {r['matched_code_bytes']:9,} / {r['code_bytes']:<9,} B  "
              f"{100 * r['matched_code_bytes'] / r['code_bytes']:7.3f} %   blocked {r['blocked_functions']} fns / {r['blocked_code_bytes']:,} B"
              + (f"   STALE blocked entries with a source: {r['blocked_matched']}" if r["blocked_matched"] else ""))
    t = fig["total"]
    print(f"  {'Both':22} {t['matched_functions']:6,} / {t['functions']:<6,} fns  {t['matched_code_bytes']:9,} / {t['code_bytes']:<9,} B  "
          f"{t['percent_code_bytes']:7.3f} %   blocked {t['blocked_functions']} fns / {t['blocked_code_bytes']:,} B")
    print(f"  {'Publishable scope':22} {t['matched_functions']:6,} / {t['publishable_functions']:<6,} fns  "
          f"{t['matched_code_bytes']:9,} / {t['publishable_code_bytes']:<9,} B  {t['percent_publishable']:7.3f} %   "
          "(owner 2026-11-10: known Sony SDK and SGX code left out; strict figure unchanged)")
    print(f"  {'Clean (2026-11-23)':22} {t['clean_functions']:6,} / {t['functions']:<6,} fns  "
          f"{t['clean_code_bytes']:9,} / {t['code_bytes']:<9,} B  {t['percent_clean']:7.3f} %   "
          "(no fixed-offset casts, no MATCH-PENDING; tools/hstclean.py)")
    print(f"  public sources {fig['sources']:,}; near misses {fig['near_misses']}; notes awaiting review "
          f"{fig['provenance_notes_awaiting_review']:,}; human reviewed "
          f"{'not available (no reviews/decisions.jsonl)' if fig['human_reviewed'] is None else fig['human_reviewed']}")
    print("Scope (docs/COMPLETION.md): six modules")
    for name, r in sc["modules"].items():
        print(f"  {name:32} image {r['image_bytes']:>9,} B   load segments {r['segment_bytes']:>9,} B   reviewed functions {r['function_bytes']:>9,} B ({r['functions']:,})")
    print(f"  {'total':32} image {sc['scope_bytes']:>9,} B   load segments {sc['segment_bytes']:>9,} B   reviewed functions {sc['function_bytes']:>9,} B")
    print(f"Tier ladder, public sources, share of the {ladder['scope_bytes']:,} scope bytes:")
    print(f"  T1 function matches (code only)  {ladder['t1_bytes']:>9,} B  {ladder['t1_percent']:7.3f} %"
          f"   ({100 * ladder['t1_bytes'] / sc['segment_bytes']:.3f} % of the load-segment bytes)")
    note = "" if reports else "   (no try/build/*-report.json: no whole-module build yet)"
    print(f"  T2 whole-module build from source {ladder['t2_bytes']:>8,} B  {ladder['t2_percent']:7.3f} %{note}")
    print(f"  T3 shifted build                  {ladder['t3_bytes']:>9,} B  {ladder['t3_percent']:7.3f} %")
    print(f"  T4 STRICT (reviewed)              {ladder['t4_bytes']:>9,} B  {ladder['t4_percent']:7.3f} %   <- headline")


def print_own(own: dict | None) -> None:
    if own is None:
        print("The game's own code: NOT MEASURED (it needs the maintainers' accepted ledger)")
        return
    print(f"The game's own code in {own['module']} ({OWNERS.as_posix()}; accepted ledger, unpublished sources included)")
    for name, f in (("whole program", own["program"]), ("game", own["game"]), (f"game + {HELPERS}", own["with_helpers"]), *own["unknown"].items()):
        print(f"  {name:22} {f['matched_functions']:6,} / {f['functions']:<6,} fns  {f['matched_code_bytes']:9,} / {f['code_bytes']:<9,} B   "
              f"identical once {f['once_matched_functions']:,} / {f['once_functions']:,} fns  {f['once_matched_code_bytes']:,} / "
              f"{f['once_code_bytes']:,} B  {share(f['once_matched_code_bytes'], f['once_code_bytes']):.3f} %   "
              f"not published {f['unpublished_functions']:,} fns / {f['unpublished_code_bytes']:,} B")
    if own["changed_sources"]:
        print(f"  NOT COUNTED: {own['changed_sources']:,} accepted proofs whose source changed or left the tree since (promote them first)")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--check-readme", action="store_true")
    ap.add_argument("--private", action="store_true", help="also print the all-sources figures (not written anywhere)")
    ap.add_argument("--date", default=datetime.date.today().isoformat(), help="date of the CSV row (default today)")
    ap.add_argument("--proofs", action="store_true", help="count tier 1 from the accepted ledger only (tools/hstproof.py: "
                    "proofs from verification runs), not from the sources present in src/")
    args = ap.parse_args()
    led = ledger()
    classes, _warnings = hstorigin.classify(ROOT)
    fig = measure(classes=classes, led=led, from_proofs=args.proofs)
    sc = scope(led)
    all_modules = [m["name"] for m in led["modules"]]
    public6 = measure(all_modules, classes=classes, led=led, from_proofs=args.proofs)
    reports = build_reports()
    public_paths = {p for p in (v["path"] for v in public6["source_rows"].values())}
    ladder = tier_ladder(sc["scope_bytes"], public6["total"]["matched_code_bytes"], reports, public_paths)
    print("Tier 1 counted from: " + ("the accepted ledger (proofs; tools/hstproof.py)" if args.proofs else
                                     "the sources present in src/ (presence; --proofs counts the accepted ledger)"))
    own = measure_own(classes)
    if args.write and own is None:
        raise SystemExit("--write needs the accepted ledger (the README's first block counts from it); nothing was written")
    print_own(own)
    print_figures(fig, sc, ladder, reports)
    kinds = functools.cache(lambda: source_kinds(classes))      # read every source once, and only when needed
    fixes = corrections() if args.check_readme or args.write else []
    status = 0
    if args.check_readme:
        diffs = compare_readme(fig)
        print("README table: " + ("agrees" if not diffs else "DIFFERS"))
        for d in diffs:
            print("  " + d)
        import hstreport
        report_diffs = hstreport.differences(*hstreport.inputs_from(fig, sc, led, classes))
        print("objdiff report (docs/objdiff-report.json): " + ("agrees" if not report_diffs else "DIFFERS"))
        for d in report_diffs:
            print("  " + d)
        block_diffs = compare_blocks(lambda d: render_blocks(fig, ladder, kinds(), d, fixes, own))
        print(f"generated figure blocks ({', '.join(BLOCK_FILES)}): "
              + ("agree" if not block_diffs else "DIFFER (python tools/hstprogress.py --write rewrites them)"))
        for d in block_diffs:
            print("  " + d)
        if own is None:
            print("README block readme-own: NOT CHECKED (it needs the maintainers' accepted ledger)")
        badge_diffs = compare_badges(fig, kinds()["licences"])
        print("README badges (docs/*-badge.svg): " + ("agree" if not badge_diffs else "DIFFER"))
        for d in badge_diffs:
            print("  " + d)
        status = 1 if diffs or report_diffs or block_diffs or badge_diffs else 0
    if args.private:
        full = measure(all_modules, include_excluded=True, classes=classes, led=led, from_proofs=args.proofs)
        t = full["total"]
        priv = tier_ladder(sc["scope_bytes"], t["matched_code_bytes"], build_reports(mode="private"), None)
        print("PRIVATE (all sources incl. unpublished SDK reconstructions; do not publish): "
              f"T1 {t['matched_functions']:,} fns, {t['matched_code_bytes']:,} B = {priv['t1_percent']:.3f} % of scope "
              f"({100 * t['matched_code_bytes'] / sc['segment_bytes']:.3f} % of load-segment bytes); "
              f"{100 * t['matched_code_bytes'] / t['code_bytes']:.3f} % of the six modules' reviewed-function bytes")
    if args.write:
        rows = [r for r in csv_rows() if not (r["date"] == args.date and r["source"] == "hstprogress")]
        rows.append(today_row(fig, ladder, args.date))
        write_csv(rows)
        JSON_PATH.write_text(json.dumps(badge(ladder), indent=1) + "\n", encoding="utf-8", newline="\n")
        import hstviz  # the visuals read the CSV just written
        drawn = [p.relative_to(ROOT).as_posix() for p in hstviz.write()]
        import hstreport  # the objdiff report recomp.fyi reads, from the same figures
        report = hstreport.write(*hstreport.inputs_from(fig, sc, led, classes)).relative_to(ROOT).as_posix()
        drawn += write_badges(fig, kinds()["licences"])
        docs = write_blocks(render_blocks(fig, ladder, kinds(), args.date, fixes, own))
        print(f"wrote {JSON_PATH.name}, {CSV_PATH.relative_to(ROOT).as_posix()} ({len(rows)} rows), {', '.join(drawn)}, {report}"
              + (f"; figure blocks in {', '.join(docs)}" if docs else "; figure blocks unchanged"))
    return status


if __name__ == "__main__":
    raise SystemExit(main())
