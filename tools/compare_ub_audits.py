#!/usr/bin/env python3
"""Compare two saved audit_ub_false_positives.py JSON reports offline.

    python tools/compare_ub_audits.py before.json after.json [--json]

The executable fingerprint and recorded coverage cannot establish source
identity. Compare input digests when both reports have them. Older reports
remain unverified. No checkout, scanner, game image or external index is consulted.

Cancel identical findings with multiplicity at each (file, line, VA). A
promotion requires the original cast evidence plus an explicit use in the
alias finding. Group remaining two-sided changes without guessing pairs.
Exit 0 for a valid comparison, including differences, and 2 for bad inputs.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
import re
import sys
from typing import NamedTuple


LEVELS = ("CRITICAL", "HIGH", "MEDIUM", "LOW")
COVERAGE = {".cpp", ".h", "annotations", "overrides"}
SYMBOLS = {"full", "qualified", "different", "missing"}
LOCATION = ("file", "line", "va")
BOUNDARY = set(LOCATION) | {"size", "aot", "next", "delta", "end", "padding", "tail", "after", "table"}
TABLE = {"offset", "targets", "alignment", "map_bytes", "unknown"}
USE = re.compile(r"(.+ -> .+ in .+) (dereferenced|indexed|used as receiver) at line ([1-9][0-9]*)")


class Detail(NamedTuple):
    rule: str
    severity: str
    evidence: str


FINDING = set(LOCATION) | set(Detail._fields)


def require(condition, message):
    if not condition:
        raise ValueError(message)


def count(value, minimum=0):
    return type(value) is int and value >= minimum


def nonempty(value):
    return isinstance(value, str) and value.strip()


def address(value):
    return isinstance(value, str) and re.fullmatch(r"0x[0-9A-F]{8}", value)


def location(row, *, nullable):
    require(nonempty(row["file"]) and count(row["line"], 1)
            and (nullable and row["va"] is None or address(row["va"])), "invalid file, line or VA")
    return row["file"], row["line"], row["va"]


def boundary_index(rows, expected):
    require(isinstance(rows, list) and len(rows) == expected, "incomplete override boundaries")
    index = {}
    markers = set()
    for row in rows:
        require(isinstance(row, dict) and row.keys() == BOUNDARY, "invalid boundary fields")
        file, line, va = location(row, nullable=False)
        require(va not in index, f"duplicate boundary VA {va}")
        require((file, line) not in markers, f"duplicate override marker in {file} at line {line}")
        markers.add((file, line))
        index[va] = row
        size, nxt, delta = row["size"], row["next"], row["delta"]
        require(count(size, 1) and (row["aot"] is None or count(row["aot"]))
                and row["end"] == f"0x{int(va, 16) + size:08X}", f"invalid boundary size at {va}")
        require((nxt is None and delta is None) or
                (address(nxt) and count(delta, 1) and int(nxt, 16) - int(va, 16) == delta),
                f"invalid boundary successor at {va}")
        gap = 8 if delta is None else max(0, delta - size)
        require(count(row["padding"]) and row["padding"] <= gap, f"invalid padding at {va}")
        for key, length in (("tail", size), ("after", gap)):
            window = row[key]
            require(isinstance(window, str) and len(window.split()) == min(6, length)
                    and all(re.fullmatch(r"[0-9a-f]{2}", b) for b in window.split()),
                    f"invalid boundary {key} at {va}")
        table = row["table"]
        if table is not None:
            require(isinstance(table, dict) and table.keys() == TABLE and all(map(count, table.values()))
                    and table["targets"] >= 2 and table["alignment"] <= 3
                    and table["offset"] + 4 * table["targets"] + table["map_bytes"] + table["unknown"] == size,
                    f"invalid boundary table at {va}")
    return index


def validate(raw):
    require(isinstance(raw, dict) and raw.keys() - {"input_digest"} == {
        "sha256", "coverage", "symbols", "parse_errors", "severity", "findings", "boundaries"
    }, "expected a complete UB audit object")
    if "input_digest" in raw:
        digest = raw["input_digest"]
        require(isinstance(digest, str) and re.fullmatch(r"[0-9a-f]{64}", digest), "invalid input digest")
    sha = raw["sha256"]
    require(isinstance(sha, str) and re.fullmatch(r"[0-9a-fA-F]{64}", sha), "invalid executable SHA-256")
    require(raw["parse_errors"] == {}, "expected empty parse_errors")
    cov, symbols, severity = raw["coverage"], raw["symbols"], raw["severity"]
    require(isinstance(cov, dict) and cov.keys() == COVERAGE and all(map(count, cov.values()))
            and cov[".cpp"] and cov[".h"] and cov["annotations"] and cov["overrides"] <= cov["annotations"],
            "invalid coverage")
    require(isinstance(symbols, dict) and symbols.keys() <= SYMBOLS and all(map(count, symbols.values()))
            and sum(symbols.values()) == cov["annotations"], "symbols disagree with annotations")
    boundaries = boundary_index(raw["boundaries"], cov["overrides"])
    require(isinstance(severity, dict) and severity.keys() == set(LEVELS)
            and all(map(count, severity.values())), "invalid severity histogram")
    require(isinstance(raw["findings"], list), "expected a findings array")
    sites = defaultdict(Counter)
    levels = Counter()
    rules = {level: Counter() for level in LEVELS}
    for i, row in enumerate(raw["findings"]):
        require(isinstance(row, dict) and row.keys() == FINDING
                and row["severity"] in LEVELS and nonempty(row["rule"]) and nonempty(row["evidence"]),
                f"invalid finding {i}")
        detail = Detail(row["rule"], row["severity"], row["evidence"])
        sites[location(row, nullable=True)][detail] += 1
        levels[detail.severity] += 1
        rules[detail.severity][detail.rule] += 1
    require(all(levels[s] == severity[s] for s in LEVELS), "severity histogram disagrees with findings")
    # Qualified destructor spellings can be silent. Missing or different
    # symbols always produce one diagnostic per marker in check_symbol.
    diagnostics = Counter(row["rule"] for row in raw["findings"])
    require(diagnostics["missing-coff"] + diagnostics["orphan-marker"] == symbols.get("missing", 0)
            and diagnostics["coff-drift"] == symbols.get("different", 0)
            and diagnostics["coff-signature"] <= symbols.get("qualified", 0),
            "symbols disagree with COFF diagnostics")
    return sites, boundaries, dict(findings=len(raw["findings"]), severity=severity, rules=rules)


def promotions(left, right):
    """Consume only unambiguous cast origins and uses in one location's residuals."""
    views, uses = defaultdict(list), defaultdict(list)
    old_aliases = {d.evidence for d in left if d.rule == "alias"}
    new_views = {d.evidence for d in right if d.rule == "cast-view"}
    for item in left:
        if item.rule == "cast-view" and item.evidence not in new_views:
            views[item.evidence].append(item)
    for item in right:
        if item.rule != "alias" or item.evidence in old_aliases:
            continue
        match = USE.fullmatch(item.evidence)
        if match:
            uses[match[1]].append((item, match[2], int(match[3])))
    for evidence in sorted(views.keys() & uses.keys()):
        if len(views[evidence]) != 1 or len(uses[evidence]) != 1:
            continue
        before, = views[evidence]
        (after, action, line), = uses[evidence]
        for _ in range(min(left[before], right[after])):
            left[before] -= 1
            right[after] -= 1
            yield dict(before=before._asdict(), after=after._asdict(), action=action, use_line=line)


