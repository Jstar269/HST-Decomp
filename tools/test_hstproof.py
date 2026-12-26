#!/usr/bin/env python3
"""Synthetic tests for the accepted ledger and proof verifier (hstproof.py)."""
from __future__ import annotations

import json
import os
import shutil
import struct
import subprocess
import tempfile
import time
import unittest
from pathlib import Path
from unittest.mock import patch

import sys
sys.path.insert(0, str(Path(__file__).resolve().parent))
import hstproof as P


class PrimitiveTests(unittest.TestCase):
    def test_canon_and_digest(self) -> None:
        obj = {"b": 2, "a": 1}
        self.assertEqual(P.canon(obj), b'{"a":1,"b":2}')
        self.assertEqual(P.digest(obj), P.sha256(b'{"a":1,"b":2}'))

    def test_hx_and_unhx(self) -> None:
        self.assertEqual(P.hx(0x1234abcd), "0x1234abcd")
        self.assertEqual(P.unhx("0x1234abcd"), 0x1234abcd)
        with self.assertRaises(P.ProofError) as cm:
            P.unhx("1234abcd")
        self.assertEqual(cm.exception.code, "ledger")
        with self.assertRaises(P.ProofError):
            P.unhx("0x123")

    def test_link_targets_are_recorded_inside_their_configured_root(self) -> None:
        roots = {"pspdev_bin": "/mnt/c/somewhere/pspdev/bin", "gcc4_home": "/home/user/lbp-gcc4", "HOME": "/home/user"}
        self.assertEqual(P.link_target("/mnt/c/somewhere/pspdev/bin/psp-as", roots), "<pspdev_bin>/psp-as")
        self.assertEqual(P.link_target("/home/user/lbp-gcc4/sony-as", roots), "<gcc4_home>/sony-as")   # the deepest root
        self.assertEqual(P.link_target("/home/user/other/x", roots), "<HOME>/other/x")
        self.assertEqual(P.link_target("/usr/bin/ar", roots), "/usr/bin/ar")
        self.assertEqual(P.link_target("/mnt/c/somewhere/pspdev/binx", roots), "/mnt/c/somewhere/pspdev/binx")
        self.assertEqual(P.link_target("../lib/x", {}), "../lib/x")

    def test_to_wsl(self) -> None:
        p = Path("C:/Users/test/file.c")
        with patch.object(Path, "resolve", return_value=p):
            self.assertEqual(P.to_wsl(p), "/mnt/c/Users/test/file.c")

        p_invalid = Path("/relative/path")
        with patch.object(Path, "resolve", return_value=p_invalid):
            with self.assertRaises(P.ProofError) as cm:
                P.to_wsl(p_invalid)
            self.assertEqual(cm.exception.code, "path")


class RangeTests(unittest.TestCase):
    def test_merge(self) -> None:
        self.assertEqual(P.merge([(8, 12), (0, 4), (4, 8)]), [(0, 12)])
        self.assertEqual(P.merge([(0, 5), (10, 15), (5, 10)]), [(0, 15)])
        self.assertEqual(P.merge([(0, 5), (10, 15)]), [(0, 5), (10, 15)])

    def test_subtract(self) -> None:
        self.assertEqual(P.subtract([(0, 100)], [(10, 20), (30, 40)]), [(0, 10), (20, 30), (40, 100)])
        self.assertEqual(P.subtract([(0, 100)], [(0, 100)]), [])
        self.assertEqual(P.subtract([(0, 50)], [(60, 100)]), [(0, 50)])

    def test_length_and_intersect(self) -> None:
        self.assertEqual(P.length([(0, 10), (5, 15)]), 15)
        self.assertEqual(P.intersect_length([(0, 10)], [(5, 20)]), 5)
        self.assertEqual(P.intersect_length([(0, 10)], [(10, 20)]), 0)


