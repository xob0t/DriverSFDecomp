"""Small paired CI/v4 captures. No checkout inventory, compiler or PE required."""
from contextlib import redirect_stderr, redirect_stdout
from copy import deepcopy
import hashlib
import io
import json
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import triage_unobserved_sites as tool
from ci_reloc_evidence import join_reloc_evidence
from verify_relocs import Site


TU, OTHER = "decomp/src/a.cpp", "decomp/src/b.cpp"
NAME, PEER = "?Read@Engine@@QAEHXZ", "?Read@Engine@@UAEHXZ"
CALLER, TARGET = "0x00401000", "0x00402000"


def unit(path, undefined):
    run = dict(log="", exit=0, ms=1, warnings={}, diagnostics=[])
    sections = [dict(index=1, name=".text$mn", size=64, flags=0, relocations=4),
                dict(index=2, name=".rdata$T", size=12, flags=0x1000, relocations=2,
                     selection="ANY", key="??_7Engine@@6B@")]
    defs = [dict(section=1, value=0, name="_caller", binding="static", function=True),
            dict(section=2, value=0, name=sections[1]["key"], binding="external", function=False)]
    return dict(path=path, compile=run, w3=run, coff=dict(sections=sections, definitions=defs, undefined=undefined))


def pair():
    a = unit(TU, {NAME: [dict(section=1, section_offset=4, type=20, caller=CALLER, offset=4, target=TARGET),
                         dict(section=1, section_offset=12, type=20)],
                  PEER: [dict(section=1, section_offset=20, type=20)], "_empty": []})
    b = unit(OTHER, {NAME: [dict(section=2, section_offset=4, type=6)]})
    unresolved = {NAME: dict(referrers=[TU, OTHER], evidence="relocation", targets=[dict(va=TARGET)]),
                  PEER: dict(referrers=[TU], evidence="unique_name_candidate", targets=[dict(va=TARGET)]),
                  "_empty": dict(referrers=[TU], evidence="name_only", targets=[])}
    providers = [dict(path=path, binding="external", section=2, size=12, selection="ANY") for path in (TU, OTHER)]
    report = dict(compiler={}, units=[a, b], binary_sha256="a" * 64, duplicates={}, unresolved=unresolved,
                  coalescible={"??_7Engine@@6B@": providers},
                  summary=dict(tus=2, headers=0, warnings=0, warning_codes={}, coalescible=1))
    obs = Site(TU, 0x401000, 0x401004, NAME, 20, 0, 0x402000, ".text", kind="call",
               owner_file=TU, owner="_caller", owner_va=0x401000, owner_section=1,
               owner_scope=TU, binding_scope="").as_dict()
    audit = dict(verifier_version=4, input_digest="b" * 64, functions={CALLER: dict(file=TU)}, sites=[obs],
                 summary=dict(sha256=report["binary_sha256"], functions=1, sites=1, units=2))
    return report, audit


def seal(report, audit):
    data = json.dumps(audit).encode()
    report["relocation_evidence"] = dict(join_reloc_evidence(report, audit), verifier_version=4,
                                         input_digest=audit["input_digest"],
                                         report_sha256=hashlib.sha256(data).hexdigest())
    return data


