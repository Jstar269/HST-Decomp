#!/usr/bin/env python3
"""Tests for the contribution checks (hstprcheck.py), on a throwaway git repository."""
from __future__ import annotations

import json
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstprcheck as P

HEADER = "/* HSTMATCH module=EBOOT.BIN start=0x00010000 end=0x00010008 symbol=FUN_00010000 lang=c99 */\n"
NOTE = "/* Hand-written reconstruction from the disassembly; exact match verified; names and types await human review. */\n"
GOOD = HEADER + NOTE + "int FUN_00010000(void) { return 0; }\n"


class PrCheckTests(unittest.TestCase):
    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.repo = Path(self.tmp.name)
        self.git("init", "-q", "-b", "main")
        self.git("config", "user.email", "test@example.invalid")
        self.git("config", "user.name", "test")
        self.git("config", "core.autocrlf", "false")
        self.write("symbols/EBOOT.BIN.txt", "a = 0x00010000;\n")
        self.write("src/eboot/FUN_00010000.c", GOOD)
        self.commit("base")
        self.git("branch", "base")
        self.git("checkout", "-q", "-b", "topic")

    def tearDown(self) -> None:
        self.tmp.cleanup()

    def git(self, *args: str) -> None:
        subprocess.run(["git", *args], cwd=self.repo, check=True, capture_output=True)

    def write(self, rel: str, data: str | bytes) -> None:
        path = self.repo / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        (path.write_bytes if isinstance(data, bytes) else lambda d: path.write_text(d, encoding="utf-8", newline="\n"))(data)

    def commit(self, message: str) -> None:
        self.git("add", "-A")
        self.git("commit", "-q", "-m", message)

    def refusals(self) -> list[str]:
        return P.check(self.repo, "base")

    def test_a_clean_source_passes(self) -> None:
        self.write("src/eboot/FUN_00010010.c", GOOD.replace("00010000", "00010010").replace("0x00010008", "0x00010018"))
        self.write("symbols/EBOOT.BIN.txt", "a = 0x00010000;\nb = 0x00010010;   # appended\n")
        self.commit("match")
        self.assertEqual(self.refusals(), [])

    def test_binaries_and_never_versioned_places(self) -> None:
        self.write("inputs/EBOOT.BIN", b"\x7fELF\0\0")
        self.write("docs/notes.txt", b"text\0more")
        self.write("try/me/scratch.c", "int x;\n")
        self.write("hst-config.json", "{}\n")
        self.commit("bad")
        kinds = sorted(r.split()[0] for r in self.refusals())
        self.assertEqual(kinds, ["binary", "binary", "place", "place"])

    def test_fingerprint_catalogues_are_never_versioned(self) -> None:
        catalogue = '{"format": "psp-decomp.sdk-fingerprints.v1", "masking": "clone-analyse.v1", "entries": []}\n'
        self.write("data/sdk-fingerprints-hst-decomp.json", catalogue)
        self.write("docs/renamed.json", catalogue)
        self.write("docs/proposals.JSON", catalogue.replace("v1", "v1.proposals"))
        self.write("docs/format.md", "The catalogue starts with " + catalogue)
        self.commit("catalogue")
        kinds = sorted(r.split()[0] for r in self.refusals())
        self.assertEqual(kinds, ["catalogue", "catalogue", "place"])

    def test_paths_the_ignore_rules_keep_out(self) -> None:
        # as lbp-psp-decomp's lbpprcheck: a file added by force past the base's .gitignore (maintainer-only notes, the
        # owner's review decisions, an objdiff project that names retail-derived objects) is refused like NEVER
        self.write(".gitignore", "/docs/history/\n/HANDOFF-*.md\n/reviews/\n/objdiff.json\n__pycache__/\n")
        self.commit("rules")
        self.git("branch", "-f", "base")
        self.write("docs/history/2026-11-01.md", "notes\n")
        self.write("HANDOFF-2026-11-01.md", "notes\n")
        self.write("reviews/decisions.json", "{}\n")
        self.write("objdiff.json", "{}\n")
        self.write("tools/__pycache__/x.txt", "x\n")
        self.write(".gitignore", "")                              # the base's rules count, not the branch's
        self.git("add", "-A", "-f")
        self.git("commit", "-q", "-m", "forced")
        got = sorted(r.split()[1] for r in self.refusals() if r.startswith("place"))
        self.assertEqual(got, ["HANDOFF-2026-11-01.md:", "docs/history/2026-11-01.md:", "objdiff.json:",
                               "reviews/decisions.json:", "tools/__pycache__/x.txt:"])
        self.assertEqual(len(self.refusals()), 5)

    def test_a_path_the_ignore_rules_allow_passes(self) -> None:
        self.write(".gitignore", "/docs/history/\n/HANDOFF-*.md\n")
        self.commit("rules")
        self.git("branch", "-f", "base")
        self.write("docs/notes/history.md", "x\n")
        self.write("docs/history.md", "x\n")
        self.write("docs/HANDOFF-old.md", "x\n")                # /HANDOFF-*.md is anchored at the root
        self.commit("ok")
        self.assertEqual(self.refusals(), [])

    def test_a_nested_ignore_file_of_the_base_counts(self) -> None:
        self.write("docs/.gitignore", "/drafts/\n")
        self.commit("rules")
        self.git("branch", "-f", "base")
        self.write("docs/drafts/plan.md", "notes\n")
        self.git("add", "-A", "-f")
        self.git("commit", "-q", "-m", "forced")
        self.assertEqual([r.split()[:2] for r in self.refusals()], [["place", "docs/drafts/plan.md:"]])

    def test_this_machines_own_excludes_do_not_count(self) -> None:
        # only the base's .gitignore files decide: a global or local exclude file of the machine running the check
        # (a contributor's, or the CI runner's) neither refuses nor allows a path
        machine = tempfile.TemporaryDirectory()
        self.addCleanup(machine.cleanup)
        excludes = Path(machine.name, "excludes")
        excludes.write_text("docs/\n", encoding="utf-8")
        config = Path(machine.name, "gitconfig")
        config.write_text(f"[core]\n\texcludesFile = {excludes.resolve().as_posix()}\n", encoding="utf-8")
        old = os.environ.get("GIT_CONFIG_GLOBAL")
        os.environ["GIT_CONFIG_GLOBAL"] = str(config.resolve())
        self.addCleanup(lambda: os.environ.pop("GIT_CONFIG_GLOBAL") if old is None
                        else os.environ.__setitem__("GIT_CONFIG_GLOBAL", old))
        self.write(".gitignore", "/HANDOFF-*.md\n")                # the base has rules, so they are read
        self.commit("rules")
        self.git("branch", "-f", "base")
        self.write("docs/notes.md", "x\n")
        self.git("add", "-A", "-f")
        self.git("commit", "-q", "-m", "notes")
        self.assertEqual(self.refusals(), [])

    @unittest.skipIf(os.name == "nt", "names Windows cannot create")
    def test_a_source_whose_name_holds_a_newline_is_still_a_source(self) -> None:
        # `.` stops at a newline without re.S, so `src/eboot/x<LF>y.c` skipped the header, note and gate checks
        self.write("src/eboot/x\ny.c", HEADER + NOTE + 'void FUN_00010000(void) { asm("addiu $sp,$sp,-16"); }\n')
        self.write("wip/a\nb.c", "int f(void) { return 0; }\n")
        self.commit("names")
        got = sorted(r.split()[0] for r in self.refusals())
        self.assertEqual(got, ["gate", "header"])

    def test_private_paths_secrets_and_dumps(self) -> None:
        self.write("docs/a.md", "see C:" + "\\Users\\someone\\game\n")   # split: this file is checked too
        self.write("docs/b.md", "token ghp_" + "a" * 30 + "\n")
        self.write("docs/c.md", "placeholders are fine: C:\\Users\\<you>\\x and /home/<user>/x\n")
        self.write("wip/x.txt", "".join(f"{0x10000 + 4 * i:08x}:  27bdfff0  addiu sp,sp,-16\n" for i in range(20)))
        self.commit("bad")
        got = self.refusals()
        self.assertEqual(sorted(r.split()[0] + " " + r.split()[1] for r in got),
                         ["dump wip/x.txt:", "private docs/a.md:", "private docs/b.md:"])

    def test_unusual_file_names_are_checked_like_any_other(self) -> None:
        leaked = "token ghp_" + "a" * 30 + "\n"
        self.write("docs/caf\u00e9.md", leaked)                                   # C-quoted by git without -z
        self.write("docs/big\u00e9.txt", ("y" * 99 + "\n") * 12000)   # over 1 MiB
        self.write("src/eboot/caf\u00e9.c", "int f(void) { return 0; }\n")       # no header
        self.write("docs/[ab].md", leaked)                                        # a glob as a name
        self.commit("names")
        got = sorted(r.split()[0] for r in self.refusals())
        self.assertEqual(got, ["header", "private", "private", "size"])
        for rel in ("docs/big\u00e9.txt", "src/eboot/caf\u00e9.c"):
            (self.repo / rel).unlink()
        self.write("docs/caf\u00e9.md", "a clean note\n")
        self.write("docs/[ab].md", "a clean note\n")
        self.commit("clean")
        self.assertEqual(self.refusals(), [])                                     # a clean file with such a name passes

    @unittest.skipIf(os.name == "nt", "names Windows cannot create")
    def test_names_with_quotes_pathspec_magic_or_bytes_that_are_not_utf8(self) -> None:
        leaked = "token ghp_" + "a" * 30 + "\n"
        self.write('docs/say "hi".md', leaked)                                    # C-quoted by git without -z
        self.write(":(exclude)*", leaked)                                         # pathspec magic as a name
        (self.repo / os.fsdecode(b"docs/raw\xff.md")).write_bytes(leaked.encode())   # not UTF-8
        self.commit("names")
        got = sorted(r.split()[0] for r in self.refusals())
        self.assertEqual(got, ["name", "private", "private"])
        (self.repo / os.fsdecode(b"docs/raw\xff.md")).unlink()
        self.write('docs/say "hi".md', "a clean note\n")
        self.write(":(exclude)*", "a clean note\n")
        self.commit("clean")
        self.assertEqual(self.refusals(), [])                                     # a clean file with such a name passes

    def test_symbols_are_append_only(self) -> None:
        self.write("symbols/EBOOT.BIN.txt", "a = 0x00010004;\n")
        self.commit("edit")
        self.assertEqual([r.split()[0] for r in self.refusals()], ["symbols"])

    def test_lines_that_look_like_diff_headers_or_hold_other_separators_are_checked(self) -> None:
        listing = [f"{0x10000 + 4 * i:08x}:  27bdfff0  addiu sp,sp,-16" for i in range(20)]
        self.write("docs/plus.txt", "".join(f"++ {line}\n" for line in listing))      # "+++ ..." in the diff
        self.write("docs/cr.txt", "".join(f"{line}\r" for line in listing))           # one line to git
        self.write("docs/ff.md", "page\x0ctoken ghp_" + "a" * 30 + "\n")              # after a form feed
        self.commit("hidden")
        got = sorted(r.split()[0] + " " + r.split()[1] for r in self.refusals())
        self.assertEqual(got, ["dump docs/cr.txt:", "dump docs/plus.txt:", "private docs/ff.md:"])

    def test_a_log_or_symbols_line_that_starts_with_two_dashes_is_append_only_too(self) -> None:
        self.git("checkout", "-q", "base")
        self.write("docs/MWCC-NOTES.md", "- 2026-10-01: a lesson\n-- a continuation\n---\n")
        self.write("symbols/EBOOT.BIN.txt", "a = 0x00010000;\n-- b = 0x00010004;\n")
        self.commit("log")
        self.git("checkout", "-q", "topic")
        self.git("merge", "-q", "base")
        self.write("docs/MWCC-NOTES.md", "- 2026-10-01: a lesson\n- 2026-11-01: appended\n")   # "---" lines deleted
        self.write("symbols/EBOOT.BIN.txt", "a = 0x00010000;\n-- b = 0x00099999;\n")
        self.commit("rewrite")
        self.assertEqual(sorted(r.split()[0] for r in self.refusals()), ["log", "symbols"])

    def test_append_only_files_cannot_be_deleted_renamed_or_replaced(self) -> None:
        self.git("checkout", "-q", "base")
        self.write("docs/MWCC-NOTES.md", "- 2026-10-01: a lesson\n")
        self.write("symbols/hstp_trans_main.prx.txt", "c = 0x00000010;\n")
        self.commit("log")
        self.git("checkout", "-q", "topic")
        self.git("merge", "-q", "base")
        self.git("mv", "symbols/EBOOT.BIN.txt", "symbols/EBOOT.txt")                 # a rename that edits a line
        self.write("symbols/EBOOT.txt", "a = 0x00099999;\n")
        (self.repo / "symbols/hstp_trans_main.prx.txt").unlink()                     # a deletion
        (self.repo / "docs/MWCC-NOTES.md").unlink()                                  # the log, replaced by a link
        (self.repo / "docs/MWCC-NOTES.md").symlink_to("../README.md")
        self.commit("rewrite")
        got = sorted(r.split()[0] + " " + r.split()[1] for r in self.refusals())
        self.assertEqual(got, ["log docs/MWCC-NOTES.md:", "symbols symbols/EBOOT.BIN.txt:",
                               "symbols symbols/hstp_trans_main.prx.txt:"])
        self.git("checkout", "-q", "base", "--", "symbols", "docs")
        self.git("rm", "-q", "--cached", "symbols/EBOOT.txt")
        (self.repo / "symbols/EBOOT.txt").unlink()
        self.write("symbols/new_module.prx.txt", "d = 0x00000020;\n")                # a new map is an append
        (self.repo / "src/eboot/FUN_00010000.c").unlink()                            # other deletions are fine
        self.commit("restore")
        self.assertEqual(self.refusals(), [])

    def test_appended_symbol_lines_must_keep_the_map_loadable(self) -> None:
        # every tool that loads symbols/<module>.txt (hstmatch.load_symbols) refuses the whole map over one bad line,
        # so an appended line that is malformed, binds a name a second time to another address, or binds an
        # address name (FUN_/DAT_...) to an address other than its own breaks every match of the module
        for line in ("b = 0x0001001;;\n", "b 0x00010010\n", "a = 0x00010004;   # a second address\n",
                     "FUN_00010010 = 0x00010020;\n"):
            with self.subTest(line=line):
                self.git("checkout", "-q", "-B", "topic", "base")
                self.write("symbols/EBOOT.BIN.txt", "a = 0x00010000;\n" + line)
                self.commit("append")
                self.assertEqual([r.split()[0] for r in self.refusals()], ["symbols"])
        self.git("checkout", "-q", "-B", "topic", "base")
        self.write("symbols/EBOOT.BIN.txt", "a = 0x00010000;\na = 0x00010000;   # repeated, same address\n"
                                            "DAT_00010020 = 0x00010020;\n# a comment\n\n")
        self.write("symbols/NEW.PRX.txt", "c = 0x0;\n")
        self.commit("append")
        self.assertEqual(self.refusals(), [])

    def test_header_values_that_reach_a_shell_are_refused(self) -> None:
        """A header hstmatch.py refuses (its values reach the maintainer's WSL command line or a build path) fails the
        check in src/ and in wip/, so CI does not pass a pull request that carries one; plain values still pass."""
        body = "int FUN_00010000(void) { return 0; }\n"
        bad = {"wip/lang_00010000.c": 'lang="c99; touch /tmp/x; true"',
               "wip/extra_00010000.c": 'lang=c99 extra="-O2; touch /tmp/x; true"',
               "wip/subst_00010000.c": 'lang=c99 extra="-O2 $(touch${IFS}/tmp/x)"',
               "src/eboot/lang_00010000.c": 'lang="c++ `touch /tmp/x`"'}
        for rel, keys in bad.items():
            self.write(rel, HEADER.replace("lang=c99", keys) + (NOTE if rel.startswith("src/") else "") + body)
        self.write("wip/escape_00010000.c", HEADER.replace("module=EBOOT.BIN", "module=../../../tmp/out") + body)
        self.write("wip/plain_00010000.c", HEADER.replace("lang=c99", 'lang=c++ extra="-fno-common -O2"') + body)
        self.commit("headers")
        got = sorted(r.split()[0] + " " + r.split()[1] for r in self.refusals())
        self.assertEqual(got, sorted(f"header {rel}:" for rel in [*bad, "wip/escape_00010000.c"]))
        self.assertFalse([r for r in self.refusals() if str(self.repo) in r])    # repository-relative messages only

    def test_header_note_and_gate(self) -> None:
        self.write("src/eboot/no_header.c", "int f(void) { return 0; }\n")
        self.write("src/eboot/no_note.c", HEADER + "/* written somehow */\nint FUN_00010000(void) { return 0; }\n")
        self.write("src/eboot/asm.c", HEADER + NOTE + 'void FUN_00010000(void) { asm("addiu $sp,$sp,-16"); }\n')
        self.commit("bad")
        got = sorted(r.split()[0] + " " + r.split()[1] for r in self.refusals())
        self.assertEqual(got, ["gate src/eboot/asm.c:", "header src/eboot/no_header.c:", "header src/eboot/no_note.c:"])

    def test_a_source_the_pull_request_adds_reaches_fields_through_typed_members(self) -> None:
        cast = HEADER + NOTE + "int FUN_00010000(char *p) { return *(int *)(p + 0x14); }\n"
        typed = HEADER + NOTE + "struct S { char pad[0x14]; int n; };\nint FUN_00010000(struct S *p) { return p->n; }\n"
        self.git("checkout", "-q", "base")
        self.write("src/eboot/old.c", cast.replace("return", "return *(int *)(p + 8) +"))   # accepted before
        self.commit("older source")
        self.git("checkout", "-q", "topic")
        self.git("merge", "-q", "base")
        self.write("src/eboot/typed.c", typed)
        self.write("src/eboot/old.c", cast)                # an older source partly retyped: one cast left
        self.write("wip/near_00010000.c", cast)            # a near miss is not a match
        self.commit("ok")
        self.assertEqual(self.refusals(), [])
        self.write("src/eboot/cast.c", cast)
        self.commit("new source with a fixed-offset cast")
        got = self.refusals()
        self.assertEqual([r.split()[0] + " " + r.split()[1] for r in got], ["offset-cast src/eboot/cast.c:"])
        self.assertIn("(int *)(p + 0x14)", got[0])

    def test_a_note_says_who_wrote_the_source_and_names_only_files_of_the_tree(self) -> None:
        new = lambda note: HEADER + f"/* {note}; exact match verified. */\nint FUN_00010000(void) {{ return 0; }}\n"
        self.write("src/eboot/agent.c", new("Reconstruction by an AI agent from the disassembly"))
        self.write("src/eboot/port.c", new("Reconstruction by an AI agent: port of FUN_00010000.c"))
        self.commit("agent\n\nAssisted-by: Tool (model)")
        self.write("src/eboot/person.c", GOOD)
        self.commit("a person's own work")
        self.write("src/eboot/applied.c", GOOD)
        self.commit("a contributor's source, applied by an agent\n\nContributed-by: A Person\nAssisted-by: Tool (model)")
        self.write("src/eboot/FUN_00010000.c", GOOD + "\n")          # an older source: changed, not added
        self.commit("touch\n\nAssisted-by: Tool (model)")
        self.assertEqual(self.refusals(), [])
        self.write("src/eboot/claim.c", GOOD)
        self.write("src/eboot/gone.c", new("Reconstruction by an AI agent, from wip/gone_00010000.c"))
        self.commit("wrong\n\nAssisted-by: Tool (model)")
        got = self.refusals()
        self.assertEqual([r.split()[0] + " " + r.split()[1] for r in got],
                         ["note src/eboot/claim.c:", "note src/eboot/gone.c:"])
        self.assertIn("Assisted-by", got[0])
        self.assertIn("wip/gone_00010000.c", got[1])

    def test_a_steering_trick_needs_its_marker(self) -> None:
        idiom = " MATCH-PENDING matching idiom: volatile limit. */\n"
        body = "".join(f"int v{i};\n" for i in range(20)) + "extern volatile int limit;\nint f(void) { return limit; }\n"
        note = "/* Hand-written reconstruction{}; exact match verified."
        self.write("src/eboot/original_00010000.c", HEADER + note.format("") + idiom + body)
        self.write("src/eboot/copy_ok.c", HEADER + note.format(": port of original_00010000.c") + idiom + body)
        self.write("src/eboot/thread.c", HEADER + NOTE + "/* a\n   b */\nvolatile int run;   /* the threads read it */\n")
        self.write("src/eboot/asm.c", HEADER + NOTE + 'void f(void) { __asm__ volatile ("nop"); }\n/* volatile */\n')
        self.write("src/eboot/other.c", HEADER + note.format(": see original_00010000.c") + " */\nint other;\n")
        self.commit("ok")
        self.assertEqual([r for r in self.refusals() if r.startswith("marker")], [])
        self.write("src/eboot/plain.c", HEADER + NOTE + body)
        self.write("src/eboot/copy_bad.c", HEADER + note.format(": port of original_00010000.c") + " */\n"
                   + body.replace("volatile ", ""))
        self.commit("bad")
        got = [r for r in self.refusals() if r.startswith("marker")]
        self.assertEqual([r.split()[1] for r in got], ["src/eboot/copy_bad.c:", "src/eboot/plain.c:"])
        self.assertIn("src/eboot/original_00010000.c", got[0])

    def test_the_sdk_units_are_the_bases_not_the_pull_requests(self) -> None:
        units = lambda *ranges: ('{"modules": {"EBOOT.BIN": [' + ", ".join(
            f'{{"start": "0x{lo:08x}", "end": "0x{hi:08x}"}}' for lo, hi in ranges) + "]}}\n")
        self.git("checkout", "-q", "base")
        self.write("data/sdk-gcc4-units.json", units((0x4000, 0x5000)))
        self.commit("units")
        self.git("checkout", "-q", "topic")
        self.git("merge", "-q", "base")
        gcc = lambda addr: GOOD.replace("lang=c99", "cc=gcc404x-O2").replace("00010000", f"{addr:08x}") \
            .replace("0x00010008", f"0x{addr + 8:08x}")
        self.write("src/eboot/FUN_00004100.c", gcc(0x4100))                          # inside the base's units
        self.write("src/eboot/FUN_00010010.c", gcc(0x10010))                         # outside them ...
        self.write("data/sdk-gcc4-units.json", units((0x4000, 0x5000), (0x10010, 0x10018)))   # ... widened here
        self.commit("widen")
        got = [r.split()[0] + " " + r.split()[1] for r in self.refusals()]
        self.assertEqual(got, ["gate src/eboot/FUN_00010010.c:"])

    @unittest.skipUnless(hasattr(P.hstgate, "included_findings"), "this hstgate does not check included headers")
    def test_the_headers_a_source_includes_are_gated_with_the_bases_sdk_units(self) -> None:
        # the gate's transitive header check must still run when prcheck supplies the base's SDK units
        include = lambda name: GOOD.replace(NOTE, NOTE + f'#include "{name}"\n')
        self.write("include/plain.h", "struct S { int a; };\n")
        self.write("include/emits.h", 'static void g(void) { asm("addiu $2,$2,1"); }\n')
        self.write("src/eboot/FUN_00010000.c", include("plain.h"))
        self.commit("ordinary header")
        self.assertEqual(self.refusals(), [])
        self.write("src/eboot/FUN_00010000.c", include("emits.h"))
        self.commit("header that emits instructions")
        got = [r.split()[0] + " " + r.split()[1] for r in self.refusals()]
        self.assertEqual(got, ["gate src/eboot/FUN_00010000.c:"])

    def test_note_rules_agree_with_published_sources(self) -> None:
        body = "int FUN_00010000(void) { return 0; }\n"
        # a docs/DATA-TABLES.md pointer between the header and the note, as 44 published sources carry
        self.write("src/eboot/annotated.c", HEADER + "/* Table reader; see docs/DATA-TABLES.md */\n" + NOTE + body)
        # a near miss needs the header only, with trailing comments (CONTRIBUTING.md, "Near misses"), as harvests write
        self.write("wip/near_00010000.c", HEADER + body + "// near miss from lane x (unreviewed)\n")
        self.commit("ok")
        self.assertEqual(self.refusals(), [])
        self.write("wip/twice_00010000.c", HEADER + HEADER + body)
        self.write("src/eboot/twice.c", HEADER + NOTE + HEADER + body)
        self.write("src/eboot/late_note.c", HEADER + "/* a */\n/* b */\n/* c */\n" + NOTE + body)   # too far down
        self.commit("bad")
        got = sorted(r.split()[0] + " " + r.split()[1] for r in self.refusals())
        self.assertEqual(got, ["header src/eboot/late_note.c:", "header src/eboot/twice.c:",
                               "header wip/twice_00010000.c:"])

    def test_the_compiler_log_is_judged_by_what_is_appended(self) -> None:
        big = "".join(f"- 2026-10-{i % 28 + 1:02d} 0x{i:08x}: a lesson that is long enough to count {'x' * 60}\n"
                      for i in range(12000))                            # over 1 MiB, like the real log
        self.git("checkout", "-q", "base")                                # the big log is already on the base
        self.write("docs/MWCC-NOTES.md", big)
        self.commit("log")
        self.git("checkout", "-q", "topic")
        self.git("merge", "-q", "base")
        self.write("docs/MWCC-NOTES.md", big + "- 2026-11-01 0x00010000: one new lesson\n")
        self.commit("append")
        self.assertEqual(self.refusals(), [])                             # a one-line append to a big log is fine
        self.write("docs/MWCC-NOTES.md", big.replace("0x00000005", "0x00000006", 1) + "- one new lesson\n")
        self.commit("edit")
        self.assertEqual([r.split()[0] for r in self.refusals()], ["log"])
        self.write("docs/README.md", big)
        self.commit("big doc")
        self.assertIn("size", [r.split()[0] for r in self.refusals()])   # other files keep the whole-file limit


    def test_a_local_path_in_the_compiler_log_may_be_redacted(self) -> None:
        log = ("- 2026-10-01 0x00010000: a lesson\n"
               "- 2026-10-02: measure only from `C:/work/tree/project/try/gen-aN/` from now on\n")
        self.git("checkout", "-q", "base")
        self.write("docs/MWCC-NOTES.md", log)
        self.commit("log with a local path")
        self.git("checkout", "-q", "topic")
        self.git("merge", "-q", "base")
        self.write("docs/MWCC-NOTES.md", log.replace("C:/work/tree", "<private tree>") + "- 2026-11-02: appended\n")
        self.commit("redact and append")
        self.assertEqual(self.refusals(), [])                           # a redaction is the one allowed change
        self.write("docs/MWCC-NOTES.md", log.replace("C:/work/tree/project/try", "<private tree>/x"))
        self.commit("redact and rewrite")
        self.assertEqual([r.split()[0] for r in self.refusals()], ["log"])  # the rest of the line must stay

    def test_a_redaction_replaces_only_local_path_roots(self) -> None:
        R = P.is_redaction
        self.assertTrue(R(r"image `C:\work\tree\a\b.elf` here", r"image `<private tree>\a\b.elf` here"))
        self.assertTrue(R("from `/mnt/c/work/x/try/` and `/home/user/y`", "from `<private tree>/try/` and `<private tree>/y`"))
        self.assertFalse(R("from `C:/work/x/try/`", "from `<private tree>/try/` (edited)"))
        self.assertFalse(R("value 0x10 here", "value <private tree> here"))              # nothing local was there
        self.assertFalse(R("a `C:/work/x` and `C:/work/y`", "a `<private tree>` and `C:/work/y`"))  # a path is left
        self.assertFalse(R("a lesson", "a different lesson"))
        self.assertEqual(P.unredacted(["a C:/work/x b", "c"], ["a <private tree> b"]), ["c"])

    def test_a_contribution_never_records_a_figure_correction(self) -> None:
        # data/figure-corrections.json is the one way a published figure goes down (tools/hstrelease.py step 3); only
        # the maintainer appends an entry, so a pull request cannot lower a figure for itself
        def record(*prs: int) -> str:
            return json.dumps({"schema": "hst-decomp.figure-corrections.v1", "corrections": [
                {"pr": pr, "repository": "public", "reason": "measurement corrected", "approved_by": "the maintainer",
                 "approved_on": "2000-01-02", "figures": [{"file": "docs/milestones.json",
                                                            "figure": f"m{pr}.progress", "old": 2.0, "new": 1.0}]}
                for pr in prs]}, indent=1)

        self.assertEqual(P.CORRECTIONS, "data/figure-corrections.json")
        self.write(P.CORRECTIONS, record())                       # added with no entry, as by the guard's own PR
        self.commit("empty record")
        self.assertEqual(self.refusals(), [])
        self.write(P.CORRECTIONS, record(7))                      # an entry added in the same pull request
        self.commit("entry")
        self.assertEqual([r.split()[0] for r in self.refusals()], ["figures"])
        self.git("checkout", "-q", "base")                        # the maintainer recorded #7 on the base
        self.write(P.CORRECTIONS, record(7))
        self.commit("maintainer's correction")
        self.git("checkout", "-q", "-B", "topic", "base")
        self.write(P.CORRECTIONS, json.dumps(json.loads(record(7))))      # reformatted, same entries
        self.commit("reformat")
        self.assertEqual(self.refusals(), [])
        for name, text in (("appended", record(7, 8)), ("removed", record()),
                           ("edited", record(7).replace("the maintainer", "someone")),
                           ("unreadable", "{"), ("duplicate key", record(7).replace('"pr": 7', '"pr": 7, "pr": 7'))):
            with self.subTest(name):
                self.git("checkout", "-q", "-B", "topic", "base")
                self.write(P.CORRECTIONS, text)
                self.commit(name)
                refused = self.refusals()
                self.assertEqual([r.split()[0] for r in refused], ["figures"], refused)
        self.git("checkout", "-q", "-B", "topic", "base")
        self.git("rm", "-q", P.CORRECTIONS)
        self.commit("delete")
        self.assertEqual([r.split()[0] for r in self.refusals()], ["figures"])

    def test_figures_git_cannot_read_are_refused_not_taken_as_missing(self) -> None:
        import test_hstrelease as T
        self.git("checkout", "-q", "-B", "topic", "base")
        self.write(T.MS, json.dumps(T.milestones(23.0)))
        self.commit("figures")
        self.assertRegex(P.figure_drops(self.repo, "1" * 40, {T.MS})[0], "the figures cannot be compared: cannot read")
        with mock.patch.object(P, "git", return_value="1" * 40):            # a merge base that is not here
            self.assertRegex(P.correction_change(self.repo, "base", b"[]"), "corrections cannot be compared: cannot read")

    def test_a_contribution_never_lowers_a_published_figure(self) -> None:
        # the never-lower guard of tools/hstrelease.py step 3, for a pull request merged on GitHub: a branch that
        # changes a figure file is compared with the base branch as it is now (what the merge would replace), and a
        # contribution never records a correction, so every drop is refused
        import test_hstrelease as T
        self.git("checkout", "-q", "base")
        for rel, text in T.published().items():
            self.write(rel, text)
        self.commit("published figures")
        self.git("checkout", "-q", "-B", "topic", "base")
        self.write(T.MS, json.dumps(T.milestones(21.5)))
        self.commit("lower")
        refused = self.refusals()
        self.assertEqual([r.split()[0] for r in refused], ["figures"], refused)
        self.assertIn(f"{T.MS} psp-rebuild.progress: 22.1 published, now 21.5", refused[0])
        for name, change in (("raised", lambda: self.write(T.MS, json.dumps(T.milestones(23.0)))),
                             ("deleted", lambda: self.git("rm", "-q", T.OBJ)),
                             ("unreadable", lambda: self.write(T.MS, "{"))):
            with self.subTest(name):
                self.git("checkout", "-q", "-B", "topic", "base")
                change()
                self.commit(name)
                kinds = [r.split()[0] for r in self.refusals()]
                self.assertEqual(kinds, [] if name == "raised" else ["figures"])
        # a branch that records its own correction is refused for the record and for the drop it would cover
        self.git("checkout", "-q", "-B", "topic", "base")
        self.write(T.MS, json.dumps(T.milestones(21.5)))
        self.write(P.CORRECTIONS, T.corrections(T.entry(T.CorrectionTests.ALL_CODE)))
        self.commit("lower with a correction")
        refused = self.refusals()
        self.assertEqual([r.split()[0] for r in refused], ["figures", "figures"], refused)
        self.assertIn(f"{T.MS} psp-rebuild.progress: 22.1 published, now 21.5", refused[0])
        # the base rose after the branch started: the merge would replace the base's figures with the branch's
        start = self.repo_head("base")
        self.git("checkout", "-q", "base")
        self.write(T.MS, json.dumps(T.milestones(25.0)))
        self.commit("published higher")
        self.git("checkout", "-q", "-B", "topic", start)
        self.write(T.MS, json.dumps(T.milestones(24.0)))
        self.commit("between")
        refused = self.refusals()
        self.assertEqual([r.split()[0] for r in refused], ["figures"], refused)
        self.assertIn(f"{T.MS} psp-rebuild.progress: 25 published, now 24", refused[0])
        # a branch that changes no figure file keeps the base's figures, however old its start
        self.git("checkout", "-q", "-B", "topic", start)
        self.write("docs/notes.md", "notes\n")
        self.commit("docs")
        self.assertEqual(self.refusals(), [])
        # the base has since published a correction: a branch started before it, without the record, that raises a
        # figure is judged with the base's record, not refused for a removed one
        self.git("checkout", "-q", "base")
        self.write(P.CORRECTIONS, T.corrections(T.entry(T.CorrectionTests.ALL_CODE)))
        self.commit("published correction")
        self.git("checkout", "-q", "-B", "topic", start)
        self.write(T.MS, json.dumps(T.milestones(26.0)))
        self.commit("raised from an old start")
        self.assertEqual(self.refusals(), [])

    def repo_head(self, rev: str) -> str:
        return subprocess.run(["git", "rev-parse", rev], cwd=self.repo, check=True, capture_output=True,
                              text=True).stdout.strip()



