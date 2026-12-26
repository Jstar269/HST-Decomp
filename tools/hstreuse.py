#!/usr/bin/env python3
"""Licensing bookkeeping: REUSE coverage check and the newlib annotation block.

    python tools/hstreuse.py check            # every tracked file is covered by exactly one effective annotation
    python tools/hstreuse.py newlib           # print the generated newlib annotations and the source table
    python tools/hstreuse.py newlib --write   # rewrite the generated parts of REUSE.toml and third_party/newlib/README.md

The repository follows the REUSE specification (3.x): REUSE.toml maps path globs to SPDX-License-Identifier and
SPDX-FileCopyrightText, the licence texts are in LICENSES/. This tool is the project's own check, for machines that
do not have the `reuse` tool installed. `check` does what `reuse lint` is meant to establish:

  * every file git tracks matches at least one [[annotations]] path glob of REUSE.toml, and the LAST matching
    annotation is the effective one (the order of the file decides, so the newlib annotations come after the
    generic src/** one and carry precedence = "override");
  * every licence named by an effective annotation has a text in LICENSES/<id>.txt (warns about unused texts);
  * the generated newlib block of REUSE.toml and the table in third_party/newlib/README.md are current, and the
    paths they cover are exactly the sources tools/hstorigin.py classifies as `newlib` and the mixed ones
    (mixed_problems): private sources that hold parts of newlib beside code that is not newlib's.

Files REUSE itself does not annotate are skipped as the tool does: LICENSES/, licence files named LICENSE* or
COPYING* and *.license files.

The newlib annotations are derived from the sources themselves: each newlib-derived source in src/ is the upstream
file preprocessed with its comments kept, so the notices that appear in the file (from the upstream file and from
the newlib headers it includes) say which licences apply. A source whose upstream file has no notice of its own
(NO_OWN_NOTICE) falls under newlib's default copyright, "Red Hat Incorporated" in COPYING.NEWLIB. A source adapted
by an agent (its note names no release) takes the notices of its upstream file from ADAPTED_NOTICES, which
`python tools/hstreuse.py adapted` derives from the newlib trees; a clone without a note of its own takes its
exemplar's.
"""
from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
import tomllib
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstbadge
import hstorigin

ROOT = hstorigin.ROOT
PROJECT_COPYRIGHT = "2026 Jstar269 and contributors"

# sha256 of the newlib release tarballs the sources were reconstructed from (PROVENANCE.json beside them).
TARBALLS = {
    "1.12.0": "93ed7c1df0f04656b119745671b08b43befdc0a420b5752ea99ff0057f0238ea",
    "1.13.0": "c8562ef73ced13940829faa5f6a8ce4fd1d44e45388b3043ce58baedf03830d9",
    "1.14.0": "7db55671132c2943dbbdadfaa954915c23dbc329168575a42bb940ef4bf50a23",
    "1.15.0": "c4496102d38c59d1a47ddd5481af35caa1f65b76e2a94d9607737e17fd9e4465",
}
# Upstream files that carry no copyright or licence comment of their own (found by scanning each upstream file
# of the tarballs for "copyright", "permission to use" and "redistribution"). They fall under the default
# copyright of newlib's COPYING.NEWLIB: Red Hat Incorporated.
NO_OWN_NOTICE = {
    ("1.12.0", "libc/machine/mips/memcpy.c"), ("1.12.0", "libc/reent/reent.c"), ("1.12.0", "libc/signal/signal.c"),
    ("1.13.0", "libc/string/strcasecmp.c"),
    ("1.14.0", "libc/search/bsearch.c"), ("1.14.0", "libc/stdlib/abort.c"), ("1.14.0", "libc/stdlib/mbrtowc.c"),
    ("1.14.0", "libc/stdlib/mbtowc_r.c"), ("1.14.0", "libc/stdlib/wcrtomb.c"), ("1.14.0", "libc/stdlib/wcsrtombs.c"),
    ("1.14.0", "libc/string/memchr.c"), ("1.14.0", "libc/string/memcmp.c"), ("1.14.0", "libc/string/strcat.c"),
    ("1.14.0", "libc/string/strchr.c"), ("1.14.0", "libc/string/strcpy.c"), ("1.14.0", "libc/string/strncmp.c"),
    ("1.14.0", "libc/string/strrchr.c"),
    # mallocr.c says that Doug Lea released his malloc to the public domain; newlib's changes to it state no terms
    ("1.14.0", "libc/machine/mips/memset.c"), ("1.14.0", "libc/reent/reent.c"), ("1.14.0", "libc/stdlib/mallocr.c"),
}
RED_HAT_DEFAULT = {   # the default copyright of COPYING.NEWLIB in each release
    "1.12.0": "Copyright (c) 1994, 1997, 2001, 2002, 2003, 2004 Red Hat Incorporated",
    "1.13.0": "Copyright (c) 1994, 1997, 2001, 2002, 2003, 2004 Red Hat Incorporated",
    "1.14.0": "Copyright (c) 1994, 1997, 2001, 2002, 2003, 2004, 2005 Red Hat Incorporated",
}
# The identifiers in LICENSES/ for the newlib notices, in the order they are written in an expression.
ID_ORDER = ["LicenseRef-Newlib-UCB-BSD-4-Clause", "LicenseRef-Newlib-UCB-BSD-3-Clause",
            "LicenseRef-Newlib-UCB-Advertising-Notice", "LicenseRef-Newlib-Gay-AT-T", "LicenseRef-Newlib-Sun-fdlibm",
            "LicenseRef-Newlib-Red-Hat", "LicenseRef-Newlib-Red-Hat-2001", "LicenseRef-Newlib-OAR",
            "LicenseRef-Newlib-Birgmeier"]
