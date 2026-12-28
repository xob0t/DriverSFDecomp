"""Offline COFF observations for caller bounds and unresolved-site comparisons."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import ci_compile_link_diag as ci


TU = "decomp/src/caller.cpp"
NAME = "_missing"
TEXT = dict(name=".text", flags=0x1000, selection="ANY", key="_caller")
DEBUG = dict(name=".debug$S", flags=0)


def child(parent):
    return dict(name=".debug$F", flags=0x1000, selection="ASSOCIATIVE", parent=parent)


def unit(*sections, at=1):
    inventory, definitions = [], []
    for n, section in enumerate(sections, 1):
        inventory.append(dict(section, index=n, size=111, relocations=1))
        if "key" in section:
            definitions.append(dict(name=section["key"], section=n, value=0, binding="static", function=True))
    site = dict(section=at, section_offset=77, type=20)
    return dict(path=TU, coff=dict(sections=inventory, definitions=definitions, undefined={NAME: [site]}))


def sites(*sections, at=1):
    observation = unit(*sections, at=at)
    ci.validate_coff(observation, {})
    return ci.reference_sites(observation, NAME)


class RecoveredBoundsTests(unittest.TestCase):
    def test_entire_caller_must_fit_even_when_operand_fits(self):
        matches = {"0x00415430": dict(file=TU, symbol="_caller", exact=True,
                                      compiled_size=111, byte_diffs=0, fuzzy_pct=100, orig_size=111)}
        for start in (0, 12):
            with self.subTest(start=start):
                observation = unit(TEXT)
                obj = observation["coff"]
                obj["definitions"][0]["value"] = start
                obj["undefined"][NAME][0].update(section_offset=start + 77, caller="0x00415430",
                                                 offset=77, target="0x004085D0")
                section = obj["sections"][0]
                section["size"] = start + 111
                ci.validate_coff(observation, matches)
                section["size"] -= 1
                with self.assertRaisesRegex(ValueError, "invalid recovered site"):
                    ci.validate_coff(observation, matches)


class SiteIdentityTests(unittest.TestCase):
    def test_unique_comdat_survives_unrelated_insertion(self):
        self.assertEqual(sites(TEXT, child(1)), sites(DEBUG, TEXT, child(2), at=2))

    def test_association_tracks_parent_and_distinguishes_child(self):
        original = sites(TEXT, child(1), at=2)
        self.assertEqual(original, sites(DEBUG, TEXT, child(2), at=3))
        self.assertNotEqual(original, sites(TEXT, child(1)))
        self.assertNotEqual(original, sites(dict(TEXT, key="_other"), child(1), at=2))
        self.assertNotEqual(original, sites(TEXT, dict(child(1), name=".xdata"), at=2))

    def test_ambiguous_and_keyless_sections_keep_their_numbers(self):
        for sections, first, second in (((TEXT, TEXT), 1, 2), ((DEBUG, DEBUG), 1, 2),
                                        ((TEXT, child(1), child(1)), 2, 3)):
            with self.subTest(sections=sections):
                self.assertNotEqual(sites(*sections, at=first), sites(*sections, at=second))

    def test_duplicate_parent_keys_cannot_hide_a_changed_association(self):
        self.assertNotEqual(sites(TEXT, TEXT, child(1), at=3), sites(TEXT, TEXT, child(2), at=3))

    def test_renumbering_cannot_hide_a_replacement(self):
        original = sites(TEXT)
        shifted = unit(DEBUG, TEXT, at=2)
        for change in (dict(section_offset=78), dict(type=6)):
            with self.subTest(change=change):
                changed = deepcopy(shifted)
                changed["coff"]["undefined"][NAME][0].update(change)
                self.assertTrue(ci.reference_sites(changed, NAME) - original)
        self.assertTrue(sites(DEBUG, dict(TEXT, key="_other"), at=2) - original)


if __name__ == "__main__":
    unittest.main()
