#!/usr/bin/env python3
"""Check ledger-only weak deleting-destructor aliases against two saved VC9 builds.

    python tools/check_weak_delta.py build/spike/integration373 build/spike/integration375

Requires paired/, reloc.json, ci/snapshot.json and paired-ci/report.json on
both sides. Checks the effect of reviewed aliases, not their retail identity.
"""
import argparse
import json
from pathlib import Path
import re
import sys

if __package__:
    from . import check_vtable_delta as tables, ci_compile_link_diag as ci
else:
    import check_vtable_delta as tables
    import ci_compile_link_diag as ci

ledger, compare, require = tables.ledger, tables.compare, tables.require
same = compare.dashboard.same_values
FUNCTIONS = "symbols/functions.jsonl"


def changes(old, new):
    # Enforce confirmed entries, distinct labels and append-only history.
    added = {(va, name) for _, va, name in ledger.additions(old, new, "function")}
    result = {}
    for va, row in new.items():
        prior = old.get(va, {})
        if same(prior, row):
            continue
        tables.validate_row(va, row)
        aliases = row["aliases"][len(prior.get("aliases", [])):]
        require(len(aliases) == 1 and re.fullmatch(r"\?\?_E(?:\w+|\?\$[A-Za-z0-9_@$]+)@@UAEPAXI@Z", aliases[0]),
                f"{va}: expected one weak deleting-destructor alias")
        previous = prior.get("evidence", {}).get("static", [])
        citations = row["evidence"]["static"]
        require(len(citations) == len(previous) + 1 and
                citations[-1].strip() not in {s.strip() for s in previous}, f"{va}: need new evidence")
        if prior:
            expected = dict(prior, aliases=row["aliases"], evidence=dict(prior["evidence"], static=citations))
            require(same(row, expected), f"{va}: existing function changed")
        else:
            require(row.get("section", ".text") == ".text" and row["evidence"]["runtime"] == []
                    and row["name"].strip() and not row["name"].startswith("?")
                    and type(row["size"]) is int and row["size"] > 0, f"{va}: invalid new function")
        result[va, aliases[0]] = row
    primaries = {(va, new[va]["name"]) for va in new.keys() - old.keys()}
    require(result and added == result.keys() | primaries, "expected only weak aliases and new primaries")
    return result


def replay(folder):
    root = folder / "paired"
    audit, digest = compare.read_audit(folder / "reloc.json", None)
    inputs, records = compare.checkout_scope(root)
    compare.validate(audit, 4, inputs, records)
    data = ci.snapshot(root, 1, folder / "ci/snapshot.json")
    report = ci.analyze(root, data)
    # This also checks the current provider graph and audit against this checkout.
    ci.attach_relocations(root, report, folder / "reloc.json")
    saved = ci.saved_report((folder / "paired-ci/report.json").read_bytes())
    require(not report["failures"] and same(saved, dict(report, baseline_used=True)),
            f"{folder}: paired CI does not reproduce")
    return audit, digest, report


def build_inputs(report):
    # Compare the full build, including diagnostics, apart from elapsed times.
    units = []
    for unit in report["units"]:
        copy = dict(unit)
        for key in ("w3", "compile"):
            if key in unit:
                copy[key] = dict(unit[key], ms=0)
        units.append(copy)
    return dict(units=units, link=dict(report["link"], ms=0),
                resolved=report["resolved"], unresolved=report["unresolved"],
                analysis={k: v for k, v in report["analysis_sha256"].items() if k != FUNCTIONS},
                input_sha256=report["input_sha256"])


def check_fallback(report, slot, row):
    path, owner, index = slot["owner_file"], slot["owner"], slot["owner_section"]
    offset = int(slot["va"], 16) - int(slot["owner_va"], 16)
    alias = slot["symbol"]
    scalar = "??_G" + alias[4:]
    cls = alias[4:-len("@@UAEPAXI@Z")]
    keys = {alias, scalar, owner}
    require(owner.startswith("??_7" + cls + "@@6B"), f"{alias}: table class differs")
    require(type(offset) is int and offset >= 0 and offset % 4 == 0, f"{alias}: bad slot offset")
    units = report["units"]
    record = report["resolved"][alias]
    referrers = list(record["referrers"])
    require(path in referrers and len(referrers) == len(set(referrers)), f"{alias}: bad referrers")
    aliases = ci.alias_index(units)
    expected_aliases = sorted(
        [dict(alias=alias, target=scalar, path=p, kind="weak") for p in referrers],
        key=lambda item: item["path"],
    )
    actual_aliases = sorted(
        [item for name, items in aliases.items() for item in items if name in keys or item["target"] in keys],
        key=lambda item: (item["path"], item["alias"], item["target"]),
    )
    require(actual_aliases == expected_aliases, f"{alias}: competing fallback")
    by_path = {u["path"]: u["coff"] for u in units if "coff" in u}
    obj = by_path[path]
    providers_by_path = {p["path"]: p for p in record["providers"]}
    require(len(providers_by_path) == len(record["providers"]) and set(providers_by_path) == set(referrers),
            f"{alias}: provider/referrer mismatch")
    helper = providers_by_path[path]["section"]
    definitions = [(u["path"], d) for u in units for d in u.get("coff", {}).get("definitions", [])
                   if d["name"] in keys]
    for p, d in definitions:
        require(p in providers_by_path and d["binding"] == "external" and d["value"] == 0,
                f"{alias}: conflicting definition in {p}")
    require(len(definitions) == 2 * len(referrers) and
            (path, dict(name=owner, binding="external", section=index, value=0, function=False)) in definitions and
            (path, dict(name=scalar, binding="external", section=helper, value=0, function=True)) in definitions,
            f"{alias}: conflicting or missing definition")
    table, body = (obj["sections"][n - 1] for n in (index, helper))
    require(table["name"] == ".rdata" and table["key"] == owner and table["size"] >= offset + 4
            and body["name"] == ".text" and body["key"] == scalar and body["size"] > 0
            and body["size"] == row.get("size", body["size"])
            and table["selection"] == body["selection"] == "ANY", f"{alias}: wrong COMDAT")
    for p, prov in providers_by_path.items():
        p_obj = by_path[p]
        p_body = p_obj["sections"][prov["section"] - 1]
        require(prov["size"] == body["size"] and p_body["name"] == ".text"
                and p_body["key"] == scalar and p_body["selection"] == "ANY"
                and p_body["size"] == body["size"], f"{alias}: inconsistent provider in {p}")
    refs = [(name, ref["type"]) for name, sites in obj["undefined"].items() for ref in sites
            if ref["section"] == index and ref["section_offset"] == offset]
    require(refs == [(alias, tables.vr.DIR32)], f"{alias}: wrong slot or provider")