def make_synthetic_elf(
    sections: list[tuple[str, int, int, int, bytes]] = None,
    symbols: list[tuple[str, int, int, int, int]] = None,
    relocs: list[tuple[int, int, int]] = None,
) -> bytes:
    """Build a minimal valid ELF32 LE bytes buffer with custom sections, symbol table, and relocations."""
    sections = sections or []
    symbols = symbols or []
    relocs = relocs or []

    # Prepare string tables
    shstrtab = b"\0"
    shstr_map = {}
    for name, _, _, _, _ in sections:
        if name not in shstr_map:
            shstr_map[name] = len(shstrtab)
            shstrtab += name.encode("latin-1") + b"\0"
    shstr_map[".shstrtab"] = len(shstrtab)
    shstrtab += b".shstrtab\0"

    strtab = b"\0"
    str_map = {}
    if symbols:
        for name, _, _, _, _ in symbols:
            if name not in str_map:
                str_map[name] = len(strtab)
                strtab += name.encode("latin-1") + b"\0"
        shstr_map[".strtab"] = len(shstrtab)
        shstrtab += b".strtab\0"
        shstr_map[".symtab"] = len(shstrtab)
        shstrtab += b".symtab\0"

    if relocs:
        shstr_map[".rel.text"] = len(shstrtab)
        shstrtab += b".rel.text\0"

    # Layout offsets
    header_size = 52
    data_offset = header_size

    section_data_blocks = []

    # User sections
    user_sec_headers = []
    for name, stype, flags, addr, sdata in sections:
        offset = data_offset
        size = len(sdata)
        section_data_blocks.append(sdata)
        data_offset += size
        user_sec_headers.append((shstr_map[name], stype, flags, addr, offset, size, 0, 0, 4, 0))

    # .shstrtab section
    shstrtab_offset = data_offset
    section_data_blocks.append(shstrtab)
    data_offset += len(shstrtab)

    # .strtab & .symtab section
    strtab_idx, symtab_idx, rel_idx = 0, 0, 0
    symtab_offset, strtab_offset, rel_offset = 0, 0, 0
    symtab_size, strtab_size, rel_size = 0, 0, 0

    if symbols:
        strtab_offset = data_offset
        section_data_blocks.append(strtab)
        data_offset += len(strtab)
        strtab_size = len(strtab)

        symtab_data = bytearray()
        for name, val, sz, info, shndx in symbols:
            st_name = str_map[name]
            symtab_data += struct.pack("<IIIBBH", st_name, val, sz, info, 0, shndx)
        symtab_offset = data_offset
        section_data_blocks.append(bytes(symtab_data))
        data_offset += len(symtab_data)
        symtab_size = len(symtab_data)

    if relocs:
        rel_data = bytearray()
        for off, rtype, rsym in relocs:
            info = (rsym << 8) | (rtype & 0xFF)
            rel_data += struct.pack("<II", off, info)
        rel_offset = data_offset
        section_data_blocks.append(bytes(rel_data))
        data_offset += len(rel_data)
        rel_size = len(rel_data)

    shoff = data_offset
    num_sections = 1 + len(sections) + 1  # NULL + user sections + .shstrtab
    shstrndx = len(sections) + 1

    if symbols:
        strtab_idx = num_sections
        symtab_idx = num_sections + 1
        num_sections += 2
    if relocs:
        rel_idx = num_sections
        num_sections += 1

    # Build section header table
    all_shdrs = [struct.pack("<10I", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)]  # Section 0
    for sh in user_sec_headers:
        all_shdrs.append(struct.pack("<10I", *sh))
    # .shstrtab header
    all_shdrs.append(struct.pack("<10I", shstr_map[".shstrtab"], P.SHT_PROGBITS, 0, 0, shstrtab_offset, len(shstrtab), 0, 0, 1, 0))

    if symbols:
        all_shdrs.append(struct.pack("<10I", shstr_map[".strtab"], P.SHT_PROGBITS, 0, 0, strtab_offset, strtab_size, 0, 0, 1, 0))
        # link field points to strtab_idx
        all_shdrs.append(struct.pack("<10I", shstr_map[".symtab"], P.SHT_SYMTAB, 0, 0, symtab_offset, symtab_size, strtab_idx, 0, 4, 16))

    if relocs:
        # info field points to target section index (assuming section 1 ".text")
        all_shdrs.append(struct.pack("<10I", shstr_map[".rel.text"], P.SHT_REL, 0, 0, rel_offset, rel_size, symtab_idx if symbols else 0, 1, 4, 8))

    # Build ELF header (e_shnum = num_sections, e_shstrndx = shstrndx)
    elf_header = struct.pack(
        "<16sHHIIIIIHHHHHH",
        b"\x7fELF\x01\x01\x01\x00" + b"\x00" * 8,  # e_ident (32-bit LE)
        2,  # e_type (ET_EXEC)
        8,  # e_machine (MIPS)
        1,  # e_version
        0x00010000,  # e_entry
        0,  # e_phoff
        shoff,  # e_shoff
        0,  # e_flags
        52,  # e_ehsize
        0, 0,  # e_phentsize, e_phnum
        40,  # e_shentsize
        num_sections,  # e_shnum
        shstrndx,  # e_shstrndx
    )

    return elf_header + b"".join(section_data_blocks) + b"".join(all_shdrs)