# The licence of the project's own part of a near miss in wip/ (the generic src/**, wip/** annotation of REUSE.toml).
PROJECT_LICENCE = "CC0-1.0"

LIB_NOTE = re.compile(r"Library source: newlib (?P<ver>\d+\.\d+\.\d+) (?P<dir>\w+)/(?P<file>\w+)\.c function (?P<fn>\w+)")
# Adapted sources name no release: "newlib libm <file>.c" or "newlib libc <directory> <file>.c".
ADAPTED_NOTE = re.compile(r"Library source: newlib (?P<dir>libm|libc \w+) (?P<file>\w+)\.c function (?P<fn>\w+)")
IDENTIFIED_NOTE = re.compile(r"Identified as newlib (?P<dir>libm) (?P<file>\w+)\.c \((?P<fn>\w+)")
NEWLIB_RELEASES = ("1.13.0", "1.14.0", "1.15.0")
RED_HAT_DEFAULT_1_15 = "Copyright (c) 1994-2006 Red Hat, Inc."   # COPYING.NEWLIB of 1.15.0, notice (1)
# The notices of the upstream file of each adapted source. These sources were adapted by an agent without
# recording the newlib release and most do not repeat the upstream notice, so the notice comes from the upstream
# file itself, read in all three releases: the licence is the same in each, and the copyright statements are the
# union over the releases (fflush.c added a year in 1.15.0; s_isinf.c and s_isnan.c moved from libm/math to
# libm/common). A file with no notice of its own falls under the default copyright of COPYING.NEWLIB.
# Regenerate with `python tools/hstreuse.py adapted` (needs the newlib_home trees) when a new kind is added.
# key: the note's "<dir>/<file>" -> (upstream file, licence ids, copyright statements)
ADAPTED_NOTICES = {
    "libc/locale/locale": ("libc/locale/locale.c", ("LicenseRef-Newlib-Red-Hat",),
                           (RED_HAT_DEFAULT_1_15, *RED_HAT_DEFAULT.values())),
    "libc/stdio/fflush": ("libc/stdio/fflush.c", ("LicenseRef-Newlib-UCB-Advertising-Notice",),
                          ("Copyright (c) 1990 The Regents of the University of California",
                           "Copyright (c) 1990, 2006 The Regents of the University of California")),
    "libc/stdio/findfp": ("libc/stdio/findfp.c", ("LicenseRef-Newlib-UCB-Advertising-Notice",),
                          ("Copyright (c) 1990 The Regents of the University of California",)),
    "libc/stdio/fwalk": ("libc/stdio/fwalk.c", ("LicenseRef-Newlib-UCB-Advertising-Notice",),
                         ("Copyright (c) 1990 The Regents of the University of California",)),
    "libc/stdio/printf": ("libc/stdio/printf.c", ("LicenseRef-Newlib-UCB-Advertising-Notice",),
                          ("Copyright (c) 1990 The Regents of the University of California",)),
    "libc/stdio/sprintf": ("libc/stdio/sprintf.c", ("LicenseRef-Newlib-UCB-Advertising-Notice",),
                           ("Copyright (c) 1990 The Regents of the University of California",)),
    "libc/stdio/sscanf": ("libc/stdio/sscanf.c", ("LicenseRef-Newlib-UCB-Advertising-Notice",),
                          ("Copyright (c) 1990 The Regents of the University of California",)),
    "libc/stdio/vsprintf": ("libc/stdio/vsprintf.c", ("LicenseRef-Newlib-UCB-Advertising-Notice",),
                            ("Copyright (c) 1990 The Regents of the University of California",)),
    "libc/stdlib/rand": ("libc/stdlib/rand.c", ("LicenseRef-Newlib-Red-Hat",),
                         (RED_HAT_DEFAULT_1_15, *RED_HAT_DEFAULT.values())),
    "libc/stdlib/strtod": ("libc/stdlib/strtod.c", ("LicenseRef-Newlib-Gay-AT-T",), ("Copyright (c) 1991 by AT&T",)),
    **{f"libm/{f}": (f"libm/math/{f}.c", ("LicenseRef-Newlib-Sun-fdlibm",),
                     ("Copyright (C) 1993 by Sun Microsystems, Inc.",))
       for f in ("ef_pow", "kf_cos", "kf_rem_pio2", "s_cos", "s_fabs", "s_sin", "sf_cos", "sf_fabs", "sf_sin",
                 "sf_tan")},
    "libm/s_finite": ("libm/common/s_finite.c", ("LicenseRef-Newlib-Sun-fdlibm",),
                      ("Copyright (C) 1993 by Sun Microsystems, Inc.",)),
    "libm/s_isinf": ("libm/common/s_isinf.c", ("LicenseRef-Newlib-Red-Hat",),
                     (RED_HAT_DEFAULT_1_15, *RED_HAT_DEFAULT.values())),
    "libm/s_isnan": ("libm/common/s_isnan.c", ("LicenseRef-Newlib-Sun-fdlibm",),
                     ("Copyright (C) 1993 by Sun Microsystems, Inc.",)),
}
CLONE_NOTE = re.compile(r"^/\* Clone of (src/\S+) \(hstclone\.py tag \w+\)")
COMMENT = re.compile(r"/\*.*?\*/", re.S)

