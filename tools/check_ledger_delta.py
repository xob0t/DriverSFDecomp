#!/usr/bin/env python3
"""Check two saved ledger-only integration passes without rebuilding.

    python tools/check_ledger_delta.py build/spike/integration188 build/spike/integration196

Each directory must contain paired/ and reloc.json. This checks the exact
effects of added ledger names. It cannot establish that those names are
correct. Review the independent evidence before accepting a checkpoint.
"""
from collections import Counter
import argparse
import hashlib
import json
from pathlib import Path
import sys

if __package__:
    from . import compare_reloc_audits as compare, verify_relocs
else:
    import compare_reloc_audits as compare
    import verify_relocs

require = compare.require
LEDGERS = {"symbols/functions.jsonl": "function", "symbols/globals.jsonl": "global"}
MUTABLE = {"review", "evidence", "target_status", "status"}


def fixed_inputs(root):
    paths = [root / "progress/matches.json", root / "tools/verify_relocs.py"]
    for directory in ("decomp", "types/include", "builds", "symbols"):
        paths.extend(p for p in (root / directory).rglob("*") if p.is_file())
    return {p.relative_to(root).as_posix(): hashlib.sha256(p.read_bytes().replace(b"\r\n", b"\n")).digest()
            for p in paths if p.relative_to(root).as_posix() not in LEDGERS}


def ledger(path):
    records = {}
    with path.open(encoding="utf-8") as stream:
        for line in stream:
            row = json.loads(line, object_pairs_hook=compare.dashboard.unique_object)
            require(row["va"] not in records, f"{path}: duplicate address {row['va']}")
            records[row["va"]] = row
    return records


def additions(before, after, kind):
    """Allow new static entries or appended aliases and static evidence."""
    require(before.keys() <= after.keys(), f"removed {kind} record")
    known = {name for row in before.values() if row["status"].startswith("confirmed-")
             for name in (row["name"], *(row.get("aliases") or []))}
    for va, row in after.items():
        old = before.get(va)
        if old == row:
            continue
        require(row["kind"] == kind and row["status"].startswith("confirmed-"), f"{va}: unconfirmed entry")
        names = row.get("aliases") or []
        evidence = row["evidence"]["static"]
        require(isinstance(names, list) and isinstance(evidence, list) and evidence, f"{va}: missing evidence")
        if old is None:
            require(row["status"] == "confirmed-static", f"{va}: expected static entry")
            new = [row["name"], *names]
        else:
            prior = old.get("aliases") or []
            citations = old["evidence"].get("static", [])
            require(names[:len(prior)] == prior and evidence[:len(citations)] == citations,
                    f"{va}: existing aliases or evidence changed")
            expected = dict(old, aliases=names, evidence=dict(old["evidence"], static=evidence))
            require(row == expected, f"{va}: existing record changed")
            new = names[len(prior):]
        require(new and len(set(new)) == len(new) and not known.intersection(new),
                f"{va}: expected distinct new labels")
        known.update(new)
        for name in new:
            yield kind, va, name


def check_sites(before, after, added):
    def index(sites):
        keyed = {compare.location(site, replay=True): site for site in sites}
        require(len(keyed) == len(sites), "duplicate site")
        return keyed

    for key in ("binding_conflicts", "aliases"):
        require(before[key] == after[key], f"{key} changed")
    left, right = index(before["sites"]), index(after["sites"])
    require(left.keys() == right.keys(), "relocation locations changed")
    gains = Counter()
    for key, a in left.items():
        b = right[key]
        if a == b:
            continue
        va = a["va"]
        require(a.keys() == b.keys() and all(a[k] == b[k] for k in a.keys() - MUTABLE),
                f"{va}: relocation identity, target or provider changed")
        kind = {"call": "function", "function_pointer": "function", "global": "global"}.get(a["kind"])
        require(kind and a["source"] == ".text" and not a["evidence"] and b["evidence"] == kind + " DB"
                and all(a[k] == "unproven" and b[k] == "verified" for k in ("target_status", "status")),
                f"{va}: unexpected verdict or evidence change")
        require(Counter(b["review"]) == Counter(r for r in a["review"] if not r.startswith("DB label ")),
                f"{va}: unrelated review change")
        label = (b["symbol"] if (kind, b["base"], b["symbol"]) in added
                 else verify_relocs.identifier(b["symbol"]))
        gains[kind, b["base"], label] += 1
    require(set(gains) == added, f"unaccounted ledger or operand changes: {sorted(set(gains) ^ added)}")
    return gains


def check(before, after):
    roots = [folder / "paired" for folder in (before, after)]
    require(fixed_inputs(roots[0]) == fixed_inputs(roots[1]), "non-ledger inputs changed")
    added = {key for path, kind in LEDGERS.items()
             for key in additions(ledger(roots[0] / path), ledger(roots[1] / path), kind)}
    audits, coverage = [], []
    for root in roots:
        raw, digest = compare.read_audit(root.parent / "reloc.json", None)
        inputs, records = compare.checkout_scope(root)
        # Check current verdict rules as well as the archive's reverse indexes.
        compact = compare.dashboard.compact_reloc(raw, inputs, records)
        compare.validate(raw, 4, inputs, records)
        audits.append(raw)
        coverage.append(dict(sha256=digest, **compact["coverage"]["verified"]))
    gains = check_sites(*audits, added)
    return dict(before=coverage[0], after=coverage[1], sites=len(audits[0]["sites"]),
                failed_operands=sum(site["status"] == "failed" for site in audits[0]["sites"]),
                verified_operands=sum(gains.values()),
                additions=[dict(kind=k, base=v, label=n, operands=count)
                           for (k, v, n), count in sorted(gains.items())])


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    args = parser.parse_args(argv)
    try:
        print(json.dumps(check(args.before, args.after), indent=2, sort_keys=True))
    except (ValueError, TypeError, KeyError, IndexError, AttributeError, OSError) as exc:
        print(f"check_ledger_delta: {exc}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