class ElfTests(unittest.TestCase):
    def test_non_elf_raises_proof_error(self) -> None:
        with self.assertRaises(P.ProofError) as cm:
            P.Elf(b"not an elf file header", "test_file")
        self.assertEqual(cm.exception.code, "elf")

    def test_synthetic_elf_parsing(self) -> None:
        text_data = b"\x00\x00\x00\x00\x08\x00\xe0\x03"
        raw = make_synthetic_elf(
            sections=[(".text", P.SHT_PROGBITS, P.SHF_ALLOC, 0x1000, text_data)],
            symbols=[("my_func", 0x1000, 8, 2, 1)],
            relocs=[(0, 4, 0)],
        )
        elf = P.Elf(raw, "synthetic_elf")
        sec = elf.section(".text")
        self.assertIsNotNone(sec)
        self.assertEqual(sec.name, ".text")
        self.assertEqual(sec.addr, 0x1000)
        self.assertEqual(elf.contents(sec), text_data)

        named_secs = elf.named(".text")
        self.assertEqual(len(named_secs), 1)

        placements = elf.placements(".text", 0x1000)
        self.assertEqual(len(placements), 1)
        self.assertEqual(placements[0][1], 0x1000)

        syms = elf.symbols()
        self.assertEqual(len(syms), 1)
        self.assertEqual(syms[0].name, "my_func")
        self.assertEqual(syms[0].value, 0x1000)

        rels = elf.relocations(sec)
        self.assertEqual(len(rels), 1)
        self.assertEqual((rels[0].offset, rels[0].type, rels[0].sym), (0, 4, 0))

    def test_rela_relocation_raises_error(self) -> None:
        # Manually change relocation section type to SHT_RELA (4)
        raw = make_synthetic_elf(
            sections=[(".text", P.SHT_PROGBITS, P.SHF_ALLOC, 0x1000, b"\x00" * 8)],
            relocs=[(0, 4, 0)],
        )
        # Find SHT_REL and mutate to SHT_RELA
        rela_raw = raw.replace(struct.pack("<I", P.SHT_REL), struct.pack("<I", P.SHT_RELA))
        elf = P.Elf(rela_raw, "rela_elf")
        sec = elf.section(".text")
        with self.assertRaises(P.ProofError) as cm:
            elf.relocations(sec)
        self.assertEqual(cm.exception.code, "relocation")


class MaskedDifferenceTests(unittest.TestCase):
    def test_masked_difference_exact_match(self) -> None:
        obj = bytes.fromhex("0000000c" "00000000")  # jal 0 ; nop
        linked = bytes.fromhex("74b0000c" "00000000")  # jal with target
        self.assertIsNone(P.masked_difference(obj, linked, [P.Reloc(0, 4, 1)]))

    def test_masked_difference_mismatch(self) -> None:
        obj = bytes.fromhex("0000000c" "00000000")
        bad = bytes.fromhex("74b00008" "00000000")
        self.assertEqual(P.masked_difference(obj, bad, [P.Reloc(0, 4, 1)]), 3)

    def test_masked_difference_unknown_reloc_type(self) -> None:
        obj = bytes.fromhex("0000000c" "00000000")
        linked = bytes.fromhex("74b0000c" "00000000")
        with self.assertRaises(P.ProofError) as cm:
            P.masked_difference(obj, linked, [P.Reloc(0, 99, 1)])
        self.assertEqual(cm.exception.code, "relocation")

    def test_masked_difference_misaligned_or_oob_reloc(self) -> None:
        obj = bytes.fromhex("0000000c" "00000000")
        linked = bytes.fromhex("74b0000c" "00000000")
        with self.assertRaises(P.ProofError):
            P.masked_difference(obj, linked, [P.Reloc(1, 4, 1)])  # unaligned
        with self.assertRaises(P.ProofError):
            P.masked_difference(obj, linked, [P.Reloc(8, 4, 1)])  # out of bounds


