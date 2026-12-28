"""Offline ODR checks on small groups of registry definitions."""
from itertools import permutations
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from type_registry import check_odr


def alias(size=4, align=4, target="PtrHandle<CutsceneScene>"):
    return dict(name="CutsceneScenePtr", kind="typedef", size=size, align=align, target=target)


def findings(*variants):
    issues = []

    def report(code, name, location, message, severity="error", **details):
        issues.append(dict(code=code, type=name, location=location, message=message,
                           severity=severity, **details))

    definitions = [dict(d, path=f"decomp/include/{i}.h", line=i)
                   for i, d in enumerate(variants, 1)]
    check_odr(definitions[0]["name"], definitions, report)
    return issues


class RegistryODRTests(unittest.TestCase):
    def test_same_target_with_partial_layout_remains_unverified(self):
        for group in permutations([alias(), alias(None, None)]):
            with self.subTest(group=group):
                issue, = findings(*group)
                self.assertEqual((issue["code"], issue["severity"]), ("odr.incomplete", "warning"))
                self.assertEqual(issue["type"], "CutsceneScenePtr")
                self.assertEqual(issue["sites"], ["decomp/include/1.h:1", "decomp/include/2.h:2"])
                self.assertEqual(issue["location"], issue["sites"][0])
                self.assertEqual(issue["differences"], ["size", "align"])
                self.assertIn("incomplete", issue["message"])

    def test_measurements_are_independent(self):
        for a, b, partial in [(alias(), alias(None, 4), ["size"]),
                              (alias(), alias(4, None), ["align"]),
                              (alias(4, None), alias(None, 4), ["size", "align"])]:
            with self.subTest(a=a, b=b):
                issue, = findings(a, b, a)
                self.assertEqual((issue["code"], issue["severity"]), ("odr.incomplete", "warning"))
                self.assertEqual(issue["differences"], partial)
                self.assertEqual(len(issue["sites"]), 3)

    def test_identical_views_have_no_difference_in_availability(self):
        for view in (alias(), alias(None, None), alias(4, None)):
            self.assertEqual(findings(view, view), [])

    def test_unknown_measurements_cannot_mask_known_conflicts(self):
        for other, differences in [(alias(8, 4), ["size"]), (alias(4, 8), ["align"]),
                                   (alias(8, 8), ["size", "align"])]:
            for group in permutations([alias(None, None), alias(), other]):
                with self.subTest(group=group):
                    issue, = findings(*group)
                    self.assertEqual((issue["code"], issue["severity"]), ("odr.typedef", "error"))
                    self.assertEqual(issue["differences"], differences)
                    self.assertEqual(len(issue["sites"]), 3)

    def test_distinct_target_is_a_conflict_even_without_layout(self):
        unknown = alias(None, None)
        other = alias(None, None, "PtrHandle<Other>")
        for group in [(unknown, other), (alias(), other), (unknown, alias(), other)]:
            with self.subTest(group=group):
                issue, = findings(*group)
                self.assertEqual((issue["code"], issue["severity"]), ("odr.typedef", "error"))
                self.assertEqual(issue["differences"], ["target"])

    def test_partial_layout_does_not_change_structural_conflict_category(self):
        view = dict(name="View", kind="struct", size=4, align=4, methods=[], fields=[])
        unknown = dict(view, size=None, align=None)
        for change, code in [(dict(methods=["run void ()"]), "odr.interface"),
                             (dict(kind="class"), "odr.interface"),
                             (dict(fields=[dict(name="x", type="int", size=4, offset=0)]), "odr.layout")]:
            with self.subTest(change=change):
                issue, = findings(unknown, view, dict(view, **change))
                self.assertEqual((issue["code"], issue["severity"]), (code, "error"))
                self.assertEqual(issue["differences"], list(change))


if __name__ == "__main__":
    unittest.main()