BEGIN_TOML, END_TOML = "# BEGIN generated newlib annotations", "# END generated newlib annotations"
BEGIN_MD, END_MD = "<!-- BEGIN generated source table -->", "<!-- END generated source table -->"
README = ROOT / "third_party" / "newlib" / "README.md"
REUSE_TOML = ROOT / "REUSE.toml"
LICENSES = ROOT / "LICENSES"


# ---- notices -----------------------------------------------------------------------------------------------------
def families(text: str) -> dict[str, set[str]]:
    """{licence id: {copyright statements}} for the newlib notices found in the comments of a source."""
    found: dict[str, set[str]] = defaultdict(set)
    for comment in COMMENT.findall(text):
        flat = re.sub(r"\s*\n\s*\*?\s*", " ", comment)
        if "Martin Birgmeier" in flat:
            found["LicenseRef-Newlib-Birgmeier"].add("Copyright (c) 1993 Martin Birgmeier")
        elif "On-Line Applications Research" in flat:
            found["LicenseRef-Newlib-OAR"].add("Copyright (c) 1989-2000 On-Line Applications Research Corporation (OAR)")
        elif "David M. Gay" in flat:
            found["LicenseRef-Newlib-Gay-AT-T"].add("Copyright (c) 1991 by AT&T")
        elif ("The authors hereby grant permission" in flat
              and (own := re.search(r"Copyright \(c\) 2001(?:, 2002)? Red Hat, Inc\.", flat))):
            found["LicenseRef-Newlib-Red-Hat-2001"].add(own.group(0))
        elif "Sun Microsystems" in flat:
            found["LicenseRef-Newlib-Sun-fdlibm"].add("Copyright (C) 1993 by Sun Microsystems, Inc.")
        elif "Regents of the University of California" in flat and "Copyright" in flat:
            years = re.search(r"Copyright \(c\) ([\d, ]+?)\s+(?:The )?(Regents of the University of California)", flat)
            if years is None:
                continue
            holder = f"Copyright (c) {years.group(1)} " + ("The " if "The Regents" in flat else "") + years.group(2)
            if "All advertising materials mentioning features or use of this software" in flat:
                family = "LicenseRef-Newlib-UCB-BSD-4-Clause"
            elif "Neither the name of the University nor the names of its contributors" in flat:
                family = "LicenseRef-Newlib-UCB-BSD-3-Clause"
            elif "provided that the above copyright notice and this paragraph are" in flat:
                family = "LicenseRef-Newlib-UCB-Advertising-Notice"
            elif "%sccs.include.redist.c%" in flat:
                # exit.c: Berkeley's redistribution notice, left as an unexpanded SCCS keyword. The file does not say
                # which version, so it gets the one with the most conditions.
                family = "LicenseRef-Newlib-UCB-BSD-4-Clause"
            else:
                raise SystemExit(f"unrecognised University of California notice: {flat[:200]}")
            found[family].add(holder)
    return found


# Notices of other projects' code that families() does not map to a newlib licence; a source carrying one is not the
# project's own work, so the generic CC0-1.0 annotation must not cover it.
OTHER_NOTICES = {"Free Software Foundation": "GNU/FSF", "GNU General Public License": "GNU GPL",
                 "Jean-loup Gailly": "zlib"}
GNU_NOTICES = {"GNU/FSF", "GNU GPL"}


