"""Offline report consistency checks using historical observations only."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import ci_compile_link_diag as ci


NAME = "?Vec4_Select@@YA?AUAIVec4@@ABU1@00@Z"
CALLER = "0x00415430"
TARGET = "0x004085D0"
OTHER = "0x004085E0"
TU = "decomp/src/ai/stuck.cpp"
HEADER = "decomp/include/Movie.h"
WARNING = HEADER + "(213) : warning C4099: 'MoviePlayer' : first seen using 'struct'"


def report():
    def run(log):
        return dict(log=log, exit=0, ms=1)

    site = dict(section=1, section_offset=77, type=20, caller=CALLER, offset=77, target=TARGET)
    # Leave spare relocation capacity so a duplicate must fail on its address.
    obj = dict(sections=[dict(index=1, name=".text", size=128, flags=0x60000020, relocations=3)],
               definitions=[dict(section=1, value=0, name="_Caller", binding="external", function=True)],
               undefined={NAME: [site]})
    units = [dict(path=HEADER, w3=run("unit0000.cpp\n" + WARNING)),
             dict(path=TU, object="unit0001.obj", compile=run("stuck.cpp"), w3=run("stuck.cpp"), coff=obj)]
    for unit in units:
        ci.compile_diagnostics(Path("."), unit)
    entry = dict(evidence="relocation", targets=[dict(va=TARGET)], referrers=[TU],
                 coverage=ci.site_coverage({TU: [site]}))
    return dict(units=units, compiler=dict(version="15.00.30729.01"), flags=[], binary_sha256="ab",
                link_flags=ci.LINK_FLAGS, link=None, unresolved={NAME: entry}, duplicates={},
                summary=dict(tus=1, headers=1, warnings=1, warning_codes={"C4099": 1}))


class BaselineTests(unittest.TestCase):
    def setUp(self):
        self.old = report()
        self.obj = self.old["units"][1]["coff"]
        self.sites = self.obj["undefined"][NAME]
        self.entry = self.old["unresolved"][NAME]

    def test_duplicate_site_cannot_hide_a_target_substitution(self):
        del self.entry["coverage"]  # Anchored reports predate coverage counts.
        current = deepcopy(self.old)
        current["units"][1]["coff"]["undefined"][NAME][0]["target"] = OTHER
        self.assertIn("target " + OTHER, ci.regressions(current, self.old)[0])
        self.sites.append(dict(self.sites[0], target=OTHER))
        self.entry["targets"].append(dict(va=OTHER))
        with self.assertRaisesRegex(ValueError, "COFF site"):
            ci.regressions(current, self.old)
        self.obj["undefined"]["_another"] = [self.sites.pop()]
        self.entry["targets"].pop()
        with self.assertRaisesRegex(ValueError, "COFF site"):
            ci.validate_baseline(self.old)

    def test_legacy_inventory_must_match_recovered_targets(self):
        del self.entry["coverage"]
        ci.validate_baseline(self.old)
        for evidence, addresses in [("relocation", []), ("relocation", [OTHER]),
                                    ("relocation", [TARGET, TARGET]), ("relocation", [TARGET, OTHER]),
                                    ("unique_name_candidate", [TARGET]), ("name_only", [])]:
            with self.subTest(evidence=evidence, addresses=addresses):
                self.entry.update(evidence=evidence, targets=[dict(va=va) for va in addresses])
                with self.assertRaisesRegex(ValueError, "baseline targets"):
                    ci.validate_baseline(self.old)

    def test_name_candidates_do_not_certify_recovered_sites(self):
        self.sites[0] = dict(section=1, section_offset=77, type=20)
        self.entry.update(evidence="unique_name_candidate", coverage=ci.site_coverage({TU: self.sites}))
        ci.validate_baseline(self.old)
        self.entry.update(evidence="name_only", targets=[])
        ci.validate_baseline(self.old)
        self.entry.update(evidence="relocation", targets=[dict(va=TARGET)])
        with self.assertRaisesRegex(ValueError, "baseline targets"):
            ci.validate_baseline(self.old)

    def test_mixed_target_multiplicity_and_missing_modern_coverage(self):
        self.sites.extend([dict(self.sites[0], section_offset=i, offset=i, target=OTHER) for i in (82, 87)])
        self.entry.update(targets=[dict(va=TARGET), dict(va=OTHER)], coverage=ci.site_coverage({TU: self.sites}))
        ci.validate_baseline(self.old)
        self.sites[1]["target"] = TARGET  # Same target set and total, different multiplicities.
        with self.assertRaisesRegex(ValueError, "coverage"):
            ci.validate_baseline(self.old)
        self.old["summary"]["matched_coverage"] = {}
        del self.entry["coverage"]
        with self.assertRaisesRegex(ValueError, "coverage"):
            ci.validate_baseline(self.old)

    def test_old_coff_checks_geometry_and_recovery_without_live_matches(self):
        ci.validate_baseline(self.old)
        for key, value in [("section", 0), ("section_offset", 125), ("offset", True), ("offset", 76),
                           ("caller", "bad"), ("target", "bad"), ("type", 7)]:
            with self.subTest(key=key):
                original = self.sites[0]
                self.sites[0] = dict(original, **{key: value})
                with self.assertRaises(ValueError):
                    ci.validate_baseline(self.old)
                self.sites[0] = original
        for key in ("caller", "offset", "target"):
            with self.subTest(missing=key):
                saved = self.sites[0].pop(key)
                with self.assertRaisesRegex(ValueError, "recovered site"):
                    ci.validate_baseline(self.old)
                self.sites[0][key] = saved
        self.obj["definitions"][0]["function"] = False
        with self.assertRaisesRegex(ValueError, "caller"):
            ci.validate_baseline(self.old)

    def test_caller_and_function_start_must_agree_across_sites(self):
        self.sites.append(dict(self.sites[0], section_offset=90, offset=90))
        self.entry["coverage"] = ci.site_coverage({TU: self.sites})
        ci.validate_baseline(self.old)
        self.sites[1]["caller"] = "0x00415500"
        with self.assertRaisesRegex(ValueError, "caller"):
            ci.validate_baseline(self.old)
        self.obj["definitions"].append(dict(self.obj["definitions"][0], name="_Other", value=85))
        self.sites[1].update(caller=CALLER, offset=5)
        with self.assertRaisesRegex(ValueError, "caller"):
            ci.validate_baseline(self.old)

    def test_log_only_warning_replacement_cannot_grandfather_new_diagnostic(self):
        current = deepcopy(self.old)
        header = current["units"][0]
        run = header["w3"]
        run["log"] = run["log"].replace("MoviePlayer", "NewClass")
        ci.compile_diagnostics(Path("."), header)
        self.assertIn("NewClass", ci.regressions(current, self.old)[0])
        self.old["units"][0]["w3"]["log"] = run["log"]
        with self.assertRaisesRegex(ValueError, "diagnostics disagree"):
            ci.regressions(current, self.old)

    def test_compare_saved_diagnostics_to_own_logs_before_ignoring_line_shifts(self):
        run = self.old["units"][0]["w3"]
        run["diagnostics"][0].update(dependency="old classification", source="old source")
        ci.validate_baseline(self.old)
        for key in ("message", "code", "level", "location"):
            with self.subTest(key=key):
                row = run["diagnostics"][0]
                saved = row[key]
                row[key] = "changed"
                with self.assertRaisesRegex(ValueError, "diagnostics disagree"):
                    ci.validate_baseline(self.old)
                row[key] = saved
        del run["diagnostics"]
        with self.assertRaisesRegex(ValueError, "diagnostics disagree"):
            ci.validate_baseline(self.old)

    def test_compile_diagnostics_checked_too(self):
        run = self.old["units"][1]["compile"]
        run["log"] += "\n" + WARNING
        run["warnings"] = {"C4099": 1}
        with self.assertRaisesRegex(ValueError, "diagnostics disagree"):
            ci.validate_baseline(self.old)

    def test_vc9_requires_correct_source_banners_for_reports_and_snapshots(self):
        cfg = dict(compiler=self.old["compiler"], flags=[], sha256="ab")
        matches = {CALLER: dict(file=TU, symbol="_Caller", exact=True,
                                compiled_size=128, byte_diffs=0, fuzzy_pct=100, orig_size=128)}
        paths = [HEADER, TU]
        ci.validate_snapshot(self.old, paths, cfg, matches)
        for index, stage in [(0, "w3"), (1, "w3"), (1, "compile")]:
            run = self.old["units"][index][stage]
            original = run["log"]
            for banner in ("wrong.cpp", "unrecognized", ""):
                with self.subTest(index=index, stage=stage, banner=banner):
                    run["log"] = banner + original[len(original.splitlines()[0]):]
                    with self.assertRaisesRegex(ValueError, "compiler input"):
                        ci.validate_baseline(self.old)
                    with self.assertRaisesRegex(ValueError, "compiler input"):
                        ci.validate_snapshot(self.old, paths, cfg, matches)
            run["log"] = original
        self.old["compiler"] = {}
        self.old["units"][1]["w3"]["log"] = ""
        ci.validate_baseline(self.old)


if __name__ == "__main__":
    unittest.main()
