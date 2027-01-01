"""Offline i386 COFF tests. Set DSF_RELOC_LIVE=1 to add VC9/dsf-build checks."""

from __future__ import annotations

from contextlib import redirect_stdout
import base64
import io
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tarfile
import tempfile
import unittest
import zipfile
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import verify_relocs as vr


def dword(value):
    return struct.pack("<I", value & 0xFFFFFFFF)


def obj(sections, symbols):
    """Make actual COFF bytes with an auxiliary symbol and a long-name table."""
    data = bytearray(20 + 40 * len(sections))
    for i, (name, payload, relocs) in enumerate(sections):
        pos = len(data)
        data.extend(payload)
        reloc_pos = len(data)
        for off, sym, kind in relocs:
            data.extend(struct.pack("<IIH", off, sym + 2, kind))
        struct.pack_into(
            "<8sIIIIIIHHI",
            data,
            20 + 40 * i,
            name.encode(),
            0,
            0,
            len(payload),
            pos,
            reloc_pos,
            0,
            len(relocs),
            0,
            0,
        )
    struct.pack_into("<HHIIIHH", data, 0, 0x14C, len(sections), 0, len(data), len(symbols) + 2, 0, 0)
    data.extend(struct.pack("<8sIhHBB", b".text", 0, 1, 0, 3, 1) + bytes(18))
    strings = bytearray(4)
    for name, off, sec, typ, storage in symbols:
        label = name.encode()
        if len(label) > 8:
            pointer = dword(0) + dword(len(strings))
            strings.extend(label + b"\0")
            label = pointer
        data.extend(struct.pack("<8sIhHBB", label, off, sec, typ, storage, 0))
    strings[:4] = dword(len(strings))
    return vr.Coff(bytes(data + strings))


CODE, RDATA, DATA = 0x401000, 0x402000, 0x403000
FN = ("_caller", 0, 1, 32, 2)
DIR, REL = vr.DIR32, vr.REL32


def image(code, rdata=b""):
    pe = object.__new__(vr.Image)
    pe.raw = code.ljust(4096, b"\0") + rdata.ljust(4096, b"\0")
    pe.sections = {
        ".text": (CODE, 4096, 0, 4096),
        ".rdata": (RDATA, 4096, 4096, 4096),
        ".data": (DATA, 4096, 8192, 0),
        ".tls": (DATA + 4096, 128, 8192, 0),
    }
    pe.imports = {}
    pe.base = 0x400000
    pe.sha256 = "test"
    return pe


def unit(payload, relocs, symbols, extra=(), name="test.cpp", va=CODE):
    o = obj([(".text", payload, relocs), *extra], [FN, *symbols])
    return vr.Unit(name, o, {o.symbols[2]: (va, len(payload))})


def audit(pe, *units, index=None):
    return vr.Audit(pe, index or vr.Index()).run(units)


def capture(result, *units):
    import generate_dashboard as dashboard
    inputs = dict(pe_sha256=result.pe.sha256, input_digest=result.input_digest,
                  tu_sha256={u.path: "fixture" for u in units})
    records = {address: dict(orig_size=size, symbol=sym.name, file=u.path, exact=True,
                             compiled_size=size, byte_diffs=0, fuzzy_pct=100)
               for u in units for sym, (address, size) in u.functions.items()}
    return dashboard.compact_reloc(result.as_dict(), inputs, records)


def anchor(name, va=RDATA, kind="global"):
    index = vr.Index()
    index.add_record(dict(name=name, kind=kind, va=vr.hx(va), status="confirmed-static"))
    return index


