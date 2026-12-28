"""Cross-check v4 table walks against independent COFF definitions and uses."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import generate_dashboard as dashboard
import reconcile_link as rl


CODE, TABLES = "code.cpp", "tables.cpp"
CALLER, BASE, CALLBACK = 0x401000, 0x600000, 0x402000


def definition(name, offset, *, code=False, binding="external"):
    return dict(name=name, binding=binding, section=1 if code else 2, value=offset, function=code)


def fixture(*, same_file=False, local=False):
    """Two external tables at distinct offsets feed the same image address."""
    caller = TABLES if same_file else CODE
    objects = {path: dict(definitions=[], undefined={},
                          sections=[dict(index=1, name=".text", size=48)]) for path in (CODE, TABLES)}
    objects[caller]["definitions"].append(definition("_caller", 0, code=True))
    tables = objects[TABLES]
    tables["sections"].append(dict(index=2, name=".rdata", size=24))
    tables["definitions"].extend([definition("_hooks", 0), definition("_alias", 0),
                                  definition("_hooks", 8), definition("_unvisited", 16)])
    if not same_file:
        objects[caller]["undefined"]["_hooks"] = [
            dict(section=1, section_offset=4, type=6, caller=dashboard.va(CALLER),
                 offset=4, target=dashboard.va(BASE))]
    if local:
        tables["definitions"].extend([definition("_fn", 16, code=True, binding="static"),
                                      definition("_other", 32, code=True, binding="static")])
    else:
        objects[CODE]["definitions"].append(definition("_fn", 16, code=True))
        # Only the first two fields are inside the walked tables.
        tables["undefined"]["_fn"] = [dict(section=2, section_offset=n, type=6) for n in (4, 12, 20)]
    units = [dict(path=path, coff=obj) for path, obj in objects.items()]
    providers, refs = rl.ci.symbol_index(units)
    resolved = {name: dict(referrers=sorted(paths), providers=providers[name]) for name, paths in refs.items()}
    report = dict(units=units, resolved=resolved, unresolved={})

    root = dashboard.verify_relocs.Site(
        caller, CALLER, CALLER + 4, "_hooks", 6, 0, BASE, ".rdata", kind="global", evidence="global DB",
        owner="_caller", owner_file=caller, owner_va=CALLER, owner_section=1, binding_scope="").as_dict()
    sites = [root]
    for offset in (0, 8):
        root["providers"].append(dict(file=TABLES, section=2, offset=offset, scope="", symbol="_hooks",
                                      base=dashboard.va(BASE), size=8, slots=[dashboard.va(BASE + 4)],
                                      payload=dict(obj="00" * 8, pe="0000000000204000"),
                                      error="", status="verified"))
        slot = dashboard.verify_relocs.Site(
            caller, CALLER, BASE + 4, "_fn", 6, 0, CALLBACK, ".text", kind="function_pointer",
            source="table", owner="_hooks", owner_file=TABLES, owner_va=BASE, owner_section=2,
            owner_offset=offset, binding_scope=TABLES if local else "", evidence="function DB").as_dict()
        if local:
            slot["local_target"] = dict(scope=TABLES, section=1, offset=16, type=32, storage=3)
        sites.append(slot)
    return report, sites


def checked_audit(sites):
    """Every mutation must still pass the standalone audit replay before the join."""
    caller = sites[0]["file"]
    counts = {"global": dict(verified=1)}
    if len(sites) > 1:
        counts["table_slot"] = dict(verified=len(sites) - 1)
    function = dict(file=caller, code_sites=1, verified=1, unproven=0, failed=0, status="verified", vtable_deps=[])
    audit = dict(verifier_version=4, input_digest="synthetic", sites=sites, functions={dashboard.va(CALLER): function},
                 summary=dict(sha256="test", units=2, functions=1, sites=len(sites), counts=counts))
    inputs = dict(input_digest="synthetic", pe_sha256="test", tu_sha256={CODE: None, TABLES: None})
    records = {CALLER: dict(file=caller, symbol="_caller", orig_size=16, exact=True,
                            compiled_size=16, byte_diffs=0, fuzzy_pct=100)}
    dashboard.compact_reloc(audit, inputs, records)
    return audit


class ProviderJoinTests(unittest.TestCase):
    def test_distinct_providers_and_unvisited_data_stay_separate(self):
        for same_file in (False, True):
            with self.subTest(same_file=same_file):
                report, sites = fixture(same_file=same_file)
                fields, groups = rl.partition(report, checked_audit(sites))
                self.assertEqual([row["observations"] for row in fields["_fn"]], [[1], [2], []])
                self.assertEqual(groups["resolved"], [1, 2] if same_file else [0, 1, 2])
                if same_file:
                    self.assertEqual(groups["defined_here"], [0])

    def test_one_provider_cannot_stand_in_for_two_in_the_same_object(self):
        for same_file in (False, True):
            with self.subTest(same_file=same_file):
                report, sites = fixture(same_file=same_file)
                root = sites[0]
                root["providers"].pop()
                sites.pop()
                root["payload"] = root["providers"][0]["payload"]
                audit = checked_audit(sites)
                with self.assertRaises(ValueError):
                    rl.partition(report, audit)

    def test_walked_data_cannot_omit_known_resolved_fields_without_recovered_targets(self):
        for size in (8, 4):
            with self.subTest(size=size):
                report, sites = fixture()
                # Claim plain bytes in place of both slots, or end both walks just before them.
                for provider in sites[0]["providers"]:
                    data = provider["payload"]["pe"][:2 * size]
                    provider.update(size=size, slots=[], payload=dict(obj=data, pe=data))
                audit = checked_audit(sites[:1])
                with self.assertRaises(ValueError):
                    rl.partition(report, audit)

    def test_resolved_slot_cannot_belong_to_an_earlier_table_across_a_definition(self):
        report, sites = fixture()
        # Unlike the alias at zero, this definition ends the first table before its slot.
        report["units"][1]["coff"]["definitions"].append(definition("_next", 4, binding="static"))
        audit = checked_audit(sites)
        with self.assertRaises(ValueError):
            rl.partition(report, audit)

    def test_agreeing_local_targets_must_identify_the_named_static(self):
        report, sites = fixture(local=True)
        _, groups = rl.partition(report, checked_audit(sites))
        self.assertEqual(groups["static"], [1, 2])
        for slot in sites[1:]:
            slot["local_target"]["offset"] = 32  # Both now identify _other.
        audit = checked_audit(sites)
        with self.assertRaises(ValueError):
            rl.partition(report, audit)


if __name__ == "__main__":
    unittest.main()
