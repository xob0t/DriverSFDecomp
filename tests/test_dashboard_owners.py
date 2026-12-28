"""Offline ownership checks for paired CI and v4 dashboard captures."""
from copy import deepcopy
import json
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import generate_dashboard as dashboard


TU, OTHER = "decomp/src/caller.cpp", "decomp/src/other.cpp"
CALLER = "0x00401000"


class CodeOwnerTests(unittest.TestCase):
    def setUp(self):
        self.site = dashboard.verify_relocs.Site(
            TU, 0x401000, 0x401001, "_target", 20, 0, 0x402000, ".text", kind="call",
            owner_file=TU, owner="_caller", owner_va=0x401000, owner_section=1, owner_offset=8,
            owner_scope="", binding_scope="").as_dict()
        self.audit = dict(verifier_version=4, sites=[self.site], functions={CALLER: dict(file=TU)})
        self.records = {CALLER: dict(file=TU, symbol="_caller", orig_size=16, exact=True)}
        self.text = dict(index=1, name=".text$mn", size=24)
        self.owner = dict(name="_caller", section=1, value=8, binding="external", function=True)
        self.coff = dict(sections=[self.text, dict(index=2, name=".rdata", size=64)],
                         definitions=[self.owner], undefined={})
        self.unit = dict(path=TU, compile=dict(exit=0), coff=self.coff)
        self.report = dict(units=[self.unit])

    def validate(self):
        dashboard.validate_ci_definitions(self.report, self.audit, records=self.records)

    def test_wrong_owner_even_when_target_is_absent_from_ci_undefined(self):
        self.report["units"].append(dict(path=OTHER, coff=deepcopy(self.coff)))
        self.validate()
        for change in (dict(owner_section=999, owner_offset=999), dict(owner_section=2),
                       dict(owner_offset=9), dict(owner_section=True), dict(owner_offset=8.0),
                       dict(owner_file=OTHER), dict(owner="_target"), dict(owner_va="0x00401001"),
                       dict(owner_scope=TU), dict(owner_scope=OTHER)):
            self.audit["sites"] = [dict(self.site, **change)]
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, "code owner"):
                self.validate()

    def test_replaying_an_unjoined_observation_does_not_excuse_a_wrong_owner(self):
        self.coff["undefined"]["_target"] = []
        self.report["unresolved"] = {"_target": dict(referrers=[TU], evidence="name_only", targets=[])}
        inputs = dict(input_digest="a" * 64, audit_sha256="b" * 64)

        def replay(reason):
            joined = dashboard.join_reloc_evidence(self.report, self.audit)
            self.assertEqual(joined["summary"]["unjoined_observations"], {reason: 1})
            self.report["relocation_evidence"] = dict(joined, verifier_version=4,
                                                      input_digest=inputs["input_digest"],
                                                      report_sha256=inputs["audit_sha256"])
            dashboard.validate_ci_audit(self.report, self.audit, inputs, records=self.records)

        replay("missing_site")
        self.site.update(owner_section=999, owner_offset=999)
        with self.assertRaisesRegex(ValueError, "code owner"):
            replay("owner_location_mismatch")

    def test_compiled_object_must_define_this_function_in_code(self):
        self.report["units"].append(dict(path=OTHER, coff=deepcopy(self.coff)))
        for change in (dict(function=False), dict(function=1), dict(section=2), dict(value=9),
                       dict(name="_alias"), dict(binding="static"), dict(binding="common")):
            self.coff["definitions"] = [dict(self.owner, **change)]
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, "code owner"):
                self.validate()
        self.coff["definitions"] = []
        with self.assertRaisesRegex(ValueError, "code owner"):
            self.validate()
        self.coff["definitions"] = [self.owner]
        self.owner["section"] = self.site["owner_section"] = 2
        with self.assertRaisesRegex(ValueError, "code owner"):
            self.validate()

    def test_linkage_is_the_owners_and_aliases_do_not_shorten_the_body(self):
        self.owner["binding"] = "static"
        self.site.update(owner_scope=TU, binding_scope="", va="0x0040100C")
        self.coff["definitions"].extend([
            dict(self.owner, name="_external_alias", binding="external"),
            dict(self.owner, name="_label", value=12, function=False),
            dict(self.owner, name="_earlier", value=0),
            dict(self.owner, name="_other_section", section=2, value=12)])
        self.validate()
        self.site["owner_scope"] = ""
        with self.assertRaisesRegex(ValueError, "code owner"):
            self.validate()

    def test_whole_span_must_fit_before_next_distinct_start(self):
        self.text["size"] = 64
        helper = dict(self.owner, value=24, name="_helper", binding="static")
        self.coff["definitions"].insert(0, helper)
        self.validate()
        helper["value"] -= 1  # The operand still fits, but the last byte of the caller does not.
        with self.assertRaisesRegex(ValueError, "code owner extent"):
            self.validate()

    def test_compaction_checks_span_from_hashed_ledger_with_a_saved_join(self):
        self.text["size"] -= 1
        self.unit["w3"] = dict(warnings={})
        self.report.update(compiler={}, flags=[], binary_sha256="pe", input_sha256="ci", analysis_sha256={})
        inputs = dict(pe_sha256="pe", tu_sha256={TU: "tu"}, input_digest="a"*64, audit_sha256="b"*64)
        self.report["unresolved"] = {}
        self.report["relocation_evidence"] = dict(
            dashboard.join_reloc_evidence(self.report, self.audit), verifier_version=4,
            input_digest=inputs["input_digest"], report_sha256=inputs["audit_sha256"])
        ci = dashboard.ci_diag
        files = {ci.CONFIG: json.dumps(dict(compiler={}, flags=[], sha256="pe")).encode(),
                 "progress/matches.json": json.dumps(dict(functions=self.records)).encode()}
        with (patch.object(ci, "inputs", return_value=([TU], files, "ci")),
              patch.object(ci, "analysis_hashes", return_value={}),
              self.assertRaisesRegex(ValueError, "code owner extent")):
            dashboard.compact_ci(self.report, inputs, Path("."), audit=self.audit)

    def test_field_must_fit_even_if_only_the_raw_audit_is_available(self):
        self.text["size"] = 13
        dashboard.validate_ci_definitions(self.report, self.audit)
        self.text["size"] -= 1
        with self.assertRaisesRegex(ValueError, "code owner extent"):
            dashboard.validate_ci_definitions(self.report, self.audit)

    def test_one_annotated_address_per_physical_entry_and_vice_versa(self):
        self.text["size"] = 64
        self.coff["definitions"].append(dict(self.owner, value=24))
        self.audit["sites"].append(dict(self.site, va="0x00401008", owner_offset=24))
        with self.assertRaisesRegex(ValueError, "code owner"):
            self.validate()
        other = "0x00402000"
        self.records[other] = dict(self.records[CALLER], symbol="_alias")
        self.coff["definitions"].append(dict(self.owner, name="_alias"))
        self.audit["sites"][1] = dict(self.site, function=other, owner_va=other, va="0x00402001", owner="_alias")
        with self.assertRaisesRegex(ValueError, "code owner"):
            self.validate()

    def test_failed_compile_and_zero_field_annotations_supply_no_owner_evidence(self):
        del self.unit["coff"]
        self.unit["compile"]["exit"] = 1
        before = deepcopy(self.audit)
        self.validate()
        self.assertEqual(self.audit, before)
        self.unit["compile"]["exit"] = 0
        with self.assertRaisesRegex(ValueError, "code owner"):
            self.validate()
        self.unit["coff"] = dict(self.coff, definitions=[])
        self.audit["sites"] = []
        self.validate()


if __name__ == "__main__":
    unittest.main()
