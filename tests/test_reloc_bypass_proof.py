"""Run offline with Python alone. Add --live to also run VC9 and match.py on dsf-build."""

import base64
import contextlib
import io
import json
from pathlib import Path
import struct
import subprocess
import sys
import tarfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch
import warnings

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import match
import reloc_bypass_proof as audit
import verify_relocs as vr

LIVE = "--live" in sys.argv
if LIVE:
    sys.argv.remove("--live")


def coff(code, relocations, literal=b"", prefix=b""):
    """Small i386 COFF with an auxiliary symbol and a nonzero .rdata symbol value."""
    strings = bytearray(4)

    def symbol(name, value, section, kind=0, storage=2, aux=0):
        field = struct.pack("<II", 0, len(strings))
        strings.extend(name.encode() + b"\0")
        return struct.pack("<8sIhHBB", field, value, section, kind, storage, aux)

    symbols = symbol(".text", 0, 1, storage=3, aux=1) + bytes(18)
    symbols += symbol("_probe", len(prefix), 1, 0x20)
    records = bytearray()
    for index, (off, name, kind) in enumerate(relocations, 3):
        records.extend(struct.pack("<IIH", off + len(prefix), index, kind))
        symbols += symbol(name, 2 if literal else 0, 2 if literal else 0)
    text = prefix + code
    data = b"\xaa\xbb" + literal
    relptr = 100 + len(text) + len(data)
    header = struct.pack("<HHIIIHH", 0x14C, 2, 0, relptr + len(records), len(symbols) // 18, 0, 0)
    header += struct.pack("<8s8xIII4xH2xI", b".text", len(text), 100, relptr, len(relocations), 0x60000020)
    header += struct.pack("<8s8xIII4xH2xI", b".rdata", len(data), 100 + len(text), 0, 0, 0x40000040)
    struct.pack_into("<I", strings, 0, len(strings))
    return header + text + data + records + symbols + strings


def offline_match(obj, original, va):
    """Execute the actual remote evaluator unchanged, supplying only its external inputs."""

    def compile_fixture(command, cwd, **kwargs):
        Path(cwd, "out.obj").write_bytes(obj)
        Path(cwd, "out.cod").write_text("; File fixture.cpp\n_probe PROC\n; Line 2\n_probe ENDP\n")
        return subprocess.CompletedProcess(command, 0, "", "")

    buf = io.BytesIO()
    with tarfile.open(fileobj=buf, mode="w:gz"):
        pass
    request = dict(
        tar_b64=base64.b64encode(buf.getvalue()).decode(),
        src_rel="fixture.cpp",
        flags=[],
        annos=[dict(va=hex(va), size=len(original), line=1)],
    )
    pe = SimpleNamespace(
        OPTIONAL_HEADER=SimpleNamespace(ImageBase=0x400000), get_data=lambda rva, size: original[:size]
    )
    capstone = SimpleNamespace(
        CS_ARCH_X86=0, CS_MODE_32=0, Cs=lambda *_: SimpleNamespace(disasm=lambda *_: ())
    )
    output = io.StringIO()
    with (
        patch.dict(sys.modules, pefile=SimpleNamespace(PE=lambda *a, **kw: pe), capstone=capstone),
        patch.object(subprocess, "run", compile_fixture),
        patch.object(sys, "stdin", io.StringIO(json.dumps(request))),
        contextlib.redirect_stdout(output),
        warnings.catch_warnings(),
    ):
        # The existing evaluator calls open(...).read() on both outputs without a with block.
        warnings.filterwarnings("ignore", r"unclosed file .*out\.(cod|obj)", ResourceWarning)
        exec(match.REMOTE_EVAL_PY, {})
    return json.loads(output.getvalue())["results"][0]


def extract(obj, va, original, data_va=0, data=b""):
    sections = [
        dict(va=hex(va), raw_offset="0", raw_size=len(original), virtual_size=len(original)),
        dict(va=hex(data_va), raw_offset=hex(len(original)), raw_size=len(data), virtual_size=len(data)),
    ]
    image = audit.Image(original + data, sections)
    functions = {"_probe": dict(va=va, size=len(original))}
    return audit.extract(obj, image, functions, "fixture.cpp")


def verify_both(raw, original, data, addresses):
    """Give both independent COFF parsers exactly the same code, PE and anchors."""
    code_va, data_va = 0x401000, 0x402000
    rows = extract(raw, code_va, original, data_va, data)
    audit.verify(rows, addresses)
    pe = object.__new__(vr.Image)
    pe.raw = original + data
    pe.base, pe.imports = 0x400000, {}
    pe.sections = {".text": (code_va, 4096, 0, len(original)),
                   ".rdata": (data_va, 4096, len(original), len(data))}
    obj = vr.Coff(raw)
    unit = vr.Unit("fixture.cpp", obj, {obj.functions()["_probe"]: (code_va, len(original))})
    index = vr.Index()
    for name, va in addresses.items():
        index.add_record(dict(name=name, va=vr.hx(va), status="confirmed-static", kind="global"))
    return rows, vr.Audit(pe, index).run([unit]).sites


# Same instruction bytes, offsets, symbol spellings and payloads seen in the VC9 proof.
# The test COFF is assembled in memory, without a compiler, game install or disassembler.
FIXTURES = {
    "callee": (
        0x006C2EA0,
        "8b0150e8e801000083c404c3",
        "8b0150e80000000083c404c3",
        [(4, "?SplitScreenViewport_GetY@@YAMH@Z", 20)],
        0x006C3090,
        b"",
        b"",
    ),
    "global": (
        0x00BAAF30,
        "a11ccb6e01c3",
        "a100000000c3",
        [(1, "?g_BackbufferHeight@@3HA", 6)],
        0x016ECB1C,
        b"",
        b"",
    ),
    "addend": (
        0x00BA9560,
        "a184c86e018a8077c86e01c3",
        "a1000000008a80feffffffc3",
        [(1, "?g_RenderStateStack_DepthA@@3HA", 6), (7, "?g_RenderStateStack_LayerA@@3PAEA", 6)],
        0x016EC877,
        b"",
        b"",
    ),
    "float": (
        0x008482B0,
        "d94164d84954d80de06be300c3",
        "d94164d84954d80d00000000c3",
        [(8, "__real@3f3538cd", 6)],
        0x00E36BE0,
        bytes.fromhex("cd38353f"),
        bytes.fromhex("af25643f"),
    ),
    "string": (
        0x0074BD80,
        "b88ca7e200c3",
        "b800000000c3",
        [(1, "??_C@_03BAHLAJNE@ttv?$AA@", 6)],
        0x00E2A78C,
        b"ttv\0",
        b"ttt\0",
    ),
}


class ProofTests(unittest.TestCase):
    def test_proof_rejects_incomplete_or_inconsistent_measurements(self):
        for change in (dict(byte_diffs=None), dict(byte_diffs=False), dict(compiled_size=4),
                       dict(fuzzy_pct=99), dict(status=None)):
            rows = [dict(va=hex(va), exact=True, status="EXACT MATCH", byte_diffs=0, symbol="_fn",
                         orig_size=5, compiled_size=5, fuzzy_pct=100) for va in audit.CASES]
            rows[0].update(change)
            response = json.dumps(dict(compile_ok=True, results=rows))
            with self.subTest(change=change), patch.object(audit, "retry_ssh", return_value=response), \
                    self.assertRaisesRegex(ValueError, "masked comparison failed"):
                audit.proof()

    def test_five_false_positives(self):
        addresses = audit.anchors()
        self.assertEqual(set(FIXTURES), {case[0] for case in audit.CASES.values()})
        for case, (va, orig, code, rels, target, payload, reference) in FIXTURES.items():
            with self.subTest(case=case):
                exe = bytes.fromhex(orig)
                obj = coff(bytes.fromhex(code), rels, payload)
                result = offline_match(obj, exe, va)
                self.assertEqual((result["status"], result["byte_diffs"]), ("EXACT MATCH", 0))
                self.assertEqual(result["reloc_count"], len(rels))
                rows = extract(obj, va, exe, target, reference)
                audit.verify(rows, addresses)
                self.assertEqual([r.status for r in rows], ["verified"] * (len(rels) - 1) + ["contradictory"])
                defect = rows[-1]
                self.assertEqual(defect.target_va_in_exe, target)
                self.assertEqual(defect.inline_addend, -2 if case == "addend" else 0)
                self.assertEqual(defect.symbol_name, rels[-1][1])
                self.assertEqual(defect.reloc_type, "REL32" if case == "callee" else "DIR32")
                self.assertTrue(defect.reason.startswith("literal" if payload else "anchor"))

    def test_unmasked_opcode_is_still_rejected(self):
        va, orig, code, rels, *_ = FIXTURES["global"]
        obj = coff(b"\xa3" + bytes.fromhex(code)[1:], rels)
        result = offline_match(obj, bytes.fromhex(orig), va)
        self.assertEqual((result["status"], result["byte_diffs"]), ("MISMATCH", 1))
        with self.assertRaisesRegex(ValueError, "unmasked bytes"):
            extract(obj, va, bytes.fromhex(orig))

    def test_signed_addends_and_cross_object_consistency(self):
        def use(addend, target):
            obj = coff(struct.pack("<i", addend), [(0, "_table", 6)], prefix=b"\xcc" * 3)
            (row,) = extract(obj, 0x400100, struct.pack("<I", target))
            self.assertEqual((row.offset, row.site_va), (3, 0x400100))
            return row

        rows = [use(4, 0x500004), use(-1, 0x4FFFFF)]
        rows[1].source = "other.cpp"
        audit.verify(rows, {})
        self.assertEqual([r.status for r in rows], ["unresolved"] * 2)
        rows.append(use(8, 0x500004))
        audit.verify(rows, {})
        self.assertEqual([r.status for r in rows], ["contradictory"] * 3)
        audit.verify(rows, {"table": 0x500000})
        self.assertEqual([r.status for r in rows], ["verified", "verified", "contradictory"])

    def test_relative_backwards_with_addend(self):
        for addend in (0, 4, 1, -1):
            obj = coff(b"\xe8" + struct.pack("<i", addend), [(1, "_callee", 20)])
            (row,) = extract(obj, 0x401000, b"\xe8" + struct.pack("<i", -0x105 + addend))
            audit.verify([row], {"callee": 0x400F00})
            self.assertEqual((row.target_va_in_exe, row.base), (0x400F00 + addend, 0x400F00))
            self.assertEqual(row.status, "contradictory" if addend else "verified")

    def test_shared_literal_addend_must_stay_within_payload(self):
        for addend in (0, 1, 3, 4, -1):
            with self.subTest(addend=addend):
                raw = coff(struct.pack("<i", addend), [(0, "??_C@_03fixture", 6)], b"abc\0")
                # Keep even the negative addend inside .rdata to isolate the extent check.
                (row,), (site,) = verify_both(raw, struct.pack("<I", 0x402001 + addend), b"!abc\0bad\0", {})
                valid = 0 <= addend < 4
                self.assertEqual(row.status, "verified" if valid else "contradictory")
                self.assertEqual(site.status, "verified" if valid else "failed")
                self.assertEqual(row.base, site.base)
                if not valid:
                    self.assertIn("addend", row.reason)
                    self.assertIn("addend", site.errors[0])

    def test_shared_anchor_evidence_and_binding_conflicts_are_independent(self):
        raw = coff(bytes(8), [(0, "_g_A", 6), (4, "_g_A", 6)], b"abcd")
        original = struct.pack("<II", 0x402000, 0x402004)
        for addresses in ({"g_A": 0x402000}, {}):
            rows, sites = verify_both(raw, original, b"abcdabcd", addresses)
            self.assertEqual([r.target_status for r in rows],
                             ["verified", "contradictory"] if addresses else ["unresolved"] * 2)
            self.assertEqual([s.target_status for s in sites],
                             ["verified", "failed"] if addresses else ["unproven"] * 2)
            self.assertTrue(all(r.record()["binding_error"] for r in rows))
            self.assertTrue(all(s.as_dict()["binding_error"] for s in sites))
            audit.verify(rows[:1], addresses)
            self.assertFalse(rows[0].binding_error)
            self.assertEqual(rows[0].status, "verified" if addresses else "unresolved")

    def test_literal_bytes_include_double_precision_and_string_terminator(self):
        for name, payload in [
            ("__real@401921fb54442d18", bytes.fromhex("182d4454fb211940")),
            ("??_C@_03fixture", b"abc\0"),
        ]:
            with self.subTest(name=name):
                obj = coff(bytes(4), [(0, name, 6)], payload)
                for data, expected in [
                    (payload, "verified"),
                    (payload[:-1] + b"x", "contradictory"),
                    (payload[:-1], "unresolved"),
                ]:
                    (row,) = extract(obj, 0x401000, struct.pack("<I", 0x500000), 0x500000, data)
                    self.assertEqual(row.status, expected)

    def test_unplaced_and_section_relative_are_preserved(self):
        obj = coff(bytes(12), [(0, "_table", 6), (4, "_tls", 11), (8, "_other", 99)])
        rows = audit.extract(obj, audit.Image(b"", []), {}, "unmapped.cpp")
        self.assertEqual([r.reloc_type for r in rows], ["DIR32", "SECREL", "0x0063"])
        self.assertTrue(all(r.target_va_in_exe is None and r.status == "unresolved" for r in rows))

    def test_section_relative_is_not_an_absolute_address(self):
        obj = coff(bytes(8), [(0, "_data", 7), (4, "_tls", 11)])
        data, tls = extract(obj, 0x401000, struct.pack("<II", 0x10100, 12))
        audit.verify([data, tls], {"data": 0x410100, "tls": 0x41000C})
        self.assertEqual((data.status, data.base), ("verified", 0x410100))
        self.assertEqual((tls.status, tls.base), ("unresolved", None))

    def test_retry_direct_and_wrapped_ssh_255(self):
        for code, output in [(255, b""), (1, b'{"error":"SSH/remote failed (255)"}')]:
            attempts = [
                subprocess.CompletedProcess([], code, output, b""),
                subprocess.CompletedProcess([], 0, b"success", b""),
            ]
            with (
                patch.object(subprocess, "run", side_effect=attempts),
                patch.object(audit.time, "sleep") as sleep,
            ):
                self.assertEqual(audit.retry_ssh(["ssh"]), b"success")
                sleep.assert_called_once_with(1)

    @unittest.skipUnless(LIVE, "pass --live for real match.py and cl9.sh")
    def test_live_controls_and_mutations(self):
        evidence = audit.proof()
        self.assertEqual(len(evidence), 10)
        for e in evidence:
            with self.subTest(case=e["case"], source=e["source"]):
                self.assertEqual((e["masked"], e["byte_diffs"]), ("EXACT MATCH", 0))
                self.assertFalse(any(r["binding_error"] for r in e["rows"]))
                bad = e["source"] == "defect.cpp"
                self.assertEqual(e["verification"], "FAIL" if bad else "PASS")
                if bad:
                    _, _, _, rels, target, *_ = FIXTURES[e["case"]]
                    (row,) = [r for r in e["rows"] if r["status"] == "contradictory"]
                    self.assertEqual((row["symbol_name"], row["target_va_in_exe"]), (rels[-1][1], target))
                    self.assertEqual(row["inline_addend"], -2 if e["case"] == "addend" else 0)


if __name__ == "__main__":
    unittest.main(verbosity=2)