def upgrade(a, b):
    return a["status"] == "unproven" and same(b, dict(a, status="verified"))


def check_sites(before, after, added, old, reports):
    def index(raw):
        sites = {compare.location(s, replay=True): s for s in raw["sites"]}
        require(len(sites) == len(raw["sites"]), "duplicate observation")
        return sites

    left, right = index(before), index(after)
    require(left.keys() == right.keys(), "relocation locations changed")
    for key in ("aliases", "binding_conflicts"):
        require(same(before[key], after[key]), f"{key} changed")
    slots, slot_bases, owners = {}, set(), set()
    for loc, a in left.items():
        key = a["base"], a["symbol"]
        if key not in added:
            continue
        va, alias = key
        offset = int(a["va"], 16) - int(a["owner_va"], 16)
        expected_db = ["DB label " + old[va]["name"]] if va in old else []
        retained = [r for r in a["review"] if r not in expected_db]
        require(all(re.fullmatch(
            r"(?:callee name differs from definition \?ScalarDeleting(?:Dtor|Destroy)@(?:\w+|\?\$[A-Za-z0-9_@$]+)@@[A-Za-z0-9_@?$]+|multiple COFF symbols at 0x[0-9A-Fa-f]+)",
            r,
        ) for r in retained), f"{alias}: unexpected review note {retained}")
        expected_before_review = sorted(expected_db + retained)
        require(a["source"] == "vtable" and a["kind"] == "function_pointer"
                and a["section"] == ".text" and a["target"] == va and a["relocation"] == tables.vr.DIR32
                and offset >= 0 and offset % 4 == 0
                and a["status"] == a["target_status"] == "unproven"
                and sorted(a["review"]) == expected_before_review and not any(a[k] for k in (
                    "addend", "owner_offset", "binding_scope", "owner_scope", "providers", "evidence",
                    "errors", "target_errors", "binding_error")), f"{alias}: unexpected original slot")
        require(same(right[loc], dict(a, review=retained, evidence="function DB", status="verified",
                                     target_status="verified")), f"{alias}: unexpected slot change")
        for report in reports:
            check_fallback(report, a, added[key])
        slots.setdefault(key, set()).add(a["va"])
        slot_bases.add(a["owner_va"])
        owners.add((a["owner_file"], a["owner_section"], a["owner"], a["owner_va"]))
    require(slots.keys() == added.keys(), "unused alias")

    # Both graphs have already been recomputed by compact_reloc. Permit only
    # status changes on these exact providers and their dependent callers.
    providers = 0
    for loc, a in left.items():
        b = right[loc]
        if (a["base"], a["symbol"]) in slots or same(a, b):
            continue
        require(a["source"] == ".text" and a["kind"] == "vtable"
                and same(b, dict(a, providers=b["providers"])), f"{a['va']}: unrelated change")
        for x, y in zip(a["providers"], b["providers"], strict=True):
            if same(x, y):
                continue
            require((x["file"], x["section"], x["symbol"], x["base"]) in owners and upgrade(x, y),
                    f"{a['va']}: unrelated provider")
            providers += 1
    functions = []
    require(before["functions"].keys() == after["functions"].keys(), "function inventory changed")
    for va, a in before["functions"].items():
        b = after["functions"][va]
        if not same(a, b):
            require(upgrade(a, b) and set(a["vtable_deps"]).intersection(slot_bases),
                    f"{va}: unrelated function")
            functions.append(va)
    return dict(slots=sorted(v for vs in slots.values() for v in vs), providers=providers, functions=sorted(functions))


def check(before, after):
    roots = [folder / "paired" for folder in (before, after)]
    fixed = [ledger.fixed_inputs(root) for root in roots]
    require(fixed[0] == fixed[1] and (roots[0] / "symbols/globals.jsonl").read_bytes()
            == (roots[1] / "symbols/globals.jsonl").read_bytes(), "unrelated inputs changed")
    old, new = [ledger.ledger(root / FUNCTIONS) for root in roots]
    added = changes(old, new)
    a, first, left = replay(before)
    b, last, right = replay(after)
    require(same(build_inputs(left), build_inputs(right)), "build or resolution changed")
    result = check_sites(a, b, added, old, (left, right))
    return dict(before=first, after=last, sites=len(a["sites"]),
                failed=sum(s["status"] == "failed" for s in a["sites"]), **result)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    args = parser.parse_args(argv)
    try:
        print(json.dumps(check(args.before.resolve(), args.after.resolve()), indent=2, sort_keys=True))
    except (ValueError, TypeError, KeyError, IndexError, AttributeError, OSError, OverflowError) as exc:
        print(f"check_weak_delta: {exc}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
