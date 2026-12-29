#!/usr/bin/env python3
"""Check ledger-only changes to vtable references and virtual function pointers.

    python tools/check_vtable_delta.py build/spike/integration235 build/spike/integration237

Both inputs must be saved integration passes with paired/ and reloc.json.
Requires unchanged providers, failed observations and whole-function verdicts.
Independent evidence is still needed for the meaning of every new name.
"""
import argparse
from collections import Counter
import json
from pathlib import Path
import sys

if __package__:
    from . import check_ledger_delta as ledger
else:
    import check_ledger_delta as ledger

compare, vr, require = ledger.compare, ledger.verify_relocs, ledger.require
TABLES = "symbols/vtables.jsonl"


def validate_row(va, row):
    require(row["build"] == "pc-1.04" and int(row["rva"], 16) + 0x400000 == int(va, 16),
            f"{va}: wrong build or RVA")
    citations = row["evidence"]["static"]
    require(isinstance(citations, list) and citations and all(isinstance(c, str) and c.strip() for c in citations),
            f"{va}: missing static evidence")


def table_changes(before, after, functions):
    require(before.keys() <= after.keys(), "removed vtable")
    known = {s for row in before.values() if row["status"].startswith("confirmed-")
             for s in (row["name"], row.get("class_name"), *(row.get("aliases") or []))}
    changes = {}
    for va, row in after.items():
        old = before.get(va)
        if old == row:
            continue
        validate_row(va, row)
        require(row["kind"] == "vtable" and row["status"].startswith("confirmed-"), f"{va}: unconfirmed table")
        slots, count = row["slots"], row["slot_count"]
        require(type(count) is int and count > 0 and isinstance(slots, list) and count == len(slots),
                f"{va}: wrong slot count")
        for i, slot in enumerate(slots):
            target = slot["va"]
            require(type(slot["index"]) is int and slot["index"] == i
                    and int(slot["rva"], 16) + 0x400000 == int(target, 16), f"{va}: invalid slot {i}")
            if "name" in slot:
                require(slot["name"] == functions[target]["name"], f"{va}: slot {i} name differs")
        aliases = row.get("aliases", [])
        require(isinstance(aliases, list), f"{va}: invalid aliases")
        if old is None:
            require(row["status"] == "confirmed-static" and row["section"] == ".rdata"
                    and not row["evidence"]["runtime"], f"{va}: expected new static table")
            names = [row["class_name"], *aliases]
            labels = [row["name"], *names]
        else:
            prior = old.get("aliases", [])
            evidence, previous = row["evidence"]["static"], old["evidence"]["static"]
            expected = dict(old, aliases=aliases, slots=slots, slot_count=count,
                            evidence=dict(old["evidence"], static=evidence))
            require(row == expected and not old.get("slots") and not old.get("slot_count")
                    and aliases[:len(prior)] == prior and evidence[:len(previous)] == previous
                    and len(evidence) > len(previous), f"{va}: table history or extent changed")
            labels = names = aliases[len(prior):]
        require(names and all(isinstance(n, str) and n.strip() for n in labels)
                and len(set(labels)) == len(labels) and not known.intersection(labels),
                f"{va}: missing or conflicting names")
        known.update(labels)
        for name in names:
            changes["vtable", va, name] = row
    return changes


def check_extent(site, row):
    base = int(site["base"], 16)
    slots = row["slots"]
    addresses = [vr.hx(base + 4 * i) for i in range(len(slots))]
    payload = b"".join(int(slot["va"], 16).to_bytes(4, "little") for slot in slots)
    require(site["providers"], f"{site['va']}: missing provider")
    for provider in site["providers"]:
        require(not provider["error"] and provider["base"] == site["base"] and provider["slots"] == addresses
                and provider["size"] == len(payload) and bytes.fromhex(provider["payload"]["pe"]) == payload
                and len(bytes.fromhex(provider["payload"]["obj"])) == len(payload),
                f"{site['va']}: provider extent or target words differ")