class ProofValidationTests(unittest.TestCase):
    def make_valid_proof(self, source="src/a.c", start="0x00000000", end="0x00000008") -> dict:
        base = {
            "schema": P.PROOF_SCHEMA,
            "module": "EBOOT.BIN",
            "start": start,
            "end": end,
            "symbol": "f",
            "source": source,
            "source_sha256": "a" * 64,
            "cc": "mwcc219",
            "lang": "c99",
            "deps": {"source_sha256": "a" * 64, "headers": [], "unresolved_includes": [], "symbols": []},
            "toolchain": "b" * 64,
            "target": "c" * 64,
            "compared": {},
            "object_sha256": "d" * 64,
            "status": "EXACT",
            "gate": {"result": "pass", "idioms": []},
            "run": "run1",
            "verified_utc": "2025-01-01T00:00:00Z",
        }
        base["deps_sha256"] = P.digest(base["deps"])
        base["proof_sha256"] = P.proof_digest(base)
        return base

    def test_valid_proof_passes(self) -> None:
        p1 = self.make_valid_proof("src/a.c", "0x00000000", "0x00000008")
        p2 = self.make_valid_proof("src/b.c", "0x00000008", "0x00000010")
        P.validate_proofs([p1, p2])

    def test_missing_keys_raises_error(self) -> None:
        p = self.make_valid_proof()
        del p["cc"]
        with self.assertRaises(P.ProofError) as cm:
            P.validate_proofs([p])
        self.assertEqual(cm.exception.code, "ledger")

    def test_non_exact_or_failed_gate_raises_error(self) -> None:
        p = self.make_valid_proof()
        p["status"] = "MISMATCH"
        p["proof_sha256"] = P.proof_digest(p)
        with self.assertRaises(P.ProofError):
            P.validate_proofs([p])

    def test_tampered_proof_sha256_raises_error(self) -> None:
        p = self.make_valid_proof()
        p["proof_sha256"] = "0" * 64
        with self.assertRaises(P.ProofError):
            P.validate_proofs([p])

    def test_out_of_order_or_overlapping_proofs_raise_error(self) -> None:
        p1 = self.make_valid_proof("src/a.c", "0x00000000", "0x00000008")
        p2 = self.make_valid_proof("src/b.c", "0x00000004", "0x0000000c")
        with self.assertRaises(P.ProofError):
            P.validate_proofs([p1, p2])


