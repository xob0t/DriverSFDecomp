#!/usr/bin/env python3
"""Offline regression tests. All corruptions live in a temporary checkout."""
from __future__ import annotations

from contextlib import redirect_stderr, redirect_stdout
from copy import deepcopy
import hashlib
from io import StringIO
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import generate_dashboard as dashboard
from ci_reloc_evidence import join_reloc_evidence


class DashboardTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        for directory in ["builds", "progress", "docs", "decomp/src/core", "symbols", "bindings", "tools"]:
            (self.root / directory).mkdir(parents=True)
        for name in ("pc-1.04.json", "tu-atlas.jsonl", "compiler-flags.json"):
            shutil.copyfile(ROOT / "builds" / name, self.root / "builds" / name)
        for name in ("_ci_msvc.py", "audit_size_boundaries.py"):
            shutil.copyfile(ROOT / "tools" / name, self.root / "tools" / name)
        self.atlas = self.root / "builds/tu-atlas.jsonl"
        self.progress = self.root / "progress/matches.json"
        self.out = self.root / "reports"
        path = "decomp/src/core/test.cpp"
        self.cpp = self.root / path
        self.cpp.write_text(
            "// volatile noinline _ReadWriteBarrier\n"
            "// FUNCTION: DRIVER 0x00401000 SIZE 0x20\n"
            "__declspec(noinline) void f() { volatile int v; _ReadWriteBarrier(); }\n"
            "// FUNCTION: DRIVER 0x00401020\n"
            'void g() { /* noinline */ const char *s = "volatile"; }\n'
            "// FUNCTION: DRIVER 0x00401060\nvoid partial() {}\n", encoding="utf-8")
        (self.root / "docs/REMATCH.md").write_text(f"| 0x00401000 | f | {path} | reason |\n", encoding="utf-8")
        for name in ("symbols/fields", "symbols/globals", "symbols/vtables", "bindings/lua"):
            (self.root / (name + ".jsonl")).touch()
        symbols = [{"va": va, "name": name} for va, name in [
            ("0x00401000", "f"), ("0x00401020", "g</script>"), ("0x00401060", "partial"),
            ("0x00402000", "candidate"), ("0x00402010", "next")]]
        symbols.append(dict(va="0x00402012", name="label", classification="mid_function_label"))
        self.write_rows(self.root / "symbols/functions.jsonl", symbols)
        self.db = dict(target="Driver.exe (pc-1.04)", native_engine_total_funcs=18242,
                       native_engine_total_bytes=4117174, tracked_funcs=3, exact_match_funcs=2,
                       exact_match_bytes=87, perfect_match_pct_funcs=0.011,
                       perfect_match_pct_bytes=0.0021, fuzzy_match_pct_bytes=0.0023, functions={})
        self.functions = self.db["functions"]
        for va, size, exact in [("0x00401000", 32, True), ("0x00401020", 55, True), ("0x00401060", 10, False)]:
            self.functions[va] = dict(va=va, file=path, symbol="fn_" + va, orig_size=size, compiled_size=size,
                                      exact=exact, byte_diffs=0 if exact else 3,
                                      fuzzy_pct=100.0 if exact else 75.0)
        self.save()

    @staticmethod
    def write_rows(path, rows):
        path.write_text("".join(json.dumps(r) + "\n" for r in rows), encoding="utf-8")

    def save(self):
        self.progress.write_text(json.dumps(self.db), encoding="utf-8")

    def run_cli(self, *flags, error=None):
        stdout, stderr = StringIO(), StringIO()
        with redirect_stdout(stdout), redirect_stderr(stderr):
            code = dashboard.main(["--root", str(self.root), "--validate", *flags])
        if error:
            self.assertEqual(code, 1, stdout.getvalue() + stderr.getvalue())
            self.assertIn(error, stderr.getvalue())
        else:
            self.assertEqual(code, 0, stderr.getvalue())
        return stdout.getvalue()

    def add_baselines(self):
        # Two TUs, one zero-field function, one unproven call, one failed slot.
        first, second = "decomp/src/core/test.cpp", "decomp/src/core/other.cpp"
        body, tail = self.cpp.read_text().split("// FUNCTION: DRIVER 0x00401060")
        self.cpp.write_text(body)
        (self.root / second).write_text("// FUNCTION: DRIVER 0x00401060" + tail)
        self.functions["0x00401060"].update(file=second, exact=True, byte_diffs=0, fuzzy_pct=100.0)
        for row, symbol in zip(self.functions.values(), ("_f", "_g", "_partial"), strict=True):
            row["symbol"] = symbol
        self.db.update(exact_match_funcs=3, exact_match_bytes=97, perfect_match_pct_funcs=0.0164,
                       perfect_match_pct_bytes=0.0024, fuzzy_match_pct_bytes=0.0024)
        self.save()
        header = "decomp/include/core.h"
        (self.root / header).parent.mkdir()
        (self.root / header).touch()
        files = dashboard.read_sources(self.root)[1]
        records = {int(a, 16): r for a, r in self.functions.items()}
        inputs = dashboard.snapshot_inputs(self.root, files, records, "a"*40)
        raw = dict(verifier_version=dashboard.VERIFIER_VERSION, input_digest=inputs["input_digest"],
                   functions={
                       "0x00401000": dict(file=first, code_sites=0, vtable_deps=[], verified=0, unproven=0,
                                          failed=0, status="verified"),
                       "0x00401020": dict(file=first, code_sites=1, vtable_deps=[], verified=0, unproven=1,
                                          failed=0, status="unproven"),
                       "0x00401060": dict(file=second, code_sites=1, vtable_deps=["0x00DD0010"], verified=1,
                                          unproven=0, failed=0, status="failed")},
                   summary=dict(sha256=inputs["pe_sha256"], units=2, functions=3, sites=3,
                                counts=dict(call=dict(unproven=1), vtable=dict(verified=1),
                                            vtable_slot=dict(failed=1))),
                   sites=[])
        site = dashboard.verify_relocs.Site
        raw["sites"] = [
            site(first, 0x401020, 0x401021, "_call", 20, 0, 0xDD0010, ".text", kind="call",
                 owner_file=first, owner="_g", owner_va=0x401020).as_dict(),
            site(second, 0x401060, 0x401061, "_vt", 6, 0, 0xDD0010, ".rdata", kind="vtable",
                 evidence="vtable DB", owner_file=second, owner="_partial", owner_va=0x401060).as_dict(),
            site(second, 0x401060, 0xDD0010, "_f", 6, 0, 0x401000, ".text", kind="function_pointer",
                 source="vtable", owner_file=first, owner="_vt", owner_va=0xDD0010,
                 target_errors=["function DB expected 0x00402000"]).as_dict()]
        for s in raw["sites"]:
            s.update(binding_scope="", owner_section=2 if s["source"] == "vtable" else 1)
        raw["sites"][1]["providers"] = [
            dict(file=first, section=2, offset=0, symbol="_vt", scope="", size=4,
                 base="0x00DD0010", slots=["0x00DD0010"], status="failed", error="",
                 payload=dict(obj="00000000", pe="00104000"))]
        raw["sites"][1]["payload"] = raw["sites"][1]["providers"][0]["payload"]
        inputs["audit_sha256"] = hashlib.sha256(json.dumps(raw).encode()).hexdigest()
        self.raw, self.inputs, self.records = raw, inputs, records
        def warnings(source):
            return dict(exit=0, ms=1, log=f"{source}\ncore.h(1) : warning C4099: test")

        units = [dict(path=header, w3=warnings("unit0000.cpp"))]
        for index, path in enumerate((first, second), 1):
            coff = dict(definitions=[], undefined={}, sections=[
                dict(index=1, name=".text", size=128, flags=0, relocations=1),
                dict(index=2, name=".rdata", size=4, flags=0, relocations=1),
                dict(index=3, name=".text", size=32, flags=0, relocations=0)])
            units.append(dict(path=path, w3=warnings(Path(path).name),
                              compile=dict(exit=0, ms=1, log=Path(path).name),
                              object=f"unit{index:04d}.obj", coff=coff))
        units[1]["coff"]["definitions"] = [
            dict(name="_vt", section=2, value=0, binding="external", function=False),
            dict(name="_g", section=1, value=0, binding="external", function=True)]
        units[2]["coff"]["definitions"] = [
            dict(name="_partial", section=1, value=0, binding="external", function=True)]
        for unit in units[1:]:
            unit["coff"]["definitions"].append(dict(name="_f", section=3, value=0, binding="external", function=True))
        for unit in units:
            dashboard.ci_diag.compile_diagnostics(self.root, unit)
        call = dict(section=1, section_offset=1, type=20, caller="0x00401020", offset=1, target="0x00DD0010")
        units[1]["coff"]["undefined"] = {"_call": [call], "_h": []}
        units[2]["coff"]["undefined"] = {"_call": []}
        config = dashboard.load(self.root / "builds/compiler-flags.json")
        self.raw_ci = dict(
            compiler=config["compiler"], flags=config["flags"], link_flags=dashboard.ci_diag.LINK_FLAGS.copy(),
            input_sha256=dashboard.ci_diag.inputs(self.root)[2],
            analysis_sha256=dashboard.ci_diag.analysis_hashes(self.root),
            binary_sha256=inputs["pe_sha256"], units=units, resolved={}, coalescible={},
            summary=dict(headers=1, headers_failed=0, tus=2, objects=2, warnings=3, warning_codes={"C4099": 3}, duplicates=1,
                         sections=6, definitions=5, comdats=0, external_names=4, resolved=0, coalescible=0,
                         unresolved=2, categories={"matched_va_mismatch": 1, "import": 1}),
            link=dict(exit=96, ms=1, codes=dict(LNK2005=1, LNK2001=2, LNK2019=1, LNK1120=1), unresolved_pairs=3,
                      log="unit0001.obj : error LNK2005: _f already defined in unit0002.obj\n"
                          "unit0001.obj : error LNK2019: unresolved external symbol _call referenced in function _g\n"
                          "unit0002.obj : error LNK2001: unresolved external symbol _call\n"
                          "unit0001.obj : error LNK2001: unresolved external symbol _h\n"
                          "probe.dll : fatal error LNK1120: 2 unresolved externals"),
            duplicates={"_f": [dict(path=p, binding="external", section=3, size=32)
                               for p in (first, second)]},
            unresolved={"_call": dict(category="matched_va_mismatch", referrers=sorted([first, second]),
                                      evidence="relocation", targets=[dict(va=call["target"])]),
                        "_h": dict(category="import", referrers=[first], evidence="name_only", targets=[])}, failures=["LNK2005 _f"])
        self.raw_ci["relocation_evidence"] = self.ci_evidence(self.raw_ci)
        paired = dict(inputs, ci_report_sha256=hashlib.sha256(json.dumps(self.raw_ci).encode()).hexdigest())
        reloc = dashboard.compact_reloc(raw, paired, records)
        ci = dashboard.compact_ci(self.raw_ci, paired, self.root, audit=raw)
        self.reloc = self.root / "reloc.json"
        self.ci = self.root / "ci.json"
        self.reloc.write_text(json.dumps(reloc))
        self.ci.write_text(json.dumps(ci))
        self.flags = ("--reloc-baseline", str(self.reloc), "--ci-baseline", str(self.ci))

    def ci_evidence(self, report):
        return dict(join_reloc_evidence(report, self.raw), verifier_version=self.raw["verifier_version"],
                    input_digest=self.raw["input_digest"], report_sha256=self.inputs["audit_sha256"])

    def report(self, *extra):
        self.run_cli(*self.flags, "--out-dir", str(self.out), *extra)
        return dashboard.load(self.out / "dashboard.json")

    def capture_pair(self, raw_ci, audit=None, commit="a"*40):
        paths = self.root / "audit.json", self.root / "raw-ci.json"
        paths[0].write_bytes(audit if audit is not None else json.dumps(self.raw).encode())
        paths[1].write_text(json.dumps(raw_ci), encoding="utf-8")
        with patch.object(subprocess, "check_output", side_effect=[commit, b""]):
            dashboard.capture_baselines(self.root, paths)
        return self.root / "progress/baselines"

    def test_validate_only_and_partial_fuzzy(self):
        self.assertIn("0.0023% fuzzy", self.run_cli())
        self.assertEqual([self.progress], list(self.progress.parent.iterdir()))
        report = dashboard.build_report(self.root)
        self.assertEqual(len(report["bands"]), 28)
        self.assertEqual(report["summary"]["active_bands"], 1)
        self.assertEqual(report["history"], [])
        self.assertEqual(report["summary"]["fuzzy_only_funcs"], 1)
        self.assertEqual(report["summary"]["fuzzy_only_bytes"], 10)
        self.assertEqual(report["summary"]["fuzzy_weighted_bytes"], 94.5)
        self.assertEqual(report["relocations"]["status"], "unknown")
        self.assertEqual(report["relocations"]["coverage"]["unknown"], dict(funcs=2, bytes=87))
        self.assertEqual(report["relocations"]["fields"], "unknown")
        self.assertEqual(report["ci"]["warning_count"], "unknown")
        self.assertEqual(report["ci"]["link_status"], "unknown")
        self.assertEqual(report["regressions"]["status"], "unknown")
        b = report["bands"][0]
        self.assertEqual((b["matched_funcs"], b["matched_bytes"], b["average_bytes"]), (2, 87, 43.5))
        self.assertEqual((b["remaining_funcs"], b["remaining_bytes"]), (410, 48731))
        self.assertEqual(b["largest"][0]["va"], "0x00401020")
        self.assertEqual(b["clusters"][0]["candidate_funcs"], 2)
        self.assertEqual(b["clusters"][0]["lead_va"], "0x00402000")
        self.assertEqual(len(b["clusters"]), 1)
        tu = report["subsystems"][0]["tus"][0]
        self.assertEqual(tu["indicators"], dict.fromkeys(dashboard.FLAGS, 1))
        self.assertEqual(tu["rematch_lines"], [1])
        self.assertEqual(tu["ci"]["readiness"], "unknown")
        self.assertEqual(tu["reloc_status"], "unknown")

    def test_full_audit_and_code_only(self):
        self.add_baselines()
        report = self.report()
        r = report["relocations"]
        self.assertEqual(r["status"], "measured")
        self.assertEqual((r["verifier_version"], r["input_digest"]), (4, self.raw["input_digest"]))
        self.assertEqual(r["coverage"], dict(verified=dict(funcs=1, bytes=32), unproven=dict(funcs=1, bytes=55),
                                             failed=dict(funcs=1, bytes=10), unknown=dict(funcs=0, bytes=0)))
        self.assertEqual(r["code_coverage"]["verified"], dict(funcs=2, bytes=42))
        self.assertEqual(r["no_relocations"], 1)
        self.assertEqual(r["contradictory_symbols"], 0)
        self.assertEqual(r["fields"], dict(verified=1, unproven=1, failed=1))
        self.assertEqual(report["subsystems"][0]["relocations"], r["coverage"])
        self.assertEqual(report["bands"][0]["relocations"], r["coverage"])
        r["coverage"]["verified"]["bytes"] += 1
        with self.assertRaisesRegex(ValueError, "coverage totals disagree"):
            dashboard.reconcile(report)

    def test_source_drift_invalidates_all_relocations_and_link(self):
        self.add_baselines()
        self.cpp.write_text(self.cpp.read_text() + "// changed\n")
        report = self.report()
        r = report["relocations"]
        self.assertEqual(r["status"], "unknown")
        self.assertIn("input_digest", r["reason"])
        self.assertEqual(r["coverage"]["unknown"], dict(funcs=3, bytes=97))
        self.assertEqual(r["coverage"]["failed"], dict(funcs=0, bytes=0))
        self.assertEqual(r["fields"], "unknown")
        self.assertEqual(report["ci"]["status"], "unknown")
        self.assertEqual(report["ci"]["unresolved_total"], "unknown")
        self.assertIn("unknown", (self.out / "PROGRESS.md").read_text(encoding="utf-8"))
        (self.root / "decomp/include/core.h").write_text("// changed\n")
        self.assertEqual(self.report()["relocations"]["coverage"]["unknown"]["funcs"], 3)

    def test_old_empty_sites_report_after_source_rename(self):
        self.add_baselines()
        old = dict(summary=dict(sha256=self.inputs["pe_sha256"], units=2, functions=3, sites=0, counts={}),
                   sites=[])
        self.cpp.write_text(self.cpp.read_text().replace("void f()", "void moved()"))
        inputs = dashboard.snapshot_inputs(self.root, dashboard.read_sources(self.root)[1], self.records, "b"*40)
        self.assertNotEqual(inputs["input_digest"], self.inputs["input_digest"])
        with self.assertRaisesRegex(ValueError, "verifier_version"):
            dashboard.compact_reloc(old, inputs, self.records)
        with self.assertRaisesRegex(ValueError, "input_digest"):
            dashboard.compact_reloc(self.raw, inputs, self.records)
        old.update(verifier_version=dashboard.VERIFIER_VERSION, input_digest=inputs["input_digest"])
        with self.assertRaisesRegex(ValueError, "function inventory"):
            dashboard.compact_reloc(old, inputs, self.records)
        self.assertEqual(self.report()["relocations"]["coverage"]["unknown"], dict(funcs=3, bytes=97))

    def test_relocation_provenance_capture_and_loading(self):
        self.add_baselines()
        original = dashboard.load(self.reloc)
        for key, value in [("verifier_version", None), ("verifier_version", 1), ("verifier_version", 2),
                           ("verifier_version", 3.0), ("input_digest", None), ("input_digest", "0"*64)]:
            with self.subTest(key=key, value=value):
                raw, baseline = deepcopy(self.raw), dict(original)
                for obj in (raw, baseline):
                    if value is None:
                        obj.pop(key)
                    else:
                        obj[key] = value
                with self.assertRaisesRegex(ValueError, key):
                    dashboard.compact_reloc(raw, self.inputs, self.records)
                self.reloc.write_text(json.dumps(baseline))
                r = self.report()["relocations"]
                self.assertEqual(r["status"], "unknown")
                self.assertIn(key, r["reason"])
                self.assertEqual(r["coverage"]["unknown"], dict(funcs=3, bytes=97))
                self.assertEqual(r["code_coverage"], r["coverage"])
                self.assertEqual((r["covered_tus"], r["fields"], r["verified_pct_bytes"]), (0, "unknown", "unknown"))
        self.reloc.write_text(json.dumps(original))
        with patch.object(dashboard, "VERIFIER_VERSION", 5):
            with self.assertRaisesRegex(ValueError, "verifier_version"):
                dashboard.compact_reloc(self.raw, self.inputs, self.records)
            self.assertIn("verifier_version", self.report()["relocations"]["reason"])

    def test_relocation_digest_binds_ledger_symbols_and_headers(self):
        self.add_baselines()
        for path in (self.progress, self.root / "symbols/globals.jsonl", self.root / "decomp/include/core.h"):
            with self.subTest(path=path):
                original = path.read_bytes()
                path.write_bytes(original + b"\n")
                self.assertIn("input_digest", self.report()["relocations"]["reason"])
                path.write_bytes(original)

    def test_capture_reloc_cli_rejects_stale_and_partial_without_writing(self):
        self.add_baselines()
        path = self.root / "audit.json"
        folder = self.root / "progress/baselines"

        def capture(raw, error=None):
            path.write_text(json.dumps(raw))
            output = StringIO()
            with redirect_stderr(output), patch.object(subprocess, "check_output", side_effect=["a"*40, b""]):
                code = dashboard.main(["--root", str(self.root), "--capture-reloc", str(path)])
            self.assertEqual(code, int(bool(error)), output.getvalue())
            if error:
                self.assertIn(error, output.getvalue())

        partial = deepcopy(self.raw)
        del partial["functions"]["0x00401000"]
        capture(partial, "function inventory")
        self.assertFalse(folder.exists())
        capture(self.raw)
        baseline = folder / "reloc-baseline.json"
        expected = dashboard.load(self.reloc)
        del expected["ci_report_sha256"]
        self.assertEqual(dashboard.load(baseline), expected)
        self.reloc.write_bytes(baseline.read_bytes())
        report = self.report()
        self.assertEqual(report["relocations"]["status"], "measured")
        self.assertEqual(report["ci"]["status"], "unknown")
        self.assertIn('"0x00401060": [10, 1, 0, 0, 0, 0, 0, ["0x00DD0010"]]', baseline.read_text())
        self.assertEqual([baseline], list(folder.iterdir()))
        before = baseline.read_bytes()
        self.cpp.write_text(self.cpp.read_text().replace("void f()", "void moved()"))
        capture(self.raw, "input_digest")
        self.assertEqual(baseline.read_bytes(), before)

    def test_capture_rejects_stale_ci_analysis_sha256(self):
        self.add_baselines()
        reloc_path = self.root / "audit.json"
        ci_path = self.root / "ci.json"
        reloc_path.write_text(json.dumps(self.raw))
        stale_ci = deepcopy(self.raw_ci)
        stale_ci["analysis_sha256"]["symbols/functions.jsonl"] = "0" * 64
        ci_path.write_text(json.dumps(stale_ci))
        output = StringIO()
        with redirect_stderr(output), patch.object(subprocess, "check_output", side_effect=["a" * 40, b""]):
            code = dashboard.main(["--root", str(self.root), "--capture-baselines", str(reloc_path), str(ci_path)])
        self.assertEqual(code, 1)
        self.assertIn("stale CI analysis fingerprints", output.getvalue())

    def test_capture_binds_join_to_actual_audit_bytes_and_replays_coverage(self):
        self.add_baselines()
        audit = json.dumps(self.raw, indent=2).encode("utf-16")
        digest = hashlib.sha256(audit).hexdigest()
        evidence = self.raw_ci["relocation_evidence"]
        self.assertEqual(evidence["summary"]["joined_sites"], 1)
        evidence["report_sha256"] = digest
        folder = self.capture_pair(self.raw_ci, audit)
        ci_digest = hashlib.sha256((self.root / "raw-ci.json").read_bytes()).hexdigest()
        before = {p: p.read_bytes() for p in folder.iterdir()}
        for key, value in (("verifier_version", 3), ("verifier_version", 4.0), ("input_digest", "a"*64),
                           ("report_sha256", self.inputs["audit_sha256"]),
                           ("summary", dict(evidence["summary"], joined_sites=0))):
            with self.subTest(key=key, value=value):
                stale = dict(self.raw_ci, relocation_evidence=dict(evidence, **{key: value}))
                with self.assertRaisesRegex(ValueError, "CI relocation evidence"):
                    self.capture_pair(stale, audit)
                self.assertEqual({p: p.read_bytes() for p in folder.iterdir()}, before)
        self.assertEqual({json.loads(data)["audit_sha256"] for data in before.values()}, {digest})
        self.assertEqual({json.loads(data)["ci_report_sha256"] for data in before.values()}, {ci_digest})

    def test_bad_ci_evidence_cannot_replace_either_baseline(self):
        self.add_baselines()
        folder = self.capture_pair(self.raw_ci)
        before = {p: p.read_bytes() for p in folder.iterdir()}
        log = self.raw_ci["link"]["log"]
        lines, fatal = log.rsplit("\n", 1)
        for change, error in [
            (lambda r: r.pop("relocation_evidence"), "CI relocation evidence"),
            (lambda r: r["relocation_evidence"].pop("report_sha256"), "CI relocation evidence"),
            (lambda r: r.pop("link_flags"), "link_flags"),
            (lambda r: r.update(link_flags=["/FORCE"]), "link_flags"),
            (lambda r: r.pop("link"), "missing CI link"),
            (lambda r: r.update(link=None), "link status"),
            (lambda r: r["link"].update(exit=0), "exit status"),
            (lambda r: r["link"].update(exit=-1), "exit status"),
            (lambda r: r["link"].update(exit=True), "LINK"),
            (lambda r: r["link"].pop("exit"), "LINK"),
            (lambda r: r["link"].update(log=lines), "LNK1120"),
            (lambda r: r["link"].update(log=log + "\n" + fatal), "LNK1120"),
            (lambda r: r["link"].update(log=log.replace(": 2 ", ": 3 ")), "LNK1120"),
            (lambda r: r["link"].update(log=log.replace(": 2 ", ": 2.0 ")), "LNK1120"),
            (lambda r: r["link"].update(log=log.replace("fatal error", "warning")), "LNK1120"),
            (lambda r: r["link"]["codes"].update(LNK1120=True), "codes"),
            (lambda r: r["link"]["codes"].update(LNK2005=0), "codes"),
            (lambda r: r["link"].update(unresolved_pairs=2), "unresolved_pairs"),
            (lambda r: r["failures"].append("COFF/link disagreement on unresolved (2): _call, _h"), "disagreement"),
        ]:
            raw = deepcopy(self.raw_ci)
            change(raw)
            with self.subTest(error=error, link=raw.get("link")):
                with self.assertRaisesRegex(ValueError, error):
                    self.capture_pair(raw, commit="b"*40)
                self.assertEqual({p: p.read_bytes() for p in folder.iterdir()}, before)

    def test_capture_accepts_only_replayed_link_disagreements(self):
        self.add_baselines()
        raw = self.raw_ci
        link = raw["link"]
        link["log"] = link["log"].replace("unit0001.obj : error LNK2001: unresolved external symbol _h\n", "")
        link["log"] = link["log"].replace(": 2 unresolved", ": 1 unresolved")
        link["codes"]["LNK2001"] = 1
        link["unresolved_pairs"] = 2
        with self.assertRaisesRegex(ValueError, "missing unresolved pairs"):
            self.capture_pair(raw)
        self.assertFalse((self.root / "progress/baselines").exists())
        raw["failures"] = ["LINK missing unresolved pairs (1): decomp/src/core/test.cpp _h",
                           "COFF/link disagreement on unresolved (1): _h", "LNK2005 _f"]
        self.capture_pair(raw)
        ci = dashboard.build_report(self.root)["ci"]
        self.assertEqual((ci["status"], ci["unresolved_total"], ci["link_unresolved_total"]), ("measured", 2, 1))

    def test_success_and_duplicate_only_link_need_no_lnk1120(self):
        self.add_baselines()
        raw = self.raw_ci
        raw["unresolved"].clear()
        for unit in raw["units"][1:]:
            unit["coff"]["undefined"].clear()
        raw["summary"].update(unresolved=0, categories={})
        raw["relocation_evidence"] = self.ci_evidence(raw)
        duplicate = raw["link"]["log"].splitlines()[0]
        raw["link"] = dict(exit=145, ms=1, codes=dict(LNK2005=1, LNK1169=1), unresolved_pairs=0,
                           log=duplicate + "\nLINK : fatal error LNK1169: one or more multiply defined symbols found")
        self.capture_pair(raw)
        ci = dashboard.build_report(self.root)["ci"]
        self.assertEqual((ci["link_status"], ci["link_unresolved_total"]), ("failed", 0))
        raw.update(duplicates={}, failures=[], link=dict(exit=0, ms=1, codes={}, unresolved_pairs=0, log=""))
        raw["units"][2]["coff"]["definitions"].pop()
        raw["summary"].update(duplicates=0, definitions=4)
        self.capture_pair(raw)
        ci = dashboard.build_report(self.root)["ci"]
        self.assertEqual((ci["link_status"], ci["link_unresolved_total"]), ("passed", 0))
        raw["link"]["exit"] = 1
        with self.assertRaisesRegex(ValueError, "failed unexpectedly"):
            self.capture_pair(raw)

    def test_capture_rejects_mixed_compiler_and_provider_inventories(self):
        self.add_baselines()
        for change, error in [
            (lambda r: r.update(flags=["/Od"]), "compiler"),
            (lambda r: r.update(compiler={}), "compiler"),
            (lambda r: r["units"][1].update(coff=None), "COFF"),
            (lambda r: r["units"][1]["coff"]["definitions"][0].update(value=1), "provider"),
            (lambda r: r["units"][1]["coff"]["definitions"][0].update(binding="static"), "provider"),
            (lambda r: r["units"][2]["coff"]["definitions"].append(
                dict(name="_vt", binding="external", section=2, value=0, function=False)), "provider"),
        ]:
            raw = deepcopy(self.raw_ci)
            change(raw)
            if error == "provider":
                # Rejoin the changed COFF definitions so the independent provider check runs.
                raw["relocation_evidence"] = self.ci_evidence(raw)
            with self.subTest(error=error), self.assertRaisesRegex(ValueError, error):
                self.capture_pair(raw)
            self.assertFalse((self.root / "progress/baselines").exists())
        # A same-spelled static in another TU is not an external competitor.
        self.raw_ci["units"][2]["coff"]["definitions"].append(
            dict(name="_vt", binding="static", section=2, value=0, function=False))
        self.raw_ci["summary"]["definitions"] += 1
        self.capture_pair(self.raw_ci)

    def test_separately_valid_snapshots_cannot_mix_commits_or_audits(self):
        self.add_baselines()
        folder = self.capture_pair(self.raw_ci)
        self.reloc.write_bytes((folder / "reloc-baseline.json").read_bytes())
        for commit, audit in (("b"*40, None), ("a"*40, json.dumps(self.raw, indent=1).encode())):
            with self.subTest(commit=commit):
                if audit is not None:
                    self.raw_ci["relocation_evidence"]["report_sha256"] = hashlib.sha256(audit).hexdigest()
                self.capture_pair(self.raw_ci, audit, commit)
                self.assertEqual(dashboard.build_report(self.root)["ci"]["status"], "measured")
                self.ci.write_bytes((folder / "ci-baseline.json").read_bytes())
                report = self.report()
                self.assertEqual(report["relocations"]["status"], "measured")
                self.assertEqual(report["ci"]["status"], "unknown")
                self.assertIn("different capture", report["ci"]["reason"])
                self.assertEqual(report["ci"]["link_status"], "unknown")
                self.assertTrue(all(tu["ci"]["readiness"] == "unknown"
                                    for group in report["subsystems"] for tu in group["tus"]))

    def test_prior_dashboard_cannot_mix_captures_for_regressions(self):
        self.add_baselines()
        previous = self.report()
        previous["ci"]["warning_count"] = 0
        path = self.root / "previous.json"
        for key, value in (("snapshot_commit", "b"*40), ("ci_report_sha256", None), ("ci_report_sha256", "bad"),
                           ("audit_sha256", None), ("audit_sha256", "z"*64)):
            prior = deepcopy(previous)
            if key == "snapshot_commit":
                prior["ci"][key] = value
            else:
                for section in ("ci", "relocations"):
                    if value is None:
                        del prior[section][key]
                    else:
                        prior[section][key] = value
            with self.subTest(key=key, value=value):
                path.write_text(json.dumps(prior))
                diff = self.report("--prev-dashboard", str(path))["regressions"]
                self.assertEqual(diff["unknown"], ["relocations", "CI"] if key == "audit_sha256" else ["CI"])
                self.assertEqual(diff["changes"], [])

    def test_same_commit_and_audit_do_not_identify_the_ci_report(self):
        self.add_baselines()
        folder = self.capture_pair(self.raw_ci)
        self.reloc.write_bytes((folder / "reloc-baseline.json").read_bytes())
        header = self.raw_ci["units"][0]
        header["w3"] = dict(exit=0, ms=1, log="unit0000.cpp")
        dashboard.ci_diag.compile_diagnostics(self.root, header)
        self.raw_ci["summary"].update(warnings=2, warning_codes={"C4099": 2})
        self.capture_pair(self.raw_ci)
        self.ci.write_bytes((folder / "ci-baseline.json").read_bytes())
        self.assertEqual(dashboard.build_report(self.root)["ci"]["warning_count"], 2)
        self.assertEqual(self.report()["ci"]["status"], "unknown")
        for path in (self.reloc, self.ci):
            compact = dashboard.load(path)
            del compact["ci_report_sha256"]
            path.write_text(json.dumps(compact))
        report = self.report()
        self.assertEqual(report["relocations"]["status"], "measured")
        self.assertEqual(report["ci"]["status"], "unknown")
        self.assertEqual(report["ci"]["warning_count"], "unknown")

    def test_both_compact_reports_require_valid_paired_hashes(self):
        self.add_baselines()
        original = {p: dashboard.load(p) for p in (self.reloc, self.ci)}
        for key in ("audit_sha256", "ci_report_sha256"):
            for paths in ((self.reloc,), (self.ci,), (self.reloc, self.ci)):
                for value in (None, "z"*64, 12):
                    with self.subTest(key=key, files=[p.name for p in paths], value=value):
                        for path, snapshot in original.items():
                            compact = dict(snapshot)
                            if path in paths:
                                if value is None:
                                    del compact[key]
                                else:
                                    compact[key] = value
                            path.write_text(json.dumps(compact))
                        report = dashboard.build_report(self.root, reloc_baseline=self.reloc, ci_baseline=self.ci)
                        self.assertEqual(report["ci"]["status"], "unknown")
                        self.assertEqual(report["ci"]["link_status"], "unknown")
                        if self.reloc not in paths or (key == "ci_report_sha256" and value is None):
                            self.assertEqual(report["relocations"]["status"], "measured")

    def test_v3_history_cannot_be_promoted_by_relabeling_the_version(self):
        self.add_baselines()
        previous = self.report()
        self.assertIn("verifier v4", (self.out / "PROGRESS.md").read_text(encoding="utf-8"))
        previous_path = self.root / "previous.json"
        original = self.reloc.read_bytes()
        legacy = json.loads(original)
        legacy.pop("audit_sha256", None)
        legacy.pop("ci_report_sha256", None)
        legacy.pop("physical_field_count", None)
        legacy["verifier_version"] = 3
        data = json.dumps(legacy).encode()
        self.reloc.write_bytes(data)
        with patch.object(dashboard, "ARCHIVED_V3", hashlib.sha256(data).hexdigest()):
            historical = self.report()["relocations"]
            self.assertEqual(historical["status"], "unknown")
            self.assertEqual(historical["previous_audit"]["verifier_version"], 3)
            self.assertEqual(historical["coverage"]["unknown"], dict(funcs=3, bytes=97))
        legacy["verifier_version"] = 4
        self.reloc.write_text(json.dumps(legacy))
        self.assertEqual(self.report()["relocations"]["status"], "unknown")
        self.reloc.write_bytes(original)
        for key in ("input_digest", "audit_sha256"):
            prior = deepcopy(previous)
            prior["relocations"][key] = "unknown"
            previous_path.write_text(json.dumps(prior))
            self.assertIn("relocations", self.report("--prev-dashboard", str(previous_path))["regressions"]["unknown"])

    def test_historical_join_rejects_downgraded_v4_sites(self):
        self.add_baselines()
        legacy = dict(self.raw, verifier_version=3)
        with self.assertRaisesRegex(ValueError, "v3"):
            dashboard.compact_reloc(legacy, self.inputs, self.records, historical=True)
        for site in legacy["sites"]:
            for key in ("binding_scope", "owner_scope", "owner_section", "owner_offset", "providers"):
                del site[key]
        result = dashboard.compact_reloc(legacy, self.inputs, self.records, historical=True)
        self.assertEqual(result["verifier_version"], 3)
        self.assertEqual(result["coverage"]["failed"]["bytes"], 10)

    def test_changes_during_capture_do_not_replace_snapshots(self):
        self.add_baselines()
        compact = dashboard.compact_ci

        def change_inputs(*args, **kwargs):
            result = compact(*args, **kwargs)
            path.write_bytes(original + b"\n")
            return result

        for path in (self.cpp, self.root / "tools/_ci_msvc.py", self.root / "symbols/fields.jsonl"):
            original = path.read_bytes()
            with self.subTest(path=path), patch.object(dashboard, "compact_ci", side_effect=change_inputs):
                with self.assertRaisesRegex(ValueError, "inputs changed"):
                    self.capture_pair(self.raw_ci)
                self.assertFalse((self.root / "progress/baselines").exists())
            path.write_bytes(original)

    def test_changes_during_dashboard_generation_prevent_output(self):
        self.add_baselines()
        for path in (self.cpp, self.root / "tools/_ci_msvc.py", self.root / "symbols/fields.jsonl"):
            original = path.read_bytes()
            def change_inputs(root):
                path.write_bytes(original + b"\n")
                return []
            with self.subTest(path=path), patch.object(dashboard, "history", side_effect=change_inputs):
                self.run_cli(*self.flags, "--out-dir", str(self.out), error="inputs changed")
                self.assertFalse(self.out.exists())
            path.write_bytes(original)

    def test_ci_readback_checks_worker_and_analysis_fingerprints(self):
        self.add_baselines()
        worker = self.root / "tools/_ci_msvc.py"
        original = worker.read_bytes()
        worker.write_bytes(original + b"\n# changed compiler settings\n")
        report = self.report()
        self.assertEqual(report["ci"]["status"], "unknown")
        self.assertEqual(report["relocations"]["status"], "measured")
        worker.write_bytes(original)
        ci = dashboard.load(self.ci)
        ci["analysis_sha256"]["progress/matches.json"] = "0" * 64
        self.ci.write_text(json.dumps(ci))
        self.assertEqual(self.report()["ci"]["status"], "unknown")

    def test_missing_or_duplicate_ci_units_cannot_replace_baselines(self):
        self.add_baselines()
        audit, ci = self.root / "audit.json", self.root / "raw-ci.json"
        audit.write_text(json.dumps(self.raw))
        for i in (None, 0, 1):
            raw = deepcopy(self.raw_ci)
            if i is None:
                raw["units"].pop(0)
                raw["summary"].update(headers=0, warnings=2)
            else:
                raw["units"].append(raw["units"][i])
            ci.write_text(json.dumps(raw))
            with patch.object(subprocess, "check_output", side_effect=["a"*40, b""]):
                with self.assertRaisesRegex(ValueError, "CI header inventory|duplicate CI unit"):
                    dashboard.capture_baselines(self.root, [audit, ci])
            self.assertFalse((self.root / "progress/baselines").exists())

    def test_duplicate_slot_cannot_mask_missing_provider(self):
        self.add_baselines()
        raw = self.raw
        slot = raw["sites"][-1]
        raw["sites"].append(dict(slot, owner_file=slot["file"]))
        providers = raw["sites"][1]["providers"]
        providers.append(dict(providers[0], file=slot["file"]))
        raw["sites"][1]["payload"] = {}
        raw["summary"]["sites"] += 1
        raw["summary"]["counts"]["vtable_slot"]["failed"] += 1
        dashboard.compact_reloc(raw, self.inputs, self.records)
        raw["sites"][-1].update(target="0x00401004", base="0x00401004")
        with self.assertRaisesRegex(ValueError, "contradictory physical target"):
            dashboard.compact_reloc(raw, self.inputs, self.records)
        raw["sites"][-2] = raw["sites"][-1]
        with self.assertRaisesRegex(ValueError, "duplicate relocation site"):
            dashboard.compact_reloc(raw, self.inputs, self.records)

    def shared_data(self):
        # Unlike a vtable, a switch/data table is walked once per caller.
        self.add_baselines()
        first, second, slot = self.raw["sites"]
        second.update(kind="global", symbol="_hooks", evidence="global DB")
        second["providers"][0]["symbol"] = "_hooks"
        first.update(kind="global", symbol="_hooks", section=".rdata", relocation=6,
                     addend=1, target="0x00DD0011", providers=deepcopy(second["providers"]),
                     payload=deepcopy(second["payload"]))
        slot.update(source="table", owner="_hooks")
        self.raw["sites"].append(dict(slot, function=first["function"], file=first["file"]))
        self.raw["functions"][first["function"]]["status"] = "failed"
        self.raw["functions"][second["function"]]["vtable_deps"] = []
        self.raw["summary"].update(sites=4, counts={"global": dict(verified=1, unproven=1),
                                                  "table_slot": dict(failed=2)})

    def test_provider_consistency_across_callers_and_addends(self):
        self.shared_data()
        for change, error in [
            (lambda r: r[0].update(providers=[], payload={}), "set of COFF providers"),
            (lambda r: r[0].update(payload={}), "payload"),
            (lambda r: r[0].update(addend=4, target="0x00DD0014"), "addend"),
            (lambda r: r[0]["providers"][0].update(offset=False), "provider identity"),
            (lambda r: r[-1].update(symbol="_other"), "COFF field"),
        ]:
            sites = deepcopy(self.raw["sites"])
            change(sites)
            with self.subTest(error=error), self.assertRaisesRegex(ValueError, error):
                dashboard.validate_providers(sites, self.inputs["tu_sha256"])

    def test_caller_observations_and_physical_fields_have_separate_counts(self):
        self.shared_data()
        audit = dashboard.compact_reloc(self.raw, self.inputs, self.records)
        self.reloc.write_text(json.dumps(audit))
        result = self.report()["relocations"]
        self.assertEqual(result["field_count"], 4)
        self.assertEqual(result["physical_field_count"], 3)
        self.assertEqual(result["coverage"]["failed"], dict(funcs=2, bytes=65))
        self.assertEqual(result["code_coverage"]["failed"], dict(funcs=0, bytes=0))
        self.assertEqual(result["pe_field_count"], 3)
        self.assertEqual(audit["physical_multiplicity"], [[1, 2], [2, 1]])
        self.assertEqual(len(audit["physical_repeats"]), 1)
        # A physical COFF definition can be checked at two distinct PE bases.
        separate = dict(audit, pe_field_count=4, pe_multiplicity=[[1, 4]], pe_repeats=[])
        self.reloc.write_text(json.dumps(separate))
        self.assertEqual(self.report()["relocations"]["pe_field_count"], 4)
        for key, value in (("physical_field_count", 2), ("physical_field_count", 4),
                           ("pe_field_count", 4), ("physical_multiplicity", [[1, 4]]),
                           ("pe_multiplicity", [[True, 2], [2, 1]]), ("physical_repeats", []),
                           ("pe_repeats", [["0x00DD0010", 3]])):
            with self.subTest(key=key, value=value):
                self.reloc.write_text(json.dumps(dict(audit, **{key: value})))
                self.run_cli(*self.flags, error=key.split("_")[0] + " field")

    def test_slot_identity_preserves_owner_scope_and_definition_offset(self):
        self.add_baselines()
        for source, local, offset in (("table", True, 0), ("table", False, 4), ("vtable", False, 4)):
            with self.subTest(source=source, local=local, offset=offset):
                raw = deepcopy(self.raw)
                _, ref, slot = raw["sites"]
                item = raw["functions"][ref["function"]]
                if source == "table":
                    ref.update(kind="global", evidence="global DB")
                    slot["source"] = source
                    item["vtable_deps"] = []
                provider = ref["providers"][0]
                provider["file"] = slot["owner_file"] = ref["owner_file"]
                scope = ref["owner_file"] if local else ""
                other = dict(provider, scope=scope, offset=offset)
                if local:
                    # One caller references both the public symbol and a same-spelled static alias.
                    raw["sites"].append(dict(ref, va="0x00401065", binding_scope=scope, providers=[other]))
                    item.update(code_sites=2, verified=2)
                else:
                    ref["providers"].append(other)
                    ref["payload"] = {}
                raw["sites"].append(dict(slot, owner_scope=scope, owner_offset=offset))
                counts = {"call": dict(unproven=1), ref["kind"]: dict(verified=item["verified"]),
                          source + "_slot": dict(failed=2)}
                raw["summary"].update(sites=len(raw["sites"]), counts=counts)
                compact = dashboard.compact_reloc(raw, self.inputs, self.records)
                self.assertEqual(compact["extra_fields"]["failed"], 2)
                self.assertEqual(compact["physical_field_count"], 4)
                self.assertEqual(compact["verifier_coverage"]["failed"], dict(funcs=1, bytes=10))

    def test_provider_extent_and_literal_proof_require_payloads(self):
        self.add_baselines()
        ref = self.raw["sites"][1]
        self.raw["sites"].pop()
        self.raw["functions"][ref["function"]].update(status="verified", vtable_deps=[])
        self.raw["summary"].update(sites=2, counts=dict(call=dict(unproven=1), float=dict(verified=1)))
        payload = dict(obj="0000803f", pe="0000803f")
        ref.update(kind="float", symbol="__real@3f800000", binding_scope=None, payload=payload,
                   evidence="raw payload")
        ref["providers"][0].update(symbol=ref["symbol"], slots=[], status="verified", payload=payload)
        dashboard.compact_reloc(self.raw, self.inputs, self.records)
        ref.update(providers=[], payload={})
        with self.assertRaisesRegex(ValueError, "literal"):
            dashboard.compact_reloc(self.raw, self.inputs, self.records)
        ref.update(kind="global", symbol="_vt", binding_scope="", evidence="global DB")
        ref["providers"] = [dict(file=name, section=2, offset=0, scope="", symbol="_vt", base=ref["base"],
                                 size=n, payload=dict(obj="00"*n, pe="00"*n), slots=[], status="verified", error="")
                            for name, n in zip(self.inputs["tu_sha256"], (4, 8))]
        with self.assertRaisesRegex(ValueError, "competing provider extents"):
            dashboard.validate_providers([ref], self.inputs["tu_sha256"])
        ref.update(evidence="", target_status="unproven", status="unproven",
                   review=["competing provider extents differ"])
        dashboard.validate_providers([ref], self.inputs["tu_sha256"])
        ref["providers"][0]["payload"] = dict(obj="01000000", pe="01000000")
        with self.assertRaisesRegex(ValueError, "image bytes"):
            dashboard.validate_providers([ref], self.inputs["tu_sha256"])

    def test_competing_vtable_extents_cannot_be_promoted_with_adjusted_totals(self):
        self.add_baselines()
        _, ref, slot = self.raw["sites"]
        # Both providers agree on the prefix, but only one has a second slot.
        short, = ref["providers"]
        long = dict(short, file=ref["file"], size=8, slots=[slot["va"], "0x00DD0014"],
                    payload={k: v*2 for k, v in short["payload"].items()})
        ref["providers"].append(long)
        ref.update(payload={}, evidence="", status="unproven", target_status="unproven",
                   review=["competing provider extents differ"])
        self.raw["sites"].extend(dict(slot, owner_file=long["file"], va=va) for va in long["slots"])
        item = self.raw["functions"][ref["function"]]
        item.update(verified=0, unproven=1)
        counts = self.raw["summary"]["counts"]
        counts.update(vtable=dict(unproven=1, review=1), vtable_slot=dict(failed=3))
        self.raw["summary"]["sites"] = 5
        dashboard.compact_reloc(self.raw, self.inputs, self.records)
        ref.update(evidence="vtable DB", status="verified", target_status="verified", review=[])
        item.update(verified=1, unproven=0)
        counts["vtable"] = dict(verified=1)
        with self.assertRaisesRegex(ValueError, "competing provider extents"):
            dashboard.compact_reloc(self.raw, self.inputs, self.records)

    def test_capture_rejects_overlapping_code_and_inconsistent_provider_inventory(self):
        self.add_baselines()
        for update, error in [({"file": "other.cpp"}, "provider identity"),
                              ({"slots": []}, "slot inventory"), ({"size": 8}, "provider extent"),
                              ({"payload": dict(obj="00000000", pe="01104000")}, "provider target"),
                              ({"payload": dict(obj="01000000", pe="00104000")}, "provider addend"),
                              ({"status": "verified"}, "provider verdict")]:
            raw = deepcopy(self.raw)
            raw["sites"][1]["providers"][0].update(update)
            with self.assertRaisesRegex(ValueError, error):
                dashboard.compact_reloc(raw, self.inputs, self.records)
        raw = deepcopy(self.raw)
        raw["summary"]["sites"] += 1
        raw["sites"].append(dict(raw["sites"][0], va="0x00401022"))
        with self.assertRaisesRegex(ValueError, "overlapping relocation"):
            dashboard.compact_reloc(raw, self.inputs, self.records)
        for kind, error in [("float", "invalid binding"), ("function_pointer", "inconsistent scoped binding")]:
            raw = deepcopy(self.raw)
            message = "contradictory binding 0x00401000, 0x00402000"
            raw["sites"][-1].update(kind=kind, target_errors=[], target_status="unproven",
                                    errors=[message], binding_error=message)
            with self.assertRaisesRegex(ValueError, error):
                dashboard.compact_reloc(raw, self.inputs, self.records)
            raw["sites"][-1].update(target_errors=[message], binding_error="", target_status="failed")
            with self.assertRaisesRegex(ValueError, "invalid binding"):
                dashboard.compact_reloc(raw, self.inputs, self.records)

    def test_relocation_sites_must_match_inventory_and_summary(self):
        self.add_baselines()
        for change, error in [
                (lambda r: r["functions"]["0x00401060"].update(vtable_deps=[]), "missing vtable dependency"),
                (lambda r: r["sites"][-1].update(owner_va="0x00DD0000"), "undeclared vtable dependency"),
                (lambda r: r["sites"][0].update(file="decomp/src/core/other.cpp"), "invalid relocation site"),
                (lambda r: r["sites"][0].update(va="0x00401055"), "invalid code relocation"),
                (lambda r: r["sites"][0].update(owner_va="0x00401000"), "invalid code relocation"),
                (lambda r: r["sites"][0].update(addend=1), "inconsistent relocation evidence"),
                (lambda r: r["sites"][1].update(evidence=""), "inconsistent relocation evidence"),
                (lambda r: r["sites"][-1].update(errors=[], binding_error=""), "inconsistent relocation evidence"),
                (lambda r: r["sites"][-1].update(target_status="verified"), "inconsistent relocation evidence"),
                (lambda r: r["sites"][-1].update(va="0x00DD0013"), "invalid vtable slot offset"),
                (lambda r: r["sites"][-1].update(owner="_other"), "unreachable vtable provider"),
                (lambda r: r["sites"][-1].update(review=["alias"]), "field totals disagree"),
                (lambda r: r["summary"].update(counts={}), "field totals disagree"),
                (lambda r: r["summary"].update(sha256="0"*64), "wrong PE")]:
            raw = deepcopy(self.raw)
            change(raw)
            with self.assertRaisesRegex(ValueError, error):
                dashboard.compact_reloc(raw, self.inputs, self.records)
        raw = deepcopy(self.raw)
        raw["summary"].update(sites=0, counts={})
        raw["sites"] = []
        with self.assertRaisesRegex(ValueError, "function totals disagree"):
            dashboard.compact_reloc(raw, self.inputs, self.records)

    def test_relocation_inventory_includes_zero_field_functions(self):
        self.add_baselines()
        key = "0x00401000"
        for change in [lambda f: f.pop(key), lambda f: f.update({"0x00401070": f[key]}),
                       lambda f: f[key].pop("code_sites"), lambda f: f[key].update(code_sites=True),
                       lambda f: f[key].update(file="decomp/src/core/other.cpp"),
                       lambda f: f[key].update(vtable_deps=["0x00DD0010"]),
                       lambda f: f[key].update(code_sites=1), lambda f: f[key].update(status="failed"),
                       lambda f: f["0x00401060"].update(failed=1),
                       lambda f: f["0x00401020"].update(status="verified")]:
            raw = deepcopy(self.raw)
            change(raw["functions"])
            with self.assertRaisesRegex(ValueError, "relocation function"):
                dashboard.compact_reloc(raw, self.inputs, self.records)
        baseline = dashboard.load(self.reloc)
        tu = baseline["tus"][self.raw["functions"][key]["file"]]
        del tu["functions"][key]
        tu.update(dashboard.reloc_totals(tu["functions"], baseline["vtables"]))
        self.reloc.write_text(json.dumps(baseline))
        self.run_cli(*self.flags, error="relocation VA or size disagrees")

    def test_cross_tu_vtable_requires_a_known_provider(self):
        self.add_baselines()
        slot = self.raw["sites"][-1]
        self.assertNotEqual(slot["owner_file"], slot["file"])
        del slot["owner_file"]
        with self.assertRaisesRegex(ValueError, "owner_file"):
            dashboard.compact_reloc(self.raw, self.inputs, self.records)
        slot["owner_file"] = "missing.cpp"
        with self.assertRaisesRegex(ValueError, "owner_file"):
            dashboard.compact_reloc(self.raw, self.inputs, self.records)

    def test_shared_vtable_is_order_independent(self):
        self.add_baselines()
        for state in ("failed", "unproven"):
            raw = deepcopy(self.raw)
            first, second = "0x00401000", "0x00401060"
            raw["functions"][first] = dict(raw["functions"][second], file=self.functions[first]["file"])
            raw["functions"][first]["status"] = state
            raw["functions"][second]["status"] = state
            raw["sites"][-1]["status"] = state
            if state == "unproven":
                raw["sites"][-1].update(target_status="unproven", target_errors=[], errors=[])
                raw["sites"][1]["providers"][0]["status"] = "unproven"
            raw["sites"].insert(0, dict(raw["sites"][1], function=first, va="0x00401001",
                                        owner=self.functions[first]["symbol"], owner_va=first,
                                        owner_file=self.functions[first]["file"],
                                        file=self.functions[first]["file"]))
            raw["summary"]["sites"] = 4
            raw["summary"]["counts"].update(vtable=dict(verified=2), vtable_slot={state: 1})
            forward = dashboard.compact_reloc(raw, self.inputs, self.records)
            # The other TU triggers the single slot walk first.
            raw["sites"][-1].update(function=first, file=self.functions[first]["file"])
            raw["functions"][first]["status"] = state
            raw["sites"].reverse()
            raw["functions"] = dict(reversed(raw["functions"].items()))
            backward = dashboard.compact_reloc(raw, self.inputs, dict(reversed(self.records.items())))
            self.assertEqual(json.dumps(forward), json.dumps(backward))
            self.reloc.write_text(json.dumps(backward))
            report = self.report()
            r = report["relocations"]
            self.assertEqual(r["extra_fields"][state], 1)
            self.assertEqual(r["field_count"], 4)
            self.assertEqual(r["code_coverage"]["verified"], dict(funcs=2, bytes=42))
            self.assertEqual(r["coverage"]["verified"], dict(funcs=0, bytes=0))
            self.assertEqual(r["coverage"][state], dict(funcs=2, bytes=42) if state == "failed"
                             else dict(funcs=3, bytes=97))
            self.assertTrue(all(tu["relocations"][state]["funcs"] for tu in report["subsystems"][0]["tus"]))

    def test_distinct_table_symbols_sharing_an_address(self):
        self.add_baselines()
        raw = self.raw
        call = raw["sites"][0]
        call.update(kind="vtable", symbol="_other", base="0x00DD0010")
        raw["functions"][call["function"]].update(vtable_deps=[call["base"]])
        counts = raw["summary"]["counts"]
        counts["vtable"].update(counts.pop("call"))
        self.reloc.write_text(json.dumps(dashboard.compact_reloc(raw, self.inputs, self.records)))
        r = self.report()["relocations"]
        self.assertEqual(r["verifier_differences"], {"0x00401020": "unproven"})
        self.assertEqual(r["verifier_coverage"]["failed"]["funcs"], 1)
        self.assertEqual(r["coverage"]["failed"]["funcs"], 2)
        baseline = dashboard.load(self.reloc)
        baseline["verifier_differences"].clear()
        self.reloc.write_text(json.dumps(baseline))
        self.run_cli(*self.flags, error="named vtable verdicts")
        slot = raw["sites"][-1]
        slot.update(function=call["function"], file=call["file"])
        with self.assertRaisesRegex(ValueError, "unreachable vtable provider"):
            dashboard.compact_reloc(raw, self.inputs, self.records)
        call["symbol"] = "_vt"
        with self.assertRaisesRegex(ValueError, "function totals disagree"):
            dashboard.compact_reloc(raw, self.inputs, self.records)

    def test_boundary_fingerprints_with_and_without_aot(self):
        path = self.root / dashboard.quality.PROOF
        probe = (self.root / dashboard.quality.REMOTE).read_text(encoding="utf-8")
        sizes = {0x401000: 32}
        proof = dict(sha256=dashboard.load(self.root / "builds/pc-1.04.json")["sha256"],
                     functions={"0x00401000": dict(code=32, pad=0, aot=32)},
                     probe=dashboard.quality.digest(probe),
                     index=dashboard.quality.digest(json.dumps({"0x00401000": 32})))

        def check(index):
            path.write_text(json.dumps(proof))
            dashboard.span_accounting(self.root, "AOT" if index else None, index,
                                      {0x401000: (None, 32)}, {0x401000: self.functions["0x00401000"]},
                                      dict(exact_match_bytes=32, perfect_match_pct_bytes=1.0,
                                           native_engine_total_bytes=3200))
        check(sizes)
        with self.assertRaisesRegex(ValueError, "without an independent index"):
            check(None)
        proof["index"] = "0" * 64
        with self.assertRaisesRegex(ValueError, "index fingerprint"):
            check(sizes)
        proof["probe"] = "0" * 64
        with self.assertRaisesRegex(ValueError, "stale size boundary probe"):
            check(sizes)

    def test_named_results_follow_dependencies_for_equal_sized_callers(self):
        base, a, b = "0x00EA5C30", "0x00660CB0", "0x006606A0"
        rows = {k: [68, 0, 1, 0, 0, 0, 0, [base]] for k in (a, b)}
        owners = {"A": dict(counts=[0, 1, 0], callers=[a]), "B": dict(counts=[0, 0, 1], callers=[b])}
        self.assertEqual(dashboard.named_verdicts(rows, {base: [0, 1, 1]}, {base: owners}), {a: "unproven"})
        owners["B"]["callers"] = [a]
        with self.assertRaisesRegex(ValueError, "callers disagree"):
            dashboard.named_verdicts(rows, {base: [0, 1, 1]}, {base: owners})

    def test_stale_commit_and_changed_pe(self):
        self.add_baselines()
        for path, key, replacement in [(self.reloc, "snapshot_commit", "b"*40), (self.ci, "pe_sha256", "0"*64)]:
            data = dashboard.load(path)
            data[key] = replacement
            path.write_text(json.dumps(data))
        report = self.report()
        self.assertEqual(report["relocations"]["coverage"]["unknown"]["bytes"], 97)
        self.assertEqual(report["relocations"]["status"], "unknown")
        self.assertEqual(report["ci"]["status"], "unknown")
        self.assertEqual(report["ci"]["tus_compiled"], "unknown")

    def test_snapshot_rollups_fail_closed(self):
        self.add_baselines()
        for path, key in [(self.reloc, "field_count"), (self.reloc, "annotated_functions"),
                          (self.ci, "unresolved_total"), (self.ci, "tus_compiled"), (self.ci, "warning_count"),
                          (self.ci, "strong_duplicates"), (self.ci, "headers_compiled")]:
            with self.subTest(key=key):
                original = path.read_text()
                data = json.loads(original)
                data[key] += 1
                path.write_text(json.dumps(data))
                self.run_cli(*self.flags, "--out-dir", str(self.out), error="mismatch" if path == self.reloc else key)
                self.assertFalse(self.out.exists())
                path.write_text(original)
        data = dashboard.load(self.reloc)
        data["tus"]["decomp/src/core/test.cpp"]["functions"]["0x00401020"][2] = 0
        self.reloc.write_text(json.dumps(data))
        self.run_cli(*self.flags, error="totals disagree")

    def test_nested_coverage_counts_and_impossible_field_rows(self):
        self.add_baselines()
        for key in ("coverage", "code_coverage", "verifier_coverage"):
            with self.subTest(key=key):
                original = self.reloc.read_text()
                data = json.loads(original)
                data[key]["unproven"]["funcs"] = True
                self.reloc.write_text(json.dumps(data))
                self.run_cli(*self.flags, error="totals disagree")
                self.reloc.write_text(original)
        for row in ([4, 2, 0, 0, 0, 0, 0, []], [4, 0, 0, 0, 1, 0, 0, []]):
            with self.assertRaisesRegex(ValueError, "invalid relocation row"):
                dashboard.reloc_totals({"0x00401000": row}, {})

    def test_ci_deduplication_and_previous_dashboard(self):
        self.add_baselines()
        previous = self.report()
        ci = previous["ci"]
        self.assertEqual(ci["compile_pct"], 100)
        self.assertEqual(ci["link_status"], "failed")
        self.assertEqual(ci["warning_count"], 3)
        self.assertEqual(ci["unresolved_total"], 2)
        self.assertEqual(ci["unresolved_by_category"], {"matched_va_mismatch": 1, "unmatched_native": 0,
                                                       "synthetic": 0, "import": 1})
        tus = previous["subsystems"][0]["tus"]
        self.assertEqual(sum(t["ci"]["unresolved_total"] for t in tus), 3)
        self.assertTrue(all(t["ci"]["readiness"] == "collision" for t in tus))
        path = self.root / "previous.json"
        path.write_text(json.dumps(previous))
        self.assertEqual(self.report("--prev-dashboard", str(path))["regressions"]["changes"], [])
        ci.update(warning_count=1, unresolved_total=1, lnk2005_count=0, collisions={})
        previous["summary"]["exact_match_bytes"] += 10
        previous["relocations"]["coverage"]["verified"]["funcs"] += 1
        path.write_text(json.dumps(previous))
        diff = self.report("--prev-dashboard", str(path))["regressions"]
        self.assertEqual(diff["status"], "compared")
        self.assertEqual({d["metric"] for d in diff["changes"]},
                         {"warning_count", "unresolved_total", "lnk2005_count", "exact_match_bytes",
                          "reloc_verified_funcs", "LNK2005 _f"})
        self.reloc.unlink()
        diff = self.report("--prev-dashboard", str(path))["regressions"]
        self.assertIn("relocations", diff["unknown"])
        self.assertNotIn("reloc_verified_funcs", {d["metric"] for d in diff["changes"]})

    def test_regressions_with_unchanged_totals(self):
        self.add_baselines()
        previous = self.report()
        previous["ci"]["unresolved"]["import"] = ["_prior"]
        for tu in previous["subsystems"][0]["tus"]:
            if tu["failed_vas"]:
                tu["failed_vas"] = ["0x00401020"]
        path = self.root / "previous.json"
        path.write_text(json.dumps(previous))
        diff = self.report("--prev-dashboard", str(path))["regressions"]
        self.assertEqual(len(diff["changes"]), 2)
        self.assertEqual(diff["changes"][0]["metric"], "Failed relocation 0x00401060")
        self.assertTrue(diff["changes"][1]["metric"].endswith("_h"))
        del previous["relocations"]["verifier_version"]
        path.write_text(json.dumps(previous))
        legacy = self.report("--prev-dashboard", str(path))["regressions"]
        self.assertIn("relocations", legacy["unknown"])
        self.assertEqual(legacy["changes"], diff["changes"][1:])

    def test_link_disagreement_must_account_for_delta(self):
        self.add_baselines()
        ci = dashboard.load(self.ci)
        ci.update(link_unresolved_total=1, gate_findings=["COFF/link disagreement on unresolved (1): _h"])
        self.ci.write_text(json.dumps(ci))
        self.assertEqual(self.report()["ci"]["link_unresolved_total"], 1)
        ci.update(link_unresolved_total=0)
        self.ci.write_text(json.dumps(ci))
        self.run_cli(*self.flags, error="unexplained CI unresolved count mismatch")

    def test_difficulty(self):
        d = dashboard.difficulty(2, 1024, 1)
        self.assertEqual(d["heuristic_points"], 14)
        self.assertEqual(d["remaining_mean_bytes"], 512)
        for k in ("control_flow", "eh", "simd"):
            self.assertEqual(d[k], "unknown")
        b = dashboard.build_report(self.root)["bands"][0]
        self.assertEqual(b["difficulty"]["unmatched_large_funcs"], "unknown")
        self.assertEqual(b["difficulty"]["remaining_mean_bytes"], round(48731 / 410, 2))

    def test_format_selection_determinism_and_embedded_data(self):
        flags = ("--out-dir", str(self.out))
        self.run_cli(*flags, "--markdown")
        self.assertEqual([p.name for p in self.out.iterdir()], ["PROGRESS.md"])
        self.run_cli(*flags, "--html", "--json")
        before = {p.name: p.read_bytes() for p in self.out.iterdir()}
        self.assertEqual(set(before), {"dashboard.json", "dashboard.html", "PROGRESS.md"})
        self.run_cli(*flags)
        self.assertEqual(before, {p.name: p.read_bytes() for p in self.out.iterdir()})
        html = before["dashboard.html"].decode()
        payload = re.search(r'<script id="report" type="application/json">(.*?)</script>', html)[1]
        self.assertEqual(json.loads(payload), json.loads(before["dashboard.json"]))
        self.assertNotIn("g</script>", html)
        self.assertNotRegex(html, r"https?://|<script[^>]*\bsrc=|fetch\(")
        self.assertIn("default-src 'none'", html)

    def test_duplicate_literal_key(self):
        duplicate = '"0x00401000":'
        raw = self.progress.read_text().replace(duplicate, duplicate + " {}," + duplicate, 1)
        self.progress.write_text(raw, encoding="utf-8")
        self.run_cli(error="duplicate JSON key")

    def test_duplicate_normalized_va(self):
        self.functions["0x401000"] = self.functions["0x00401000"]
        self.save()
        self.run_cli(error="duplicate VA")

    def test_duplicate_source(self):
        with self.cpp.open("a") as stream:
            stream.write("// FUNCTION: DRIVER 0x00401000\n")
        self.run_cli(error="duplicate source VA")

    def test_summary_mismatches_cannot_write(self):
        for key in self.db.keys() - {"target", "functions"}:
            with self.subTest(key=key):
                prior = self.db[key]
                self.db[key] += 1
                self.save()
                self.run_cli("--out-dir", str(self.out), error=key)
                self.assertFalse(self.out.exists())
                self.db[key] = prior

    def test_broken_byte_sum(self):
        self.functions["0x00401020"].update(orig_size=56, compiled_size=56)
        self.save()
        self.run_cli(error="exact_match_bytes")

    def test_outside_text_and_middleware(self):
        r = self.functions.pop("0x00401000")
        for key in ("0x00400FFF", "0x005E91C0", "0x00DC9000", "0x0040FFFF"):
            with self.subTest(va=key):
                self.functions[key] = dict(r, va=key)
                self.save()
                self.run_cli(error="outside native .text band")
                del self.functions[key]

    def test_full_fuzzy_nonzero_diff_is_still_partial(self):
        separate = "decomp/src/wip/partial.cpp"
        body, marker, tail = self.cpp.read_text().partition("// FUNCTION: DRIVER 0x00401060")
        self.cpp.write_text(body)
        (self.root / separate).parent.mkdir()
        (self.root / separate).write_text(marker + tail)
        self.functions["0x00401060"].update(file=separate, fuzzy_pct=100.0, status="MISMATCH")
        self.db["fuzzy_match_pct_bytes"] = round(100 * 97 / 4117174, 4)
        self.save()
        report = dashboard.build_report(self.root)
        summary = report["summary"]
        self.assertEqual(summary["fuzzy_weighted_bytes"], 97.0)
        self.assertEqual((summary["exact_match_funcs"], summary["exact_match_bytes"]), (2, 87))
        self.assertEqual((summary["fuzzy_only_funcs"], summary["fuzzy_only_bytes"]), (1, 10))
        self.assertEqual(report["bands"][0]["matched_bytes"], 87)
        self.assertEqual((summary["landed_tus"], summary["landed_subsystems"]), (1, 1))

    def test_exact_requires_consistent_status_and_symbol(self):
        for change in (dict(status="MISMATCH"), dict(symbol=None), dict(symbol="  ")):
            with self.subTest(change=change):
                self.functions["0x00401000"].update(status="EXACT MATCH", symbol="_f")
                self.functions["0x00401000"].update(change)
                self.save()
                self.run_cli(error="exact requires")

    def test_relocation_capture_checks_exact_measurements(self):
        self.add_baselines()
        row = self.records[0x00401000]
        for change in (dict(exact="false"), dict(byte_diffs=3), dict(compiled_size=31)):
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, "masked-exact"):
                records = dict(self.records)
                records[0x00401000] = dict(row, **change)
                dashboard.compact_reloc(self.raw, self.inputs, records)

    def test_exact_requires_equal_sizes_zero_diffs_full_fuzzy(self):
        for key, value in [("byte_diffs", 1), ("fuzzy_pct", 99.99), ("compiled_size", 31)]:
            with self.subTest(key=key):
                row = self.functions["0x00401000"]
                prior, row[key] = row[key], value
                self.save()
                self.run_cli(error="exact requires")
                row[key] = prior

    def test_stale_and_untracked_annotations(self):
        source = self.cpp.read_text()
        self.cpp.write_text(source.replace("FUNCTION: DRIVER 0x00401000", "reference 0x00401000"))
        self.run_cli(error="missing source annotation")
        self.cpp.write_text(source + "// FUNCTION: DRIVER 0x00401070\n")
        self.run_cli(error="missing from matches.json")

    def test_wrong_file_or_va(self):
        row = self.functions["0x00401000"]
        row["file"] = "decomp/src/core/wrong.cpp"
        self.save()
        self.run_cli(error="source file mismatch")
        row["va"] = "0x00401010"
        self.save()
        self.run_cli(error="key/VA mismatch")

    def test_size_and_overlap(self):
        row = self.functions["0x00401000"]
        row.update(orig_size=33, compiled_size=33)
        self.save()
        self.run_cli(error="SIZE override")
        self.cpp.write_text(self.cpp.read_text().replace("SIZE 0x20", "SIZE 33"))
        self.run_cli(error="overlapping tracked")

    def test_drift_even_if_summary_agrees_with_bad_atlas(self):
        atlas = list(dashboard.rows(self.atlas))
        atlas[0]["code_bytes"] += 1
        self.db["native_engine_total_bytes"] += 1
        self.save()
        self.write_rows(self.atlas, atlas)
        self.run_cli(error="denominator drift")

    def test_band_overlap_and_pe_bounds(self):
        atlas = list(dashboard.rows(self.atlas))
        atlas[1]["start_va"] = "0x0040FFFF"
        self.write_rows(self.atlas, atlas)
        self.run_cli(error="gap, overlap")
        path = self.root / "builds/pc-1.04.json"
        build = dashboard.load(path)
        build["pe"]["sections"][0]["virtual_size"] = 1
        path.write_text(json.dumps(build))
        self.run_cli(error="PE .text bounds")

    def test_aot_per_band_and_unindexed_override(self):
        # Keep the real atlas and synthesize a full index whose first VA needs SIZE.
        functions = {}
        for b in dashboard.read_bands(self.root)[0].values():
            start = int(b["start_va"], 16)
            n = b["total_funcs"]
            sizes = [55, 10] if b["id"] == "TU-01" else []
            size, extra = divmod(b["total_bytes"] - sum(sizes), n - len(sizes))
            sizes += [size + (i < extra) for i in range(n - len(sizes))]
            if b["id"] == "TU-01":
                start += 32
            for i, size in enumerate(sizes):
                functions[dashboard.va(start)] = {"size": size}
                start += 64 if b["id"] == "TU-01" and i == 0 else size
        path = self.root / "index.json"
        path.write_text(json.dumps(dict(functions=functions)))
        report = dashboard.build_report(self.root, path)
        self.assertEqual(report["accounting"]["byte_delta"], 32)
        self.assertEqual(report["accounting"]["unindexed_vas"], ["0x00401000"])
        self.assertEqual(report["accounting"]["switch_table_bytes"], "unknown")
        self.assertEqual(report["summary"]["indexed_code_bytes"], 55)
        self.assertEqual(report["summary"]["matched_span_bytes"], 87)
        self.assertIn("Switch-table data, alignment, gaps, code extensions and tail exclusions | unknown",
                      dashboard.markdown(report))
        self.assertEqual(report["bands"][0]["difficulty"]["unmatched_large_funcs"], 0)
        functions["0x00410000"]["size"] += 1
        functions["0x00480000"]["size"] -= 1
        path.write_text(json.dumps(dict(functions=functions)))
        self.run_cli("--aot-index", str(path), error="TU-02: function index disagrees")

    def test_span_reconciliation_and_boundary_validation(self):
        self.cpp.write_text(self.cpp.read_text().replace("0x00401020\n", "0x00401020 SIZE 55\n"))
        path = self.root / "builds/size-boundaries.json"
        proof = dict(sha256=dashboard.load(self.root / "builds/pc-1.04.json")["sha256"], functions={
            "0x00401000": dict(code=23, table=8, gap=2, pad=0, aot=21),
            "0x00401020": dict(code=55, tail="0x00401200", target_bytes=4, pad=9, aot=59)})
        path.write_text(json.dumps(proof))
        pin = (dashboard.quality.digest((self.root / dashboard.quality.REMOTE).read_text()),
               dashboard.quality.digest(path.read_text()))
        pinned = patch.object(dashboard.quality, "REVALIDATED_SNAPSHOT", pin)
        pinned.start()
        self.addCleanup(pinned.stop)
        self.run_cli("--out-dir", str(self.out))
        report = dashboard.load(self.out / "dashboard.json")
        s, a = report["summary"], report["accounting"]
        self.assertEqual((s["indexed_code_bytes"], s["indexed_code_pct_bytes"]), (80, 0.0019))
        self.assertEqual((s["matched_span_bytes"], s["matched_span_pct_bytes"]), (87, 0.0021))
        self.assertEqual((a["switch_table_count"], a["switch_table_bytes"], a["switch_alignment_bytes"]), (1, 8, 1))
        self.assertEqual((a["gap_bytes"], a["tail_exclusion_bytes"], a["byte_delta"]), (2, 4, 7))
        markdown = (self.out / "PROGRESS.md").read_text(encoding="utf-8")
        html = (self.out / "dashboard.html").read_text(encoding="utf-8")
        for label in ("Indexed code coverage", "Matched-span coverage", "Switch-table data",
                      "Switch-table alignment", "Tail exclusions", "Span reconciliation"):
            self.assertIn(label, markdown)
            self.assertIn(label, html)
        for value in ("80 / 4,117,174 B (0.0019%)", "87 / 4,117,174 B (0.0021%)", "−4", "+8"):
            self.assertIn(value, markdown)
        for row, keys in [(a, ("byte_delta", "gap_bytes", "tail_exclusion_bytes", "switch_table_bytes",
                               "switch_alignment_bytes", "unindexed_bytes", "code_extension_bytes")),
                          (s, ("indexed_code_bytes", "indexed_code_pct_bytes", "matched_span_bytes",
                               "matched_span_pct_bytes"))]:
            for key in keys:
                with self.subTest(key=key):
                    old = row[key]
                    row[key] += 1
                    with self.assertRaisesRegex(ValueError, "totals disagree"):
                        dashboard.reconcile(report)
                    row[key] = old
        altered = deepcopy(proof)
        altered["functions"]["0x00401000"]["aot"] = 1
        path.write_text(json.dumps(altered))
        self.run_cli(error="stale size boundary")
        for key, value in [("table", 9), ("gap", -1), ("aot", 24), ("pad", 8), ("pad", False)]:
            broken = deepcopy(proof)
            broken["functions"]["0x00401000"][key] = value
            path.write_text(json.dumps(broken))
            self.run_cli(error="0x00401000")
        # A balanced caller cannot use a measured switch as a simple tail.
        broken = deepcopy(proof)
        broken["functions"]["0x00401020"].update(tail="0x00401000", target_bytes=21, aot=76)
        path.write_text(json.dumps(broken))
        self.run_cli(error="0x00401020: invalid size boundary")
        proof["functions"]["0x00401020"]["target_bytes"] = 5
        path.write_text(json.dumps(proof))
        self.run_cli(error="0x00401020")
        del proof["functions"]["0x00401020"]
        path.write_text(json.dumps(proof))
        self.run_cli(error="size boundary inventory mismatch")
        path.write_text(json.dumps(dict(proof, sha256="0"*64)))
        self.run_cli(error="different PE")

    def test_reconcile_independent_rollups(self):
        for key in ("matched_funcs", "matched_bytes"):
            for group in ("bands", "subsystems", "tus"):
                with self.subTest(group=group, key=key):
                    report = dashboard.build_report(self.root)
                    target = report["subsystems"][0]["tus"] if group == "tus" else report[group]
                    target[0][key] += 1
                    with self.assertRaisesRegex(ValueError, "totals disagree"):
                        dashboard.reconcile(report)

    def test_history_uses_snapshots_and_signed_deltas(self):
        (self.root / ".git").touch()
        log = (b"abc\t2026-01-01\tmisleading 1000 functions\n"
               b"bad\t2026-01-01\tmissing inventory\n"
               b"err\t2026-01-01\tcontradictory measurements\n"
               b"def\t2026-01-02\tWave F3 (Batch 2): almost anything\n")
        blobs = b""
        first_rows = deepcopy(self.functions)
        first_rows["0x00401060"].update(exact=True, byte_diffs=0, fuzzy_pct=100, orig_size=14, compiled_size=14)
        bad_rows = deepcopy(first_rows)
        bad_rows["0x00401060"]["byte_diffs"] = 3
        self.functions["0x00401060"]["fuzzy_pct"] = 100
        for rows in (first_rows, None, bad_rows, self.functions):
            body = json.dumps(dict(exact_match_funcs=3, exact_match_bytes=101, functions=rows)).encode()
            blobs += str(len(body)).encode() + b"\n" + body + b"\n"
        with redirect_stderr(StringIO()) as errors, patch.object(
                subprocess, "run", side_effect=[subprocess.CompletedProcess([], 0, result) for result in (log, blobs)]):
            first, second = dashboard.history(self.root)
        self.assertEqual(errors.getvalue().count("skipping unverifiable snapshot"), 2)
        self.assertEqual((second["matched_funcs"], second["matched_bytes"]), (2, 87))
        self.assertIsNone(first["delta_bytes"])
        self.assertEqual((second["label"], second["delta_funcs"], second["delta_bytes"]), ("F3 · 2", -1, -14))

    def test_real_checkout(self):
        cmd = [sys.executable, str(dashboard.__file__), "--validate", "--out-dir", str(self.out)]
        subprocess.run(cmd, cwd=ROOT, check=True, capture_output=True)
        first = {p.name: p.read_bytes() for p in self.out.iterdir()}
        self.assertEqual(set(first), {"dashboard.json", "dashboard.html", "PROGRESS.md"})
        subprocess.run(cmd, cwd=ROOT, check=True, capture_output=True)
        for name, body in first.items():
            self.assertTrue((self.out / name).read_bytes() == body, f"nondeterministic {name}")
        report = json.loads(first["dashboard.json"])
        html = first["dashboard.html"].decode()
        self.assertNotRegex(html, r"https?://|<script[^>]*\bsrc=|fetch\(")
        self.assertEqual(json.loads(re.search(r'<script id="report" type="application/json">(.*?)</script>',
                                              html)[1]), report)
        s = report["summary"]
        self.assertEqual((s["native_engine_total_funcs"], s["native_engine_total_bytes"]), (18242, 4117174))
        self.assertEqual({b["id"] for b in report["bands"]}, dashboard.NATIVE_IDS)
        self.assertEqual(sum(len(group["tus"]) for group in report["subsystems"]), s["landed_tus"])
        self.assertEqual(sum(b["matched_bytes"] for b in report["bands"]), s["exact_match_bytes"])
        audit = report["accounting"]
        if (s["exact_match_funcs"], s["exact_match_bytes"]) == (3485, 299951):
            self.assertEqual((audit["indexed_match_funcs"], s["indexed_code_bytes"], s["indexed_code_pct_bytes"]),
                             (3480, 296298, 7.1966))
            self.assertEqual((s["matched_span_bytes"], s["matched_span_pct_bytes"], audit["byte_delta"]),
                             (299951, 7.2854, 3653))
            self.assertEqual((audit["switch_table_count"], audit["switch_table_bytes"],
                              audit["switch_alignment_bytes"], audit["gap_bytes"]), (48, 2416, 81, 510))
            self.assertEqual((audit["code_extension_bytes"], audit["tail_exclusion_bytes"],
                              audit["unindexed_funcs"], audit["unindexed_bytes"]), (932, 401, 5, 115))
            self.assertEqual(audit["unindexed_files"], ["decomp/src/vehicle/vehicle_spec_vsct.cpp"])
        reloc, ci = report["relocations"], report["ci"]
        baseline = dashboard.load(ROOT / "progress/baselines/reloc-baseline.json")
        if not dashboard.compatible_verifier(baseline) or "input_digest" not in baseline:
            self.assertEqual(reloc["status"], "unknown")
            self.assertIn("stale", reloc["reason"])
            self.assertEqual(reloc["coverage"]["unknown"],
                             dict(funcs=s["exact_match_funcs"], bytes=s["exact_match_bytes"]))
        if reloc["status"] == "measured":
            self.assertEqual(reloc["coverage"]["unknown"]["funcs"], 0)
            self.assertEqual(reloc["covered_tus"], s["landed_tus"])
            for unit, total in zip(("funcs", "bytes"), dashboard.TOTALS):
                self.assertEqual(reloc["verified_pct_" + unit],
                                 dashboard.percent(reloc["coverage"]["verified"][unit], total))
        if ci["status"] == "measured":
            self.assertEqual(ci["tus_compiled"] + ci["tus_failed"], s["landed_tus"])
            self.assertEqual(sum(ci["unresolved_by_category"].values()), ci["unresolved_total"])

    def test_pinned_93_tu_snapshot(self):
        folder = ROOT / "progress/baselines"
        reloc, ci = (dashboard.load(folder / f"{key}-baseline.json") for key in ("reloc", "ci"))
        if "verifier_version" in reloc:
            if reloc["verifier_version"] == 3:
                self.assertFalse(dashboard.compatible_verifier(reloc))
                report = dashboard.build_report(ROOT)["relocations"]
                self.assertEqual(report["status"], "unknown")
                self.assertEqual(report["previous_audit"]["verifier_coverage"], reloc["verifier_coverage"])
            else:
                self.assertTrue(dashboard.compatible_verifier(reloc))
            self.assertRegex(reloc["input_digest"], r"^[0-9a-f]{64}$")
            functions = {a: row for tu in reloc["tus"].values() for a, row in tu["functions"].items()}
            self.assertEqual(len(functions), reloc["annotated_functions"])
            dashboard.check_totals(reloc, dashboard.reloc_totals(functions, reloc["vtables"]), "relocation snapshot")
            return
        self.assertEqual(reloc["snapshot_commit"], "df76730c055e8f1bfbc319beba84e81de173069c")
        self.assertEqual(ci["snapshot_commit"], reloc["snapshot_commit"])
        self.assertEqual(reloc["tu_sha256"], ci["tu_sha256"])
        self.assertEqual(reloc["pe_sha256"], dashboard.load(ROOT / "builds/pc-1.04.json")["sha256"])
        self.assertEqual((reloc["tu_count"], reloc["annotated_functions"], reloc["masked_exact_bytes"]),
                         (93, 3485, 299951))
        self.assertEqual(reloc["fields"], dict(verified=8294, unproven=4526, failed=1098))
        self.assertEqual(reloc["code_fields"], dict(verified=8222, unproven=3783, failed=405))
        self.assertEqual(reloc["coverage"], dict(verified=dict(funcs=1870, bytes=130640),
                                                unproven=dict(funcs=1222, bytes=132820),
                                                failed=dict(funcs=393, bytes=36491), unknown=dict(funcs=0, bytes=0)))
        self.assertEqual((len(reloc["literal_failures"]), reloc["contradictory_symbols"]), (15, 196))
        self.assertEqual((ci["headers_compiled"], ci["tus_compiled"], ci["warning_count"]), (95, 93, 45))
        self.assertEqual((ci["lnk2005_count"], ci["strong_duplicates"], ci["comdat_mismatches"]), (14, 2, 12))
        self.assertEqual((ci["unresolved_total"], ci["link_unresolved_total"]), (2896, 2895))
        self.assertEqual(ci["unresolved_by_category"], {"matched_va_mismatch": 292, "unmatched_native": 2192,
                                                       "import": 282, "synthetic": 130})


if __name__ == "__main__":
    unittest.main()