def compare_audits(before, after):
    """Return disjoint differences. Raw counts include both sides of every change."""
    old, old_bounds, first = validate(before)
    new, new_bounds, second = validate(after)
    sha = before["sha256"].lower()
    require(sha == after["sha256"].lower(), "different executable SHA-256")
    verified = "input_digest" in before and "input_digest" in after
    if verified:
        require(before["input_digest"] == after["input_digest"], "different audit input digests")
    for key in ("coverage", "symbols"):
        require(before[key] == after[key], f"different {key}")
    require(old_bounds == new_bounds, "different override boundaries")

    unchanged = 0
    added, removed, promoted, changes = [], [], [], []
    for key in sorted(old.keys() | new.keys(), key=lambda k: (k[0], k[1], k[2] or "")):
        site = dict(zip(LOCATION, key))
        unchanged += sum((old[key] & new[key]).values())
        left, right = old[key] - new[key], new[key] - old[key]
        if left and right:
            promoted.extend(dict(site, **pair) for pair in promotions(left, right))
        previous = [d._asdict() for d in sorted(left.elements())]
        current = [d._asdict() for d in sorted(right.elements())]
        if previous and current:
            changes.append(dict(site, before=previous, after=current))
        else:
            removed.extend(dict(site, **d) for d in previous)
            added.extend(dict(site, **d) for d in current)

    summary = dict(unchanged=unchanged, raw_removed=first["findings"] - unchanged,
                   raw_added=second["findings"] - unchanged, promotions=len(promoted),
                   changed_locations=len(changes), changed_before=sum(len(c["before"]) for c in changes),
                   changed_after=sum(len(c["after"]) for c in changes), removed=len(removed), added=len(added))
    return dict(executable_sha256=sha, source_identity_verified=verified,
                input_digest=before["input_digest"] if verified else None, coverage=before["coverage"],
                symbols=before["symbols"], before=first, after=second, summary=summary,
                promotions=promoted, changes=changes, removed=removed, added=added)


