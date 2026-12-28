#!/usr/bin/env python3
"""Compare two saved v1 type registries offline.

    python tools/compare_registry_issues.py before.json after.json
    python tools/compare_registry_issues.py before.json after.json --json --out delta.json

Each issue counts once, including duplicates. Only unique observations at
the same recorded sites can be paired as changes. Changes include different
recorded operands even when the diagnostic text agrees. An ODR classification
change at the same definitions counts as one change. Unpaired additions and
removals make no claim about corrections or regressions.

JSON includes both snapshots' declaration and reference candidates at the
reported locations, even for one-sided findings. Empty lists mean no matching
record at that exact location. No source files or alias tables are consulted.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
from copy import deepcopy
import json
from pathlib import Path
import re
import sys

if __package__:
    from . import triage_registry as triage
    from .registry_fields import is_padding
else:
    import triage_registry as triage
    from registry_fields import is_padding


def records(parent, key):
    rows = parent.get(key, [])
    if not isinstance(rows, list) or not all(isinstance(r, dict) for r in rows):
        raise ValueError(f"invalid {key} array")
    return rows


def site(path, row):
    line = row.get("line")
    if (not isinstance(path, str) or not triage.valid_path(path)
            or type(line) is not int or line < 1):
        raise ValueError(f"invalid declaration or reference location {path!r}:{line!r}")
    return f"{path}:{line}"


def member_key(name):
    # v1 compare_fields uses this spelling for possible references only.
    # Declaration and issue identities still require exact names.
    if not isinstance(name, str):
        raise ValueError("invalid member name")
    return name.removeprefix("m_").replace("_", "").lower()


def member_keys(field):
    aliases = field.get("aliases", [])
    if not isinstance(aliases, list):
        raise ValueError("invalid member aliases")
    return {member_key(n) for n in (field.get("name", ""), *aliases)}


def header_field(field, engine):
    # Match v1 data_fields. The symbol ledger has no such exclusions.
    name = field.get("name", "")
    if not isinstance(name, str):
        raise ValueError("invalid member name")
    return (not is_padding(field)
            and not (engine and field.get("array") and name in ("m_serviceSlots", "m_services")))


def possible_member(issue, declarations, ref, siblings):
    name = issue.get("field")
    if not name or not isinstance(ref.get("name"), str):
        return True
    kind = issue["code"].partition(".")[2]
    if kind == "missing":
        return ref["name"] == name
    key = member_key(name)
    primary = member_key(ref["name"]) == key
    if kind == "alias":
        return key in member_keys(ref)
    if kind == "offset" and not primary:
        return False
    for row in declarations or [None]:
        # compare() shares an issue anchor across snapshots. Its offset is
        # not necessarily the offset of this snapshot's declaration.
        field = row["field"] if row else issue
        pos = field.get("offset")
        if pos is None or ref.get("offset") is None:
            return True
        if pos != ref["offset"]:
            # A displaced primary and a replacement can both participate.
            # A different spelling that only normalizes alike loses to a
            # primary at this slot, except for duplicate primary names.
            if primary and kind != "name":
                here = {f["name"] for f in siblings if f.get("offset") == pos
                        and member_key(f.get("name", "")) == key}
                if not here or ref["name"] == name or ref["name"] in here:
                    return True
            continue
        if row and ("width" in field or any("width" in f and f.get("offset") == pos for f in siblings)):
            # Named bits can move within a byte. Only when there is no
            # identity in this record does v1 compare by starting bit.
            if any(key in member_keys(f) for f in siblings):
                if key not in member_keys(ref):
                    continue
            elif field.get("bit_offset", pos * 8) != ref.get("bit_offset", pos * 8):
                continue
        return True
    return False


class Evidence:
    """Index the recorded operands, retaining collisions at a single file:line."""

    def __init__(self, types):
        if not isinstance(types, dict):
            raise ValueError("expected a types object")
        self.definitions = defaultdict(list)
        self.odr = defaultdict(list)
        self.members = defaultdict(list)
        self.symbols = defaultdict(list)
        self.targets = defaultdict(set)
        self.references = defaultdict(list)
        for owner, entry in types.items():
            if not isinstance(entry, dict):
                raise ValueError(f"invalid types entry for {owner}")
            symbols = records(entry, "symbols")
            for row in symbols:
                loc = site("symbols/fields.jsonl", row)
                symbol = dict(owner=owner, symbol=row)
                self.symbols[loc].append(symbol)
                self.references[loc].append((symbol, symbols))
            for d in records(entry, "definitions"):
                # Keep definition measurements and the actual member, without
                # copying every sibling or treating coverage as a measurement.
                head = {k: d[k] for k in ("path", "line", "name", "kind", "size", "align",
                                         "target", "underlying") if k in d}
                where = site(d.get("path"), d)
                self.definitions[where].append(dict(owner=owner, definition=head))
                # portable_headers may use a record from a different bucket.
                # A chained typedef records its resolved target explicitly.
                if d.get("kind") == "typedef" and d["path"].startswith("types/"):
                    target = d.get("record_target", d.get("target", ""))
                    if isinstance(target, str):
                        self.targets[owner].add(re.sub(r"^(?:struct|class|union) ", "", target))
                # An ODR diagnostic can retain the same list of differences
                # while the underlying layouts or signatures change.
                structural = {k: d[k] for k in ("bases", "base_layout", "values", "methods", "fields",
                                                 "integer_typedefs", "record_target") if k in d}
                self.odr[where].append(dict(owner=owner, definition={**head, **structural}))
                aliases = d.get("integer_typedefs", {})
                if not isinstance(aliases, dict) or not all(isinstance(v, str) for v in aliases.values()):
                    raise ValueError("invalid integer typedef evidence")
                # Anonymous members are already promoted with enclosing offsets.
                # A named aggregate's nested members belong to that field alone.
                fields = records(d, "fields")
                siblings = [f for f in fields if header_field(f, False)]
                for f in fields:
                    member = dict(owner=owner, definition=head, field=f)
                    if f.get("name") in aliases:
                        member["integer_typedef"] = aliases[f["name"]]
                    loc = site(d["path"], f)
                    self.members[loc].append(member)
                    if header_field(f, False):
                        self.references[loc].append((member, siblings))

    def reference_rows(self, issue, declarations):
        ref, code = issue["reference"], issue["code"]
        owner = issue.get("canonical")

        def belongs(row):
            return (owner is None or row["owner"] == owner or
                    row.get("definition", {}).get("name") in self.targets.get(owner, ()))

        if code in triage.MEMBER_CODES:
            rows, specific = [], []
            for row, siblings in self.references.get(ref, ()):
                if not belongs(row):
                    continue
                field = row.get("field") or row["symbol"]
                if owner == "Engine" and "field" in row:
                    if not header_field(field, True):
                        continue
                    siblings = [f for f in siblings if header_field(f, True)]
                if possible_member(issue, declarations, field, siblings):
                    rows.append(row)
                    if (code.endswith(".name") and issue.get("field")
                            and member_key(issue["field"]) not in member_keys(field)):
                        specific.append(row)
                    if code.endswith(".offset") and any(
                            d["field"].get("offset") != field.get("offset") for d in declarations):
                        specific.append(row)
            # A name diagnostic describes an overlay, an offset diagnostic
            # a displaced primary. Keep the matching row after a correction.
            return specific or rows
        if code in triage.LAYOUT_CODES:
            return [r for r in self.definitions.get(ref, ()) if belongs(r)
                    and r["definition"].get("kind") not in ("typedef", "enum")]
        return [*self.definitions.get(ref, ()), *self.symbols.get(ref, ())]

    def lookup(self, issue):
        code, name = issue["code"], issue["type"]
        declarations = {}
        for loc in sorted({issue["location"], *issue.get("sites", [])}):
            if code in ("symbol.conflict", "engine.slot"):
                rows = [r for r in self.symbols.get(loc, ()) if r["owner"] == name]
            elif code in triage.MEMBER_CODES and code != "engine.missing":
                rows = [r for r in self.members.get(loc, ())
                        if r["definition"].get("name") == name and r["field"].get("name") == issue.get("field")]
            elif code in triage.ODR_CODES:
                rows = [r for r in self.odr.get(loc, ()) if r["owner"] == name]
            else:
                rows = [r for r in self.definitions.get(loc, ()) if r["definition"].get("name") == name]
                if code in triage.LAYOUT_CODES or code in ("engine.missing", "assert.missing"):
                    rows = [r for r in rows if r["definition"].get("kind") not in ("typedef", "enum")]
            declarations[loc] = sorted(rows, key=triage.compact)
        references = {}
        if "reference" in issue:
            ref = issue["reference"]
            rows = self.reference_rows(issue, declarations[issue["location"]])
            references[ref] = sorted(rows, key=triage.compact)
        return dict(declarations=declarations, references=references)


def snapshot(registry):
    totals = triage.triage(registry)["summary"]
    if not isinstance(registry.get("target"), str) or not registry["target"].strip():
        raise ValueError("expected a registry target")
    evidence = Evidence(registry.get("types"))
    buckets = defaultdict(Counter)
    for original in registry["issues"]:
        issue = original.copy()
        if issue["code"] in triage.CONFLICT_CODES:
            for key in ("sites", "differences"):
                issue[key] = sorted(issue[key])
        # Require exact spelling, explicit ownership, member and both source
        # locations. Measurements (including offset) are values to compare.
        anchor = {k: issue[k] for k in ("code", "type", "canonical", "field", "location",
                                        "reference", "sites") if k in issue}
        if issue["code"] in triage.CONFLICT_CODES:
            # The reporting location is already one of the validated sites.
            # Keep a change of reporter visible even when the set is stable.
            del anchor["location"]
        if issue["code"] in triage.ODR_CODES:
            del anchor["code"]  # v1 emits one classification per ODR group
        buckets[triage.compact(anchor)][triage.compact(issue)] += 1
    return {k: totals[k] for k in ("issues", "errors", "warnings")}, evidence, buckets


def changes(old, new, evidence_changed):
    keys = sorted(k for k in old.keys() | new.keys()
                  if k not in old or k not in new or triage.compact(old[k]) != triage.compact(new[k]))
    delta = dict(before=old, after=new, changed_keys=keys, evidence_changed=evidence_changed)
    if old["code"] in triage.CONFLICT_CODES:
        left, right = Counter(old["differences"]), Counter(new["differences"])
        delta["removed_dimensions"] = sorted((left - right).elements())
        delta["added_dimensions"] = sorted((right - left).elements())
    return delta


def compare(before, after):
    """Cancel exact occurrences first. Never zip non-unique observations."""
    snapshots = []
    for label, registry in (("before", before), ("after", after)):
        try:
            snapshots.append(snapshot(registry))
        except ValueError as exc:
            raise ValueError(f"{label}: {exc}") from exc
    (start, first, left), (end, second, right) = snapshots
    if before["target"] != after["target"]:
        raise ValueError("registry targets differ")

    removed, added, changed = [], [], []
    unchanged = 0
    for key in sorted(left.keys() | right.keys()):
        old, new = left[key], right[key]
        sample = json.loads(min(old or new))
        evidence = dict(before=first.lookup(sample), after=second.lookup(sample))
        different = triage.compact(evidence["before"]) != triage.compact(evidence["after"])
        common = Counter() if different else old & new
        unchanged += common.total()
        if common == old == new:
            continue
        ambiguous = (old.total() > 1 or new.total() > 1 or
                     any(len(rows) > 1 for side in evidence.values()
                         for locations in side.values() for rows in locations.values()))
        if old and new and not ambiguous:
            delta = changes(json.loads(next(iter(old))), json.loads(next(iter(new))), different)
            changed.append(dict(delta, evidence=deepcopy(evidence)))
            continue
        for output, unmatched in ((removed, old - common), (added, new - common)):
            for row in sorted(unmatched.elements()):
                output.append(dict(issue=json.loads(row), ambiguous=ambiguous, evidence=deepcopy(evidence)))

    if (unchanged + len(removed) + len(changed) != start["issues"] or
            unchanged + len(added) + len(changed) != end["issues"]):
        raise ValueError("incomplete comparison accounting")
    summary = dict(before=start, after=end, unchanged=unchanged, removed=len(removed),
                   added=len(added), changed=len(changed),
                   ambiguous_removed=sum(r["ambiguous"] for r in removed),
                   ambiguous_added=sum(r["ambiguous"] for r in added),
                   evidence_only=sum(not r["changed_keys"] for r in changed),
                   severity_changes=sum("severity" in r["changed_keys"] for r in changed),
                   code_changes=sum("code" in r["changed_keys"] for r in changed),
                   odr_fewer_dimensions=sum(r["before"]["code"] in triage.ODR_CODES
                                            and "code" not in r["changed_keys"]
                                            and bool(r["removed_dimensions"]) and not r["added_dimensions"]
                                            for r in changed))
    return dict(version=1, target=before["target"], summary=summary,
                removed=removed, added=added, changed=changed)


def summary_text(report):
    s = report["summary"]
    start, end = s["before"], s["after"]
    lines = [f"Issues {start['issues']} -> {end['issues']}, errors {start['errors']} -> {end['errors']}, "
             f"warnings {start['warnings']} -> {end['warnings']}",
             f"{s['unchanged']} unchanged, {s['removed']} removed, {s['added']} added, {s['changed']} changed",
             f"Changes affecting evidence only  {s['evidence_only']}"]
    counts = Counter()
    examples = {}
    for category in ("removed", "added"):
        for row in report[category]:
            issue = row["issue"]
            flag = " (ambiguous)" if row["ambiguous"] else ""
            counts[category, f"{issue['code']} {issue['severity']}{flag}"] += 1
    for row in report["changed"]:
        old, new = row["before"], row["after"]
        label = f"{old['code']} {old['severity']}"
        transition = "severity" in row["changed_keys"] or "code" in row["changed_keys"]
        if transition:
            label += f" -> {new['code']} {new['severity']}"
        elif not row.get("removed_dimensions") and not row.get("added_dimensions"):
            keys = row["changed_keys"] + (["evidence"] if row["evidence_changed"] else [])
            label += " (changed " + ", ".join(keys) + ")"
        for action in ("removed", "added"):
            dims = row.get(action + "_dimensions")
            if dims:
                label += f" ({action} dimensions " + ", ".join(dims) + ")"
        category = "changed" if transition else "retained"
        counts[category, label] += 1
        if transition and new["type"]:
            examples[category, label] = new["type"]
    for (category, label), count in sorted(counts.items()):
        name = examples.get((category, label))
        suffix = f" ({name})" if count == 1 and name else ""
        lines.append(f"  {count:5}  {category:8}  {label}{suffix}")
    return "\n".join(lines) + "\n"


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    parser.add_argument("--json", action="store_true", help="include every delta and both sets of evidence")
    parser.add_argument("--out", type=Path, help="write UTF-8 to this path instead of stdout")
    args = parser.parse_args(argv)
    try:
        paths = (args.before, args.after)
        if args.out and args.out.exists() and any(args.out.samefile(path) for path in paths):
            parser.error("--out must differ from both input registries")
        report = compare(*(triage.load_registry(path) for path in paths))
        output = triage.compact(report) + "\n" if args.json else summary_text(report)
        if args.out:
            args.out.write_text(output, encoding="utf-8", newline="\n")
        else:
            sys.stdout.write(output)
    except (ValueError, OSError) as exc:
        parser.error(str(exc))
    return 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8", newline="\n")
    sys.exit(main())
