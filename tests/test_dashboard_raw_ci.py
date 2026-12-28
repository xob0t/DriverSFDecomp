"""Raw compiler observations must survive dashboard compaction as gate findings."""
from copy import deepcopy
import json
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import generate_dashboard as dashboard

ci = dashboard.ci_diag
HEADER, TU, OTHER = "decomp/include/test.h", "decomp/src/a.cpp", "decomp/src/b.cpp"


class RawCompilerTests(unittest.TestCase):
    def setUp(self):
        def run(log):
            return dict(exit=0, ms=1, log=log)

        def unit(path, index):
            source = Path(path).name
            text = dict(index=1, name=".text", flags=0x60000020, size=32, relocations=0)
            return dict(path=path, compile=run(source), w3=run(source), object=f"unit{index:04d}.obj",
                        coff=dict(definitions=[], sections=[text], undefined={}))

        self.header = dict(path=HEADER, w3=run("unit0000.cpp\ntest.h(2) : warning C4099: old"))
        self.tu, self.other = unit(TU, 1), unit(OTHER, 2)
        self.tu["coff"]["definitions"].append(
            dict(name="_f", binding="static", section=1, value=0, function=True))
        units = [self.header, self.tu, self.other]
        for u in units:
            ci.compile_diagnostics(Path("."), u)
        config = dict(compiler=dict(version="15.00.30729.01"), flags=[], sha256="pe")
        matches = {"0x00401000": dict(file=TU, symbol="_f", exact=True,
                                      compiled_size=16, byte_diffs=0, fuzzy_pct=100, orig_size=16),
                   "0x00401010": dict(file=TU, symbol="_partial", exact=False, orig_size=16)}
        self.files = {ci.CONFIG: json.dumps(config).encode(),
                      "progress/matches.json": json.dumps(dict(functions=matches)).encode()}
        self.raw = dict(
            units=units, input_sha256="build", analysis_sha256={}, binary_sha256="pe",
            compiler=config["compiler"], flags=[], baseline_used=True, failures=[], duplicates={}, unresolved={},
            resolved={}, coalescible={},
            link_flags=ci.LINK_FLAGS, link=dict(exit=0, ms=1, log="", codes={}, unresolved_pairs=0),
            summary=dict(headers=1, headers_failed=0, tus=2, objects=2, warnings=1,
                         sections=2, definitions=1, comdats=0, external_names=0, resolved=0, coalescible=0,
                         warning_codes={"C4099": 1}, duplicates=0, unresolved=0, categories={}))

    def compact(self, *, paired=False):
        inputs = dict(pe_sha256="pe", tu_sha256={TU: "a", OTHER: "b"})
        audit = None
        if paired:
            audit = dict(sites=[], verifier_version=dashboard.VERIFIER_VERSION)
            inputs.update(input_digest="a"*64, audit_sha256="b"*64)
            self.raw["relocation_evidence"] = dict(
                dashboard.join_reloc_evidence(self.raw, audit), verifier_version=audit["verifier_version"],
                input_digest=inputs["input_digest"], report_sha256=inputs["audit_sha256"])
        with (patch.object(ci, "inputs", return_value=([HEADER, TU, OTHER], self.files, "build")),
              patch.object(ci, "analysis_hashes", return_value={})):
            return dashboard.compact_ci(self.raw, inputs, Path("."), audit=audit)

    def test_w3_failure_with_object_and_unrelated_baseline_finding(self):
        self.raw["failures"].append(f"{HEADER} increased /W3 C4099 count to 1")
        self.tu["w3"]["exit"] = 2
        with self.assertRaisesRegex(ValueError, "failed w3"):
            self.compact(paired=True)
        self.raw["failures"].append(f"{TU} failed w3")
        compact = self.compact(paired=True)
        self.assertTrue(compact["tus"][TU]["compiled"])
        self.assertEqual(compact["gate_findings"], self.raw["failures"])

    def test_nonzero_exit_needs_the_specific_stage_even_if_totals_agree(self):
        self.header["w3"]["exit"] = 1
        self.tu["compile"]["exit"] = 2
        del self.tu["coff"], self.tu["object"]
        self.raw["summary"].update(headers_failed=1, objects=1, sections=1, definitions=0)
        failures = [f"{HEADER} failed w3", f"{TU} failed compile"]
        for missing in failures:
            self.raw["failures"] = [f for f in failures if f != missing]
            with self.subTest(missing=missing), self.assertRaisesRegex(ValueError, missing):
                self.compact()
        self.raw["failures"] = failures
        self.assertEqual(self.compact()["gate_findings"], failures)

    def test_zero_exit_does_not_erase_error_diagnostics(self):
        for u, stage in ((self.header, "w3"), (self.tu, "w3"), (self.tu, "compile")):
            u[stage]["log"] += "\ntest.h(3) : fatal error C1083: cannot open include file"
            ci.compile_diagnostics(Path("."), u)
            finding = f"{u['path']} failed {stage}"
            with self.subTest(finding=finding), self.assertRaisesRegex(ValueError, finding):
                self.compact()
            self.raw["failures"].append(finding)
        self.assertEqual(self.compact()["gate_findings"], self.raw["failures"])

    def test_only_w3_warnings_contribute_to_dashboard_counts(self):
        self.tu["compile"]["log"] += "\na.cpp(4) : warning C4996: deprecated"
        ci.compile_diagnostics(Path("."), self.tu)
        compact = self.compact()
        self.assertEqual(compact["warning_count"], 1)
        self.assertEqual(compact["tus"][TU]["warning_count"], 0)
        self.header["compile"] = self.tu["compile"]
        with self.assertRaisesRegex(ValueError, "invalid CI header"):
            self.compact()

    def test_stale_diagnostic_or_warning_counts_even_at_same_total(self):
        original = deepcopy(self.raw)
        for index, stage, change in [
            (0, "w3", dict(log=self.header["w3"]["log"].replace("old", "new"))),
            (0, "w3", dict(warnings={"C4099": True})),
            (0, "w3", dict(warnings={"C4996": 1})),
            (1, "compile", dict(log="a.cpp\na.cpp(1) : error C2065: missing")),
            (1, "w3", dict(log="b.cpp")),
            (1, "w3", dict(exit=False)),
        ]:
            self.raw = deepcopy(original)
            self.raw["units"][index][stage].update(change)
            with self.subTest(stage=stage, change=change), self.assertRaises(ValueError):
                self.compact()
        for change in (dict(warning_codes={"C4996": 1}), dict(warning_codes={"C4099": True}),
                       dict(warnings=True)):
            self.raw = deepcopy(original)
            self.raw["summary"].update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                self.compact()

    def test_stripping_compiler_evidence_cannot_disable_validation(self):
        stages = [(u, stage) for u in self.raw["units"] for stage in ("w3", "compile") if stage in u]
        for u, stage in stages:
            saved = u.pop(stage)
            with self.subTest(path=u["path"], stage=stage), self.assertRaisesRegex(ValueError, "compiler result"):
                self.compact()
            u[stage] = saved
        for u, stage in stages:
            for key in ("ms", "log", "diagnostics"):
                del u[stage][key]
        del self.raw["summary"]["warning_codes"], self.raw["baseline_used"]
        with self.assertRaises(ValueError):
            self.compact()

    def test_contradictory_landed_function_without_relocation_sites(self):
        path = "progress/matches.json"
        data = json.loads(self.files[path])
        data["functions"]["0x00401000"]["byte_diffs"] = 3
        self.files[path] = json.dumps(data).encode()
        with self.assertRaisesRegex(ValueError, "invalid landed function measurement"):
            self.compact()

    def test_missing_landed_function_without_relocation_sites(self):
        self.assertEqual(self.compact()["gate_findings"], [])
        definition = self.tu["coff"]["definitions"].pop()
        self.raw["summary"]["definitions"] = 0
        with self.assertRaisesRegex(ValueError, "missing landed function _f"):
            self.compact(paired=True)
        finding = f"{TU} missing landed function _f"
        self.raw["failures"] = [finding]
        self.other["coff"]["definitions"].append(definition)
        self.raw["summary"]["definitions"] = 1
        with self.assertRaisesRegex(ValueError, "defined in"):
            self.compact(paired=True)
        self.raw["failures"] = [f"{finding} (defined in {OTHER})"]
        self.assertEqual(self.compact(paired=True)["gate_findings"], self.raw["failures"])


if __name__ == "__main__":
    unittest.main()