class TriageTests(unittest.TestCase):
    def setUp(self):
        self.report, self.audit = pair()
        self.coff = self.report["units"][0]["coff"]

    def run_pair(self, top=5):
        return tool.triage(self.report, seal(self.report, self.audit), top)

    def test_exact_decorations_location_and_recovery_are_independent(self):
        result = self.run_pair()
        summary = result["summary"]
        self.assertEqual((summary["sites"], summary["joined_sites"], summary["uncovered_sites"]), (4, 1, 3))
        self.assertEqual(summary["coverage"], dict(full=0, partial=1, none=1, no_sites=1))
        self.assertEqual(summary["same_decoration_joined"], dict(same_file=1, other_file_only=1, none=1))
        self.assertEqual(summary["missing_reason"], "unknown")
        self.assertEqual(summary["top_symbols_without_any_join"][0]["value"], PEER)
        data, text, peer = result["uncovered"]
        self.assertEqual((data["owner_file"], data["attribution"], data["comdat_key"]),
                         (OTHER, "non_text", "??_7Engine@@6B@"))
        self.assertEqual(summary["by_family"][".rdata"]["uncovered_with_vftable_key_prefix"], 1)
        self.assertEqual((text["section_offset"], text["function_candidates"]), (12, ["_caller"]))
        self.assertEqual(text["attribution"], "sole_function_at_zero")
        self.assertTrue(text["audit_owner_section"])
        self.assertEqual((peer["symbol"], peer["ci_recovery"], peer["same_decoration_joined"]),
                         (PEER, "no_target", "none"))
        self.assertEqual(summary["by_family"][".text"]["uncovered_by"]["relocation"], {"REL32": 2})

    def test_unjoined_observation_does_not_explain_missing_site_or_erase_recovery(self):
        self.audit["sites"][0]["va"] = "0x0040101C"
        result = self.run_pair()
        self.assertEqual(result["summary"]["unjoined_observations"], {"missing_site": 1})
        self.assertEqual(result["summary"]["uncovered_sites"], 4)
        row, = [s for s in result["uncovered"] if s["ci_recovery"] == "recovered"]
        self.assertEqual((row["attribution"], row["caller"], row["target"]), ("recovered_start", CALLER, TARGET))

    def test_ambiguous_and_absent_starts_are_explicit(self):
        defs = self.coff["definitions"]
        defs.extend([dict(defs[0], name=n, value=16) for n in ("_z", "_a")])
        self.report["units"][1]["coff"]["undefined"][NAME].append(dict(section=1, section_offset=8, type=6))
        self.report["units"][1]["coff"]["definitions"][0]["value"] = 16
        rows = self.run_pair()["uncovered"]
        peer, = [s for s in rows if s["symbol"] == PEER]
        self.assertEqual((peer["attribution"], peer["function_candidates"]), ("ambiguous_start", ["_a", "_z"]))
        unknown, = [s for s in rows if s["attribution"] == "no_preceding_start"]
        self.assertFalse(unknown["audit_owner_section"])
        self.assertNotIn("function_candidates", unknown)

    def test_fully_covered_and_siteless_symbols_contribute_no_gaps(self):
        self.coff["undefined"][NAME].pop()
        self.coff["undefined"][PEER].clear()
        self.report["units"][1]["coff"]["undefined"][NAME].clear()
        result = self.run_pair()
        self.assertEqual(result["uncovered"], [])
        self.assertEqual(result["summary"]["coverage"], dict(full=1, partial=0, none=0, no_sites=2))
        self.assertEqual(result["summary"]["by_family"][".text"]["joined_sites"], 1)

    def test_ties_reordering_limits_and_json_round_trip(self):
        result = self.run_pair(top=1)
        top, = result["summary"]["by_family"][".text"]["top_symbols"]
        self.assertEqual(top["value"], min(NAME, PEER))
        self.report["units"].reverse()
        self.coff["undefined"][NAME].reverse()
        self.assertEqual(self.run_pair(top=1), json.loads(json.dumps(result)))
        self.assertEqual(self.run_pair(top=0)["summary"]["top_symbols_without_any_join"], [])
        with self.assertRaisesRegex(ValueError, "nonnegative"):
            self.run_pair(top=-1)

    def test_rejects_wrong_audit_stale_join_and_invalid_coff(self):
        data = seal(self.report, self.audit)
        with self.assertRaisesRegex(ValueError, "report_sha256"):
            tool.triage(self.report, data + b" ")
        stale = deepcopy(self.report)
        stale["relocation_evidence"]["unresolved"][NAME]["sites"][0]["observations"] = []
        with self.assertRaisesRegex(ValueError, "CI relocation evidence"):
            tool.triage(stale, data)
        self.coff["undefined"][PEER][0]["section_offset"] = 4
        with self.assertRaisesRegex(ValueError, "COFF site"):
            self.run_pair()

    def test_cli_reads_only_the_pair_and_rejects_duplicate_keys(self):
        audit = seal(self.report, self.audit)
        args = ["--ci", "ci.json", "--audit", "audit.json", "--json", "--top", "0"]
        output = io.StringIO()
        pair_bytes = [json.dumps(self.report).encode(), audit]
        with patch.object(Path, "read_bytes", side_effect=pair_bytes), redirect_stdout(output):
            tool.main(args)
        self.assertEqual(json.loads(output.getvalue()), self.run_pair(top=0))
        with (patch.object(Path, "read_bytes", return_value=b'{"a":1,"a":2}'),
              redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as error):
            tool.main(args)
        self.assertEqual(error.exception.code, 2)


if __name__ == "__main__":
    unittest.main()
