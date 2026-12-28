#!/usr/bin/env python3
"""Compare two saved ABI audits, retaining every occurrence and its evidence.

Exit 0 for a valid comparison, 1 for differences with --check, 2 for bad inputs.
No source checkout, compiler, executable or libclang installation is required.
"""
import argparse
from collections import Counter
import json
from pathlib import Path
import re
import sys

if __package__:
    from .abi_field_evidence import validate_fields
    from .abi_inputs import input_digest
    from .ci_compile_link_diag import saved_report
else:
    from abi_field_evidence import validate_fields
    from abi_inputs import input_digest
    from ci_compile_link_diag import saved_report


SECTIONS = ("findings", "stack_checks", "alignment")


def require(condition, message):
    if not condition:
        raise ValueError(message)


def number(n):
    return type(n) is int and n >= 0


def text(value):
    return isinstance(value, str) and bool(value.strip())


def validate(report):
    require(isinstance(report, dict) and report.keys() - {"input_digest"} ==
            {"counts", "levels", "codes", *SECTIONS}, "expected a complete ABI audit")
    if "input_digest" in report:
        digest = report["input_digest"]
        require(isinstance(digest, str) and re.fullmatch("[a-f0-9]{64}", digest), "invalid input digest")
    for key in ("counts", "levels", "codes"):
        require(isinstance(report[key], dict) and all(number(v) for v in report[key].values()),
                f"invalid {key} histogram")
    for key in SECTIONS:
        rows = report[key]
        require(isinstance(rows, list) and all(isinstance(r, dict) for r in rows), f"invalid {key}")
    findings = report["findings"]
    for row in findings:
        sites = row.get("sites")
        require(row.get("level") in ("confirmed", "uncertain", "safe")
                and all(text(row.get(k)) for k in ("code", "name", "detail"))
                and isinstance(sites, list) and sites and all(map(text, sites))
                and len(set(sites)) == len(sites), "invalid ABI finding")
    for key in ("level", "code"):
        require(dict(Counter(row[key] for row in findings)) == report[key + "s"],
                f"{key} totals disagree with findings")

    counts = report["counts"]
    checked = 0
    for row in report["stack_checks"]:
        values = row.get("documented")
        require(all(text(row.get(k)) for k in ("name", "source", "symbol", "signature"))
                and row.get("join") in ("name", "va") and "status" in row and "predicted" in row
                and (row["predicted"] is None or number(row["predicted"]))
                and isinstance(values, list) and values and all(map(number, values))
                and values == sorted(set(values)), "invalid stack check")
        checked += row["predicted"] is not None and len(values) == 1

    events = Counter()
    for row in report["alignment"]:
        require(row.get("kind") in ("wide", "pack", "align") and text(row.get("site")),
                "invalid alignment event")
        events[row["kind"]] += 1
        events["wide_padding"] += bool(row.get("padding"))
    for key in ("wide", "pack", "align", "wide_padding"):
        require(counts.get(key, 0) == events[key], f"{key} count disagrees with alignment events")
    for key, value in (("ret_evidence", len(report["stack_checks"])), ("ret_checked", checked),
                       ("field_parts", sum("field_parts" in r for r in findings)),
                       ("field_array", sum("field_array" in r for r in findings))):
        require(counts.get(key, 0) == value, f"{key} count disagrees with evidence")


def inventory(rows):
    # Sites form a set. Preserve all other nested lists, including the ordered
    # parts of a field. JSON keys distinguish boolean, float and integer evidence.
    def identity(row):
        if "sites" in row:
            row = dict(row, sites=sorted(row["sites"]))
        return json.dumps(row, sort_keys=True, allow_nan=False)
    return Counter(map(identity, rows))


def compare(before, after):
    for report in (before, after):
        validate(report)
    left, right = before.get("input_digest"), after.get("input_digest")
    inputs = "unknown" if not left or not right else "same" if left == right else "different"
    coverage = {key: [before["counts"].get(key), after["counts"].get(key)]
                for key in sorted(before["counts"].keys() | after["counts"].keys())
                if before["counts"].get(key) != after["counts"].get(key)}
    result = dict(inputs=inputs, digests=[left, right], levels=[before["levels"], after["levels"]],
                  coverage_changes=coverage)
    for key in SECTIONS:
        old, new = inventory(before[key]), inventory(after[key])
        result[key] = dict(unchanged=(old & new).total(),
                           removed=[json.loads(s) for s in sorted((old - new).elements())],
                           added=[json.loads(s) for s in sorted((new - old).elements())])
    return result


def summary(diff):
    yield f"Source inputs {diff['inputs']}, {len(diff['coverage_changes'])} coverage counters changed"
    for key in SECTIONS:
        rows = diff[key]
        yield (f"{key}  {rows['unchanged']} unchanged, {len(rows['removed'])} removed, "
               f"{len(rows['added'])} added")
        for direction, sign in (("removed", "-"), ("added", "+")):
            for row in rows[direction]:
                yield f"  {sign} {json.dumps(row, sort_keys=True)}"


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    parser.add_argument("--json", action="store_true")
    parser.add_argument("--check", action="store_true",
                        help="require matching input digests, coverage and observations")
    parser.add_argument("--verify-fields", type=Path, metavar="ROOT",
                        help="also check both reports against the same source tree and PC field ledger")
    args = parser.parse_args(argv)
    try:
        reports = [saved_report(path.read_bytes()) for path in (args.before, args.after)]
        result = compare(*reports)
        if args.verify_fields:
            root = args.verify_fields.resolve()
            fingerprint = input_digest(root)
            require(all(r.get("input_digest") == fingerprint for r in reports), "ABI source inputs differ")
            with (root / "symbols/fields.jsonl").open(encoding="utf-8-sig") as stream:
                ledger = {f"symbols/fields.jsonl:{n}": saved_report(line)
                          for n, line in enumerate(stream, 1) if line.strip()}
            result["field_evidence"] = [validate_fields(r, ledger) for r in reports]
            if not args.json:
                for name, counts in zip(("before", "after"), result["field_evidence"]):
                    print(name, json.dumps(counts, sort_keys=True))
        elif args.check:
            for report in reports:
                validate_fields(report)
        print(json.dumps(result, sort_keys=True, indent=2) if args.json else "\n".join(summary(result)))
        changed = result["inputs"] != "same" or bool(result["coverage_changes"]) or any(
            result[key]["added"] or result[key]["removed"] for key in SECTIONS)
        return int(args.check and changed)
    except (ValueError, OSError) as exc:
        print(f"ABI comparison failed: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
