#!/usr/bin/env python3
"""Build the would-be public tree: the tracked files minus everything that must not leave the private repo.

    python tools/hstpublish.py --out <empty or new directory> [--list]

Copies every file git tracks (`git ls-files`) into --out, byte for byte, except:

  * sources whose origin class is in EXCLUDED_CLASSES (see tools/hstorigin.py; the classes are computed fresh
    from the sources, not read from ORIGINS.json);
  * files that git tracks although .gitignore says they are ignored (private material that was added by force);
  * symbolic links: a copy would publish the bytes of the link's target (a PRIVATE_PATHS file, or anything outside
    the tree) under the link's public name.

It refuses to write anything (exit status 1) when a file it would copy holds private content (PRIVATE_CONTENT: a
maintainer's local path, a personal home directory, a private key or an access token): the export copies bytes,
so such a line would otherwise be published unchanged. Replace the path with `<private tree>` on the private branch
and run it again.

ORIGINS.json is copied filtered: it lists only the files that were copied, so it does not name excluded sources.
The generated newlib parts of REUSE.toml and third_party/newlib/README.md (tools/hstreuse.py) are copied without the rows
of sources that their origin class holds back; each such row is printed. Nothing else in them changes, and a row for any
other reason out of place stays, so that `hstreuse.py check` refuses the public tree.

What was excluded is printed (counts and bytes per reason; --list prints every excluded path).

This tool never touches a git remote and never uses the network: the only git command it runs is the local,
read-only `git ls-files`. It writes only inside --out.

Not filtered (review these before a real release): the symbol maps in symbols/ and the function boundary lists in
ghidra/ name functions of every module, and docs/ may discuss excluded code.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstorigin
import hstreuse

ROOT = hstorigin.ROOT

# ---------------------------------------------------------------------------------------------------------------
# PUBLISH POLICY - the single setting that decides which origin classes stay private.
#
# Sony SDK excluded at publish time for now: `sony-prx` is code of Sony system-library modules (libfont,
# scePsmfP, scePsmf), `sony-middleware-sgx` is the SGX sound library, Sony middleware treated like the SDK (owner
# decision 2026-11-01: never published as source, counted as the SDK is), and `gcc-unattributed` is psp-gcc-built
# SDK code of EBOOT.BIN and the Sharing module that is not newlib and has not been attributed to anything else yet.
# A public build gets these functions from the user's own copy of the game. To release a class, remove it from this
# tuple (and re-run hstorigin.py).
# Classes: game, newlib, mw-runtime, sony-prx, sony-middleware-sgx, gcc-unattributed.
EXCLUDED_CLASSES = ("sony-prx", "sony-middleware-sgx", "gcc-unattributed")
# Maintainer-only files that stay in the maintainers' tree: working research notes, and the scripts that run
# external agent lanes (they depend on the maintainers' own tool setup). A trailing "/" excludes a whole directory.
PRIVATE_PATHS = ("docs/research/", "docs/LANE-TASK.md", "docs/AGENT-BRIEF.md", "tools/hstauto.sh", "tools/hstsupervise.sh",
                 "tools/hstlane.py", "tools/hstrestart.sh", "tools/hstpushprep.sh",
                 "tools/hstexec.py", "tools/test_hstexec.py", "tools/test_hstlane.py",
                 # the maintainers' pre-push hook (it names the private backup remote); tools/hstpublic.py install-hook
                 "tools/hooks/",
                 # the accepted ledger names every proven source, the Sony SDK ones included (tools/hstproof.py)
                 "data/accepted-ledger.jsonl", "data/accepted-journal.jsonl")
# ---------------------------------------------------------------------------------------------------------------

MANIFEST = "ORIGINS.json"
# Content that never leaves the private repository, whatever file holds it (public AGENTS.md section 5: nothing that
# shows a local path). The patterns of tools/hstprcheck.py PRIVATE and the push preparation scan (hstpushprep.sh),
# widened to the maintainer's workspace root on any drive and in its WSL and MSYS forms. Placeholders (`<you>`,
# `/home/user`) and the well-known non-personal Windows profiles (Default, Public) stay allowed.
# PRIVATE_PATH runs on the ASCII-lower-cased text and starts with the path separator, so the regex engine skips ahead
# to the next slash or backslash (a scan of the whole tree takes seconds, not minutes); the drive letter, /mnt/<drive>,
# MSYS and /home forms are checked behind it. Its forms: <drive>:\Users\<name>, the workspace root `nk` directly under
# a drive (Windows, /mnt/<drive>/ and the MSYS /<drive>/ form), /mnt/<drive>/Users/<name>, /home/<name>, the macOS
# /Users/<name> and the MSYS /<drive>/Users/<name> (both at the start of an absolute path, not inside a relative path
# or a URL), with / or \ (repeated, as in escaped JSON) as separator. PRIVATE_TOKEN runs only on text that holds one of its literal
# prefixes (_TOKEN_PREFIXES), which a substring test finds quickly.
_NOT_PERSONAL = r"(?!<|(?:default|public|all users|shared|test|user|you)\b)"
PRIVATE_PATH = re.compile(
    r"[\\/](?:(?<=[a-z]:[\\/])[\\/]*(?:users[\\/]+" + _NOT_PERSONAL + r"\w|nk\b)|"
    r"(?<=/)mnt/[a-z]/(?:nk\b|users/" + _NOT_PERSONAL + r"\w)|(?<![\w.~-]/)[a-z]/nk\b|(?<=/)home/(?!<|user\b)\w|"
    r"(?<=/)(?<![\w.~-]/)(?:[a-z]/)?users/" + _NOT_PERSONAL + r"\w)")
# Tokens in their current forms: GitHub ghp_/gho_/ghu_/ghs_/ghr_ and github_pat_, OpenAI sk- and sk-proj-/sk-svcacct-/
# sk-admin-, AWS AKIA (long-term) and ASIA (temporary) key ids; PEM and PGP private key blocks.
PRIVATE_TOKEN = re.compile(r"-----BEGIN [A-Z ]*PRIVATE KEY(?: BLOCK)?-----|\bgh[pousr]_[A-Za-z0-9]{20}|\bgithub_pat_\w{20}|"
                           r"\bsk-(?:[A-Za-z0-9]{20}|(?:proj|svcacct|admin)-[A-Za-z0-9_-]{20})|"
                           r"\b(?:AKIA|ASIA)[0-9A-Z]{16}\b")
# The names of the maintainer's repositories that are not public, in any letter case (the pattern runs on the
# lower-cased text; each name is spelt apart here so that this published file names none):
# - any repository of the owner whose name ends in `-private`, with the owner (`<owner>/<name>`, so also as a
#   github.com URL): this covers a future private repository without a new line;
# - the bare names, without the owner, of the private repositories this tool could name: the decomp ones (a project
#   name, then `-decomp-`, then `private`: HST and LBP) and Nakagawa's (`-recomp-history-`, then `private`). A bare
#   rule for every `...-private` word would also refuse ordinary text ("semi-private"), so bare names are listed;
# - a commit of the private history, named as one: nobody outside can open it.
PRIVATE_NAME = re.compile(r"\bjstar269/[\w.-]*-privat[e]\b|decomp-privat[e]\b|recomp-history-privat[e]\b|"
                          r"\bprivate commits? `?[0-9a-f]{7}")
_TOKEN_PREFIXES = ("PRIVATE KEY", "ghp_", "gho_", "ghu_", "ghs_", "ghr_", "github_pat_", "sk-", "AKIA", "ASIA")
_ASCII_LOWER = str.maketrans("ABCDEFGHIJKLMNOPQRSTUVWXYZ", "abcdefghijklmnopqrstuvwxyz")  # keeps offsets


def private_content(files) -> list[str]:
    """`<path>:<line>` for each (path, bytes) that holds a PRIVATE_PATH, PRIVATE_TOKEN or PRIVATE_NAME (the first hit
    per file); the matched text is not repeated, so a token is not printed again."""
    hits = []
    for path, data in files:
        text = data.decode("utf-8", "replace")
        lower = text.translate(_ASCII_LOWER)
        token = PRIVATE_TOKEN.search(text) if any(k in text for k in _TOKEN_PREFIXES) else None
        found = [m.start() for m in (PRIVATE_PATH.search(lower), PRIVATE_NAME.search(lower), token) if m]
        if found:
            hits.append(f"{path}:{text.count(chr(10), 0, min(found)) + 1}")
    return hits


# The generated parts that list sources: (begin marker, end marker) of tools/hstreuse.py.
GENERATED = {"REUSE.toml": (hstreuse.BEGIN_TOML, hstreuse.END_TOML),
             "third_party/newlib/README.md": (hstreuse.BEGIN_MD, hstreuse.END_MD)}
ANNOTATION = re.compile(r'\n\[\[annotations\]\]\npath = \[\n(?P<rows>(?:  "[^"\n]*",\n)*)\]\n')
# an annotation written by hand, with the comment right above it and the blank line in front
WRITTEN = re.compile(r'(?P<head>\n(?:#[^\n]*\n)*\[\[annotations\]\]\npath = \[\n)(?P<rows>(?:  "[^"\n]*",\n)*)(?P<tail>\]\n(?:[^\n]+\n)*)')
TABLE_ROW = re.compile(r"\| `([^`\n]*)` \|")


def without_rows(path: str, text: str, held: set[str]) -> tuple[str, list[str]]:
    """(text of the GENERATED file `path` without the rows of the sources in `held`, those sources). An annotation that
    loses its last source goes with it, and in the part of REUSE.toml written by hand so does the comment above it.
    Everything else outside the generated part stays as it is."""
    begin, end = GENERATED[path]
    if begin not in text or end not in text:
        return text, []
    i, j = text.index(begin), text.index(end)
    gone: list[str] = []
    parts = []
    if path == "REUSE.toml":
        for part in re.split(r"(?=\n\[\[annotations\]\]\n)", text[i:j]):
            m = ANNOTATION.match(part)
            rows = m["rows"].splitlines(keepends=True) if m else []
            stay = [r for r in rows if r.strip()[1:-2] not in held]
            if len(stay) < len(rows):
                gone += [r.strip()[1:-2] for r in rows if r not in stay]
                part = part[:m.start("rows")] + "".join(stay) + part[m.end("rows"):] if stay else ""
            parts.append(part)
    else:
        for line in text[i:j].splitlines(keepends=True):
            m = TABLE_ROW.match(line)
            if m and m[1] in held:
                gone.append(m[1])
            else:
                parts.append(line)
    block = "".join(parts)
    left = sorted(p for p in held if f'"{p}"' in block or f"`{p}`" in block)
    if left:
        raise SystemExit(f"{path}: cannot leave out the row of {left[0]} (hstreuse.py writes another form now)")
    before, after = text[:i], text[j:]
    if path == "REUSE.toml":
        def trimmed(m: re.Match) -> str:
            rows = m["rows"].splitlines(keepends=True)
            stay = [r for r in rows if r.strip()[1:-2] not in held]
            gone.extend(r.strip()[1:-2] for r in rows if r not in stay)
            return m["head"] + "".join(stay) + m["tail"] if stay or not rows else ""
        before, after = WRITTEN.sub(trimmed, before), WRITTEN.sub(trimmed, after)
    return before + block + after, list(dict.fromkeys(gone))


def git_lines(*args: str) -> list[str]:
    """Run a local read-only `git ls-files` variant in the repository root; the NUL-separated paths."""
    assert args and args[0] == "ls-files", "hstpublish runs git ls-files only"
    out = subprocess.run(["git", *args, "-z"], cwd=ROOT, check=True, capture_output=True,
                         env={**os.environ, "GIT_TERMINAL_PROMPT": "0"}).stdout
    return [p.decode("utf-8") for p in out.split(b"\0") if p]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", type=Path, required=True, help="destination directory (new or empty)")
    ap.add_argument("--list", action="store_true", help="print every excluded path")
    args = ap.parse_args()
    out = args.out.resolve()
    if out == ROOT or ROOT in out.parents and ".git" in out.relative_to(ROOT).parts or out in ROOT.parents:
        raise SystemExit(f"refusing --out {out}: it must be a directory of its own, outside .git")
    if out.exists() and (not out.is_dir() or any(out.iterdir())):
        raise SystemExit(f"refusing --out {out}: it exists and is not empty")
    unknown = [c for c in EXCLUDED_CLASSES if c not in hstorigin.CLASSES]
    if unknown:
        raise SystemExit(f"EXCLUDED_CLASSES names unknown class(es): {', '.join(unknown)}")

    tracked = git_lines("ls-files")
    tracked_ignored = set(git_lines("ls-files", "-c", "-i", "--exclude-standard"))
    classes, warnings = hstorigin.classify()
    for w in warnings:
        print(f"warning: {w}", file=sys.stderr)
    if (ROOT / MANIFEST).exists() and hstorigin.load_manifest(ROOT / MANIFEST) != classes:
        print(f"warning: {MANIFEST} is stale (run tools/hstorigin.py); the fresh classification is used",
              file=sys.stderr)

    # its class is not known then, so nobody could say whether a row that names it may be published
    if missing := [p for p in tracked if p.endswith(hstorigin.SOURCE_SUFFIXES) and p.split("/")[0] in hstorigin.SOURCE_TREES
                   and not (ROOT / p).is_file()]:
        print(f"REFUSED: {len(missing)} tracked source(s) missing from the work tree, {missing[0]} first; restore them, or "
              "commit that they are gone; nothing was written", file=sys.stderr)
        return 1

    keep: list[str] = []
    excluded: dict[str, list[str]] = defaultdict(list)
    for path in tracked:
        if path in tracked_ignored:
            excluded["gitignored (tracked by force)"].append(path)
        elif (ROOT / path).is_symlink():
            excluded["symbolic link (its target is never copied)"].append(path)
        elif any(path == q or q.endswith("/") and path.startswith(q) for q in PRIVATE_PATHS):
            excluded["maintainer-only path (PRIVATE_PATHS)"].append(path)
        elif classes.get(path) in EXCLUDED_CLASSES:
            excluded[f"origin class {classes[path]}"].append(path)
        elif not (ROOT / path).is_file():
            excluded["missing in the work tree"].append(path)
        else:
            keep.append(path)

    hits = private_content((p, (ROOT / p).read_bytes()) for p in keep if p != MANIFEST)
    if hits:
        for h in hits:
            print(f"REFUSED private content (a local path or a secret): {h}", file=sys.stderr)
        print(f"REFUSED: {len(hits)} file(s) hold private content; nothing was written", file=sys.stderr)
        return 1

    held = {p for reason, paths in excluded.items() if reason.startswith("origin class ") for p in paths}
    trimmed: dict[str, tuple[str, list[str]]] = {}
    for path in GENERATED:
        if path in keep:
            text, gone = without_rows(path, (ROOT / path).read_bytes().decode("utf-8"), held)
            if gone:
                trimmed[path] = text, gone

    out.mkdir(parents=True, exist_ok=True)
    copied_bytes = 0
    for path in keep:
        dest = out / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        if path == MANIFEST:
            kept_paths = set(keep)
            kept = {p: c for p, c in classes.items() if p in kept_paths}
            dest.write_text(json.dumps(kept, indent=0, sort_keys=True) + "\n", encoding="utf-8", newline="\n")
        elif path in trimmed:
            dest.write_bytes(trimmed[path][0].encode("utf-8"))
        else:
            shutil.copyfile(ROOT / path, dest)
        copied_bytes += dest.stat().st_size

    print(f"public tree: {out}")
    print(f"tracked files: {len(tracked)}; copied: {len(keep)} ({copied_bytes} bytes); "
          f"excluded: {sum(len(v) for v in excluded.values())}")
    for reason, paths in sorted(excluded.items()):
        size = sum((ROOT / p).stat().st_size for p in paths if (ROOT / p).is_file())
        print(f"  excluded {len(paths):5d} files, {size:9d} bytes: {reason}")
        if args.list:
            for p in paths:
                print(f"    {p}")
    for path, (_text, gone) in trimmed.items():
        for p in gone:
            print(f"  left out of {path}: the row of {p} (origin class {classes[p]})")
    kept_classes = defaultdict(int)
    for path in keep:
        if path in classes:
            kept_classes[classes[path]] += 1
    print("  sources kept by class: " + ", ".join(f"{c} {kept_classes[c]}" for c in hstorigin.CLASSES))
    print(f"  excluded origin classes (EXCLUDED_CLASSES): {', '.join(EXCLUDED_CLASSES)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
