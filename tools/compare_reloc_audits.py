#!/usr/bin/env python3
"""Compare PC 1.04 relocation audits offline, using the pinned v3 archive or two v4 replays.

    python tools/compare_reloc_audits.py audit_anchored.json audit_v4.json --out delta.json
    python tools/compare_reloc_audits.py --v4-v4 before.json after.json --json

Exit 0 for a complete comparison, 1 for changed destinations, changed v4
provider inventories or incomplete site correspondence, 2 for invalid inputs.
Verdict changes are diagnostic. Both reports must match the same checkout.
This reads the current source inventory and the two reports, never the PE.

Site counts are observations. PE fields are keyed by VA and relocation type.
In v4 replays, changed_sites counts result changes. Provider inventories
are compared separately per joined reference by definition and slot layout.
Unmatched observations retain their own inventories without inferring pairs.
Only v4 records enough COFF identity to count physical binding failures.
The local target verdict and the overall verdict can differ when a scoped
symbol has conflicting destinations. Review flags overlap both verdicts.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
import sys

if __package__:
    from . import generate_dashboard as dashboard
else:
    import generate_dashboard as dashboard


# research/verification-ef8d561.md pins the raw file, including its encoding.
V3_SHA256 = "70c480deaa90648545c814c002676b6810a2a4e16badf9646a87b1450a92eaf9"
STATES = dashboard.STATES
require = dashboard.require
LOCATION = ("source", "owner_file", "owner", "owner_va", "va")
COFF_OWNER = ("owner_section", "owner_offset", "owner_scope")
PROVIDER = ("file", "section", "offset", "scope", "symbol")
ARCHIVE_LABELS = ("v3", "v4")
REPLAY_LABELS = ("before", "after")
RESULT = ("target", "base", "addend", "section", "kind", "target_status", "status",
          "binding_error", "target_errors", "evidence", "review")


def checkout_scope(root):
    paths = {p.relative_to(root).as_posix() for p in (root / "decomp/src").rglob("*.cpp")}
    sha = dashboard.load(root / "builds/pc-1.04.json")["sha256"]
    inventory = dashboard.load(root / "progress/matches.json")["functions"]
    records = {int(key, 16): item for key, item in inventory.items()}
    require(records and len(records) == len(inventory) and {r["file"] for r in records.values()} == paths,
            "source and progress inventories disagree")
    return dict(pe_sha256=sha, tu_sha256=dict.fromkeys(paths),
                input_digest=dashboard.relocation_digest(root, paths, sha)), records


def counts(values):
    totals = Counter(values)
    return {state: totals[state] for state in STATES}


def physical(site):
    # A COFF field can be reached under multiple names or through several
    # callers. Keep each PE placement, including conflicting destinations.
    offset = site["owner_offset"] + int(site["va"], 16) - int(site["owner_va"], 16)
    return site["owner_file"], site["owner_section"], offset, site["va"]


def physical_status(aliases, destination):
    # The verifier counts one representative per field. Only a singleton
    # names that representative, and even then it omits the caller.
    if "singleton" in destination:
        aliases = [s for s in aliases if destination["singleton"] == dict(
            file=s["owner_file"], source=s["source"], va=s["va"], owner=s["owner"], owner_va=s["owner_va"])]
        require(aliases, "binding singleton disagrees")
    states = {s["target_status"] for s in aliases}
    require(len(states) == 1, "ambiguous local status for physical binding site")
    return states.pop()


def check_conflicts(raw, conflicts):
    """Cross-check the v4 inventory against all observations in each scope."""
    rows = raw["binding_conflicts"]
    require(isinstance(rows, list) and len(rows) == len(conflicts), "binding conflict count mismatch")
    by_name = {(c["scope"], c["symbol"]): c for c in rows}
    require(by_name.keys() == conflicts.keys(), "binding conflict scope mismatch")
    total = 0
    for name, uses in conflicts.items():
        row = by_name[name]
        destinations = defaultdict(lambda: defaultdict(list))
        for s in uses:
            destinations[s["base"]][physical(s)].append(s)
        size = sum(map(len, destinations.values()))
        total += size
        require(type(row["observations"]) is int and type(row["sites"]) is int
                and row["observations"] == len(uses) and row["sites"] == size
                and len(row["destinations"]) == len(destinations), "physical binding totals disagree")
        reported = {d["base"]: d for d in row["destinations"]}
        require(reported.keys() == destinations.keys(), "binding destinations disagree")
        for base, sites in destinations.items():
            detail = reported[base]
            require(("singleton" in detail) == (len(sites) == 1), "binding singleton count disagrees")
            local = counts(physical_status(aliases, detail) for aliases in sites.values())
            require(type(detail["sites"]) is int and detail["sites"] == len(sites)
                    and all(type(detail["local"][state]) is int for state in STATES)
                    and detail["local"] == local, "binding destination counts disagree")
    return total


def validate(raw, version, inputs, records):
    require(type(raw.get("verifier_version")) is int and raw["verifier_version"] == version,
            f"expected verifier_version {version}")
    # This also checks zero-field functions, group and per-function counts,
    # evidence, overlapping fields, dependencies and the v4 provider graph.
    # Both inputs are archived measurements. Newer verification rules may
    # account for the precise changes that this diagnostic needs to show.
    compact = dashboard.compact_reloc(raw, inputs, records, historical=True)
    aliases = raw["aliases"]
    require(isinstance(aliases, dict) and type(raw["summary"]["aliases"]) is int
            and len(aliases) == raw["summary"]["aliases"], "alias count mismatch")
    reverse = defaultdict(set)
    conflicts = defaultdict(list)
    fields = {}
    for s in raw["sites"]:
        require(all(dashboard.va(dashboard.address(s[k])) == s[k] for k in ("va", "owner_va", "target"))
                and type(s["relocation"]) is int and s["owner_file"] in inputs["tu_sha256"],
                "invalid relocation identity")
        if version == 4:
            identity = physical(s)
            definition = (s["symbol"], s["relocation"], s["addend"], s["binding_scope"])
            require(fields.setdefault(identity, definition) == definition,
                    f"contradictory COFF field at {s['va']}")
        if s["kind"] in dashboard.LITERALS or s["kind"] in ("switch_base", "switch_entry"):
            continue
        if version == 4:
            name = dashboard.scoped(s["binding_scope"], s["symbol"])
            if s["binding_error"]:
                conflicts[s["binding_scope"], s["symbol"]].append(s)
        else:
            # v3 only serialized scopes in the reverse alias inventory.
            local = dashboard.scoped(s["owner_file"], s["symbol"])
            name = local if local in aliases.get(s["base"], ()) else s["symbol"]
        reverse[s["base"]].add(name)
    require(all(isinstance(names, list) for names in aliases.values())
            and {va: sorted(names) for va, names in reverse.items() if len(names) > 1}
            == {va: sorted(names) for va, names in aliases.items()},
            "alias inventory disagrees with sites")
    physical_conflicts = check_conflicts(raw, conflicts) if version == 4 else None
    sites = raw["sites"]
    bound = [s for s in sites if s["binding_error"]]
    summary = dict(verifier_version=version, pe_sha256=inputs["pe_sha256"], input_digest=inputs["input_digest"],
                   units=raw["summary"]["units"], functions=len(records), sites=len(sites),
                   sources=dict(Counter(s["source"] for s in sites)), aliases=len(aliases),
                   pe_fields=len({(s["va"], s["relocation"]) for s in sites}),
                   local=counts(s["target_status"] for s in sites), overall=compact["fields"],
                   binding_failures=len(bound), binding_local=counts(s["target_status"] for s in bound),
                   conflicting_symbols=len({s["symbol"] for s in bound}),
                   scoped_conflicts=len(conflicts) if version == 4 else None,
                   review=sum(bool(s["review"]) for s in sites),
                   physical_binding_failures=physical_conflicts,
                   named=compact["verifier_coverage"], address=compact["coverage"])
    verdicts = {}
    for tu in compact["tus"].values():
        for va, row in tu["functions"].items():
            address = dashboard.verdict(dashboard.field_counts(row, compact["vtables"]))
            verdicts[va] = dict(named=raw["functions"][va]["status"], address=address)
    summary["named_address_differences"] = {
        va: result for va, result in verdicts.items() if result["named"] != result["address"]}
    return summary, verdicts


def location_fields(s, replay):
    # A shared vtable retains only its first caller. Ordinary data tables
    # are rechecked in the context of each caller's local labels.
    caller = ("function",) if s["source"] == "table" else ()
    return LOCATION + caller + (COFF_OWNER if replay else ())


def location(s, *, replay=False):
    return tuple(s[k] for k in location_fields(s, replay))


def comparison_value(s, field):
    # Flag order is incidental. Keep duplicates in comparisons and emitted details.
    value = s[field]
    return sorted(value) if field in ("review", "target_errors") else value


def detail(s):
    keys = (*LOCATION, "file", "function", "symbol", "relocation", *RESULT,
            *COFF_OWNER, "binding_scope", "local_target")
    return {k: comparison_value(s, k) for k in keys if k in s}


def provider_inventory(site):
    # Compare the definitions and their layout. PE placement belongs to the
    # reference, and a provider's verdict can change solely through its slots.
    inventory = []
    for p in sorted(site["providers"], key=lambda p: tuple(p[k] for k in PROVIDER)):
        base = int(p["base"], 16)
        definition = {k: p[k] for k in (*PROVIDER, "size")}
        definition["slot_offsets"] = [int(va, 16) - base for va in p["slots"]]
        inventory.append(definition)
    return inventory


def index_sites(sites, *, replay=False):
    index = defaultdict(list)
    targets = {}
    for s in sites:
        owner = location(s, replay=replay)
        if replay:
            require(isinstance(s["owner"], str) and isinstance(s["symbol"], str),
                    f"invalid v4 COFF name at {s['va']}")
            require(owner not in index, f"ambiguous v4 relocation owner at {s['va']}")
        index[owner].append(s)
        key = s["va"], s["relocation"]
        require(targets.setdefault(key, s["target"]) == s["target"], f"contradictory PE target at {key}")
    for group in index.values():
        if len(group) > 1:
            group.sort(key=lambda s: json.dumps(detail(s), sort_keys=True))
    return index, targets


def compare_sites(before, after, *, replay=False):
    def unmatched_details(group):
        if replay:
            return [dict(detail(s), providers=provider_inventory(s)) for s in group]
        return [detail(s) for s in group]

    first, second = REPLAY_LABELS if replay else ARCHIVE_LABELS
    old, old_pe = index_sites(before, replay=replay)
    new, new_pe = index_sites(after, replay=replay)
    physical_changes = [{"va": va, "relocation": typ, first: old_pe[va, typ], second: new_pe[va, typ]}
                        for va, typ in sorted(old_pe.keys() & new_pe.keys()) if old_pe[va, typ] != new_pe[va, typ]]
    added, removed, unjoinable, changes, provider_changes = [], [], [], [], []
    transitions = {field: Counter() for field in ("target_status", "status", "binding_error", "review")}
    changed = Counter()
    joined = 0
    for key in sorted(old.keys() | new.keys()):
        left, right = old[key], new[key]
        if not left:
            added.extend(unmatched_details(right))
            continue
        if not right:
            removed.extend(unmatched_details(left))
            continue
        # v3 has no COFF section or definition offset. Never pair by order,
        # by destination, or by verdict when a projected key is ambiguous.
        reason = None
        if len(left) != 1 or len(right) != 1:
            reason = "ambiguous_owner"
        elif left[0]["relocation"] != right[0]["relocation"]:
            reason = "relocation_changed"
        elif left[0]["symbol"] != right[0]["symbol"]:
            reason = "symbol_changed"
        elif replay and left[0]["binding_scope"] != right[0]["binding_scope"]:
            reason = "binding_scope_changed"
        elif replay and left[0].get("local_target") != right[0].get("local_target"):
            # A label spelling is only local to its definition. Even a missing
            # identity on the historical side prevents an exact v4 join.
            reason = "local_target_changed"
        elif replay and left[0]["addend"] != right[0]["addend"]:
            reason = "addend_changed"
        if reason:
            unjoinable.append({"reason": reason, first: unmatched_details(left), second: unmatched_details(right)})
            continue
        a, b = left[0], right[0]
        joined += 1
        if replay and (a["providers"] or b["providers"]):
            previous, current = provider_inventory(a), provider_inventory(b)
            if previous != current:
                keys = (*location_fields(a, replay), "symbol", "binding_scope", "relocation", "addend")
                provider_changes.append(dict(site={k: a[k] for k in keys}, before=previous, after=current))
        for field, matrix in transitions.items():
            x, y = a[field], b[field]
            if field in ("binding_error", "review"):
                x, y = bool(x), bool(y)
            matrix[f"{x}->{y}"] += 1
        diff = [field for field in RESULT if comparison_value(a, field) != comparison_value(b, field)]
        if diff:
            changed.update(diff)
            changes.append({"fields": diff, first: detail(a), second: detail(b)})
    summary = dict(joined=joined, added=len(added), removed=len(removed),
                   changed_sites=len(changes), changed_targets=changed["target"], changed_bases=changed["base"],
                   changed_pe_targets=len(physical_changes), changed_local=changed["target_status"],
                   changed_overall=changed["status"], full_join=not (added or removed or unjoinable))
    for label, sites, unmatched in ((first, before, removed), (second, after, added)):
        count = sum(len(row[label]) for row in unjoinable)
        summary[f"unjoinable_{label}"] = count
        require(joined + len(unmatched) + count == len(sites), "incomplete observation accounting")
    result = dict(summary=summary, transitions=transitions, changes=changes, added=added, removed=removed,
                  unjoinable=unjoinable, pe_target_changes=physical_changes)
    if replay:
        result["provider_changes"] = provider_changes
        summary["changed_provider_inventories"] = len(provider_changes)
    return result


def compare_audits(v3, v4, inputs, records):
    return _compare_audits(v3, v4, inputs, records, replay=False)


def compare_v4_replays(before, after, inputs, records):
    return _compare_audits(before, after, inputs, records, replay=True)


def _compare_audits(before, after, inputs, records, *, replay):
    """Check both reports against one independent inventory before joining."""
    first, second = REPLAY_LABELS if replay else ARCHIVE_LABELS
    old, left = validate(before, 4 if replay else 3, inputs, records)
    new, right = validate(after, 4, inputs, records)
    result = compare_sites(before["sites"], after["sites"], replay=replay)
    result[first], result[second] = old, new
    result["function_changes"] = [
        {"va": va, "file": before["functions"][va]["file"], first: left[va], second: right[va]}
        for va in sorted(left) if left[va] != right[va]]
    a, b = before["aliases"], after["aliases"]
    result["alias_changes"] = []
    for va in sorted(a.keys() | b.keys()):
        previous, current = sorted(a.get(va, [])), sorted(b.get(va, []))
        if previous != current:
            result["alias_changes"].append({"base": va, first: previous, second: current})
    result["summary"].update(changed_aliases=len(result["alias_changes"]),
                             changed_functions=len(result["function_changes"]))
    return result


def read_audit(path, expected):
    data = path.read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    require(expected is None or digest == expected.lower(), f"{path}: unexpected SHA-256 {digest}")
    raw = json.loads(data, object_pairs_hook=dashboard.unique_object)
    require(isinstance(raw, dict), f"{path}: expected an audit object")
    return raw, digest


def print_summary(report):
    first, second = REPLAY_LABELS if "before" in report else ARCHIVE_LABELS
    for version in (first, second):
        s = report[version]
        print(f"{version}  {s['units']} TUs, {s['functions']} functions, {s['sites']} observations, "
              f"{s['pe_fields']} PE fields")
        print(f"    {s['local']['failed']} local failures, {s['binding_failures']} binding failures "
              f"({s['binding_local']['failed']} overlap), "
              f"{s['overall']['failed']} overall failures, {s['aliases']} alias addresses")
        if s["physical_binding_failures"] is not None:
            print(f"    {s['scoped_conflicts']} scoped conflicts at {s['physical_binding_failures']} physical sites")
        print(f"    {s['named']['failed']['funcs']} named and {s['address']['failed']['funcs']} "
              f"address-based function failures, {len(s['named_address_differences'])} different verdicts")
    s = report["summary"]
    print(f"{s['joined']} joined, {s['added']} added, {s['removed']} removed, "
          f"{s['unjoinable_' + first]} {first} and {s['unjoinable_' + second]} {second} sites unjoinable")
    if "provider_changes" in report:
        print(f"{s['changed_sites']} changed site results, "
              f"{s['changed_provider_inventories']} changed provider inventories at joined sites")
    print(f"Changes  {s['changed_targets']} joined targets, {s['changed_bases']} adjusted bases, "
          f"{s['changed_pe_targets']} PE targets across all shared fields, {s['changed_local']} local and "
          f"{s['changed_overall']} overall verdicts, {s['changed_functions']} functions, "
          f"{s['changed_aliases']} alias groups")


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("before", type=Path, help="pinned audit_anchored.json or first v4 report with --v4-v4")
    parser.add_argument("after", type=Path, help="full raw verifier v4 JSON")
    parser.add_argument("--v4-v4", action="store_true", dest="replay", help="compare two full v4 audits")
    parser.add_argument("--before-sha256", help="require the first v4 report hash (only with --v4-v4)")
    parser.add_argument("--v4-sha256", "--after-sha256", help="require the second report hash")
    parser.add_argument("--json", action="store_true", help="print deterministic JSON instead of text")
    parser.add_argument("--out", type=Path, help="also save JSON to a new file, refusing overwrites")
    args = parser.parse_args(argv)
    try:
        require(args.replay or args.before_sha256 is None, "--before-sha256 requires --v4-v4")
        first, second = REPLAY_LABELS if args.replay else ARCHIVE_LABELS
        before, sha_before = read_audit(args.before, args.before_sha256 if args.replay else V3_SHA256)
        after, sha_after = read_audit(args.after, args.v4_sha256)
        compare = compare_v4_replays if args.replay else compare_audits
        report = compare(before, after, *checkout_scope(dashboard.ROOT))
        report[first]["report_sha256"] = sha_before
        report[second]["report_sha256"] = sha_after
        if args.out or args.json:
            data = json.dumps(report, sort_keys=True, indent=2, allow_nan=False)
            if args.out:
                with args.out.open("x", encoding="utf-8", newline="\n") as stream:
                    stream.write(data + "\n")
        if args.json:
            print(data)
        else:
            print_summary(report)
        summary = report["summary"]
        return int(not summary["full_join"] or bool(summary["changed_bases"] or summary["changed_pe_targets"]
                                                    or report.get("provider_changes")))
    except (ValueError, TypeError, KeyError, IndexError, AttributeError, OSError) as exc:
        print(f"compare_reloc_audits: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