class BatchTransport(unittest.TestCase):
    @staticmethod
    def response(entries):
        stream = io.BytesIO()
        with zipfile.ZipFile(stream, "w") as archive:
            for name, data in entries:
                archive.writestr(name, data)
        return stream.getvalue()

    def test_batch_keeps_duplicate_basenames_and_sibling_headers_separate(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            shared = root / "decomp/include/common.h"
            shared.parent.mkdir(parents=True)
            shared.write_bytes(b"shared")
            paths, entries = [], []
            for index in range(2):
                path = root / str(index) / "same.cpp"
                path.parent.mkdir()
                path.write_bytes(b"source" + bytes([index]))
                (path.parent / "local.hpp").write_bytes(bytes([index]))
                paths.append(path)
                stem = f"{index}/src_dir/same.cpp"
                entries.extend([(stem + ".obj", bytes([index])), (stem + ".cod", b"\xff\r\n")])
            reply = subprocess.CompletedProcess([], 0, self.response(entries))
            with (patch.object(vr.match, "REPO", root),
                  patch.object(vr.subprocess, "run", return_value=reply) as ssh):
                self.assertEqual(vr.compile_batch(paths, 8), [(b"\0", "\xff\r\n"), (b"\1", "\xff\r\n")])
            ssh.assert_called_once()
            job = json.loads(ssh.call_args.kwargs["input"])
            self.assertEqual(job["jobs"], 2)
            self.assertEqual(job["sources"], ["src_dir/same.cpp"] * 2)
            with tarfile.open(fileobj=io.BytesIO(base64.b64decode(job["tar"]))) as archive:
                self.assertEqual(archive.getnames().count("decomp/include/common.h"), 1)
                for index, path in enumerate(paths):
                    self.assertEqual(archive.extractfile(f"{index}/src_dir/same.cpp").read(), path.read_bytes())
                    self.assertEqual(archive.extractfile(f"{index}/src_dir/local.hpp").read(), bytes([index]))

    def test_batch_rejects_incomplete_reordered_empty_or_damaged_results(self):
        one = [("0/a.cpp.obj", b"object"), ("0/a.cpp.cod", b"listing")]
        for entries in (one[:1], one[::-1], one + [("1/a.cpp.obj", b"x")],
                        [one[0], ("0/a.cpp.cod", b"")], [("1/a.cpp.obj", b"x"), one[1]]):
            with self.subTest(entries=entries), self.assertRaises(ValueError):
                vr.unpack_units(self.response(entries), ["a.cpp"])
        with self.assertRaisesRegex(ValueError, "corrupt"):
            vr.unpack_units(self.response(one).replace(b"object", b"damage"), ["a.cpp"])

    def test_missing_unit_never_publishes_a_partial_capture(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td).resolve()
            paths = [root / name for name in ("a.cpp", "b.cpp")]
            for path in paths:
                path.write_text("void f() {}")
            folder = root / "private"
            with (patch.object(vr, "ROOT", root), patch.object(vr, "Image", return_value=image(b"")),
                  patch.object(vr.match, "load_size_map", return_value={}),
                  patch.object(vr, "compile_batch", return_value=[]) as batch,
                  self.assertRaisesRegex(ValueError, "incomplete relocation build")):
                vr.verify(paths, save_artifacts=folder)
            batch.assert_called_once_with(paths, 4)
            self.assertFalse((folder / "manifest.json").exists())

    def test_only_transport_failure_retries_and_uses_the_same_input(self):
        with (patch.object(vr.match, "_pack_sources", return_value=(b"tar", [("a.cpp", b"a")], [])) as pack,
              patch.object(vr.time, "sleep") as sleep,
              patch.object(vr.subprocess, "run", side_effect=[
                  subprocess.CompletedProcess([], 255, stderr=b"disconnected"),
                  subprocess.CompletedProcess([], 1, stderr=b"unit 0: compile failed")]) as ssh):
            with self.assertRaisesRegex(ValueError, "unit 0: compile failed"):
                vr.compile_tu(Path("a.cpp"))
        pack.assert_called_once()
        sleep.assert_called_once_with(1)
        self.assertEqual(ssh.call_count, 2)
        self.assertEqual(ssh.call_args_list[0], ssh.call_args_list[1])


class Offline(unittest.TestCase):
    def test_private_artifact_replay_checks_pair_inventory_and_context_without_ssh(self):
        pe = image(b"\xc3")
        compiled = obj([(".text", b"\xc3", [])], [FN])
        listing = "; File fixture.cpp\r\n_caller PROC\r\n; Line 2\r\n_caller ENDP\r\n; \xff"
        with tempfile.TemporaryDirectory() as td:
            root = Path(td).resolve()
            source = root / "decomp/src/fixture.cpp"
            source.parent.mkdir(parents=True)
            source.write_text("// FUNCTION: DRIVER 0x00401000 SIZE 1\nvoid caller() {}\n")
            folder = root / "private"
            with (patch.object(vr, "ROOT", root), patch.object(vr, "Image", return_value=pe),
                  patch.object(vr.match, "load_size_map", return_value={}),
                  patch.object(vr.Index, "load", side_effect=lambda units: vr.Index()),
                  patch.object(vr, "Coff", return_value=compiled) as parse,
                  patch.object(vr, "compile_tu", return_value=(b"COFF", listing)) as compiler):
                original = vr.verify([source], save_artifacts=folder).as_dict()
                compiler.assert_called_once()
                compiler.side_effect = AssertionError("unexpected remote build")
                with self.assertRaises(FileExistsError):
                    vr.verify([source], save_artifacts=folder)
                def replay():
                    return vr.verify([source], offline_artifacts=folder).as_dict()
                self.assertEqual(replay(), original)
                for suffix in (".obj", ".cod"):
                    saved = folder / ("decomp/src/fixture.cpp" + suffix)
                    raw = saved.read_bytes()
                    saved.write_bytes(raw + b"x")
                    parse.reset_mock()
                    with self.assertRaisesRegex(ValueError, "digest mismatch"):
                        replay()
                    parse.assert_not_called()
                    saved.write_bytes(raw)
                manifest = folder / "manifest.json"
                data = json.loads(manifest.read_text())
                original_manifest = manifest.read_bytes()
                data["units"]["decomp/src/fixture.cpp"]["spans"] = "0" * 64
                manifest.write_text(json.dumps(data))
                with self.assertRaisesRegex(ValueError, "spans changed"):
                    replay()
                manifest.write_bytes(original_manifest)
                source.with_suffix(".h").write_text("struct Changed {};")
                with self.assertRaisesRegex(ValueError, "stale"):
                    replay()
                data = json.loads(manifest.read_text())
                data["input_digest"] = vr.input_digest(root, [source], pe.sha256)
                data["units"]["extra.cpp"] = {}
                manifest.write_text(json.dumps(data))
                with self.assertRaisesRegex(ValueError, "incomplete"):
                    replay()
                manifest.write_text('{"version":1,"version":1}')
                with self.assertRaisesRegex(ValueError, "duplicate"):
                    replay()
                compiler.assert_called_once()

    def test_interrupted_capture_cannot_be_replayed(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td).resolve()
            source = root / "fixture.cpp"
            source.write_text("void f() {}")
            folder = root / "private"
            with (patch.object(vr, "ROOT", root), patch.object(vr, "Image", return_value=image(b"")),
                  patch.object(vr.match, "load_size_map", return_value={}),
                  patch.object(vr, "compile_tu", return_value=(b"obj", "")) as compiler):
                with self.assertRaisesRegex(ValueError, "empty object or listing"):
                    vr.verify([source], save_artifacts=folder)
                self.assertFalse((folder / "manifest.json").exists())
                with self.assertRaises(FileNotFoundError):
                    vr.verify([source], offline_artifacts=folder)
                compiler.assert_called_once()

    def test_binding_diagnostics_preserve_overloads_and_local_uncertainty(self):
        scalar, placement = "??2@YAPAXI@Z", "??2@YAPAXIPAX@Z"
        u = unit(bytes(16), [(0, 1, REL), (4, 1, REL), (8, 1, REL), (12, 2, REL)],
                 [(scalar, 0, 0, 32, 2), (placement, 0, 0, 32, 2)])
        result = audit(image(dword(28) + dword(24) + dword(52) + dword(16)), u)
        conflicts = result.as_dict()["binding_conflicts"]
        self.assertEqual([(c["scope"], c["symbol"], c["sites"]) for c in conflicts], [("", scalar, 3)])
        frequent, rare = conflicts[0]["destinations"]
        self.assertEqual(frequent, dict(base=vr.hx(CODE + 32), sites=2,
                                       local=dict(verified=0, unproven=2, failed=0)))
        self.assertEqual(rare["singleton"]["va"], vr.hx(CODE + 8))
        self.assertEqual(rare["singleton"]["owner_va"], vr.hx(CODE))
        self.assertEqual(result.sites[-1].status, "unproven")
        with patch.object(vr, "verify", return_value=result), redirect_stdout(io.StringIO()) as out:
            self.assertEqual(vr.main(["--strict", "test.cpp"]), 1)
        self.assertIn("0x00401040 x 1 (test.cpp 0x00401008)", out.getvalue())
        self.assertEqual(out.getvalue().count("no independent anchor"), 4)
        self.assertEqual(out.getvalue().count("[local unproven, overall failed]"), 3)
        self.assertEqual(capture(result, u)["contradictory_symbols"], 1)

    def test_binding_diagnostics_separate_static_scopes_and_tied_counts(self):
        result = vr.Audit(image(b""), vr.Index())
        for path in ("b.cpp", "a.cpp"):
            for base in (DATA + 4, DATA):
                site = vr.Site(path, CODE, CODE, "_g", DIR, 0, base, ".data", owner_file=path)
                if base == DATA:
                    site.evidence = "same TU"
                result.bindings[path, "_g"].append(site)
        result.check_bindings()
        before = result.binding_conflicts()
        self.assertEqual([r["scope"] for r in before], ["a.cpp", "b.cpp"])
        for row in before:
            self.assertEqual([r["local"]["verified"] for r in row["destinations"]], [1, 0])
            self.assertTrue(all("singleton" in r for r in row["destinations"]))
        for uses in result.bindings.values():
            uses.reverse()
        self.assertEqual(before, result.binding_conflicts())

    def test_literal_bytes_not_decorations(self):
        for name, good, bad in [
            ("__real@3f800000", struct.pack("<f", 1), struct.pack("<f", 2)),
            ("__real@401921fb54442d18", struct.pack("<d", 1), struct.pack("<d", 1.00000001)),
            ("??_C@_03@foo", b"foo\0", b"bar\0"),
            ("??_C@_03@foo", b"foo\0", b"fooX"),
            ("__xmm@sign", dword(1) * 4, dword(1) * 3 + dword(2)),
            ("__mask@@NegFloat@", bytes(16), bytes(15) + b"\x80"),
            ("_integers", dword(17), dword(18)),
        ]:
            with self.subTest(symbol=name):
                pe = image(dword(RDATA), good)
                for contents, failed in [(good, False), (bad, True)]:
                    u = unit(bytes(4), [(0, 1, DIR)], [(name, 0, 2, 0, 2)], [(".rdata", contents, [])])
                    result = audit(pe, u, index=anchor("integers") if name == "_integers" else None)
                    self.assertEqual(result.failed(strict=True), failed)
                    self.assertEqual(result.sites[0].payload["pe"], good.hex())

    def test_shared_section_and_addend(self):
        u = unit(
            dword(4),
            [(0, 1, DIR)],
            [("_arr", 4, 2, 0, 3), ("_other", 12, 2, 0, 3)],
            [(".rdata", b"pad!abcdefghmore", [])],
        )
        self.assertFalse(audit(image(dword(RDATA + 4), b"abcdefgh"), u, index=anchor("arr")).failed(True))
        self.assertTrue(audit(image(dword(RDATA + 4), b"abcdefg!"), u, index=anchor("arr")).failed())

    def test_fixed_width_pool_requires_the_whole_value(self):
        for name, width in [("__real@3f800000", 4), ("__real@401921fb54442d18", 8),
                            ("__xmm@sign", 16), ("__mask@@NegFloat@", 16)]:
            with self.subTest(name=name):
                # The next definition bounds the symbol, even if the rest of
                # the section happens to contain the missing bytes.
                u = unit(bytes(4), [(0, 1, DIR)], [(name, 0, 2, 0, 2), ("_next", width - 1, 2, 0, 3)],
                         [(".rdata", bytes(width), [])])
                result = audit(image(dword(RDATA)), u)
                self.assertTrue(result.failed())
                provider, = result.sites[0].as_dict()["providers"]
                self.assertEqual((provider["size"], provider["status"]), (width - 1, "failed"))
                self.assertEqual(capture(result, u)["literal_failure_count"], 1)

    def test_relocated_switch_entry_does_not_verify_a_float(self):
        u = unit(bytes(4), [(0, 1, DIR)], [("__real@3f800000", 0, 2, 0, 2), ("$case", 1, 1, 0, 6)],
                 [(".rdata", bytes(4), [(0, 2, DIR)])])
        result = audit(image(dword(RDATA), dword(CODE + 1)), u)
        self.assertEqual([s.target_status for s in result.sites], ["failed", "verified"])
        self.assertEqual(capture(result, u)["literal_failure_count"], 1)

    def test_relocations_starting_before_the_provider_are_not_raw_bytes(self):
        for section, base in [(".rdata", RDATA), (".data", DATA)]:
            for kind, width in [(DIR, 4), (10, 2)]:  # DIR32 and unsupported i386 SECTION
                for offset in (width - 1, width):
                    with self.subTest(section=section, kind=kind, offset=offset):
                        u = unit(bytes(4), [(0, 1, DIR)], [("_g", offset, 2, 0, 2), ("_other", 0, 0, 0, 2)],
                                 [(section, bytes(width + 4), [(0, 2, kind)])])
                        pe = image(dword(base))
                        pe.raw += bytes(4)
                        pe.sections[".data"] = DATA, 4096, 8192, 4
                        if offset < width:
                            with self.assertRaisesRegex(ValueError, "overlapping"):
                                audit(pe, u, index=anchor("g", base))
                        else:
                            self.assertFalse(audit(pe, u, index=anchor("g", base)).failed(True))

    def test_named_read_only_global_requires_confirmed_address_even_for_identical_bytes(self):
        u = unit(bytes(4), [(0, 1, DIR)], [("_g_A", 0, 2, 0, 2)], [(".rdata", b"abcd", [])])
        wrong = image(dword(0x402004), b"abcdabcd")
        result = audit(wrong, u, index=anchor("g_A", 0x402000))
        self.assertTrue(result.failed())
        self.assertTrue(result.failed(strict=True))
        self.assertEqual(result.sites[0].kind, "global")
        self.assertIn("global DB expected 0x00402000", result.sites[0].errors)
        self.assertEqual(audit(wrong, u).sites[0].status, "unproven")
        self.assertFalse(audit(image(dword(RDATA), b"abcd"), u, index=anchor("g_A")).failed(True))
        self.assertTrue(audit(image(dword(RDATA), b"efgh"), u, index=anchor("g_A")).failed())

    def test_named_read_only_binding_conflict_keeps_correct_target_evidence(self):
        u = unit(bytes(8), [(0, 1, DIR), (4, 1, DIR)], [("_g_A", 0, 2, 0, 2)], [(".rdata", b"abcd", [])])
        result = audit(image(dword(RDATA) + dword(RDATA + 4), b"abcdabcd"), u, index=anchor("g_A"))
        self.assertEqual([s.target_status for s in result.sites], ["verified", "failed"])
        self.assertTrue(all(s.binding_error and s.status == "failed" for s in result.sites))
        self.assertEqual(result.sites[0].as_dict()["target_status"], "verified")

    def test_external_global_checks_provider_section_and_bytes(self):
        ref = unit(bytes(4), [(0, 1, DIR)], [("_g_A", 0, 0, 0, 2)])
        pe = image(dword(RDATA) + b"\xc3", b"good")
        for section, payload, failed in [
            (".rdata$A", b"good", False), (".rdata$A", b"bad!", True),
            (".data", b"good", True), (".bss", b"", True),
        ]:
            with self.subTest(section=section, payload=payload):
                o = obj([(".text", b"\xc3", []), (section, payload, [])],
                        [("_other", 0, 1, 32, 2), ("_g_A", 0, 2, 0, 2)])
                provider = vr.Unit("def.cpp", o, {o.symbols[2]: (CODE + 4, 1)})
                result = audit(pe, ref, provider, index=anchor("g_A"))
                self.assertEqual((result.failed(), result.failed(strict=True)), (failed, failed))
                self.assertEqual(result.sites[0].target_status, "failed" if failed else "verified")

    def test_local_label_must_belong_to_provider_and_never_be_a_virtual_method(self):
        for table in (False, True):
            name = "??_7Task@@6B@" if table else "_hooks"
            ref = unit(bytes(4), [(0, 1, DIR)], [(name, 0, 0, 0, 2)])
            o = obj([(".text", b"\x90\xc3", []), (".rdata", bytes(4), [(0, 2, DIR)])],
                    [("_local", 0, 1, 32, 2), (name, 0, 2, 0, 2), ("$LN1", 1, 1, 0, 6)])
            provider = vr.Unit("def.cpp", o, {o.symbols[2]: (CODE + 4, 2)})
            for off in (1, 5):
                index = anchor("Task", kind="vtable") if table else anchor("hooks")
                result = audit(image(dword(RDATA) + b"\x90\xc3", dword(CODE + off)), ref, provider, index=index)
                self.assertEqual(result.failed(True), table or off != 5)
                capture(result, ref, provider)

    def test_writable_pointer_table_relocations_are_checked(self):
        u = unit(bytes(4), [(0, 1, DIR)], [("_hooks", 0, 2, 0, 2), ("_fn", 0, 0, 32, 2)],
                 [(".data", bytes(4), [(0, 2, DIR)])])
        pe = image(dword(DATA))
        pe.raw += dword(CODE + 32)
        pe.sections[".data"] = DATA, 4096, 8192, 4
        for delta in (32, 36):
            index = anchor("hooks", DATA)
            index.define("_fn", CODE + delta)
            result = audit(pe, u, index=index)
            self.assertEqual(result.failed(True), delta == 36)
            self.assertEqual(len(result.sites[0].tables), 1)
            capture(result, u)

    def test_competing_writable_zero_initializers(self):
        u = unit(bytes(4), [(0, 1, DIR)], [("_hooks", 0, 2, 0, 2), ("_fn", 0, 0, 32, 2)],
                 [(".data", bytes(4), [(0, 2, DIR)])])
        pe = image(dword(DATA))
        pe.raw += dword(CODE + 32) + bytes(4)
        pe.sections[".data"] = DATA, 4096, 8192, 8
        for size in (4, 8):
            o = obj([(".data", bytes(size), [])], [("_hooks", 0, 1, 0, 2)])
            provider = vr.Unit("other.cpp", o, {})
            index = anchor("hooks", DATA)
            index.define("_fn", CODE + 32)
            result = audit(pe, u, provider, index=index)
            self.assertTrue(result.failed())
            self.assertEqual(len(result.sites[0].tables), 2)
            capture(result, u, provider)

    def test_unavailable_competing_initializer_leaves_target_unproven(self):
        ref = unit(bytes(4), [(0, 1, DIR)], [("_hooks", 0, 2, 0, 2)], [(".data", bytes(4), [(0, 0, DIR)])])
        other = vr.Unit("other.cpp", obj([(".bss", b"", [])], [("_hooks", 0, 1, 0, 2)]), {})
        pe = image(dword(DATA))
        pe.raw += dword(CODE)
        pe.sections[".data"] = DATA, 4096, 8192, 4
        result = audit(pe, ref, other, index=anchor("hooks", DATA))
        self.assertEqual(result.sites[0].target_status, "unproven")
        self.assertIn("unavailable competing initializer in other.cpp", result.sites[0].review)
        self.assertEqual(capture(result, ref, other)["coverage"]["unproven"]["funcs"], 1)

    def test_duplicate_unit_path_cannot_reuse_another_objects_provider(self):
        ref = unit(bytes(4), [(0, 1, DIR)], [("_g", 0, 0, 0, 2)])
        providers = [vr.Unit("other.cpp", obj([(".rdata", data, [])], [("_g", 0, 1, 0, 2)]), {})
                     for data in (b"good", b"bad!")]
        with self.assertRaisesRegex(ValueError, "duplicate.*other.cpp"):
            audit(image(dword(RDATA), b"good"), ref, *providers, index=anchor("g"))

    def test_partial_progress_is_not_export_evidence(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            (root / "progress").mkdir()
            (root / "symbols").mkdir()
            for table in ("functions", "globals", "vtables"):
                (root / "symbols" / (table + ".jsonl")).touch()
            item = dict(va=vr.hx(CODE + 4), symbol="_fn", file="missing.cpp", exact=True)
            (root / "progress/matches.json").write_text(json.dumps(dict(functions={item["va"]: item})))
            u = unit(bytes(4), [(0, 1, REL)], [("_fn", 0, 0, 32, 2)])
            for offset in (0, 4):
                with patch.object(vr, "ROOT", root):
                    index = vr.Index.load([u])
                self.assertNotIn("_fn", index.definitions)
                result = audit(image(dword(offset)), u, index=index)
                self.assertTrue(result.failed(True))
                self.assertEqual(result.sites[0].status, "failed" if offset else "unproven")

    def test_shared_data_binding_reports_physical_sites_separately(self):
        o = obj([(".text", bytes(12), [(0, 2, DIR), (4, 2, DIR), (8, 3, DIR)]),
                 (".rdata", bytes(4), [(0, 3, DIR)])],
                [FN, ("_second", 4, 1, 32, 2), ("_hooks", 0, 2, 0, 2), ("_fn", 0, 0, 32, 2)])
        u = vr.Unit("hooks.cpp", o, {o.symbols[2]: (CODE, 4), o.symbols[3]: (CODE + 4, 8)})
        result = audit(image(dword(RDATA) * 2 + dword(CODE + 64), dword(CODE + 32)),
                       u, index=anchor("hooks"))
        conflict, = result.binding_conflicts()
        self.assertEqual((conflict["sites"], conflict["observations"]), (2, 3))
        self.assertEqual([d["sites"] for d in conflict["destinations"]], [1, 1])
        self.assertEqual(capture(result, u)["coverage"]["failed"]["funcs"], 2)
        import generate_dashboard as dashboard
        raw = result.as_dict()["sites"]
        references = [s for s in raw if s["kind"] == "global"]
        references[0]["providers"].clear()
        with self.assertRaisesRegex(ValueError, "inconsistent set of COFF providers"):
            dashboard.validate_providers(raw, {u.path})

    def test_data_aliases_do_not_inflate_physical_binding_sites(self):
        u = unit(bytes(12), [(0, 1, DIR), (4, 2, DIR), (8, 3, DIR)],
                 [("_hooks", 0, 2, 0, 2), ("_alias", 0, 2, 0, 2), ("_fn", 0, 0, 32, 2)],
                 [(".rdata", bytes(4), [(0, 3, DIR)])])
        result = audit(image(dword(RDATA) * 2 + dword(CODE + 64), dword(CODE + 32)), u)
        conflict, = result.binding_conflicts()
        self.assertEqual((conflict["sites"], conflict["observations"]), (2, 3))
        self.assertEqual(capture(result, u)["contradictory_symbols"], 1)

    def test_data_and_vtable_aliases_report_the_worst_observation_once(self):
        conflicts = []
        for first, second in ((1, 2), (2, 1)):
            # The pointer at +4 is valid for _hooks but invalid for the vtable.
            u = unit(bytes(12), [(0, first, DIR), (4, second, DIR), (8, 3, DIR)],
                     [("_hooks", 0, 2, 0, 2), ("??_7Task@@6B@", 0, 2, 0, 3), ("_g", 0, 0, 0, 2)],
                     [(".rdata", bytes(8), [(0, 0, DIR), (4, 3, DIR)])])
            index = anchor("g", DATA)
            result = audit(image(dword(RDATA) * 2 + dword(DATA + 4), dword(CODE) + dword(DATA)), u, index=index)
            conflict, = result.binding_conflicts()
            self.assertEqual((conflict["sites"], conflict["observations"]), (2, 3))
            self.assertEqual(conflict["destinations"][0]["local"], dict(verified=0, unproven=0, failed=1))
            self.assertEqual(conflict["destinations"][0]["singleton"]["source"], "vtable")
            self.assertEqual(capture(result, u)["contradictory_symbols"], 1)
            conflicts.append(conflict)
        self.assertEqual(*conflicts)

    def test_provider_aliases_cannot_place_one_definition_at_two_addresses(self):
        for section in (2, 3):
            for storage in (2, 3):
                with self.subTest(section=section, storage=storage):
                    u = unit(bytes(8), [(0, 1, DIR), (4, 2, DIR)],
                             [("_g", 0, 2, 0, 2), ("_other", 0, section, 0, storage)],
                             [(".rdata", b"same", []), (".rdata", b"same", [])])
                    index = anchor("g")
                    index.add_record(dict(name="other", kind="global", va=vr.hx(RDATA + 4), status="confirmed-static"))
                    result = audit(image(dword(RDATA) + dword(RDATA + 4), b"samesame"), u, index=index)
                    self.assertEqual(result.failed(True), section == 2)
                    self.assertEqual(capture(result, u)["coverage"]["verified"]["funcs"], int(section != 2))

    def test_rejected_address_does_not_erase_correct_alias_evidence(self):
        u = unit(bytes(12), [(0, 1, DIR), (4, 1, DIR), (8, 2, DIR)],
                 [("_g", 0, 2, 0, 2), ("_alias", 0, 2, 0, 3)], [(".rdata", b"same", [])])
        index = anchor("g")
        index.add_record(dict(name="alias", kind="global", va=vr.hx(RDATA), status="confirmed-static"))
        result = audit(image(dword(RDATA) + dword(RDATA + 4) + dword(RDATA), b"samesame"), u, index=index)
        self.assertEqual([s.target_status for s in result.sites], ["verified", "failed", "verified"])
        self.assertEqual([s.status for s in result.sites], ["failed", "failed", "verified"])
        self.assertEqual(capture(result, u)["contradictory_symbols"], 1)

    def test_repeated_data_symbol_records_are_one_physical_provider(self):
        u = unit(bytes(4), [(0, 1, DIR)], [("_g", 0, 2, 0, 2), ("_g", 0, 2, 4, 2)],
                 [(".rdata", bytes(4), [(0, 0, DIR)])])
        result = audit(image(dword(RDATA), dword(CODE)), u, index=anchor("g"))
        self.assertEqual(len(result.sites[0].tables), 1)
        self.assertEqual(capture(result, u)["extra_fields"]["verified"], 1)

    def test_named_data_label_preserves_local_provider_scope(self):
        u = unit(bytes(4), [(0, 1, DIR)], [("_hooks", 0, 2, 0, 6)],
                 [(".rdata", bytes(4), [(0, 0, DIR)])])
        result = audit(image(dword(RDATA), dword(CODE)), u, index=anchor("hooks"))
        ref, slot = result.as_dict()["sites"]
        self.assertEqual((ref["binding_scope"], ref["providers"][0]["scope"], slot["owner_scope"]),
                         (u.path, u.path, u.path))
        self.assertEqual(capture(result, u)["extra_fields"]["verified"], 1)

    def test_same_name_local_and_external_aliases_retain_both_owner_scopes(self):
        import generate_dashboard as dashboard
        u = unit(bytes(8), [(0, 1, DIR), (4, 2, DIR)],
                 [("_hooks", 0, 2, 0, 2), ("_hooks", 0, 2, 0, 3)],
                 [(".rdata", bytes(4), [(0, 0, DIR)])])
        result = audit(image(dword(RDATA) * 2, dword(CODE)), u, index=anchor("hooks"))
        sites = result.as_dict()["sites"]
        self.assertEqual([s["owner_scope"] for s in sites if s["source"] == "table"], ["", u.path])
        self.assertEqual([(s["binding_scope"], s["providers"][0]["scope"]) for s in sites if s["providers"]],
                         [("", ""), (u.path, u.path)])
        dashboard.validate_providers(sites, {u.path})

    def test_data_cycle_requires_reachability_from_code(self):
        import generate_dashboard as dashboard
        u = unit(bytes(4), [(0, 1, DIR)], [("_hooks", 0, 2, 0, 2), ("??_7Task@@6B@", 8, 2, 0, 2)],
                 [(".rdata", bytes(12), [(0, 1, DIR), (4, 2, DIR), (8, 0, DIR)])])
        index = anchor("hooks")
        index.add_record(dict(name="Task", kind="vtable", va=vr.hx(RDATA + 8), status="confirmed-static"))
        result = audit(image(dword(RDATA), dword(RDATA) + dword(RDATA + 8) + dword(CODE)), u, index=index)
        self.assertEqual(capture(result, u)["coverage"]["verified"]["funcs"], 1)
        orphaned = [s for s in result.as_dict()["sites"] if s["source"] != ".text"]
        with self.assertRaisesRegex(ValueError, "unreachable provider"):
            dashboard.validate_providers(orphaned, {u.path})

    def test_cyclic_reference_retains_late_provider_error(self):
        u = unit(bytes(4), [(0, 1, DIR)], [("_self", 0, 2, 0, 2)],
                 [(".rdata", bytes(8), [(0, 1, DIR)])])
        # The payload error follows the back edge in the same definition.
        result = audit(image(dword(RDATA), dword(RDATA) + b"bad!"), u, index=anchor("self"))
        ref, slot = result.sites
        self.assertEqual((ref.target_status, slot.target_status), ("failed", "failed"))
        self.assertEqual(slot.target_errors, ref.target_errors)
        self.assertEqual(capture(result, u)["extra_fields"]["failed"], 1)

    def test_equal_offsets_in_different_coff_sections_count_separately(self):
        ref = unit(bytes(8), [(0, 1, DIR), (4, 2, DIR)], [("_hooks", 0, 0, 0, 2), ("_fn", 0, 0, 32, 2)])
        o = obj([(".rdata", bytes(4), [(0, 2, DIR)])] * 2,
                [("_hooks", 0, 1, 0, 2), ("_hooks", 0, 2, 0, 2), ("_fn", 0, 0, 32, 2)])
        other = vr.Unit("other.cpp", o, {})
        pe = image(dword(RDATA) + dword(CODE + 64), dword(CODE + 32))
        result = audit(pe, ref, other, index=anchor("hooks"))
        self.assertEqual([p["section"] for p in result.sites[0].as_dict()["providers"]], [1, 2])
        conflict, = result.binding_conflicts()
        self.assertEqual((conflict["sites"], conflict["observations"]), (3, 3))
        self.assertEqual([d["sites"] for d in conflict["destinations"]], [2, 1])
        self.assertEqual(capture(result, ref, other)["extra_fields"]["failed"], 2)

    def test_competing_lengths_and_pool_definitions(self):
        for name, section, payload in [("_g", ".rdata", b"sameLONG"),
                                       ("__real@3f800000", ".rdata", b"diff"),
                                       ("??_C@_03@foo", ".data", b"same")]:
            u = unit(bytes(4), [(0, 1, DIR)], [(name, 0, 2, 0, 2)], [(".rdata", b"same", [])])
            o = obj([(".text", b"\xc3", []), (section, payload, [])],
                    [("_other", 0, 1, 32, 2), (name, 0, 2, 0, 2)])
            provider = vr.Unit("other.cpp", o, {o.symbols[2]: (CODE + 4, 1)})
            result = audit(image(dword(RDATA) + b"\xc3", b"sameLONG"), u, provider, index=anchor("g"))
            self.assertTrue(result.failed(True), name)
            capture(result, u, provider)

    def test_function_requires_compatible_external_provider(self):
        ref = unit(bytes(4), [(0, 1, REL)], [("_fn", 0, 0, 32, 2)])
        for section, storage in ((2, 2), (1, 3), (1, 2)):
            o = obj([(".text", b"\xc3", []), (".data", bytes(4), [])],
                    [("_fn", 0, section, 32 if section == 1 else 0, storage)])
            provider = vr.Unit("other.cpp", o, {o.symbols[2]: (CODE + 4, 1)} if section == 1 else {})
            result = audit(image(bytes(4) + b"\xc3"), ref, provider, index=anchor("fn", CODE + 4, "function"))
            self.assertEqual(result.failed(True), (section, storage) != (1, 2))

    def test_external_code_symbol_does_not_bypass_competing_definitions_as_switch(self):
        ref = unit(bytes(4), [(0, 1, REL)], [("_fn", 1, 1, 0, 2)])
        provider = vr.Unit("other.cpp", obj([(".data", bytes(4), [])], [("_fn", 0, 1, 0, 2)]), {})
        result = audit(image(dword(-3)), ref, provider, index=anchor("fn", CODE + 1, "function"))
        site, = result.sites
        self.assertEqual((site.kind, site.binding_scope, site.target_status), ("call", "", "failed"))
        self.assertIn("non-code function provider in other.cpp", site.errors)
        self.assertEqual(capture(result, ref, provider)["code_fields"]["failed"], 1)

    def test_static_function_does_not_borrow_another_units_same_name(self):
        ref = unit(bytes(4), [(0, 1, REL)], [("_fn", 0, 2, 32, 3)], [(".text", b"\x90\xc3", [])])
        for storage in (2, 3):
            with self.subTest(storage=storage):
                o = obj([(".text", b"\xc3", [])], [("_fn", 0, 1, 32, storage)])
                other = vr.Unit("other.cpp", o, {o.symbols[2]: (CODE + 4, 1)})
                result = audit(image(dword(0) + b"\xc3"), ref, other, index=anchor("fn", CODE + 4, "function"))
                site, = result.sites
                self.assertEqual((site.binding_scope, site.target_status), (ref.path, "unproven"))
                self.assertTrue(site.review)
                self.assertEqual(capture(result, ref, other)["code_fields"]["unproven"], 1)

    def test_competing_code_definitions_require_compatible_bodies(self):
        ref = unit(bytes(4), [(0, 1, REL)], [("_fn", 0, 0, 32, 2)])
        o = obj([(".text", b"\xc3", [])], [("_fn", 0, 1, 32, 2)])
        annotated = vr.Unit("def.cpp", o, {o.symbols[2]: (CODE + 4, 1)})
        for storage, body, expected in [(2, b"\xc3", "verified"), (2, b"\x90\xc3", "unproven"),
                                        (3, b"\x90\xc3", "verified"), (2, b"", "failed")]:
            with self.subTest(storage=storage, body=body):
                other = vr.Unit("other.cpp", obj([(".text", body, [])], [("_fn", 0, 1, 32, storage)]), {})
                result = audit(image(dword(0) + b"\xc3"), ref, annotated, other)
                self.assertEqual(result.sites[0].target_status, expected)
                self.assertEqual(capture(result, ref, annotated, other)["code_fields"][expected], 1)

    def test_competing_code_compares_relocation_targets_and_rejects_unknown_widths(self):
        ref = unit(bytes(4), [(0, 1, REL)], [("_fn", 0, 0, 32, 2)])
        for kind, target in [(DIR, "_g"), (DIR, "_other"), (10, "_g")]:
            with self.subTest(kind=kind, target=target):
                providers = []
                for i, name in enumerate(("_g", target)):
                    symbols = [("_fn", 0, 1, 32, 2), (name, 0, 0, 0, 2)]
                    o = obj([(".text", bytes(4), [(0, 1 - i, kind)])], symbols[::-1] if i else symbols)
                    providers.append(vr.Unit(f"def{i}.cpp", o, {}))
                index = anchor("fn", CODE + 4, "function")
                if kind != DIR:
                    with self.assertRaisesRegex(ValueError, "unsupported"):
                        audit(image(dword(0)), ref, *providers, index=index)
                else:
                    result = audit(image(dword(0)), ref, *providers, index=index)
                    self.assertEqual(result.failed(True), target != "_g")

    def test_ambiguous_proc_mapping_does_not_select_the_last_section(self):
        for storage in (2, 3):
            with self.subTest(storage=storage):
                o = obj([(".text", b"X", []), (".text", b"Y", [])], [FN, ("_caller", 0, 2, 32, storage)])
                listing = "; File test.cpp\n_caller PROC\n; Line 2\n_caller ENDP\n"
                with patch.object(vr.match, "parse_annotations", return_value=[dict(line=1, va=vr.hx(CODE), size=1)]):
                    with self.assertRaisesRegex(ValueError, "ambiguous.*_caller"):
                        vr.map_unit(Path("test.cpp"), o, listing, {})

    def test_competing_providers_require_consistent_relocation_layouts(self):
        ref = unit(bytes(4), [(0, 1, DIR)], [("_hooks", 0, 2, 0, 2), ("_fn", 0, 0, 32, 2)],
                   [(".rdata", bytes(4), [(0, 2, DIR)])])
        for kind in (DIR, vr.DIR32NB, None):
            with self.subTest(kind=kind):
                # Every provider independently reproduces the PE word, even
                # the fixed integer with no relocation and the image RVA.
                pe = image(dword(RDATA), dword(CODE + 32))
                pe.base = 0
                payload, relocs = (bytes(4), [(0, 1, kind)]) if kind else (dword(CODE + 32), [])
                o = obj([(".rdata", payload, relocs)], [("_hooks", 0, 1, 0, 2), ("_fn", 0, 0, 32, 2)])
                other = vr.Unit("other.cpp", o, {})
                index = anchor("hooks")
                index.define("_fn", CODE + 32)
                result = audit(pe, ref, other, index=index)
                self.assertEqual(result.failed(True), kind != DIR)
                self.assertEqual(len(result.sites[0].tables), 2)
                self.assertEqual(capture(result, ref, other)["coverage"]["verified"]["funcs"], int(kind == DIR))

    def test_vtable_rejects_misaligned_addend_and_unrecorded_length_conflict(self):
        table = ("??_7Task@@6B@", 0, 2, 0, 2)
        short = unit(bytes(4), [(0, 1, DIR)], [table], [(".rdata", bytes(4), [(0, 0, DIR)])])
        o = obj([(".text", b"\xc3", []), (".rdata", bytes(8), [(0, 2, DIR), (4, 2, DIR)])],
                [("_other", 0, 1, 32, 2), table, ("_caller", 0, 0, 32, 2)])
        long = vr.Unit("other.cpp", o, {o.symbols[2]: (CODE + 4, 1)})
        pe = image(dword(RDATA) + b"\xc3", dword(CODE) * 2)
        result = audit(pe, short, long, index=anchor("Task", kind="vtable"))
        self.assertTrue(result.failed(True))
        shifted = unit(dword(1), [(0, 1, DIR)], [table], [(".rdata", bytes(4), [(0, 0, DIR)])])
        self.assertTrue(audit(image(dword(RDATA + 1), dword(CODE)), shifted,
                              index=anchor("Task", kind="vtable")).failed())

    def test_competing_global_providers_use_exact_external_identity(self):
        name = "?g_A@@3HB"
        pe = image(dword(RDATA) + b"\xc3", b"good")
        # All spellings normalize to g_A. Only the exact external can replace the caller's definition.
        for ref_storage, other, storage, failed in [
            (2, name, 2, True), (2, name, 3, False), (3, name, 2, False),
            (2, "?g_A@@3MB", 2, False), (2, "_g_A", 2, False),
        ]:
            with self.subTest(ref_storage=ref_storage, other=other, storage=storage):
                ref = unit(bytes(4), [(0, 1, DIR)], [(name, 0, 2, 0, ref_storage)], [(".rdata", b"good", [])])
                o = obj([(".text", b"\xc3", []), (".rdata", b"bad!", [])],
                        [("_other", 0, 1, 32, 2), (other, 0, 2, 0, storage)])
                provider = vr.Unit("def.cpp", o, {o.symbols[2]: (CODE + 4, 1)})
                result = audit(pe, ref, provider, index=anchor("g_A"))
                self.assertEqual((result.failed(), result.failed(strict=True)), (failed, failed))
                self.assertEqual(result.function_results[vr.hx(CODE)]["status"], "failed" if failed else "verified")

    def test_cross_tu_global_table_slot_conflict_reaches_both_callers(self):
        ref = unit(bytes(4), [(0, 1, DIR)], [("_hooks", 0, 0, 0, 2)], name="ref.cpp")
        o = obj([(".text", bytes(4), [(0, 2, DIR)]), (".rdata", bytes(4), [(0, 2, DIR)])],
                [("_other", 0, 1, 32, 2), ("_hooks", 0, 2, 0, 2), ("_hook", 0, 0, 32, 2)])
        provider = vr.Unit("def.cpp", o, {o.symbols[2]: (CODE + 4, 4)})
        index = anchor("hooks")
        index.define("_hook", CODE + 32)
        result = audit(image(dword(RDATA) + dword(CODE + 32), dword(CODE + 36)), ref, provider, index=index)
        self.assertTrue(result.failed())
        uses = [s for s in result.sites if s.symbol == "_hook"]
        self.assertCountEqual([s.target_status for s in uses], ["verified", "failed"])
        self.assertTrue(all(s.binding_error and s.status == "failed" for s in uses))
        self.assertEqual([r["status"] for r in result.function_results.values()], ["failed", "failed"])
        self.assertEqual(capture(result, ref, provider)["extra_fields"]["failed"], 1)

    def test_pooling_is_limited_to_compiler_symbols(self):
        for name, storage in [("??_C@_03@abc", 2), ("$SG12", 3), ("$LN5", 3), (".rdata", 3)]:
            with self.subTest(name=name):
                u = unit(bytes(8), [(0, 1, DIR), (4, 1, DIR)], [(name, 0, 2, 0, storage)],
                         [(".rdata", b"abc\0", [])])
                self.assertFalse(audit(image(dword(RDATA) + dword(RDATA + 4), b"abc\0abc\0"), u).failed(True))

    def test_every_reference_rechecked(self):
        u = unit(
            bytes(8), [(0, 1, DIR), (4, 1, DIR)], [("??_C@_03@foo", 0, 2, 0, 2)], [(".rdata", b"foo\0", [])]
        )
        r = audit(image(dword(RDATA) + dword(RDATA + 4), b"foo\0bar\0"), u)
        self.assertEqual([s.status for s in r.sites], ["verified", "failed"])

    def test_contradictory_calls(self):
        u = unit(bytes(8), [(0, 1, REL), (4, 1, REL)], [("_callee", 0, 0, 32, 2)])
        self.assertTrue(audit(image(dword(8) + dword(8)), u).failed())
        r = audit(image(dword(8) + dword(4)), u)
        self.assertFalse(r.failed())
        self.assertTrue(r.failed(strict=True))  # consistency alone cannot prove a target

    def test_same_tu_backwards_rel32(self):
        o = obj(
            [(".text", b"\xc3\xc3" + bytes(4), [(2, 1, REL)])],
            [("_A", 0, 1, 32, 2), ("_B", 1, 1, 32, 2), ("_C", 2, 1, 32, 2)],
        )
        u = vr.Unit("shared.cpp", o, {o.symbols[i + 2]: (CODE + i, n) for i, n in enumerate((1, 1, 4))})
        self.assertFalse(audit(image(b"\xc3\xc3" + dword(-5)), u).failed(True))
        self.assertTrue(audit(image(b"\xc3\xc3" + dword(-6)), u).failed())

    def test_cross_tu_name_signature_and_address(self):
        name = "?Run@Task@@QAEXH@Z"
        o = obj([(".text", b"\xc3", [])], [(name, 0, 1, 32, 2)])
        defn = vr.Unit("def.cpp", o, {o.symbols[2]: (CODE + 8, 1)})
        for ref, off, reason in [
            (name, 4, ""),
            (name, 8, "cross TU"),
            ("?Run@Task@@QAEXM@Z", 4, "signature"),
            ("?Stop@Task@@QAEXH@Z", 4, "callee name"),
        ]:
            use = unit(bytes(4), [(0, 1, REL)], [(ref, 0, 0, 32, 2)])
            r = audit(image(dword(off) + bytes(4) + b"\xc3"), use, defn)
            self.assertEqual(r.failed(True), bool(reason))
            self.assertIn(reason, str(r.sites[0].as_dict()))

    def test_db_anchor_does_not_hide_static_callee_signature_mismatch(self):
        ref = unit(bytes(4), [(0, 1, REL)], [("?run@@YAXM@Z", 0, 0, 32, 2)])
        for storage in (2, 3):
            with self.subTest(storage=storage):
                o = obj([(".text", b"\xc3", [])], [("?run@@YAXH@Z", 0, 1, 32, storage)])
                provider = vr.Unit("def.cpp", o, {o.symbols[2]: (CODE + 4, 1)})
                result = audit(image(dword(0) + b"\xc3"), ref, provider, index=anchor("run", CODE + 4, "function"))
                self.assertFalse(result.failed())
                self.assertTrue(result.failed(strict=True))
                self.assertTrue(result.sites[0].review)

    def test_global_cross_tu_and_negative_addend(self):
        symbol = ("?g_Array@@3PAHA", 0, 0, 0, 2)
        a = unit(dword(-4), [(0, 1, DIR)], [symbol])
        o = obj([(".text", bytes(4), [(0, 1, DIR)])], [("_other", 0, 1, 32, 2), symbol])
        b = vr.Unit("other.cpp", o, {o.symbols[2]: (CODE + 4, 4)})
        self.assertFalse(audit(image(dword(DATA) + dword(DATA + 4)), a, b).failed())
        self.assertTrue(audit(image(dword(DATA) + dword(DATA + 8)), a, b).failed())
        self.assertTrue(audit(image(dword(CODE + 4)), a).failed())

    def test_global_db_and_reverse_alias(self):
        index = vr.Index()
        index.add_record(dict(name="g_A", kind="global", va=vr.hx(DATA), status="confirmed-static"))
        u = unit(bytes(8), [(0, 1, DIR), (4, 2, DIR)], [("_g_A", 0, 0, 0, 2), ("_g_B", 0, 0, 0, 2)])
        r = audit(image(dword(DATA + 4) * 2), u, index=index)
        self.assertTrue(r.failed())
        self.assertIn(vr.hx(DATA + 4), r.aliases)

    def test_vtable_section_identity_and_slot(self):
        u = unit(
            bytes(4), [(0, 1, DIR)], [("??_7Task@@6B@", 0, 2, 0, 2)], [(".rdata", bytes(4), [(0, 0, DIR)])]
        )

        def check(address, target):
            index = vr.Index()
            index.add_record(
                dict(
                    name="vftable_Task",
                    kind="vtable",
                    class_name="Task",
                    va=vr.hx(RDATA),
                    status="confirmed-static",
                )
            )
            return audit(image(dword(address), dword(target) * 2), u, index=index)

        self.assertFalse(check(RDATA, CODE).failed(True))
        self.assertTrue(check(DATA, CODE).failed())
        self.assertTrue(check(RDATA + 4, CODE).failed())
        self.assertTrue(check(RDATA, CODE + 4).failed())
        import generate_dashboard as dashboard
        raw = check(RDATA, CODE).as_dict()["sites"]
        raw[-1].update(relocation=vr.DIR32NB, target=vr.hx(CODE + 1), base=vr.hx(CODE + 1))
        with self.assertRaisesRegex(ValueError, "absolute code pointer"):
            dashboard.validate_providers(raw, {u.path})

    def test_vtable_address_alone_cannot_prove_missing_provider(self):
        u = unit(bytes(4), [(0, 1, DIR)], [("??_7Task@@6B@", 0, 0, 0, 2)])
        result = audit(image(dword(RDATA), dword(CODE)), u, index=anchor("Task", kind="vtable"))
        self.assertFalse(result.failed())
        self.assertTrue(result.failed(strict=True))
        site = result.as_dict()["sites"][0]
        self.assertEqual((site["status"], site["providers"]), ("unproven", []))

    def test_static_tables_keep_their_own_provider_and_slot_scope(self):
        for storage in (2, 3):
            units = []
            for i, name in enumerate(("a.cpp", "b.cpp")):
                o = obj([(".text", bytes(4), [(0, 1, DIR)]), (".rdata", bytes(4), [(0, 2, DIR)])],
                        [("_a" if not i else "_b", 0, 1, 32, 2), ("??_7Task@@6B@", 0, 2, 0, storage),
                         ("_good" if not i else "_bad", 0, 0, 32, 2)])
                units.append(vr.Unit(name, o, {o.symbols[2]: (CODE + i * 4, 4)}))
            index = anchor("Task", kind="vtable")
            index.define("_good", CODE + 8)
            index.define("_bad", CODE + 12)
            result = audit(image(dword(RDATA) * 2, dword(CODE + 8)), *units, index=index)
            self.assertEqual([v["status"] for v in result.function_results.values()],
                             ["failed" if storage == 2 else "verified", "failed"])
            site = result.as_dict()["sites"][0]
            self.assertEqual(site["binding_scope"], "" if storage == 2 else "a.cpp")
            self.assertEqual([p["file"] for p in site["providers"]],
                             ["a.cpp", "b.cpp"] if storage == 2 else ["a.cpp"])
            if storage == 2:
                self.assertEqual(site["payload"], {})
            compact = capture(result, *units)
            self.assertEqual(compact["verifier_differences"], {} if storage == 2 else {vr.hx(CODE): "verified"})
            self.assertEqual(compact["coverage"]["failed"]["funcs"], 2)

    def test_shared_vtable_verdict_and_json_are_order_independent(self):
        o = obj(
            [(".text", bytes(8) + b"\xc3", [(0, 3, DIR), (4, 3, DIR)]),
             (".rdata", bytes(8), [(0, 0, DIR), (4, 4, DIR)])],
            [FN, ("_second", 4, 1, 32, 2), ("_empty", 8, 1, 32, 2),
             ("??_7Task@@6B@", 0, 2, 0, 2), ("_outside", 0, 0, 32, 2)],
        )
        functions = [(o.symbols[i + 2], (CODE + 4 * i, size)) for i, size in enumerate((4, 4, 1))]
        for expected in vr.STATES:
            pe = image(dword(RDATA) * 2 + b"\xc3", dword(CODE + (1 if expected == "failed" else 0)) +
                       dword(CODE + 32))
            reports = []
            for order in (functions, reversed(functions)):
                index = anchor("Task", kind="vtable")
                if expected == "verified":
                    index.define("_outside", CODE + 32)
                u = vr.Unit("shared.cpp", o, dict(order))
                result = vr.Audit(pe, index, "a" * 64).run([u])
                with patch.object(vr, "verify", return_value=result), redirect_stdout(io.StringIO()) as stdout:
                    self.assertEqual(vr.main(["--json", "shared.cpp"]), int(expected == "failed"))
                report = json.loads(stdout.getvalue())
                reports.append(report)
                self.assertEqual(report["verifier_version"], 4)
                self.assertEqual(report["input_digest"], "a" * 64)
                self.assertEqual(report["summary"]["functions"], 3)
                self.assertEqual(report["summary"]["sites"], 4)
                self.assertEqual(sum(s["source"] == "vtable" for s in report["sites"]), 2)
                self.assertEqual([t.status for t in result.tables.values()], [expected])
                self.assertEqual(set(report["functions"]), {vr.hx(CODE + offset) for offset in (0, 4, 8)})
                for va in (CODE, CODE + 4):
                    self.assertEqual(report["functions"][vr.hx(va)], dict(
                        file="shared.cpp", code_sites=1, vtable_deps=[vr.hx(RDATA)],
                        verified=1, unproven=0, failed=0, status=expected))
                self.assertEqual(report["functions"][vr.hx(CODE + 8)], dict(
                    file="shared.cpp", code_sites=0, vtable_deps=[],
                    verified=0, unproven=0, failed=0, status="verified"))
            self.assertEqual(reports[0], reports[1])

    def test_late_slot_binding_conflict_propagates_to_both_callers(self):
        o = obj([(".text", bytes(12), [(0, 2, DIR), (4, 2, DIR), (8, 3, DIR)]),
                 (".rdata", bytes(4), [(0, 3, DIR)])],
                [FN, ("_second", 4, 1, 32, 2), ("??_7Task@@6B@", 0, 2, 0, 2), ("_outside", 0, 0, 32, 2)])
        u = vr.Unit("shared.cpp", o, {o.symbols[2]: (CODE, 4), o.symbols[3]: (CODE + 4, 8)})
        result = audit(image(dword(RDATA) * 2 + dword(CODE + 64), dword(CODE + 32)), u,
                       index=anchor("Task", kind="vtable"))
        self.assertEqual(result.function_results[vr.hx(CODE)]["failed"], 0)
        self.assertEqual([r["status"] for r in result.function_results.values()], ["failed", "failed"])

    def test_slot_conflict_follows_all_providers_but_not_same_va_alias(self):
        a = ("??_7A@@6B@", 0, 2, 0, 2)
        b = ("??_7B@@6B@", 4, 2, 0, 2)
        hook = ("_hook", 0, 0, 32, 2)
        o = obj([(".text", bytes(12), [(0, 3, DIR), (4, 4, DIR), (8, 5, DIR)]),
                 (".rdata", bytes(8), [(0, 5, DIR), (4, 6, DIR)])],
                [FN, ("_second", 4, 1, 32, 2), ("_third", 8, 1, 32, 2), a, b, hook, ("_alias", 0, 0, 32, 2)])
        ref = vr.Unit("ref.cpp", o, {o.symbols[2 + i]: (CODE + 4 * i, 4) for i in range(3)})
        other = obj([(".text", b"\xc3", []), (".rdata", bytes(4), [(0, 2, DIR)])],
                    [("_other", 0, 1, 32, 2), a, hook])
        provider = vr.Unit("def.cpp", other, {other.symbols[2]: (CODE + 12, 1)})
        pe = image(dword(RDATA) * 2 + dword(CODE + 36) + b"\xc3", dword(CODE + 32))
        index = anchor("A", kind="vtable")
        index.add_record(dict(name="B", kind="vtable", va=vr.hx(RDATA), status="confirmed-static"))
        index.add_record(dict(name="hook", aliases=["alias"], kind="function", va=vr.hx(CODE + 32),
                              status="confirmed-static"))
        result = audit(pe, ref, provider, index=index)
        slots = [s for s in result.sites if s.source == "vtable"]
        self.assertCountEqual([(s.owner, s.owner_file, s.target_status, s.status) for s in slots], [
            (a[0], "ref.cpp", "verified", "failed"), (a[0], "def.cpp", "verified", "failed"),
            (b[0], "ref.cpp", "verified", "verified"),
        ])
        self.assertEqual([r["status"] for r in result.function_results.values()],
                         ["failed", "verified", "failed", "verified"])
        self.assertTrue(result.failed(strict=True))

    def test_zero_filled_vtable_without_relocations(self):
        u = unit(bytes(8), [(0, 1, DIR), (4, 1, DIR)], [("??_7Task@@6B@", 0, 2, 0, 2)],
                 [(".rdata", bytes(8), [])])
        result = audit(image(dword(RDATA) * 2, dword(CODE) * 2), u, index=anchor("Task", kind="vtable"))
        self.assertTrue(result.failed())
        self.assertEqual(len(result.tables), 1)
        self.assertTrue(all("payload" in s.errors[0] for s in result.sites))

    def test_later_vtable_slot_cannot_be_an_anchored_data_pointer(self):
        u = unit(bytes(4), [(0, 1, DIR)], [("??_7Task@@6B@", 0, 2, 0, 2), ("_g_A", 0, 0, 0, 2)],
                 [(".rdata", bytes(8), [(0, 0, DIR), (4, 2, DIR)])])
        index = anchor("Task", kind="vtable")
        index.add_record(dict(name="g_A", kind="global", va=vr.hx(DATA), status="confirmed-static"))
        result = audit(image(dword(RDATA), dword(CODE) + dword(DATA)), u, index=index)
        self.assertTrue(result.failed())
        self.assertEqual([s.target_status for s in result.sites if s.source == "vtable"], ["verified", "failed"])
        self.assertEqual(result.function_results[vr.hx(CODE)]["status"], "failed")

    def test_confirmed_vtable_slot_count_applies_to_each_provider(self):
        table = ("??_7Task@@6B@", 0, 2, 0, 2)
        ref = unit(bytes(4), [(0, 1, DIR)], [table], [(".rdata", bytes(8), [(0, 0, DIR), (4, 0, DIR)])])
        pe = image(dword(RDATA) + b"\xc3", dword(CODE) * 2)
        for count in (2, 1):
            with self.subTest(count=count):
                relocs = [(4 * i, 2, DIR) for i in range(count)]
                o = obj([(".text", b"\xc3", []), (".rdata", bytes(4 * count), relocs)],
                        [("_other", 0, 1, 32, 2), table, ("_caller", 0, 0, 32, 2)])
                provider = vr.Unit("def.cpp", o, {o.symbols[2]: (CODE + 4, 1)})
                index = vr.Index()
                slots = [dict(index=i, va=vr.hx(CODE), rva=vr.hx(CODE - pe.base), name="caller") for i in range(2)]
                index.add_record(dict(name="Task", kind="vtable", va=vr.hx(RDATA), status="confirmed-static",
                                      slot_count=2, slots=slots))
                result = audit(pe, ref, provider, index=index)
                failed = count != 2
                providers = result.sites[0].as_dict()["providers"]
                self.assertEqual(sorted(p["size"] for p in providers), [count * 4, 8])
                self.assertEqual(sorted(len(p["slots"]) for p in providers), [count, 2])
                self.assertEqual((result.failed(), result.failed(strict=True)), (failed, failed))
                self.assertEqual(result.function_results[vr.hx(CODE)]["status"], "failed" if failed else "verified")

    def test_inline_switch(self):
        u = unit(
            bytes(12),
            [(0, 1, DIR), (4, 2, DIR), (8, 3, DIR)],
            [("$table", 4, 1, 0, 3), ("$case1", 0, 1, 0, 6), ("$case2", 1, 1, 0, 6)],
        )
        good = dword(CODE + 4) + dword(CODE) + dword(CODE + 1)
        self.assertFalse(audit(image(good), u).failed(True))
        self.assertTrue(audit(image(good[:8] + dword(CODE)), u).failed())
        self.assertTrue(audit(image(dword(CODE + 8) + good[4:]), u).failed())

    def test_rdata_switch(self):
        u = unit(
            bytes(4),
            [(0, 1, DIR)],
            [("$table", 0, 2, 0, 3), ("$case", 1, 1, 0, 6)],
            [(".rdata", bytes(4), [(0, 2, DIR)])],
        )
        result = audit(image(dword(RDATA), dword(CODE + 1)), u)
        self.assertFalse(result.failed(True))
        self.assertEqual(capture(result, u)["extra_fields"]["verified"], 1)
        self.assertTrue(audit(image(dword(RDATA), dword(CODE + 2)), u).failed())

    def test_import_and_dir32nb(self):
        pe = image(dword(RDATA - 0x400000))
        u = unit(bytes(4), [(0, 1, vr.DIR32NB)], [("__imp__CloseHandle@4", 0, 0, 0, 2)])
        pe.imports[RDATA] = "CloseHandle"
        self.assertFalse(audit(pe, u).failed(True))
        pe.imports[RDATA] = "Sleep"
        self.assertTrue(audit(pe, u).failed())

    def test_import_thunk(self):
        pe = image(dword(0) + b"\xff\x25" + dword(RDATA))
        u = unit(bytes(4), [(0, 1, REL)], [("_CloseHandle@4", 0, 0, 32, 2)])
        pe.imports[RDATA] = "CloseHandle"
        self.assertFalse(audit(pe, u).failed(True))
        pe.imports[RDATA] = "Sleep"
        self.assertTrue(audit(pe, u).failed())

    def test_import_thunk_requires_exact_entry_with_zero_addend(self):
        for addend in (0, 1, -1):
            with self.subTest(addend=addend):
                pe = image(b"\xe8" + dword(addend) + b"\xff\x25" + dword(RDATA))
                pe.imports[RDATA] = "CloseHandle"
                u = unit(b"\xe8" + dword(addend), [(1, 1, REL)], [("_CloseHandle@4", 0, 0, 32, 2)])
                result = audit(pe, u)
                site = result.sites[0]
                self.assertEqual((site.base, site.target, site.addend), (CODE + 5, CODE + 5 + addend, addend))
                self.assertEqual(result.failed(), addend != 0)
                self.assertEqual(result.failed(strict=True), addend != 0)
                self.assertEqual(site.evidence == "PE import thunk", addend == 0)

    def test_genuine_negative_rel32_to_thunk(self):
        pe = image(b"\xff\x25" + dword(RDATA) + b"\xe8" + dword(-11))
        pe.imports[RDATA] = "CloseHandle"
        u = unit(b"\xe8" + bytes(4), [(1, 1, REL)], [("_CloseHandle@4", 0, 0, 32, 2)], va=CODE + 6)
        self.assertFalse(audit(pe, u).failed(True))

    def test_interior_thunk_destination_even_with_zero_coff_addend(self):
        u = unit(b"\xe8" + bytes(4), [(1, 1, REL)], [("_CloseHandle@4", 0, 0, 32, 2)])
        for delta in range(1, 6):
            pe = image(b"\xe8" + dword(delta) + b"\xff\x25" + dword(RDATA))
            pe.imports[RDATA] = "CloseHandle"
            result = audit(pe, u)
            self.assertTrue(result.failed())
            self.assertIn("interior import thunk", result.sites[0].errors[0])

    def test_secrel_definition_overrides_misleading_spelling(self):
        for section in (".data", ".rdata", ".bss", ".tlsFoo", ".tls", ".tls$A"):
            with self.subTest(section=section):
                u = unit(bytes(4), [(0, 1, vr.SECREL)], [("_not_tls", 0, 2, 0, 2)], [(section, bytes(4), [])])
                result = audit(image(dword(4)), u, index=anchor("not_tls", DATA + 4096 + 4))
                expected = "verified" if section in (".tls", ".tls$A") else "failed"
                self.assertEqual(result.sites[0].status, expected)
                self.assertEqual(result.failed(True), expected == "failed")

    def test_digest_covers_only_selected_tus_and_all_shared_inputs(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            sources = ["decomp/src/b.cpp", "decomp/src/a.cpp"]
            context = ["decomp/src/local.hpp", "decomp/include/sub/Shared.h", "types/include/Layout.h",
                       "symbols/functions.jsonl", "symbols/globals.jsonl", "symbols/vtables.jsonl",
                       "symbols/fields.jsonl", "progress/matches.json", "builds/compiler-flags.json"]
            for name in sources + context:
                (root / name).parent.mkdir(parents=True, exist_ok=True)
                (root / name).write_bytes(b"fixture")
            digest = vr.input_digest(root, sources, "AB" * 32)
            self.assertRegex(digest, "^[0-9a-f]{64}$")
            (root / "decomp/src/other.cpp").write_bytes(b"other")
            paths = [root / p for p in reversed(sources)]
            self.assertEqual(vr.input_digest(root, paths, "ab" * 32), digest)
            self.assertNotEqual(vr.input_digest(root, paths, "CD" * 32), digest)
            self.assertNotEqual(vr.input_digest(root, paths[:1], "AB" * 32), digest)
            for name in sources + context:
                with self.subTest(name=name):
                    (root / name).write_bytes(b"changed")
                    self.assertNotEqual(vr.input_digest(root, paths, "AB" * 32), digest)
                    (root / name).write_bytes(b"fixture")

    def test_cli_provenance_and_mid_audit_input_change(self):
        pe = image(b"\xc3")
        pe.sha256 = "AB" * 32
        compiled = obj([(".text", b"\xc3", [])], [FN])
        listing = "; File fixture.cpp\n_caller PROC\n; Line 2\n_caller ENDP\n"
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            path = root / "decomp/src/fixture.cpp"
            path.parent.mkdir(parents=True)
            path.write_text("// FUNCTION: DRIVER 0x00401000 SIZE 1\nvoid caller() {}\n")
            (root / "symbols").mkdir()
            for name in ("functions", "globals", "vtables"):
                (root / f"symbols/{name}.jsonl").write_bytes(b"")
            with (
                patch.object(vr, "ROOT", root),
                patch.object(vr, "Image", return_value=pe),
                patch.object(vr.match, "load_size_map", return_value={}),
                patch.object(vr, "Coff", return_value=compiled),
                patch.object(vr, "compile_tu", return_value=(b"", listing)) as compiler,
                redirect_stdout(io.StringIO()) as output,
            ):
                self.assertEqual(vr.main(["--json"]), 0)
                report = json.loads(output.getvalue())
                self.assertEqual(report["input_digest"], vr.input_digest(root, [path], pe.sha256))
                self.assertEqual(report["functions"][vr.hx(CODE)]["file"], "decomp/src/fixture.cpp")

                def change_header(_):
                    path.with_suffix(".h").write_bytes(b"new header")
                    return b"", listing

                compiler.side_effect = change_header
                with self.assertRaisesRegex(ValueError, "inputs changed"):
                    vr.verify([path])

    def test_tls_and_wrong_bss_section(self):
        u = unit(
            bytes(8), [(0, 1, DIR), (4, 2, vr.SECREL)], [("__tls_array", 0, 0, 0, 2), ("_tlsVar", 0, 0, 0, 2)]
        )
        self.assertFalse(audit(image(dword(0x2C) + dword(4)), u).failed())
        self.assertTrue(audit(image(dword(0x2C) + dword(128)), u).failed())
        bss = unit(bytes(4), [(0, 1, DIR)], [("_var", 0, 2, 0, 3)], [(".bss", b"", [])])
        self.assertTrue(audit(image(dword(RDATA)), bss).failed())
        self.assertFalse(audit(image(dword(DATA)), bss).failed())

    def test_external_db_alias_thunk_and_unconfirmed_record(self):
        u = unit(bytes(4), [(0, 1, REL)], [("?Clear@Task@@QAEXXZ", 0, 0, 32, 2)])
        pe = image(dword(0) + b"\xe9" + dword(1))
        index = vr.Index()
        record = dict(
            name="Task_ClearAll",
            aliases=["Task_Clear"],
            kind="function",
            va=vr.hx(CODE + 10),
            status="hypothesis",
        )
        index.add_record(record)
        self.assertEqual(audit(pe, u, index=index).sites[0].status, "unproven")
        index = vr.Index()
        index.add_record(dict(record, status="confirmed-static"))
        r = audit(pe, u, index=index)
        self.assertTrue(r.failed())
        self.assertIn("direct JMP thunk to expected function", r.sites[0].review)

    def test_mixed_linkage(self):
        u = unit(bytes(8), [(0, 1, REL), (4, 2, REL)], [("_run", 0, 0, 32, 2), ("?run@@YAXXZ", 0, 0, 32, 2)])
        r = audit(image(dword(4) + dword(4)), u)
        self.assertTrue(all("C and C++" in s.review[0] for s in r.sites))

    def test_cross_tu_zero_filled_vtable_rejected(self):
        pe = image(dword(RDATA) + b"\xc3\xc3\xc3\xc3", rdata=dword(CODE + 4) + dword(CODE + 5))
        index = vr.Index()
        index.add_record(dict(name="Foo_vftable", class_name="Foo", kind="vtable", va=vr.hx(RDATA), status="confirmed-static"))
        def_o = obj(
            [(".text", b"\xc3", []), (".rdata", bytes(8), [])],
            [("_definer", 0, 1, 32, 2), ("??_7Foo@@6B@", 0, 2, 0, 2)],
        )
        def_u = vr.Unit("def.cpp", def_o, {def_o.symbols[2]: (CODE + 4, 1)})
        ref_u = unit(
            bytes(4),
            [(0, 1, DIR)],
            [("??_7Foo@@6B@", 0, 0, 0, 2)],
            name="ref.cpp",
            va=CODE,
        )
        r = audit(pe, def_u, ref_u, index=index)
        self.assertTrue(r.failed())
        self.assertEqual(r.function_results[vr.hx(CODE)]["status"], "failed")

    def test_cross_tu_secrel_non_tls_rejected(self):
        pe = image(dword(4) + b"\xc3")
        index = vr.Index()
        index.add_record(dict(name="not_tls", kind="global", va=vr.hx(DATA + 4096 + 4), status="confirmed-static"))
        def_o = obj(
            [(".text", b"\xc3", []), (".data", dword(0), [])],
            [("_definer", 0, 1, 32, 2), ("_not_tls", 0, 2, 0, 2)],
        )
        def_u = vr.Unit("def.cpp", def_o, {def_o.symbols[2]: (CODE + 4, 1)})
        ref_u = unit(
            bytes(4),
            [(0, 1, vr.SECREL)],
            [("_not_tls", 0, 0, 0, 2)],
            name="ref.cpp",
            va=CODE,
        )
        r = audit(pe, def_u, ref_u, index=index)
        self.assertTrue(r.failed())
        self.assertIn("SECREL requires .tls", r.sites[0].target_errors[0])

    def test_secrel_checks_competing_external_sections_but_respects_static_linkage(self):
        pe = image(dword(4) + b"\xc3")
        for storage, section, expected in [(2, ".data", "failed"), (2, ".tls$B", "verified"),
                                           (3, ".data", "verified")]:
            with self.subTest(storage=storage, section=section):
                ref = unit(bytes(4), [(0, 1, vr.SECREL)], [("_tlsVar", 0, 2, 0, storage)],
                           [(".tls$A", bytes(4), [])])
                other = obj([(".text", b"\xc3", []), (section, bytes(4), [])],
                            [("_other", 0, 1, 32, 2), ("_tlsVar", 0, 2, 0, 2)])
                provider = vr.Unit("other.cpp", other, {other.symbols[2]: (CODE + 4, 1)})
                result = audit(pe, ref, provider, index=anchor("tlsVar", DATA + 4096 + 4))
                self.assertEqual(result.sites[0].status, expected)

    def test_secrel_name_and_address_alone_do_not_prove_tls(self):
        ref = unit(bytes(4), [(0, 1, vr.SECREL)], [("_tlsVar", 0, 0, 0, 2)])
        result = audit(image(dword(4)), ref, index=anchor("tlsVar", DATA + 4096 + 4))
        self.assertEqual(result.sites[0].status, "unproven")
        self.assertTrue(result.failed(strict=True))

    def test_invalid_secrel_still_participates_in_global_binding(self):
        o = obj([(".text", bytes(8), [(0, 2, vr.SECREL), (4, 2, vr.SECREL)]), (".tls$A", bytes(4), [])],
                [FN, ("_other", 4, 1, 32, 2), ("_tlsVar", 0, 2, 0, 2)])
        u = vr.Unit("ref.cpp", o, {o.symbols[2]: (CODE, 4), o.symbols[3]: (CODE + 4, 4)})
        for offset in (8, 128):  # Wrong address inside .tls, then just outside it.
            with self.subTest(offset=offset):
                result = audit(image(dword(4) + dword(offset)), u, index=anchor("tlsVar", DATA + 4096 + 4))
                self.assertEqual([s.target_status for s in result.sites], ["verified", "failed"])
                self.assertTrue(all(s.binding_error and s.status == "failed" for s in result.sites))
                self.assertEqual([r["status"] for r in result.function_results.values()], ["failed", "failed"])

    def test_competing_comdat_zero_filled_vtable_rejected(self):
        pe = image(dword(RDATA) + b"\xc3\xc3", rdata=dword(CODE + 4) + dword(CODE + 5))
        index = vr.Index()
        index.add_record(dict(name="Foo_vftable", class_name="Foo", kind="vtable", va=vr.hx(RDATA), status="confirmed-static"))
        good_o = obj(
            [(".text", bytes(4), [(0, 1, DIR)]), (".rdata", bytes(8), [(0, 2, DIR), (4, 3, DIR)])],
            [("_caller", 0, 1, 32, 2), ("??_7Foo@@6B@", 0, 2, 0, 2), ("_v1", 0, 0, 32, 2), ("_v2", 0, 0, 32, 2)],
        )
        good_u = vr.Unit("good.cpp", good_o, {good_o.symbols[2]: (CODE, 4)})
        bad_o = obj(
            [(".text", b"\xc3", []), (".rdata", bytes(8), [])],
            [("_other", 0, 1, 32, 2), ("??_7Foo@@6B@", 0, 2, 0, 2)],
        )
        bad_u = vr.Unit("bad.cpp", bad_o, {bad_o.symbols[2]: (CODE + 4, 1)})
        r = audit(pe, good_u, bad_u, index=index)
        self.assertTrue(r.failed())
        self.assertEqual(r.function_results[vr.hx(CODE)]["status"], "failed")

    def test_cross_tu_vtable_slot_retains_caller_file_and_owner_file(self):
        pe = image(dword(RDATA) + b"\xc3\xc3", rdata=dword(CODE + 4))
        index = vr.Index()
        index.add_record(dict(name="Foo_vftable", class_name="Foo", kind="vtable", va=vr.hx(RDATA), status="confirmed-static"))
        def_o = obj(
            [(".text", b"\xc3", []), (".rdata", bytes(4), [(0, 0, DIR)])],
            [("_definer", 0, 1, 32, 2), ("??_7Foo@@6B@", 0, 2, 0, 2)],
        )
        def_u = vr.Unit("def.cpp", def_o, {def_o.symbols[2]: (CODE + 4, 1)})
        ref_u = unit(
            bytes(4),
            [(0, 1, DIR)],
            [("??_7Foo@@6B@", 0, 0, 0, 2)],
            name="ref.cpp",
            va=CODE,
        )
        r = audit(pe, def_u, ref_u, index=index)
        self.assertFalse(r.failed())
        vtable_slots = [s for s in r.sites if s.source == "vtable"]
        self.assertEqual(len(vtable_slots), 1)
        self.assertEqual(vtable_slots[0].file, "ref.cpp")
        self.assertEqual(vtable_slots[0].owner_file, "def.cpp")
        self.assertEqual(vtable_slots[0].status, "verified")

    def test_input_digest_ignores_crlf_vs_lf(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            p = root / "decomp/src/a.cpp"
            p.parent.mkdir(parents=True)
            p.write_bytes(b"int a();\nint b();\n")
            d_lf = vr.input_digest(root, [p], "AB" * 32)
            p.write_bytes(b"int a();\r\nint b();\r\n")
            d_crlf = vr.input_digest(root, [p], "AB" * 32)
            self.assertEqual(d_lf, d_crlf)

    def test_identifier_template_args_and_namespaced_vtable(self):
        # Template arguments/returns on non-template functions still demangle to Class_Method.
        sym = "?GetTowingLink@GameVehicle@@QAE?AU?$PtrHandle@VTowingLink@@@@XZ"
        self.assertEqual(vr.identifier(sym), "GameVehicle_GetTowingLink")
        # Template functions/classes themselves stay mangled.
        tpl = "?PushBack@?$PoolList@PAVGameVehicle@@$0BE@@@QAEXABQAVGameVehicle@@@Z"
        self.assertEqual(vr.identifier(tpl), tpl)
        # Namespaced vtables reverse @ segments while template vtables stay intact.
        self.assertEqual(vr.identifier("??_7bad_alloc@stdext@@6B@"), "stdext_bad_alloc")
        self.assertEqual(vr.identifier("??_7?$CommentaryBankPool@$0BE@@@6B@"), "?$CommentaryBankPool@$0BE@")
        # Exact decorated DB aliases take precedence over demangled identifier().
        u = unit(bytes(4), [(0, 1, REL)], [(sym, 0, 0, 32, 2)])
        idx = vr.Index()
        idx.add_record(dict(name="AltAlias", aliases=[sym], kind="function",
                            va=vr.hx(CODE + 8), status="confirmed-static"))
        r = audit(image(dword(4) + bytes(4) + b"\xc3"), u, index=idx)
        self.assertFalse(r.failed(True))
        self.assertEqual(r.sites[0].evidence, "function DB")

    def test_no_silent_skip(self):
        for rels in ([(0, 1, 99)], [(1, 1, DIR)], [(0, 1, REL), (0, 1, REL)]):
            with self.assertRaises(ValueError):
                audit(image(bytes(4)), unit(bytes(4), rels, [("_g", 0, 0, 0, 2)]))
        with self.assertRaises(ValueError):
            image(b"").read(DATA, 4)
        with self.assertRaisesRegex(ValueError, "SHA-256"):
            vr.Image(Path(__file__))


class SharedLifetimeTable(unittest.TestCase):
    def test_one_pure_slot_and_distinct_base_names(self):
        index = vr.Index.load([])
        tables = [r for r in index.records[0xEA5C30] if r["kind"] == "vtable"]
        self.assertEqual(len(tables), 1)
        table = tables[0]
        self.assertEqual(table["slot_count"], 1)
        self.assertEqual(len(table["slots"]), 1)
        slot = table["slots"][0]
        self.assertEqual((slot["index"], slot["name"], slot["va"]), (0, "_purecall", "0x00C28B85"))
        self.assertEqual(index.names["function", slot["name"]], {0xC28B85})
        for base in ("LuaModuleLifetime", "IActiveLifeBehaviour", "INetBase", "IZapTransitionTaskBase"):
            self.assertEqual(index.names["vtable", base], {0xEA5C30})

    @unittest.skipUnless(os.getenv("DSF_RELOC_LIVE") == "1", "set DSF_RELOC_LIVE=1 for dsf-build")
    def test_lifetime_provider_stops_before_next_table(self):
        paths = [vr.ROOT / "decomp/src/lua/lua_race_atlas_modules.cpp"]
        result = vr.verify(paths, Path(os.getenv("DSF_EXE", vr.DEFAULT_EXE)), jobs=1)
        uses = [s for s in result.sites if s.symbol == "??_7LuaModuleLifetime@@6B@"]
        self.assertTrue(uses)
        self.assertEqual(result.pe.read(0xEA5C30, 8), dword(0xC28B85) + dword(0xC5AE30))
        for site in uses:
            self.assertEqual((site.base, site.status), (0xEA5C30, "verified"))
            self.assertTrue(site.tables)
            for table in site.tables:
                self.assertEqual(table.provider["size"], 4)
                self.assertEqual([(s.va, s.target, s.symbol) for s in table.slots],
                                 [(0xEA5C30, 0xC28B85, "__purecall")])


class SpawnerAndZapTables(unittest.TestCase):
    lengths = {0xE2FF0C: 6, 0xE2FF24: 6, 0xE2FF8C: 7, 0xE2DDD0: 4, 0xE2E088: 4}

    @classmethod
    def setUpClass(cls):
        with (vr.ROOT / "symbols/vtables.jsonl").open(encoding="utf-8") as stream:
            cls.tables = {int(t["va"], 16): t for t in map(json.loads, stream)
                          if int(t["va"], 16) in cls.lengths}

    def test_slot_records_agree_with_function_ledger(self):
        with (vr.ROOT / "symbols/functions.jsonl").open(encoding="utf-8") as stream:
            names = {f["va"]: f["name"] for f in map(json.loads, stream)
                     if f["status"].startswith("confirmed-")}
        for va, count in self.lengths.items():
            table = self.tables[va]
            self.assertEqual(table["slot_count"], count)
            self.assertEqual(len(table["slots"]), count)
            for i, slot in enumerate(table["slots"]):
                self.assertEqual(slot["index"], i)
                self.assertEqual(int(slot["rva"], 16) + 0x400000, int(slot["va"], 16))
                self.assertEqual(names[slot["va"]], slot["name"])
        self.assertEqual(0xE2FF0C + 4 * self.tables[0xE2FF0C]["slot_count"], 0xE2FF24)

    @unittest.skipUnless(os.getenv("DSF_RELOC_LIVE") == "1", "set DSF_RELOC_LIVE=1 for dsf-build")
    def test_pe_words_and_compiled_base_tables(self):
        paths = [vr.ROOT / "decomp/src" / path for path in (
            "vehicle/felony_events_lists.cpp", "vehicle/player_analysis_felony.cpp",
            "zap/zap_camera_ctrls.cpp", "zap/zap_state.cpp", "zap/zap_lists_settings.cpp")]
        result = vr.verify(paths, Path(os.getenv("DSF_EXE", vr.DEFAULT_EXE)), jobs=3)
        for va, table in self.tables.items():
            expected = [int(slot["va"], 16) for slot in table["slots"]]
            self.assertEqual(result.pe.read(va, 4 * len(expected)), b"".join(map(dword, expected)))
        # Both spawner base providers must stop before the adjacent derived
        # table. Check each provider separately, including shared slots.
        for va, providers in ((0xE2FF0C, 2), (0xE2FF8C, 1), (0xE2DDD0, 3)):
            by_file = {}
            for site in result.sites:
                if site.source == "vtable" and site.owner_va == va:
                    by_file.setdefault(site.owner_file, []).append(site)
            self.assertEqual(len(by_file), providers, vr.hx(va))
            for path, sites in by_file.items():
                self.assertEqual([s.va for s in sites], [va + 4*i for i in range(self.lengths[va])], path)
                for site in sites:
                    self.assertEqual(site.target_status, "verified", (path, site.symbol, site.errors))


@unittest.skipUnless(os.getenv("DSF_RELOC_LIVE") == "1", "set DSF_RELOC_LIVE=1 for dsf-build")
class Live(unittest.TestCase):
    """Compile original and changed C++ in temporary directories, preserving
    the repository TUs. The original PE is immutable for both comparisons."""

    @classmethod
    def setUpClass(cls):
        cls.pe = vr.Image(Path(os.getenv("DSF_EXE", vr.DEFAULT_EXE)))
        cls.sizes = vr.match.load_size_map()

    def check(self, good, bad, expected):
        with tempfile.TemporaryDirectory() as td:
            path = Path(td) / "negative.cpp"
            for code in (good, bad):
                path.write_text(code, encoding="utf-8")
                if code == bad:
                    masked = vr.match.run_match(path)
                    self.assertTrue(masked["compile_ok"], masked)
                    self.assertTrue(all(r["exact"] for r in masked["results"]), masked)
                raw, listing = vr.compile_tu(path)
                u = vr.map_unit(path, vr.Coff(raw), listing, self.sizes)
                r = audit(self.pe, u)
                errors = [e for site in r.sites for e in site.errors]
                self.assertEqual(r.failed(), code == bad, errors)
                if code == bad:
                    self.assertTrue(any(expected in e for e in errors), errors)

    @staticmethod
    def extract(path, header, *addresses):
        text = (vr.ROOT / "decomp/src" / path).read_text(encoding="utf8")
        return f'#include "{header}"\n' + "\n".join(
            re.search(rf"// FUNCTION: DRIVER 0x{a:08X}.*?^}}", text, re.S | re.M)[0] for a in addresses
        )

    def test_float(self):
        good = self.extract("vehicle/game_vehicle_core.cpp", "vehicle/GameVehicleCore.h", 0x8D0070)
        self.check(good, good.replace("1.0f", "2.0f"), "payload")

    def test_string(self):
        good = '// FUNCTION: DRIVER 0x0074BEA0 SIZE 6\nconst char *format() { return "tvb"; }'
        self.check(good, good.replace("tvb", "bar"), "payload")

    def test_foo_bar(self):
        # Same VC9 code shape with the requested literal pair in a synthetic
        # image. The separate tvb/bar test compares to the untouched game.
        with tempfile.TemporaryDirectory() as td:
            path = Path(td) / "literal.cpp"
            pe = image(b"\xb8" + dword(RDATA) + b"\xc3", b"foo\0")
            for string in ("foo", "bar"):
                path.write_text(
                    f"// FUNCTION: DRIVER {vr.hx(CODE)} SIZE 6\n"
                    f'const char *format() {{ return "{string}"; }}',
                    encoding="utf-8",
                )
                raw, listing = vr.compile_tu(path)
                r = audit(pe, vr.map_unit(path, vr.Coff(raw), listing, {}))
                self.assertEqual(r.failed(True), string == "bar")
                self.assertEqual(r.sites[0].payload["obj"], (string.encode() + b"\0").hex())

    def test_global(self):
        good = """extern int width, height;
// FUNCTION: DRIVER 0x00BAAF30 SIZE 6
int get_w() { return width; }
// FUNCTION: DRIVER 0x00BAAF40 SIZE 6
int get_h() { return height; }
"""
        self.check(good, good.replace("return height", "return width"), "contradictory")

    def test_switch(self):
        good = self.extract("ui/frontend_singleplayer_hud.cpp", "ui/FrontendSingleplayerHud.h", 0x6CC860)
        self.check(good, good.replace("case 4:", "case 2: case 4:"), "wrong local destination")

    def viewport(self, same_tu):
        defs = [0x6C2F20, 0x6C3090] if same_tu else []
        good = self.extract(
            "render/scene_render_view.cpp", "render/SceneRenderView.h", 0x6C2EA0, 0x6C2EC0, *defs
        )
        self.check(
            good,
            good.replace("return SplitScreenViewport_GetWidth(", "return SplitScreenViewport_GetX("),
            "same TU expected" if same_tu else "contradictory",
        )

    def test_same_tu(self):
        self.viewport(True)

    def test_extern(self):
        self.viewport(False)


if __name__ == "__main__":
    unittest.main(verbosity=2)
