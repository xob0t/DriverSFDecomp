#!/usr/bin/env python3
"""Account for each saved registry issue, preserving evidence and multiplicity.

    python tools/reconcile_registry.py registry.json --out review.json
    python tools/reconcile_registry.py registry.json --verify review.json
    python tools/reconcile_registry.py new.json --before old.json

This is a review index. A cause identifies one comparison or check, not a
proven defect. It never changes registry severity or chooses a winning view.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict, deque
import hashlib
from pathlib import Path
import re
import sys

if __package__:
    from . import triage_registry as triage
    from .compare_registry_issues import Evidence, header_field, member_key, member_keys
    from .registry_fields import engine_view, is_padding, key as owner_key, portable_headers
else:
    import triage_registry as triage
    from compare_registry_issues import Evidence, header_field, member_key, member_keys
    from registry_fields import engine_view, is_padding, key as owner_key, portable_headers


def digest(value):
    return hashlib.sha256(triage.compact(value).encode("utf-8")).hexdigest()


def site(d):
    return f"{d['path']}:{d['line']}"


def check(condition, message):
    if not condition:
        raise ValueError(message)


def disposition(code):
    if code in triage.MEMBER_CODES:
        dimension = code.partition(".")[2]
        if dimension in ("width", "bit_offset", "size", "offset"):
            return "storage-disagreement"
        if dimension in ("missing", "unmapped"):
            return "missing-comparison"
        if dimension in ("name", "alias"):
            return "name-or-alias"
        if dimension == "type":
            return "type-disagreement"
        return "qualifier-or-refinement"
    return {"assert.missing": "assertion-gap", "layout.prefix": "shorter-view",
            "layout.align": "alignment-disagreement", "layout.size": "extent-disagreement",
            "odr.incomplete": "incomplete-measurement", "odr.interface": "interface-disagreement",
            "odr.typedef": "typedef-disagreement", "odr.enum": "enum-disagreement",
            "symbol.conflict": "ledger-disagreement"}.get(code, "manual-review")


def classify_layout(views):
    """Find concrete contradictory claims even when another view is opaque."""
    positions = defaultdict(lambda: defaultdict(set))
    opaque = []
    aliases = {}
    for d in views:
        if d["kind"] == "typedef":
            aliases[site(d)] = d["target"]
            continue
        fields = [f for f in d.get("fields", ()) if f.get("name") and not is_padding(f)]
        if not fields and not d.get("bases"):
            opaque.append(site(d))
        for f in fields:
            for key in ("offset", "size", "bit_offset", "width"):
                if triage.nonnegative_integer(f.get(key)):
                    positions[f["name"]][key].add(f[key])
    differing = {name: {key: sorted(v) for key, v in attrs.items() if len(v) > 1}
                 for name, attrs in positions.items() if any(len(v) > 1 for v in attrs.values())}
    evidence = dict(opaque_sites=sorted(opaque), differing_members=differing, typedef_sites=aliases)
    if differing:
        return "shared-member-storage-disagreement", evidence
    if aliases:
        return "mixed-typedef-and-record", evidence
    if opaque:
        return "opaque-view-present", evidence
    return "other-layout-disagreement", evidence


class Index:
    def __init__(self, registry):
        self.declarations = defaultdict(list)
        self.shapes = {}
        self.views = defaultdict(list)
        check(isinstance(registry.get("types"), dict), "expected registry types")
        self.types = registry["types"]
        self.odr = defaultdict(list)
        self.operands = Evidence(registry["types"])
        ndefs = nsymbols = 0
        for owner, bucket in registry["types"].items():
            nsymbols += len(bucket.get("symbols", ()))
            for d in bucket.get("definitions", ()):
                ndefs += 1
                loc = site(d)
                self.views[owner, loc].append(d)
                if (not d["path"].startswith("types/") and not
                        (d["kind"] == "typedef" and
                         re.sub(r"^(?:struct|class|union|enum) ", "", d["target"]) == d["name"])):
                    self.odr[owner, d["name"]].append(loc)
                if "fields" in d:
                    self.declarations[d["name"], loc].append(d)
                # Only measured records may share a cause across source sites.
                # Keep method order, typedef evidence, callback signatures,
                # nested fields and original spellings in the owner identity.
                layout = triage.owner_layout(d) if "fields" in d else None
                if layout is not None:
                    shape = {k: v for k, v in d.items()
                             if k not in ("path", "line", "coverage", "checks", "fields")}
                    shape["fields"] = layout["fields"]
                    self.shapes[id(d)] = digest((owner, shape))
                for f in d.get("fields", ()):
                    field_site = f"{d['path']}:{f['line']}"
                    self.declarations[d["name"], field_site, f["name"], f.get("offset")].append(d)
        for key, n in (("types", len(registry["types"])), ("definitions", ndefs), ("symbols", nsymbols)):
            if key in registry["summary"]:
                check(registry["summary"][key] == n, f"summary.{key} disagrees with inventory")

    def unmapped_sources(self, issue, owner, candidates):
        """Check the negative claim against the eligible source, including aliases."""
        path = issue["reference"]
        if path == "symbols/fields.jsonl":
            symbols = self.types.get(owner, {}).get("symbols")
            if symbols is None:
                return [], False
            sources, fields = [symbols], symbols
        else:
            sources = [h for h in portable_headers(self.types, owner) if h["path"] == path]
            fields = [f for h in sources for f in h["fields"] if header_field(f, owner == "Engine")]
        pos, name = issue["offset"], issue["field"]
        local = [f for d in candidates for f in d["fields"] if f["name"] == name
                 and f["offset"] == pos and f"{d['path']}:{f['line']}" == issue["location"]]
        for ref in fields:
            if name and member_key(name) in member_keys(ref):
                return sources, True
            if ref["offset"] == pos and any(f.get("bit_offset", pos * 8) == ref.get("bit_offset", pos * 8)
                                            for f in local):
                return sources, True
        return sources, False

    def identify(self, issue):
        code, name, loc = issue["code"], issue["type"], issue["location"]
        action = disposition(code)
        if code in ("symbol.conflict", "engine.slot"):
            rows = [r for r in self.types.get(name, {}).get("symbols", ())
                    if r["name"] == issue.get("field")]
            if code == "engine.slot":
                rows = [r for r in rows if r["offset"] == issue.get("offset")
                        and f"symbols/fields.jsonl:{r['line']}" == loc]
            evidence = dict(reference_digest=digest(self.operands.lookup(issue)))
            if Counter(f"symbols/fields.jsonl:{r['line']}" for r in rows) != Counter(issue.get("sites", [loc])):
                evidence.update(reason="missing or inconsistent primary symbol", candidates_digest=digest(rows))
                return (issue, evidence), "manual-review", evidence
            return (issue, evidence), action, evidence
        if code in triage.ODR_CODES:
            views = [d for s in sorted(set(issue["sites"])) for d in self.views[name, s]]
            if (Counter(site(d) for d in views) != Counter(issue["sites"])
                    or len({d["name"] for d in views}) != 1
                    or Counter(self.odr[name, views[0]["name"]]) != Counter(issue["sites"])):
                evidence = dict(reason="ambiguous or incomplete ODR sites",
                                definition_digest=digest(self.types.get(name, {}).get("definitions", [])))
                return (issue, evidence), "manual-review", evidence
            evidence = {}
            if code == "odr.layout":
                action, evidence = classify_layout(views)
            evidence["definition_digest"] = digest(views)
            return dict(issue, **evidence), action, evidence
        member = code in triage.MEMBER_CODES
        if not member and code not in triage.LAYOUT_CODES and code != "assert.missing":
            return issue, action, {}

        key = (name, loc)
        if member and code != "engine.missing":
            key += (issue.get("field"), issue.get("offset"))
        candidates = self.declarations[key]
        details = dict(definitions=sorted(site(d) for d in candidates))
        reference = issue.get("reference")
        if reference:
            bucket = owner_key(name)
            canonical = "Engine" if engine_view(bucket, self.types.get(bucket, {})) else bucket
            if issue.get("canonical") != canonical:
                details.update(reason="missing or inconsistent reference owner", definition_digest=digest(candidates))
                return (issue, details), "manual-review", details
            contradicted = False
            if code.endswith(".unmapped"):
                refs, contradicted = self.unmapped_sources(issue, canonical, candidates)
            else:
                refs = self.operands.lookup(issue)["references"][reference]
                refs = [r for r in refs if "symbol" in r or r["definition"]["path"].startswith("types/")]
            if code == "engine.missing":
                refs = [r for r in refs if r.get("symbol", {}).get("offset") == issue.get("offset")]
            if not member:
                # A layout reference also depends on the record's fields.
                refs = [(r["owner"], d) for r in refs for d in self.views[r["owner"], reference]
                        if "fields" in d and d["name"] == r["definition"]["name"]]
            details["reference_digest"] = digest(sorted(refs, key=triage.compact))
            if len(refs) != 1 or contradicted:
                reason = "unexpected matching reference" if contradicted else "ambiguous or missing reference"
                details.update(reason=reason, definition_digest=digest(candidates))
                return (issue, details), action, details
        if len(candidates) != 1 or id(candidates[0]) not in self.shapes:
            details["reason"] = ("ambiguous declaration" if len(candidates) > 1 else
                                 "incomplete declaration" if candidates else "missing declaration")
            details["definition_digest"] = digest(candidates)
            return dict(issue, **details), action, details

        if code != "assert.missing" and not reference:
            return issue, "manual-review", dict(details, reason="missing reference")
        details["definition_digest"] = self.shapes[id(candidates[0])]
        # Combine different diagnostic dimensions only for one measured pair.
        # Keep unknown extra fields, canonical name presence and exact spelling.
        identity = {k: v for k, v in issue.items() if k not in ("location", "code", "message", "severity")}
        identity.update(comparison=code.partition(".")[0], definition_digest=details["definition_digest"],
                        reference_digest=details.get("reference_digest"))
        return identity, action, details


def reconcile(registry):
    ranked = triage.triage(registry)["summary"]
    check(isinstance(registry.get("target"), str) and registry["target"].strip(), "expected target")
    check(isinstance(registry.get("summary"), dict) and
          {"errors", "warnings", "counts"} <= registry["summary"].keys(), "incomplete registry summary")
    index = Index(registry)
    causes, rows = {}, []
    seen = defaultdict(set)
    for i, issue in enumerate(registry["issues"]):
        identity, action, evidence = index.identify(issue)
        cid = digest(identity)
        group = digest(triage.cause(issue))
        entry = causes.setdefault(cid, dict(owner=issue.get("canonical", issue["type"]), rows=[]))
        role = ("first" if not entry["rows"] else
                "repeat" if group in seen[cid] else "additional-diagnostic")
        seen[cid].add(group)
        entry["rows"].append(i)
        rows.append(dict(index=i, issue=issue, cause=cid, group=group,
                         disposition=action, role=role, evidence=evidence))
    check(sorted(i for e in causes.values() for i in e["rows"]) == list(range(ranked["issues"])),
          "incomplete issue accounting")
    check(len({row["group"] for row in rows}) == ranked["groups"], "triage group count mismatch")
    owners = defaultdict(list)
    for entry in causes.values():
        entry["severity"] = ("error" if any(rows[i]["issue"]["severity"] == "error"
                                           for i in entry["rows"]) else "warning")
        owners[entry["owner"]].append(entry)
    by_owner = {}
    for owner, entries in owners.items():
        subset = [rows[i] for e in entries for i in e["rows"]]
        by_owner[owner] = dict(rows=len(subset), groups=len({r["group"] for r in subset}),
                               causes=len(entries), roles=Counter(r["role"] for r in subset),
                               row_severity=Counter(r["issue"]["severity"] for r in subset),
                               cause_severity=Counter(e["severity"] for e in entries))
    summary = dict(rows=len(rows), groups=ranked["groups"], causes=len(causes),
                   row_severity=Counter(r["issue"]["severity"] for r in rows),
                   cause_severity=Counter(c["severity"] for c in causes.values()),
                   dispositions=Counter(r["disposition"] for r in rows),
                   roles=Counter(r["role"] for r in rows),
                   site_local=Counter(r["evidence"]["reason"] for r in rows if "reason" in r["evidence"]))
    return dict(version=1, target=registry["target"], registry_digest=digest(registry),
                summary=summary, by_owner=by_owner, causes=causes, rows=rows)


def trace_rows(old, new):
    """Cancel identical occurrences first, then follow unique unchanged diagnostics.

    Never infer which of several unmatched occurrences was replaced. A changed
    diagnostic is retired and introduced here, even if the cause survives.
    """
    available = defaultdict(deque)
    for r in new["rows"]:
        available[triage.compact(r["issue"]), r["cause"]].append(r["index"])
    matches, remaining = [], defaultdict(list)
    for r in old["rows"]:
        key = triage.compact(r["issue"])
        exact = available[key, r["cause"]]
        if exact:
            matches.append((r["index"], exact.popleft(), "retained"))
        else:
            remaining[key].append(r["index"])
    extras = defaultdict(list)
    for (key, _), occurrences in available.items():
        extras[key].extend(occurrences)
    for key, indices in remaining.items():
        if len(indices) == len(extras[key]) == 1:
            matches.append((indices[0], extras[key].pop(), "cause-changed"))
        else:
            matches.extend((i, None, "retired") for i in indices)
    introduced = sorted(i for indices in extras.values() for i in indices)
    check(sorted(i for i, _, _ in matches) == list(range(len(old["rows"]))) and
          sorted(introduced + [j for _, j, _ in matches if j is not None]) == list(range(len(new["rows"]))),
          "incomplete before/after row accounting")
    return dict(before=[dict(index=i, cause=old["rows"][i]["cause"], after=j, status=status)
                        for i, j, status in sorted(matches)],
                statuses=Counter(status for _, _, status in matches), introduced=introduced)


def compare(old, new):
    check(old["target"] == new["target"], "registry targets differ")
    def signatures(report):
        return {cid: Counter(triage.compact(report["rows"][i]["issue"]) for i in c["rows"])
                for cid, c in report["causes"].items()}
    a, b = signatures(old), signatures(new)
    return dict(before=old["summary"], after=new["summary"], before_digest=old["registry_digest"],
                trace=trace_rows(old, new),
                removed=sorted(a.keys() - b.keys()), added=sorted(b.keys() - a.keys()),
                changed=sorted(k for k in a.keys() & b.keys() if a[k] != b[k]))


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("registry", type=Path)
    p.add_argument("--before", type=Path, help="also compare cause inventories with a prior registry")
    group = p.add_mutually_exclusive_group()
    group.add_argument("--out", type=Path, help="write the full row index as JSON")
    group.add_argument("--verify", type=Path, help="rebuild and check a saved index without writing")
    args = p.parse_args(argv)
    try:
        report = reconcile(triage.load_registry(args.registry))
        if args.before:
            report["comparison"] = compare(reconcile(triage.load_registry(args.before)), report)
        if args.verify:
            check(triage.compact(triage.load_registry(args.verify)) == triage.compact(report),
                  "saved review differs from recomputed row dispositions")
        if args.out:
            check(args.out.resolve() not in {q.resolve() for q in (args.registry, args.before) if q}
                  and not (args.out.exists() and any(args.out.samefile(q) for q in
                                                     (args.registry, args.before) if q)),
                  "output must differ from both registry inputs")
            args.out.write_text(triage.compact(report) + "\n", encoding="utf-8", newline="\n")
        print(triage.compact(report["summary"]))
        if args.before:
            print(triage.compact({k: len(report["comparison"][k]) for k in ("added", "removed", "changed")}))
    except (OSError, KeyError, TypeError, ValueError, AttributeError) as exc:
        p.error(str(exc))
    return 0


if __name__ == "__main__":
    sys.exit(main())