def check_sites(before, after, additions, previous):
    def index(raw):
        sites = {compare.location(s, replay=True): s for s in raw["sites"]}
        require(len(sites) == len(raw["sites"]), "duplicate observation")
        return sites

    for key in ("aliases", "binding_conflicts"):
        require(before[key] == after[key], f"{key} changed")
    left, right = index(before), index(after)
    require(left.keys() == right.keys(), "relocation locations changed")
    counts = {va: dict(fn) for va, fn in before["functions"].items()}
    gains, fields = Counter(), set()
    for location, a in left.items():
        b = right[location]
        kind = {(".text", "vtable"): "vtable", ("vtable", "function_pointer"): "function"}.get(
            (a["source"], a["kind"]))
        key = kind, a["base"], vr.identifier(a["symbol"])
        if key not in additions:
            require(a == b, f"{a['va']}: unrelated observation changed")
            continue
        require(a["relocation"] == vr.DIR32 and a["base"] == a["target"] and not a["addend"]
                and a["status"] == a["target_status"] == "unproven" and not a["evidence"],
                f"{a['va']}: expected unproven direct address")
        review = list(a["review"])
        old = previous[kind].get(a["base"])
        if old:
            label = "DB label " + old["name"]
            require(review.count(label) == 1, f"{a['va']}: prior label mismatch")
            review.remove(label)
        require(b == dict(a, status="verified", target_status="verified", evidence=kind + " DB", review=review),
                f"{a['va']}: unexpected change to site, review or provider")
        if kind == "vtable":
            check_extent(a, additions[key])
            fn = counts[a["function"]]
            fn["unproven"] -= 1
            fn["verified"] += 1
        gains[key] += 1
        fields.add(a["va"])
    require(counts == after["functions"], "unexpected function verdict or counters")
    require(gains and gains.keys() == additions.keys(), "missing or unused ledger change")
    return dict(observations=sum(gains.values()), addresses=len(fields),
                additions=[dict(kind=k, base=v, label=n, observations=c) for (k, v, n), c in sorted(gains.items())])


def check(before, after):
    roots = [folder / "paired" for folder in (before, after)]
    fixed = [ledger.fixed_inputs(root) for root in roots]
    for root, inventory in zip(roots, fixed):
        inventory.pop(TABLES)
        inventory["symbols/globals.jsonl"] = (root / "symbols/globals.jsonl").read_bytes()
    require(fixed[0] == fixed[1], "unrelated inputs changed")
    old, new = [ledger.ledger(root / "symbols/functions.jsonl") for root in roots]
    prior, tables = [ledger.ledger(root / TABLES) for root in roots]
    added = table_changes(prior, tables, new)
    for key in ledger.additions(old, new, "function"):
        _, va, name = key
        row = new[va]
        validate_row(va, row)
        if va in old:
            require(len(row["evidence"]["static"]) > len(old[va]["evidence"]["static"]),
                    f"{va}: missing new evidence")
        else:
            require(row["section"] == ".text" and not row["evidence"]["runtime"], f"{va}: invalid new function")
            # Template keys can only be bound by their full decoration. A new
            # descriptive primary label then accompanies the observed alias.
            if name == row["name"] and any("?$" in s and s.startswith("?")
                                           for s in row.get("aliases", [])):
                continue
        added[key] = row

    audits, digests = [], []
    for root in roots:
        raw, digest = compare.read_audit(root.parent / "reloc.json", None)
        inputs, records = compare.checkout_scope(root)
        compare.dashboard.compact_reloc(raw, inputs, records)
        compare.validate(raw, 4, inputs, records)
        audits.append(raw)
        digests.append(digest)
    result = check_sites(*audits, added, {"function": old, "vtable": prior})
    return dict(before=digests[0], after=digests[1], sites=len(audits[0]["sites"]),
                failed=sum(s["status"] == "failed" for s in audits[0]["sites"]), **result)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    args = parser.parse_args(argv)
    try:
        print(json.dumps(check(args.before, args.after), indent=2, sort_keys=True))
    except (ValueError, TypeError, KeyError, IndexError, AttributeError, OSError, OverflowError) as exc:
        print(f"check_vtable_delta: {exc}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