def third_party_notices(text: str) -> list[str]:
    """The third-party notices found in the comments of a source: newlib licence ids and OTHER_NOTICES names."""
    try:
        found = sorted(families(text))
    except SystemExit as e:   # a University of California notice families() cannot place is still a notice
        found = [str(e)[:60]]
    comments = " ".join(re.sub(r"\s+", " ", c) for c in COMMENT.findall(text))
    return found + [name for marker, name in OTHER_NOTICES.items() if marker in comments]


class Entry:
    def __init__(self, path: Path):
        self.rel = hstorigin.rel(path)
        self.text = path.read_text(encoding="utf-8", errors="replace")
        lines = self.text.split("\n", 3)
        self.kind, self.exemplar = "direct", None
        clone = CLONE_NOTE.match(lines[1])
        if clone:
            self.kind, self.exemplar = "clone", clone.group(1)
        head = "\n".join(lines[:3])
        adapted = None
        m = LIB_NOTE.search(head)
        if m:
            self.ver, self.function = m["ver"], m["fn"]
            self.upstream = m["dir"].replace("_", "/") + "/" + m["file"] + ".c"   # libc_machine_mips has two
        else:
            m = ADAPTED_NOTE.search(head) or IDENTIFIED_NOTE.search(self.text[:3000])
            if m is None and clone:
                # a clone made before its exemplar carried the library note: the exemplar's note decides
                exemplar = ROOT / clone.group(1)
                if not exemplar.is_file():
                    raise SystemExit(f"{self.rel}: cannot read the newlib note, and its exemplar {clone.group(1)} "
                                     "is not a source here")
                source = Entry(exemplar)
                self.ver, self.function, self.upstream = source.ver, source.function, source.upstream
                self.ids, self.copyrights, self.project_part = source.ids, source.copyrights, not self.rel.startswith("src/")
                return
            if m is None:
                raise SystemExit(f"{self.rel}: cannot read the newlib note")
            key = m["dir"].replace(" ", "/") + "/" + m["file"]
            if key not in ADAPTED_NOTICES:
                raise SystemExit(f"{self.rel}: adapted newlib source {key}.c has no ADAPTED_NOTICES entry "
                                 "(run: hstreuse.py adapted)")
            adapted = ADAPTED_NOTICES[key]
            self.ver, self.function, self.upstream = None, m["fn"], adapted[0]
            if not clone:
                self.kind = "adapted" if self.rel.startswith("src/") else "near miss"
        found = families(self.text)
        copyrights = {c for cs in found.values() for c in cs}
        ids = set(found)
        if adapted:
            ids |= set(adapted[1])
            copyrights |= set(adapted[2])
        if self.ver and (self.ver, self.upstream) in NO_OWN_NOTICE:
            ids.add("LicenseRef-Newlib-Red-Hat")
            copyrights.add(RED_HAT_DEFAULT[self.ver])
        self.ids = [i for i in ID_ORDER if i in ids]
        self.copyrights = sorted(copyrights)
        if set(ids) - set(ID_ORDER) or not self.ids:
            raise SystemExit(f"{self.rel}: no recognised newlib notice")
        self.project_part = not self.rel.startswith("src/")      # a near miss is partly the project's own work

    @property
    def expression(self) -> str:
        return " AND ".join(self.ids + ([PROJECT_LICENCE] if self.project_part else []))

    @property
    def statements(self) -> list[str]:
        return self.copyrights + ([PROJECT_COPYRIGHT] if self.project_part else [])


# ---- mixed sources -----------------------------------------------------------------------------------------------
# One retail object file can hold parts of newlib (types, a macro) beside code that is not newlib's. hstorigin gives such
# a source the class of the other code; it is accepted only in this class, which hstpublish keeps out of the public tree.
MIXED_CLASS = "gcc-unattributed"
RED_HAT = "LicenseRef-Newlib-Red-Hat"
_NO_LIST = r"(?!(?:[Nn]ot f|F)rom newlib\b|(?i:none|nothing)\b)"        # an empty list, or the next sentence after one
FROM_NEWLIB = re.compile(r"(?<!\w)From newlib (?P<ver>\d+\.\d+\.\d+): " + _NO_LIST + r"(?P<parts>[\w`].*?)\.(?=\s|$)")
NOT_FROM_NEWLIB = re.compile(r"(?<!\w)Not from newlib: " + _NO_LIST + r"[\w`].*?\.(?=\s|$)")
UPSTREAM_FILE = re.compile(r"(?<![\w./-])(?:newlib/)?(?P<file>[\w/.-]*\w\.[chS])\b")
LEADING_COMMENTS = re.compile(r"(?:\s*/\*.*?\*/)*", re.S)
YEARS = r"\d{4}(?:(?:, ?|-)\d{4})*"