WORKFLOW = Path(__file__).resolve().parent.parent / ".github" / "workflows" / "contribution-checks.yml"


def step_script(name: str) -> str:
    """The `run: |` block of the contribution-checks step called `name`."""
    lines = WORKFLOW.read_text(encoding="utf-8").splitlines()
    start = lines.index(f"      - name: {name}")
    out, inside = [], False
    for line in lines[start + 1:]:
        if line.startswith("      - name:"):
            break
        if inside:
            if line.strip() and not line.startswith(" " * 10):
                break
            out.append(line[10:])
        elif line.strip() == "run: |":
            inside = True
    return "\n".join(out) + "\n"


class WorkflowTests(unittest.TestCase):
    """The workflow that runs this check (.github/workflows/contribution-checks.yml)."""

    @unittest.skipIf(os.name == "nt", "the step runs in bash on Linux")
    def test_the_base_branchs_tools_check_out_without_credentials(self) -> None:
        # the checkout step fetches every branch (fetch-depth: 0) and then drops its credentials
        # (persist-credentials: false), so on a private repository a second fetch cannot authenticate; here the
        # origin is unreachable, as it is to that second fetch
        script = step_script("Check out the base branch's tools")
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            env = dict(os.environ, GIT_CONFIG_GLOBAL=os.devnull, GIT_CONFIG_NOSYSTEM="1", GIT_TERMINAL_PROMPT="0")
            run = lambda *a, **k: subprocess.run(a, check=True, capture_output=True, env=env, **k)  # noqa: E731
            run("git", "init", "-q", "-b", "full", str(root / "origin"))
            (root / "origin" / "tools").mkdir()
            (root / "origin" / "tools" / "hstprcheck.py").write_text("# the base's checker\n", encoding="utf-8")
            run("git", "-C", str(root / "origin"), "add", "-A")
            run("git", "-C", str(root / "origin"), "-c", "user.name=t", "-c", "user.email=t@example.invalid",
                "commit", "-q", "-m", "base")
            # as actions/checkout does it: a new repository that fetches every branch into origin/*, no local branch
            run("git", "init", "-q", "-b", "pull", str(root / "pr"))
            run("git", "-C", str(root / "pr"), "remote", "add", "origin", str(root / "origin"))
            run("git", "-C", str(root / "pr"), "fetch", "-q", "--no-tags", "origin", "+refs/heads/*:refs/remotes/origin/*")
            run("git", "-C", str(root / "pr"), "remote", "set-url", "origin", str(root / "unreachable"))
            r = subprocess.run(["bash", "-e", "-c", script], cwd=root / "pr", capture_output=True, text=True,
                               env=dict(env, BASE_REF="full", RUNNER_TEMP=str(root / "runner")))
            self.assertEqual(r.returncode, 0, r.stderr)
            self.assertTrue((root / "runner" / "base" / "tools" / "hstprcheck.py").is_file())


if __name__ == "__main__":
    unittest.main()