def unique_object(pairs):
    obj = {}
    for key, value in pairs:
        require(key not in obj, f"duplicate JSON key {key!r}")
        obj[key] = value
    return obj


def read_audit(path):
    try:
        return json.loads(path.read_bytes(), object_pairs_hook=unique_object)
    except ValueError as exc:
        raise ValueError(f"{path}: {exc}") from exc


def print_summary(report):
    cov = report["coverage"]
    identity = f"matching inputs {report['input_digest']}" if report["source_identity_verified"] else "source identity unverified"
    print(f"Executable SHA-256 {report['executable_sha256']} ({identity})")
    print(f"{cov['.cpp']} sources, {cov['.h']} headers, {cov['annotations']} annotations, "
          f"{cov['overrides']} overrides, 0 parse errors")
    first, second, s = report["before"], report["after"], report["summary"]
    print(f"Findings {first['findings']} -> {second['findings']}, {s['unchanged']} unchanged, "
          f"{s['raw_removed']} raw removals, {s['raw_added']} raw additions")
    for level in LEVELS:
        old, new = first["rules"][level], second["rules"][level]
        print(f"  {level} {first['severity'][level]} -> {second['severity'][level]}")
        for rule in sorted(old.keys() | new.keys()):
            if old.get(rule, 0) != new.get(rule, 0):
                print(f"    {rule} {old.get(rule, 0)} -> {new.get(rule, 0)}")
    print(f"{s['promotions']} cast-view -> alias promotions, {s['changed_locations']} other changed locations "
          f"({s['changed_before']} -> {s['changed_after']} findings), {s['removed']} removed, {s['added']} added")
    for key in ("added", "removed"):
        counts = Counter((d["severity"], d["rule"]) for d in report[key])
        for (level, rule), n in sorted(counts.items()):
            print(f"  {key} {n} {level} {rule}")


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    parser.add_argument("--json", action="store_true", help="include complete differences as JSON")
    args = parser.parse_args(argv)
    try:
        result = compare_audits(read_audit(args.before), read_audit(args.after))
        if args.json:
            print(json.dumps(result, indent=2, sort_keys=True, allow_nan=False))
        else:
            print_summary(result)
        return 0
    except (ValueError, OSError) as exc:
        print(f"compare_ub_audits: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