def comment_words(text: str) -> list[str]:
    """Each comment of a text without its decoration, on one line."""
    plain = (re.sub(r"(?m)^[ \t]*\*+(?=\s|$)", "", c[2:-2].lstrip("*")) for c in COMMENT.findall(text))
    return [" ".join(c.split()) for c in plain]


def whole_notice(licence: str) -> re.Pattern:
    """The full text of LICENSES/<licence>.txt with any copyright years: each file states its own."""
    words = " ".join((LICENSES / f"{licence}.txt").read_text(encoding="utf-8").split())
    return re.compile(YEARS.join(re.escape(part) for part in re.split(rf"(?<=\([cC]\) ){YEARS}", words)))


def newlib_parts(text: str) -> re.Match | None:
    """The sentence `From newlib <version>: <parts>.` of a comment before the code that also has a sentence
    `Not from newlib: <parts>.`."""
    leading = comment_words(LEADING_COMMENTS.match(text).group())
    return next((m for c in leading if NOT_FROM_NEWLIB.search(c) and (m := FROM_NEWLIB.search(c))), None)


def mixed_problems(text: str) -> list[str]:
    """Why a source of MIXED_CLASS is not a mixed source with complete terms; empty when it is one. Its comment before
    the code says which parts are newlib's and which are not, and it keeps every newlib notice in full: those it carries,
    and newlib's default notice (Red Hat), which covers the files that have none of their own."""
    parts, notices = newlib_parts(text), third_party_notices(text)
    problems = [f"it carries another notice ({n})" for n in notices if n not in ID_ORDER]
    if parts is None:
        problems.append("no comment before the code has both `From newlib <version>: <parts>.` and "
                        "`Not from newlib: <parts>.`")
    elif parts["ver"] not in RED_HAT_DEFAULT:
        problems.append(f"no default notice is recorded for newlib {parts['ver']} (RED_HAT_DEFAULT)")
    elif not UPSTREAM_FILE.search(parts["parts"]):
        problems.append("`From newlib` names no upstream file")
    comments = comment_words(text)
    for licence in [i for i in ID_ORDER if i in {*notices, RED_HAT}]:
        if not (LICENSES / f"{licence}.txt").is_file():
            problems.append(f"LICENSES/{licence}.txt is missing")
            continue
        whole = [m.group() for c in comments for m in whole_notice(licence).finditer(c)]
        if licence == RED_HAT and parts and parts["ver"] in RED_HAT_DEFAULT:      # the years are the release's own
            whole = [w for w in whole if w.startswith(RED_HAT_DEFAULT[parts["ver"]] + ".")]
        if not whole:
            problems.append(f"the notice {licence} is not there in full")
    return problems


def has_newlib_parts(text: str) -> bool:
    """Whether a source of MIXED_CLASS claims or shows parts of newlib, so that mixed_problems applies."""
    leading = comment_words(LEADING_COMMENTS.match(text).group())
    return any(n in ID_ORDER for n in third_party_notices(text)) or any(FROM_NEWLIB.search(c) for c in leading)


class MixedEntry(Entry):
    """A source of MIXED_CLASS without mixed_problems."""

    def __init__(self, path: Path):
        self.rel = hstorigin.rel(path)
        self.text = path.read_text(encoding="utf-8", errors="replace")
        self.kind, self.exemplar, self.function, self.project_part = "mixed", None, None, True
        parts = newlib_parts(self.text)
        self.ver, self.upstream = parts["ver"], UPSTREAM_FILE.search(parts["parts"])["file"]
        found = families(self.text)
        self.ids = [i for i in ID_ORDER if i in {*found, RED_HAT}]
        self.copyrights = sorted({c for cs in found.values() for c in cs} | {RED_HAT_DEFAULT[self.ver]})


def tracked_classes() -> dict[str, str]:
    """Origin classes of the sources git tracks (scratch files under wip/ that are not tracked are left out, so the
    generated block is the same in every checkout of the same commit; as lbpreuse.py does)."""
    classes, _warnings = hstorigin.classify()
    tracked = set(tracked_files())
    return {p: c for p, c in classes.items() if p in tracked}


def newlib_entries(classes: dict[str, str] | None = None) -> list[Entry]:
    """The sources the generated parts cover: class newlib, and the mixed ones."""
    entries = []
    for p, c in (tracked_classes() if classes is None else classes).items():
        if c == "newlib":
            entries.append(Entry(ROOT / p))
        elif c == MIXED_CLASS:
            text = (ROOT / p).read_text(encoding="utf-8", errors="replace")
            if has_newlib_parts(text) and not mixed_problems(text):
                entries.append(MixedEntry(ROOT / p))
    return entries


