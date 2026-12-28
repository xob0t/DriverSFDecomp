"""Synthetic VC9 transcripts for the object, /W3 and standalone header passes."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import ci_compile_link_diag as ci


def report():
    def run(source):
        return dict(log=source, exit=0, ms=1, diagnostics=[], warnings={})

    units = [dict(path="decomp/include/a.h", w3=run("unit0000.cpp")),
             dict(path="decomp/include/b.h", w3=run("unit0001.cpp")),
             dict(path="decomp/src/ui/draw.cpp", object="unit0002.obj",
                  compile=run("draw.cpp"), w3=run("draw.cpp"),
                  coff=dict(sections=[], definitions=[], undefined={}))]
    return dict(units=units, compiler=dict(version="15.00.30729.01"), duplicates={}, unresolved={},
                summary=dict(tus=1, headers=2, warnings=0, warning_codes={}))


class CompilerAgreementTests(unittest.TestCase):
    def test_command_line_warnings_count_per_w3_input(self):
        old, current = report(), report()
        warning = "\ncl : Command line warning D9002 : ignoring unknown option '/bad'"
        for unit in (current["units"][0], current["units"][2]):
            unit["w3"]["log"] += warning * 2
            ci.compile_diagnostics(Path("."), unit)
        failures = ci.regressions(current, old)
        for unit in (current["units"][0], current["units"][2]):
            with self.subTest(path=unit["path"]):
                self.assertEqual(unit["w3"]["warnings"], {"D9002": 2})
                self.assertTrue(any(unit["path"] in f and "D9002" in f for f in failures))

    def test_command_line_error_cannot_disappear_from_object_pass(self):
        current = report()
        tu = current["units"][2]
        tu["compile"]["log"] += "\ncl : Command line error D8021 : invalid numeric argument '/W5'"
        ci.compile_diagnostics(Path("."), tu)
        self.assertIn(tu["path"] + " failed compile", ci.regressions(current, None))

    def test_header_path_swap_cannot_grandfather_another_wrappers_warning(self):
        old, current = report(), report()
        for data, index in ((old, 0), (current, 1)):
            header = data["units"][index]
            header["w3"]["log"] += "\nshared.h(7) : warning C4100: 'x' : unreferenced formal parameter"
            ci.compile_diagnostics(Path("."), header)
            data["summary"].update(warnings=1, warning_codes={"C4100": 1})
        self.assertIn("b.h", "\n".join(ci.regressions(current, old)))
        # Leave both numbered compiler banners and all diagnostic totals untouched.
        a, b = old["units"][:2]
        a["path"], b["path"] = b["path"], a["path"]
        with self.assertRaises(ValueError):
            ci.regressions(current, old)

    def test_qualified_banner_cannot_point_at_a_sibling_with_the_same_name(self):
        old = report()
        tu = old["units"][2]
        tu["compile"]["log"] = r"decomp\src\ui\draw.cpp"
        ci.validate_baseline(old)
        tu["compile"]["log"] = r"decomp\src\world\draw.cpp"
        with self.assertRaises(ValueError):
            ci.validate_baseline(old)

    def test_second_input_banner_cannot_be_appended_to_a_header_run(self):
        old = report()
        old["units"][0]["w3"]["log"] += "\nunit0001.cpp"
        with self.assertRaises(ValueError):
            ci.validate_baseline(old)

    def test_only_command_line_diagnostics_can_precede_a_successful_vc9_banner(self):
        run = dict(log="cl : Command line warning D9002 : ignoring option\nunit0000.cpp", exit=0, ms=1)
        ci.validate_run(run, "wrapper", "unit0000.cpp", require_banner=True)
        run["log"] = "unexpected input\nunit0000.cpp"
        with self.assertRaisesRegex(ValueError, "wrong compiler input"):
            ci.validate_run(run, "wrapper", "unit0000.cpp", require_banner=True)


if __name__ == "__main__":
    unittest.main()
