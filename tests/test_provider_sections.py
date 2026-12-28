"""Synthetic worker observations for COFF section and provider validation."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import ci_compile_link_diag as ci


def unit(path="a.cpp", selection="ANY"):
    section = dict(index=1, name=".text", size=8, flags=0x60001020, relocations=0,
                   selection=selection, checksum=0, key="_f")
    if selection == "EXACT_MATCH":
        section["content_id"] = "a" * 64
    symbol = dict(name="_f", section=1, value=0, binding="external", function=True)
    run = dict(log=path, exit=0, ms=1, diagnostics=[], warnings={})
    return dict(path=path, compile=run, w3=run,
                coff=dict(sections=[section], definitions=[symbol], undefined={}))


def coalescible_report(*units):
    # Keep the saved rows in sync with the observations, even when both are wrong.
    providers, refs = ci.symbol_index(units)
    repeated = {name: rows for name, rows in providers.items() if len(rows) > 1}
    unresolved = {name: dict(referrers=sorted(paths), evidence="name_only", targets=[])
                  for name, paths in refs.items()}
    return dict(units=list(units), compiler={}, duplicates={}, coalescible=repeated, unresolved=unresolved,
                summary=dict(tus=len(units), headers=0, warning_codes={}, warnings=0, coalescible=len(repeated)))


class SectionTests(unittest.TestCase):
    def test_worker_section_fields(self):
        plain = dict(index=2, name=".data", flags=0xC0000040, size=8, relocations=0)
        u = unit()
        u["coff"]["sections"].append(plain)
        ci.validate_coff(u, {})
        for change in (dict(flags=True), dict(flags=1 << 32), dict(flags=0x01000000),
                       dict(size=1 << 32), dict(relocations=1 << 16), dict(name=1),
                       dict(parent=1), dict(checksum=0), dict(content_id="a" * 64)):
            with self.subTest(change=change):
                u["coff"]["sections"][1] = dict(plain, **change)
                with self.assertRaises(ValueError):
                    ci.validate_coff(u, {})

    def test_comdat_fields_depend_on_selection(self):
        for change in (dict(checksum=True), dict(checksum=1 << 32), dict(content_id="a" * 64)):
            with self.subTest(change=change):
                u = unit()
                u["coff"]["sections"][0].update(change)
                with self.assertRaises(ValueError):
                    ci.validate_coff(u, {})
        u = unit(selection="EXACT_MATCH")
        del u["coff"]["sections"][0]["content_id"]
        with self.assertRaises(ValueError):
            ci.validate_coff(u, {})

    def test_primary_cannot_hide_a_back_edge(self):
        u = unit()
        sections = u["coff"]["sections"]
        sections.append(dict(index=2, name=".xdata", flags=0x40001040, size=4, relocations=0,
                             selection="ASSOCIATIVE", parent=1, checksum=0))
        ci.validate_coff(u, {})
        self.assertEqual(ci.section_chain(sections, 2), [2, 1])
        sections[0]["parent"] = 2
        with self.subTest(api="validate_coff"), self.assertRaises(ValueError):
            ci.validate_coff(u, {})
        with self.subTest(api="section_chain"), self.assertRaises(ValueError):
            ci.section_chain(sections, 2)

    def test_matching_key_does_not_validate_an_invalid_definition_name(self):
        for name in ("", None, 7):
            with self.subTest(name=name):
                u = unit()
                u["coff"]["sections"][0]["key"] = name
                u["coff"]["definitions"][0]["name"] = name
                with self.assertRaises(ValueError):
                    ci.validate_coff(u, {})

    def test_zero_size_common_is_undefined(self):
        u = unit()
        common = dict(name="_data", section=0, value=4, binding="common", function=False)
        u["coff"]["definitions"].append(common)
        ci.validate_coff(u, {})
        common["value"] = 0
        with self.assertRaises(ValueError):
            ci.validate_coff(u, {})

    def test_i386_token_reserves_four_bytes(self):
        u = unit()
        obj = u["coff"]
        obj["sections"][0]["relocations"] = 2
        token = dict(section=1, section_offset=4, type=0x000C)
        other = dict(section=1, section_offset=0, type=6)
        obj["undefined"] = {"_token": [token], "_other": [other]}
        ci.validate_coff(u, {})
        for offset, neighbor in ((5, 0), (1, 4)):
            with self.subTest(offset=offset, neighbor=neighbor):
                token["section_offset"], other["section_offset"] = offset, neighbor
                with self.assertRaises(ValueError):
                    ci.validate_coff(u, {})


class CoalescibleTests(unittest.TestCase):
    def test_identical_relocation_can_target_a_local_definition_in_one_object(self):
        a, b = unit("a.cpp", "EXACT_MATCH"), unit("b.cpp", "EXACT_MATCH")
        for u in (a, b):
            u["coff"]["sections"][0]["relocations"] = 1
        # Both content IDs include (0, "_x", 6). Only a.cpp reports an undefined site.
        a["coff"]["undefined"]["_x"] = [dict(section=1, section_offset=0, type=6)]
        b["coff"]["sections"].append(dict(index=2, name=".data", flags=0xC0000040, size=4, relocations=0))
        b["coff"]["definitions"].append(dict(name="_x", section=2, value=0, binding="static", function=False))
        ci.validate_baseline(coalescible_report(a, b))

    def test_a_section_cannot_coalesce_with_itself(self):
        u = unit()
        ci.validate_baseline(coalescible_report(u, unit("b.cpp")))
        definitions = u["coff"]["definitions"]
        definitions.append(dict(definitions[0], value=4))
        report = coalescible_report(u)
        with self.assertRaises(ValueError):
            ci.validate_baseline(report)

    def test_matching_invalid_content_ids_do_not_prove_equality(self):
        for content_id in (None, "a" * 63, "g" * 64):
            with self.subTest(content_id=content_id):
                units = [unit(path, "EXACT_MATCH") for path in ("a.cpp", "b.cpp")]
                for u in units:
                    u["coff"]["sections"][0]["content_id"] = content_id
                report = coalescible_report(*units)
                with self.assertRaises(ValueError):
                    ci.validate_baseline(report)

    def test_equal_content_ids_cannot_override_contradictory_sections(self):
        a, b = unit("a.cpp", "EXACT_MATCH"), unit("b.cpp", "EXACT_MATCH")
        for u in (a, b):
            u["coff"]["sections"][0]["relocations"] = 1
            u["coff"]["undefined"]["_x"] = [dict(section=1, section_offset=0, type=6)]
        ci.validate_baseline(coalescible_report(a, b))
        # The worker includes the relocation triples in the content ID.
        obj = b["coff"]
        section = obj["sections"][0]
        site = obj["undefined"]["_x"][0]
        for row, field, value in ((section, "size", 12), (section, "relocations", 2),
                                  (site, "section_offset", 4), (site, "type", 20),
                                  (obj, "undefined", {"_y": [site]})):
            original = row[field]
            with self.subTest(field=field):
                row[field] = value
                report = coalescible_report(a, b)
                with self.assertRaises(ValueError):
                    ci.validate_baseline(report)
            row[field] = original


if __name__ == "__main__":
    unittest.main()