def render_toml(entries: list[Entry]) -> str:
    groups: dict[tuple, list[str]] = defaultdict(list)
    for e in entries:
        groups[(e.expression, tuple(e.statements))].append(e.rel)
    out = [BEGIN_TOML + " (tools/hstreuse.py newlib --write); do not edit by hand",
           "# One annotation per distinct set of notices. The files are the upstream newlib files preprocessed with",
           "# their comments kept, so the licences of the notices inside them (and of the newlib headers they include)",
           "# apply; precedence = \"override\" makes these win over the generic src/** annotation above."]
    for (expression, statements), paths in sorted(groups.items()):
        out += ["", "[[annotations]]", "path = ["] + [f'  "{p}",' for p in sorted(paths)] + ["]"]
        out += ['precedence = "override"', "SPDX-FileCopyrightText = ["] + [f'  "{s}",' for s in statements] + ["]"]
        out += [f'SPDX-License-Identifier = "{expression}"']
    return "\n".join(out) + "\n" + END_TOML + "\n"


def render_table(entries: list[Entry]) -> str:
    rows = ["| Source | Kind | Newlib | Upstream file | Function | Terms (LICENSES/) | Tarball SHA-256 |",
            "|---|---|---|---|---|---|---|"]
    for e in sorted(entries, key=lambda e: e.rel):
        if e.ver:
            version, sha = e.ver, TARBALLS[e.ver]
        else:   # adapted: release not recorded; the notices are those of the file in all three (ADAPTED_NOTICES)
            version, sha = "not recorded (notices of 1.13.0, 1.14.0, 1.15.0)", "all three"
        terms = ", ".join(i.removeprefix("LicenseRef-Newlib-") for i in e.ids)
        function = f"`{e.function}`" if e.kind != "mixed" else "only the parts its comment names"
        rows.append(f"| `{e.rel}` | {e.kind} | {version} | `newlib/{e.upstream}` | {function} | {terms} | "
                    f"{'`' + sha + '`' if sha != 'all three' else sha} |")
    return "\n".join(rows) + "\n"


def splice(text: str, begin: str, end: str, block: str) -> str:
    i, j = text.index(begin), text.index(end) + len(end)
    return text[:i] + block.rstrip("\n") + text[j:]


def newlib_command(write: bool) -> int:
    entries = newlib_entries()
    toml, table = render_toml(entries), render_table(entries)
    if not write:
        print(toml)
        print(table)
        return 0
    REUSE_TOML.write_text(splice(REUSE_TOML.read_text(encoding="utf-8"), BEGIN_TOML, END_TOML, toml),
                          encoding="utf-8", newline="\n")
    README.write_text(splice(README.read_text(encoding="utf-8"), BEGIN_MD, END_MD,
                             BEGIN_MD + "\n\n" + table + "\n" + END_MD), encoding="utf-8", newline="\n")
    print(f"wrote {len(entries)} newlib-derived sources into REUSE.toml and {README.relative_to(ROOT).as_posix()}")
    return 0


# ---- coverage check ----------------------------------------------------------------------------------------------
def glob_regex(pattern: str) -> re.Pattern:
    """REUSE.toml path globs: `*` matches anything but `/`, `**` matches anything including `/`."""
    out, i = [], 0
    while i < len(pattern):
        if pattern.startswith("**", i):
            out.append(".*")
            i += 2
        elif pattern[i] == "*":
            out.append("[^/]*")
            i += 1
        elif pattern[i] == "\\" and i + 1 < len(pattern):
            out.append(re.escape(pattern[i + 1]))
            i += 2
        else:
            out.append(re.escape(pattern[i]))
            i += 1
    return re.compile("".join(out) + r"\Z")


IGNORED_NAMES = (re.compile(r"^LICEN[CS]E([-.].*)?$"), re.compile(r"^COPYING([-.].*)?$"), re.compile(r".*\.license$"))


def reuse_ignored(path: str) -> bool:
    return path.startswith("LICENSES/") or any(p.match(path.rsplit("/", 1)[-1]) for p in IGNORED_NAMES)


def tracked_files() -> list[str]:
    out = subprocess.run(["git", "ls-files", "-z"], cwd=ROOT, check=True, capture_output=True,
                         env={**os.environ, "GIT_TERMINAL_PROMPT": "0"}).stdout
    return [p.decode("utf-8") for p in out.split(b"\0") if p]


def license_ids(expression: str) -> set[str]:
    return {t for t in re.split(r"[\s()]+", expression) if t and t not in ("AND", "OR", "WITH")}


LICENCE_BADGE = "docs/license-badge.svg"
SHORT_NAMES = {"GPL-3.0-or-later": "GPL-3.0"}