class LedgerAndJournalTests(unittest.TestCase):
    def test_read_journal_and_parse_ledger(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            j_event = {
                "schema": P.JOURNAL_SCHEMA,
                "seq": 1,
                "prev_sha256": None,
                "utc": "2025-01-01T00:00:00Z",
                "event": "seed",
                "ledger_body_sha256": P.sha256(b""),
                "ledger_count": 0,
                "ranges_sha256": P.digest([]),
                "bytes": {},
                "toolchain": "b" * 64,
                "target": "c" * 64,
            }
            j_line = P.canon(j_event)
            j_data = j_line + b"\n"

            header = {
                "schema": P.LEDGER_SCHEMA,
                "toolchain": "b" * 64,
                "target": "c" * 64,
                "count": 0,
                "bytes": {},
                "ranges_sha256": P.digest([]),
                "body_sha256": P.sha256(b""),
                "journal_seq": 1,
                "journal_sha256": P.sha256(j_line),
                "symbols_sha256": {},
            }
            l_data = P.canon(header) + b"\n"

            ledger = P.parse_ledger(l_data, j_data)
            self.assertEqual(ledger.header["count"], 0)
            self.assertEqual(len(ledger.journal), 1)

            P.check_binding(ledger, "b" * 64, "c" * 64)
            with self.assertRaises(P.ProofError) as cm:
                P.check_binding(ledger, "x" * 64, "c" * 64)
            self.assertEqual(cm.exception.code, "binding")

    def test_broken_journal_chain_raises_error(self) -> None:
        bad_j_event = {
            "schema": P.JOURNAL_SCHEMA,
            "seq": 2,  # Should be 1
            "prev_sha256": None,
            "utc": "2025-01-01T00:00:00Z",
            "event": "seed",
        }
        j_data = P.canon(bad_j_event) + b"\n"
        with self.assertRaises(P.ProofError) as cm:
            P.read_journal(data=j_data)
        self.assertEqual(cm.exception.code, "journal")


class DiffDescriptionTests(unittest.TestCase):
    def test_describe_target_diff(self) -> None:
        old_target = {"game": {"title": "A"}, "modules": [{"name": "EBOOT.BIN", "size": 100}]}
        new_target = {"game": {"title": "B"}, "modules": [{"name": "EBOOT.BIN", "size": 200}]}
        desc = P.describe_target_diff(old_target, new_target)
        self.assertIn("game release fields differ", desc)
        self.assertIn("EBOOT.BIN size differs", desc)

    def test_describe_toolchain_diff(self) -> None:
        old_tc = {"profiles": {"mwcc219": "a"}, "include": {"h1.h": "sha1"}}
        new_tc = {"profiles": {"mwcc219": "b"}, "include": {"h1.h": "sha2"}}
        desc = P.describe_toolchain_diff(old_tc, new_tc)
        self.assertIn("profiles: mwcc219", desc)
        self.assertIn("h1.h changed", desc)

    def test_a_lost_file_is_named_as_gone(self) -> None:
        def core(**files: str) -> dict:
            return {"programs": {"kit": {"files": files, "present": True, "sha256": P.digest(files)}}}
        self.assertEqual(P.describe_toolchain_diff(core(ld="1", cc1="2", nm="3"), core(ld="9", nm="3", ar="4")),
                         ["kit: ar (new), cc1 (gone), ld"])


def ordinary_wsl_user() -> bool:
    # Windows only: WSL itself finds the Windows wsl.exe on its PATH, but its files have no drive path
    if os.name != "nt" or shutil.which("wsl.exe") is None:
        return False
    return subprocess.run(["wsl.exe", "-e", "sh", "-c", "[ $(id -u) != 0 ]"], capture_output=True).returncode == 0


# replaces one program of the hash script by a fake first on its PATH; `$REAL` is the real one
FAKE_PROGRAM = """#!/bin/sh
REAL=$(command -v -p {name})
{body}
"""


class ToolchainHashing(unittest.TestCase):
    """wsl_groups and host_files: an absent entry is recorded, one that cannot be read stops the reading by name. Needs
    WSL (files of its own in /tmp)."""

    def need_wsl(self) -> None:
        if not ordinary_wsl_user():
            self.skipTest("needs WSL with an ordinary user (root reads every file)")

    def hash(self, prepare: str = "", spec: tuple = ("bin", "lib"), fake: tuple[str, str] | None = None) -> dict:
        self.need_wsl()
        with tempfile.TemporaryDirectory() as tmp:
            work = Path(tmp)
            t = P.run_wsl_script("mktemp -d /tmp/hsthash-test.XXXXXX", work, "folder").strip()
            self.addCleanup(subprocess.run, ["wsl.exe", "-e", "sh", "-c", f"cd {t} && chmod -R u+rwx . && rm -f fake/* */bin/* "
                                             f"*/lib/*; rmdir */bin */lib *; rmdir {t}"], capture_output=True, check=False)
            P.run_wsl_script(f"mkdir -p {t}/fake {t}/kit/bin {t}/kit/lib; cd {t}/kit; echo a > bin/ld; echo b > bin/as; "
                             f"echo c > lib/specs; ln -s ld bin/ar; {prepare}", work, "prepare")
            script = P.HASH_SCRIPT
            if fake:
                name, body = fake
                (work / name).write_text(FAKE_PROGRAM.format(name=name, body=body), encoding="utf-8", newline="\n")
                P.run_wsl_script(f"cp '{P.to_wsl(work / name)}' {t}/fake/ && chmod +x {t}/fake/{name}", work, "fake")
                script = f"PATH={t}/fake:$PATH\n" + script
            with patch.object(P, "HASH_SCRIPT", script):
                groups, self.env = P.wsl_groups([("kit", f"{t}/kit", list(spec))], {"HOME": "$HOME", "kits": t}, work)
            return groups["kit"]

    def assertStops(self, needle: str, prepare: str = "", spec: tuple = ("bin", "lib"), **kwargs) -> None:
        with self.assertRaises(P.ProofError) as cm:
            self.hash(prepare, spec, **kwargs)
        self.assertRegex(str(cm.exception), rf"(?s)cannot read .*{needle}")

    def test_an_empty_kit_folder_is_not_a_toolchain(self) -> None:
        core = json.loads((P.ROOT / "data" / "toolchain-manifest.json").read_text(encoding="utf-8"))["core"]
        cc1 = "lib/gcc-lib/psp/3.3.3+allegrex-2.2.2-psp-1.7.1/cc1"
        self.assertIn(cc1, core["programs"]["psp-gcc-1.7.1"]["files"])

        def live(files: dict, older=tuple(P.M.OLDER_MWCC_BUILDS.values())) -> dict:
            groups = json.loads(json.dumps(core["programs"]))
            groups["psp-gcc-1.7.1"]["files"] = files
            for build in older:         # a lock from before an older mwccpsp build was added does not list it
                groups["mwcc"]["files"].setdefault(f"builds/{build}/mwccpsp.exe", "0" * 64)
            with patch.object(P, "wsl_groups", return_value=(groups, [])), patch.object(P.M, "gcc4_home", return_value="/k"), \
                    patch.object(P.M, "native_dir", return_value="/k"), patch.object(P.M, "gcc_home", return_value="/k"), \
                    patch.object(P.M, "pspdev_bin", return_value="/k"), patch.object(P, "live_profiles", return_value={}):
                return P.live_toolchain()
        full = core["programs"]["psp-gcc-1.7.1"]["files"]
        self.assertEqual(live(full)["programs"]["psp-gcc-1.7.1"]["files"], full)
        for files in ({}, {k: v for k, v in full.items() if k != cc1}):
            with self.assertRaisesRegex(P.ProofError, "toolchain component psp-gcc-1.7.1 is missing"):
                live(files)
        core["programs"]["mwcc"]["files"].pop("builds/205/mwccpsp.exe", None)
        with self.assertRaisesRegex(P.ProofError, "toolchain component mwcc is missing"):
            live(full, older=())        # build 205 is part of the lock like build 219

    def test_every_file_and_link_is_hashed(self) -> None:
        kit = self.hash()
        self.assertEqual(kit["files"], {"bin/ld": P.sha256(b"a\n"), "bin/ar": P.sha256(b"a\n"), "bin/as": P.sha256(b"b\n"),
                                        "lib/specs": P.sha256(b"c\n")})
        self.assertEqual((kit["links"], kit["missing"], kit["present"]), ({"bin/ar": "ld"}, [], True))
        self.assertFalse([x for x in self.env if x.startswith("LC_ALL=")])      # the script adds nothing to it

    def test_a_link_into_a_configured_root_names_the_root(self) -> None:
        self.assertEqual(self.hash("ln -s $PWD/lib/specs bin/specs")["links"]["bin/specs"], "<kits>/kit/lib/specs")

    def test_an_absent_entry_or_group_is_recorded(self) -> None:
        self.assertEqual(self.hash(spec=("bin/ld", "psp/lib"))["missing"], ["psp/lib"])
        self.assertEqual(self.hash("cd ..; mv kit other")["present"], False)

    def test_an_unreadable_file_stops_the_reading(self) -> None:
        self.assertStops("bin/as.*Permission denied", "chmod 000 bin/as")

    def test_an_unreadable_directory_stops_the_reading(self) -> None:
        self.assertStops("lib.*Permission denied", "chmod 000 lib")

    def test_an_entry_that_cannot_be_looked_up_is_not_absent(self) -> None:
        self.assertStops("bin/ld.*Permission denied", "chmod 000 bin", ("bin/ld",))
        self.assertStops("kit.*Permission denied", "chmod 000 ..")

    def test_a_link_to_nothing_stops_the_reading(self) -> None:
        self.assertStops("bin/ar", "mv bin/ld bin/other")

    def test_a_first_find_that_fails_stops_the_reading(self) -> None:
        # it lists what it can, so the hashes of those files would agree with their own count
        body = 'case "$*" in *-print0*) "$REAL" "$@" -name "a*"; echo "find: lost the disk" >&2; exit 1 ;; esac\nexec "$REAL" "$@"'
        self.assertStops("kit/bin .*lost the disk", fake=("find", body))

    def test_a_missing_hash_stops_the_reading(self) -> None:
        # every program succeeds, one line is missing: only the count shows it
        self.assertStops("every file of .*kit/bin", fake=("sha256sum", '"$REAL" "$@" | sed 1d'))

    def test_the_script_leaves_nothing_in_tmp(self) -> None:
        self.need_wsl()
        count = "ls -d /tmp/hsthash.?????? 2>/dev/null | wc -l"
        with tempfile.TemporaryDirectory() as tmp:
            before = P.run_wsl_script(count, Path(tmp), "count")
            self.hash()
            self.assertStops("bin/as", "chmod 000 bin/as")
            self.assertEqual(P.run_wsl_script(count, Path(tmp), "count"), before)

    def test_a_cut_off_output_is_refused(self) -> None:
        whole = "F kit 00  ld\nR HOME /x\nE-BEGIN\nHOME=/x\nE-END\n"
        for out in (whole.replace("E-END\n", ""), "F kit 00  ld\n", "", "sh: something\n" + whole,
                    whole.replace("R HOME /x\n", "")):
            with self.subTest(out=out), patch.object(P, "run_wsl_script", return_value=out), \
                    self.assertRaises(P.ProofError) as cm:
                P.wsl_groups([("kit", "/kit", ["."])], {"HOME": "$HOME"}, Path())
            self.assertEqual(cm.exception.code, "toolchain-read")
        with patch.object(P, "run_wsl_script", return_value=whole):
            self.assertEqual(P.wsl_groups([("kit", "/kit", ["."])], {"HOME": "$HOME"}, Path())[0]["kit"]["files"], {"ld": "00"})

    def test_an_unreadable_file_on_the_host_stops_the_reading(self) -> None:
        def deny(real, name: str):
            def f(p, *a, **k):
                if Path(p).name == name:
                    raise PermissionError(13, "Permission denied", str(p))
                return real(p, *a, **k)
            return f

        with tempfile.TemporaryDirectory() as tmp:
            base = Path(tmp) / "include"
            (base / "hst").mkdir(parents=True)
            for n in ("a.h", "hst/b.h"):
                (base / n).write_bytes(b"x")
            self.assertEqual([p.name for p, _sha in P.host_files(base)], ["a.h", "b.h"])
            self.assertFalse(P.is_there(Path(tmp) / "none"))
            for owner, name, denied, call in ((Path, "read_bytes", "b.h", P.host_files), (os, "scandir", "hst", P.host_files),
                                              (os, "lstat", "include", P.is_there)):
                with self.subTest(call=name), patch.object(owner, name, deny(getattr(owner, name), denied)), \
                        self.assertRaises(P.ProofError) as cm:
                    call(base)
                self.assertRegex(str(cm.exception), f"cannot read .*{denied}: Permission denied")


class TimeLimitTests(unittest.TestCase):
    @unittest.skipUnless(os.name == "nt", "the promoter calls wsl.exe, and ends a call's children, only on Windows")
    def test_a_call_that_does_not_return_is_stopped_with_its_children(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            mark = Path(tmp) / "alive"
            child = f"import time\nwhile True:\n open({str(mark)!r}, 'a').write('x'); time.sleep(0.05)"
            parent = f"import subprocess, sys; subprocess.run([sys.executable, '-c', {child!r}])"
            with self.assertRaises(P.ProofError) as cm:
                P.run_limited([sys.executable, "-c", parent], "the call", 3)
            self.assertEqual(cm.exception.code, "wsl-timeout")
            self.assertRegex(str(cm.exception), "the call did not return within 3s; stopped, and not repeated")
            time.sleep(0.5)
            size = mark.stat().st_size
            self.assertGreater(size, 0)
            time.sleep(0.5)
            self.assertEqual(mark.stat().st_size, size)

    def test_a_reading_that_does_not_return_is_not_made_again(self) -> None:
        with patch.object(P, "live_toolchain", side_effect=P.ProofError("wsl-timeout", "x")) as live:
            with self.assertRaises(P.ProofError):
                P.read_toolchain(Path(), {})
        self.assertEqual(live.call_count, 1)


class SymbolAndClosureTests(unittest.TestCase):
    def test_symbol_parsing_and_resolution(self) -> None:
        symmap = {"my_sym": 0x00123456}
        self.assertEqual(P.resolve("my_sym", symmap), 0x00123456)
        self.assertEqual(P.resolve("FUN_00654321", symmap), 0x00654321)
        self.assertIsNone(P.resolve("unknown_sym", symmap))

    def test_include_closure(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "include").mkdir()
            (root / "include" / "helper.h").write_text("#define HELPER 1\n", encoding="utf-8")
            (root / "src").mkdir()
            src_file = root / "src" / "main.c"
            src_file.write_text('#include "helper.h"\n#include <missing.h>\nint x;\n', encoding="utf-8")

            res = P.include_closure(src_file, root)
            self.assertEqual(res["headers"], [["include/helper.h", P.file_sha256(root / "include" / "helper.h")]])
            self.assertEqual(res["unresolved_includes"], ["missing.h"])


if __name__ == "__main__":
    unittest.main()