def licence_names(expressions: dict[str, int]) -> list[str]:
    """What the README's licence badge names: every licence of the SPDX list that covers a file, most files first.
    `expressions`: {SPDX expression: number of files}. The project's own LicenseRef texts (newlib's notices, the title
    screen) have no short name; licence_alt() mentions them and the README's licence section lists them."""
    files: dict[str, int] = defaultdict(int)
    for expr, count in expressions.items():
        for lid in license_ids(expr):
            files[lid] += count
    names = [SHORT_NAMES.get(lid, lid) for lid in sorted(files, key=lambda x: (-files[x], x)) if not lid.startswith("LicenseRef-")]
    return names + (["LicenseRef"] if any(lid.startswith("LicenseRef-Newlib") for lid in files) else [])


def licence_alt(names: list[str]) -> str:
    listed = [n for n in names if n != "LicenseRef"]
    return "License: " + " + ".join(listed) + ("; newlib-derived files keep their own notices" if "LicenseRef" in names else "")


def licence_badge(names: list[str]) -> str:
    return hstbadge.draw([hstbadge.Pill("license", " + ".join(n for n in names if n != "LicenseRef"))], licence_alt(names))


def tree_licences() -> list[str]:
    """licence_names() of the files git tracks here, each by its last matching annotation, as REUSE reads the map."""
    annotations = tomllib.loads(REUSE_TOML.read_text(encoding="utf-8")).get("annotations", [])
    maps = [([glob_regex(x) for x in ([a["path"]] if isinstance(a["path"], str) else a["path"])],
             a["SPDX-License-Identifier"]) for a in annotations]
    counts: dict[str, int] = defaultdict(int)
    for path in tracked_files():
        if not reuse_ignored(path):
            hit = next((x for pats, x in reversed(maps) if any(r.match(path) for r in pats)), None)
            if hit:
                counts[hit if isinstance(hit, str) else " AND ".join(hit)] += 1
    return licence_names(counts)


def check_command() -> int:
    problems: list[str] = []
    config = tomllib.loads(REUSE_TOML.read_text(encoding="utf-8"))
    annotations = config.get("annotations", [])
    compiled = []
    for n, a in enumerate(annotations):
        paths = a.get("path", [])
        paths = [paths] if isinstance(paths, str) else paths
        if not paths:
            problems.append(f"annotation #{n + 1} lacks path")
        for key in ("SPDX-License-Identifier", "SPDX-FileCopyrightText"):
            if not a.get(key):
                problems.append(f"annotation #{n + 1} ({(paths or ['?'])[0]}...) lacks {key}")
        compiled.append([glob_regex(p) for p in paths])

    def expression(n: int) -> str:
        value = annotations[n].get("SPDX-License-Identifier", "")
        return value if isinstance(value, str) else " AND ".join(value)
    files = tracked_files()
    effective: dict[str, int] = {}
    uncovered, skipped = [], 0
    for path in files:
        if reuse_ignored(path):
            skipped += 1
            continue
        matches = [n for n, pats in enumerate(compiled) if any(p.match(path) for p in pats)]
        if not matches:
            uncovered.append(path)
        else:
            effective[path] = matches[-1]
    if uncovered:
        problems.append(f"{len(uncovered)} tracked files are not covered by any annotation (first: {uncovered[0]})")
    used = set()
    for n in set(effective.values()):
        used |= license_ids(expression(n))
    for lid in sorted(used):
        if not (LICENSES / f"{lid}.txt").is_file():
            problems.append(f"licence {lid} is used but LICENSES/{lid}.txt is missing")
    present = {p.stem for p in LICENSES.glob("*.txt")}
    for lid in sorted(present - used):
        print(f"warning: LICENSES/{lid}.txt is not used by any effective annotation")
    # the newlib block must be current and cover exactly the sources hstorigin calls newlib
    classes = tracked_classes()
    entries = newlib_entries(classes)
    toml_text = REUSE_TOML.read_text(encoding="utf-8")
    if BEGIN_TOML not in toml_text or splice(toml_text, BEGIN_TOML, END_TOML, render_toml(entries)) != toml_text:
        problems.append("the generated newlib block of REUSE.toml is stale (run: hstreuse.py newlib --write)")
    readme_text = README.read_text(encoding="utf-8") if README.exists() else ""
    if BEGIN_MD not in readme_text or splice(readme_text, BEGIN_MD, END_MD,
                                             BEGIN_MD + "\n\n" + render_table(entries) + "\n" + END_MD) != readme_text:
        problems.append("the source table of third_party/newlib/README.md is stale (run: hstreuse.py newlib --write)")
    newlib_expected = {e.rel: e.expression for e in entries}
    for path, n in effective.items():
        if "LicenseRef-Newlib" in expression(n).replace("LicenseRef-Newlib-COPYING-NEWLIB", ""):
            if path not in newlib_expected:
                problems.append(f"{path} carries a newlib licence but hstorigin does not classify it newlib")
    for path, want in sorted(newlib_expected.items()):
        # the generated annotation must be the effective one: a later annotation must not replace its licence
        got = expression(effective[path]) if path in effective else None
        if "LicenseRef-Newlib" not in (got or ""):
            problems.append(f"{path} is newlib-derived but its effective annotation has no newlib licence")
        elif got != want:
            problems.append(f"{path} is newlib-derived: its effective annotation is {got!r}, not the generated {want!r}")
    # a source that carries another project's notice is not the project's own work: it must not fall under CC0-1.0
    for path, n in sorted(effective.items()):
        if (path in newlib_expected or path.split("/", 1)[0] not in ("src", "wip", "include")
                or not path.endswith((".c", ".cpp", ".h"))):
            continue
        text = (ROOT / path).read_text(encoding="utf-8", errors="replace")
        notices = third_party_notices(text)
        if notices and set(notices) <= GNU_NOTICES and any(i.startswith("GPL-") for i in license_ids(expression(n))):
            continue   # GCC runtime text (libgcc) under an annotation that gives it the GPL
        if notices:
            problems.append(f"{path} carries a third-party notice ({', '.join(notices)}) but hstorigin does not "
                            f"classify it newlib, so REUSE.toml gives it {expression(n)}")
        if classes.get(path) == MIXED_CLASS and has_newlib_parts(text):
            problems.append(f"{path} is not accepted as a source with parts of newlib: {'; '.join(mixed_problems(text))}")
    by_expr: dict[str, int] = defaultdict(int)
    for n in effective.values():
        by_expr[expression(n)] += 1
    # the README's licence badge says what the map says about these files
    main_readme = ROOT / "README.md"
    if main_readme.exists() and LICENCE_BADGE in main_readme.read_text(encoding="utf-8"):
        shown = ROOT / LICENCE_BADGE
        if not shown.is_file() or shown.read_text(encoding="utf-8") != licence_badge(licence_names(by_expr)):
            problems.append(f"{LICENCE_BADGE} does not show the licences of the map (run: hstprogress.py --write)")
    print(f"tracked files: {len(files)}; covered: {len(effective)}; skipped as REUSE does (licence files): {skipped}")
    for expr, count in sorted(by_expr.items(), key=lambda kv: -kv[1])[:12]:
        print(f"  {count:5d}  {expr}")
    if len(by_expr) > 12:
        print(f"  ... {len(by_expr) - 12} more distinct expressions")
    for p in problems:
        print(f"PROBLEM: {p}")
    print("hstreuse check: " + ("COMPLIANT" if not problems else f"{len(problems)} problem(s)"))
    return 1 if problems else 0


def adapted_command() -> int:
    """Print, for every adapted newlib source, the notices of its upstream file in each release (the input of
    ADAPTED_NOTICES). Reads the newlib trees under newlib_home through WSL."""
    import hstconfig
    home = hstconfig.wsl_path("newlib_home")
    classes, _warnings = hstorigin.classify()
    keys: dict[str, list[str]] = defaultdict(list)
    for p, c in sorted(classes.items()):
        text = (ROOT / p).read_text(encoding="utf-8", errors="replace") if c == "newlib" else ""
        head = "\n".join(text.split("\n", 3)[:3])
        m = None if LIB_NOTE.search(head) else (ADAPTED_NOTE.search(head) or IDENTIFIED_NOTE.search(text[:3000]))
        if m:
            keys[m["dir"].replace(" ", "/") + "/" + m["file"]].append(p)
    for key, paths in sorted(keys.items()):
        top, name = key.split("/", 1)[0], key.rsplit("/", 1)[1]
        dirs = ["libm/math", "libm/common"] if top == "libm" else [key.rsplit("/", 1)[0]]
        print(f"{key}: {len(paths)} source(s){'' if key in ADAPTED_NOTICES else '  (NOT IN ADAPTED_NOTICES)'}")
        for ver in NEWLIB_RELEASES:
            for d in dirs:
                r = subprocess.run(["wsl.exe", "-e", "sh", "-c", f'cat "{home}/{ver}/newlib-{ver}/newlib/{d}/{name}.c"'],
                                   capture_output=True)
                if r.returncode == 0:
                    found = families(r.stdout.decode("utf-8", "replace"))
                    print(f"  {ver} {d}/{name}.c: " + ("; ".join(f"{i}: {sorted(s)}" for i, s in sorted(found.items()))
                                                       or "no notice of its own (COPYING.NEWLIB default)"))
                    break
            else:
                print(f"  {ver}: not in {' or '.join(dirs)}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("check")
    n = sub.add_parser("newlib")
    n.add_argument("--write", action="store_true")
    sub.add_parser("adapted", help="print the upstream notices of the adapted sources (needs newlib_home)")
    args = ap.parse_args()
    if args.cmd == "adapted":
        return adapted_command()
    return check_command() if args.cmd == "check" else newlib_command(args.write)


if __name__ == "__main__":
    raise SystemExit(main())
