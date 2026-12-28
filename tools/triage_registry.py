#!/usr/bin/env python3
"""Rank review candidates from a saved v1 type registry, offline.

    python tools/triage_registry.py build/type_registry_reviewed.json --markdown --top 3
    python tools/triage_registry.py build/type_registry_reviewed.json --layout-variants --json --out build/triage.json

Each location under a type spelling represents one original issue, including
duplicates. The owner is the registry's explicit canonical name when available,
otherwise the reported type spelling. An ODR issue can additionally name many
sites without multiplying the issue count. Missing assertions are grouped by
spelling only, which can span distinct layouts. Optional layout variants refer
to the unchanged groups array by zero-based group_index.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
from copy import deepcopy
from html import escape
import json
from pathlib import Path
import re
import sys


SEVERITIES = ("error", "warning")
# Only these v1 diagnostics have known cross-site comparison semantics.
MEMBER_CODES = {
    f"{source}.{kind}"
    for source in ("field", "engine")
    for kind in ("alias", "bit_offset", "name", "offset", "qualifier", "refinement",
                 "size", "type", "unmapped", "width")
} | {"engine.missing"}
LAYOUT_CODES = {"layout.align", "layout.prefix", "layout.size"}
ODR_CODES = {"odr.enum", "odr.interface", "odr.layout", "odr.typedef", "odr.incomplete"}
CONFLICT_CODES = ODR_CODES | {"symbol.conflict"}
GROUP_KEYS = {"owner", "locations", "file_count", "count", "grouping"}


def compact(data):
    return json.dumps(data, ensure_ascii=False, sort_keys=True, separators=(",", ":"))


def valid_path(path):
    # A drive letter is the only colon allowed within a registry path.
    if re.match(r"[A-Za-z]:[\\/]", path):
        path = path[2:]
    return (bool(path) and path == path.strip() and not path.endswith(("/", "\\"))
            and re.split(r"[\\/]", path)[-1] not in (".", "..")
            and not re.search(r"[:\x00-\x1f]", path))


def file_name(site):
    path, _, line = site.rpartition(":")
    if not valid_path(path) or not re.fullmatch(r"[1-9][0-9]*", line):
        raise ValueError(f"invalid file:line {site!r}")
    return path


def nonnegative_integer(value):
    return type(value) is int and value >= 0


def cause(issue):
    """Keep all comparison dimensions, including both operands in the message."""
    if not isinstance(issue, dict) or issue.get("severity") not in SEVERITIES:
        raise ValueError("expected an error or warning")
    reserved = GROUP_KEYS.intersection(issue)
    if reserved:
        raise ValueError(f"reserved group keys: {', '.join(sorted(reserved))}")
    for k in ("code", "location", "message"):
        if not isinstance(issue.get(k), str) or not issue[k].strip():
            raise ValueError(f"invalid {k}")
    for k in ("canonical", "field", "reference"):
        if k in issue and (not isinstance(issue[k], str) or not issue[k].strip()):
            raise ValueError(f"invalid {k}")
    if "offset" in issue and not nonnegative_integer(issue["offset"]):
        raise ValueError("invalid offset")

    key = deepcopy(issue)
    code = key["code"]
    location = key.pop("location")
    file_name(location)
    # A parser diagnostic may have no type spelling.
    spelling = key.pop("type", None)
    if not isinstance(spelling, str) or spelling.isspace():
        raise ValueError("invalid type")
    key["owner"] = key.get("canonical", spelling)
    # An unmapped member points at the source as a whole, with no matching row.
    if "reference" in key and not (code in ("field.unmapped", "engine.unmapped")
                                    and valid_path(key["reference"])):
        file_name(key["reference"])
    for k in ("differences", "sites"):
        if k in key:
            if not isinstance(key[k], list) or not all(isinstance(s, str) and s.strip() for s in key[k]):
                raise ValueError(f"invalid {k}")
    for site in key.get("sites", ()):
        file_name(site)

    # Only the registry can establish a shared owner. Never normalize a name,
    # follow an alias, or use a byte position alone to identify a member.
    if code in MEMBER_CODES:
        shared = key.get("field") and "offset" in key and key.get("reference")
    elif code in LAYOUT_CODES:
        shared = key.get("reference")
    elif code in CONFLICT_CODES:
        sites = key.get("sites", [])
        if location not in sites or len(set(sites)) < 2:
            raise ValueError(f"{code} requires at least two sites including the reporting location")
        if not key.get("differences"):
            raise ValueError(f"{code} requires differences")
        key["sites"] = sorted(sites)
        key["differences"] = sorted(key["differences"])
        shared = True
    elif code == "assert.missing":
        key["grouping"] = "spelling-only"
        return key, (spelling,) if spelling else (spelling, location)
    else:
        shared = False
    if shared and spelling:
        key.pop("canonical", None)  # represented by owner for known comparisons
        return key, ()
    # Keep unrecognized and incomplete evidence site-local, including original
    # list order and whether the registry explicitly supplied a canonical name.
    return key, (spelling, location)


def affected_sites(group):
    return set(group.get("sites", ())).union(*group["locations"].values())


def totals(groups):
    multi = [g for g in groups if g["file_count"] > 1]
    return dict(issues=sum(g["count"] for g in groups), groups=len(groups),
                multi_file_groups=len(multi), multi_file_issues=sum(g["count"] for g in multi))


def definition_index(types):
    """Index the two kinds of reporting site emitted by compare_fields and audit."""
    index = defaultdict(list)
    if not isinstance(types, dict):
        return index
    for entry in types.values():
        definitions = entry.get("definitions") if isinstance(entry, dict) else None
        if not isinstance(definitions, list):
            continue
        for d in definitions:
            if not isinstance(d, dict) or not isinstance(d.get("fields"), list):
                continue
            name, path = d.get("name"), d.get("path")
            if not isinstance(name, str) or not name or not isinstance(path, str):
                continue
            # The registry bucket can differ from both the scoped declaration
            # spelling and the comparison owner (for example, an Engine view).
            if nonnegative_integer(d.get("line")) and d["line"]:
                index[name, f"{path}:{d['line']}"].append(d)
            for f in d["fields"]:
                if (isinstance(f, dict) and nonnegative_integer(f.get("line"))
                        and isinstance(f.get("name"), str) and nonnegative_integer(f.get("offset"))):
                    index[name, f"{path}:{f['line']}", f["name"], f["offset"]].append(d)
    return index


def layout_fields(fields, extent):
    """Retain ordered field evidence, including bitfields and anonymous members."""
    result = []
    for f in fields:
        if (not isinstance(f, dict) or not isinstance(f.get("name"), str)
                or not isinstance(f.get("type"), str) or not f["type"]
                or not nonnegative_integer(f.get("offset")) or not nonnegative_integer(f.get("size"))):
            return None
        if "bit_offset" in f or "width" in f:
            # The declared integer size may extend past the last occupied bit.
            if (not nonnegative_integer(f.get("bit_offset")) or not nonnegative_integer(f.get("width"))
                    or f["offset"] != f["bit_offset"] // 8
                    or f["bit_offset"] + f["width"] > extent * 8):
                return None
        elif f["offset"] + f["size"] > extent:
            return None
        field = {k: v for k, v in f.items() if k not in ("line", "members")}
        if "members" in f:
            if not isinstance(f["members"], list):
                return None
            field["members"] = layout_fields(f["members"], f["size"])
            if field["members"] is None:
                return None
        result.append(field)
    return result


def owner_layout(d):
    # Source coordinates, methods, class/struct spelling, checks and comparison
    # coverage do not describe the recorded storage layout.
    bases, base_layout = d.get("bases"), d.get("base_layout")
    if (not nonnegative_integer(d.get("line")) or not d["line"]
            or not nonnegative_integer(d.get("size")) or not nonnegative_integer(d.get("align"))
            or not d["align"] or not isinstance(bases, list)
            or not all(isinstance(b, str) and b for b in bases)):
        return None
    if bases or base_layout is not None:
        if (not isinstance(base_layout, dict) or not isinstance(base_layout.get("offsets"), dict)
                or len(base_layout["offsets"]) < len(bases)
                or not all(map(nonnegative_integer, base_layout["offsets"].values()))
                or not isinstance(base_layout.get("vbptrs"), list)
                or not all(map(nonnegative_integer, base_layout["vbptrs"]))):
            return None
    fields = layout_fields(d["fields"], d["size"])
    if fields is None:
        return None
    return dict(size=d["size"], align=d["align"], bases=bases, base_layout=base_layout, fields=fields)


def group_layouts(group, index):
    variants = defaultdict(list)
    unresolved, ambiguous = [], []
    for name, sites in group["locations"].items():
        for site, count in Counter(sites).items():
            row = dict(type=name, location=site, count=count)
            key = (name, site)
            # A missing slot has no field declaration, so the registry reports
            # it on the record line, just like a size or alignment comparison.
            if group["code"] in MEMBER_CODES and group["code"] != "engine.missing":
                key += (group.get("field"), group.get("offset"))
            matches = index.get(key, ())
            if len(matches) > 1:
                candidates = sorted(f"{d['path']}:{d['line']}" for d in matches
                                    if nonnegative_integer(d.get("line")) and d["line"])
                ambiguous.append(dict(row, matches=len(matches), definitions=candidates))
                continue
            if not matches:
                unresolved.append(dict(row, reason="no matching definition"))
                continue
            d, = matches
            layout = owner_layout(d)
            if layout is None:
                unresolved.append(dict(row, reason="incomplete layout"))
                continue
            variants[compact(layout)].append(dict(row, definition=f"{d['path']}:{d['line']}"))
    # Keep even partial evidence, but never present a lower bound as a total.
    return dict(variant_count=None if unresolved or ambiguous else len(variants),
                variants=[dict(layout=json.loads(k), sites=variants[k]) for k in sorted(variants)],
                unresolved=unresolved, ambiguous=ambiguous)


def compare_layouts(groups, types):
    index = definition_index(types)
    comparisons = MEMBER_CODES | LAYOUT_CODES
    details = []
    stats = {s: dict(groups=0, multi_variant_groups=0, incomplete_groups=0,
                     unresolved_sites=0, ambiguous_sites=0) for s in SEVERITIES}
    for i, group in enumerate(groups):
        if group["count"] < 2 or group["code"] not in comparisons:
            continue
        detail = group_layouts(group, index)
        details.append(dict(group_index=i, **detail))
        row = stats[group["severity"]]
        row["groups"] += 1
        if detail["variant_count"] is None:
            row["incomplete_groups"] += 1
        elif detail["variant_count"] > 1:
            row["multi_variant_groups"] += 1
        row["unresolved_sites"] += len(detail["unresolved"])
        row["ambiguous_sites"] += len(detail["ambiguous"])
    return dict(by_severity=stats, groups=details)


def triage(registry, *, layout_variants=False):
    if (not isinstance(registry, dict) or type(registry.get("version")) is not int
            or registry["version"] != 1):
        raise ValueError("expected a version 1 registry")
    if not isinstance(registry.get("issues"), list):
        raise ValueError("expected an issues array")

    buckets = {}
    for index, issue in enumerate(registry["issues"]):
        try:
            key, local = cause(issue)
        except ValueError as exc:
            raise ValueError(f"issues[{index}]: {exc}") from exc
        # JSON distinguishes missing keys from zero and retains any extra
        # structured evidence without having to parse diagnostic prose.
        bucket = buckets.setdefault((compact(key), local), dict(key, locations=defaultdict(list)))
        bucket["locations"][issue["type"]].append(issue["location"])

    groups = []
    for _, group in sorted(buckets.items()):
        group["locations"] = {t: sorted(s) for t, s in sorted(group["locations"].items())}
        group["count"] = sum(map(len, group["locations"].values()))
        group["file_count"] = len({file_name(s) for s in affected_sites(group)})
        groups.append(group)
    # Stable sort preserves the full key as the final tie breaker.
    groups.sort(key=lambda g: (g["severity"], -g["file_count"], -g["count"], g["code"], g["owner"]))

    summary = totals(groups)
    by_severity = {}
    for severity in SEVERITIES:
        subset = [g for g in groups if g["severity"] == severity]
        codes = defaultdict(list)
        for g in subset:
            codes[g["code"]].append(g)
        by_severity[severity] = dict(totals(subset), by_code={k: totals(codes[k]) for k in sorted(codes)})
        summary[severity + "s"] = by_severity[severity]["issues"]

    # Reject stale input summaries and never publish partial accounting.
    expected = registry.get("summary", {})
    if not isinstance(expected, dict):
        raise ValueError("invalid registry summary")
    for k in ("headers", "decomp_headers", "types", "definitions", "symbols", "aliases", "errors", "warnings"):
        if k in expected and not nonnegative_integer(expected[k]):
            raise ValueError(f"invalid summary.{k}")
    for k in ("errors", "warnings"):
        if k in expected and expected[k] != summary[k]:
            raise ValueError(f"summary.{k} disagrees with issues")
    if "counts" in expected:
        counts = expected["counts"]
        if not isinstance(counts, dict) or not all(nonnegative_integer(n) for n in counts.values()):
            raise ValueError("invalid summary.counts")
        if counts != dict(Counter(i["code"] for i in registry["issues"])):
            raise ValueError("summary.counts disagrees with issues")
    if summary["issues"] != len(registry["issues"]):
        raise ValueError("incomplete issue accounting")
    report = dict(version=1, target=registry.get("target"), summary=summary,
                  by_severity=by_severity, groups=groups)
    if layout_variants:
        report["layout_variants"] = compare_layouts(groups, registry.get("types"))
    return report


def cell(text):
    return (escape(" ".join(text.splitlines()), quote=False).replace("|", "&#124;")
            .replace("`", "&#96;"))


def samples(group):
    # Prefer examples from two different files, even for a single ODR issue.
    sites = {}
    for site in sorted(affected_sites(group)):
        sites.setdefault(file_name(site), site)
        if len(sites) == 2:
            break
    return ", ".join(sites.values())


def markdown(report, top=3):
    s = report["summary"]
    layouts = report.get("layout_variants")
    lines = [
        "# Type registry triage", "",
        f"{s['issues']:,} issues ({s['errors']:,} errors and {s['warnings']:,} warnings) "
        f"in {s['groups']:,} candidate groups. {s['multi_file_groups']:,} groups span multiple files.", "",
        "Groups use the registry's canonical owner when given, otherwise the exact reported type. "
        "Code, severity, message, member, offset, reference and recorded differences must agree. "
        "A group does not establish a common fix.", "",
        "Missing assertion groups (`assert.missing`) are spelling-only. "
        "Definitions with the same spelling can have different sizes or layouts.", "",
        "Files count distinct reporting paths and participating sites, excluding comparison references. "
        "Each ODR finding counts once. Severity is unchanged.", "",
        f"Up to {top} groups per code are shown, ranked by files and then issues. "
        "JSON includes all groups and locations.", "",
    ]
    if layouts:
        layout_counts = {d["group_index"]: d["variant_count"] for d in layouts["groups"]}
        lines.extend([
            "Owner layouts compare size, alignment, bases and ordered fields for repeated comparisons. "
            "A question mark indicates incomplete evidence. No definition is preferred.", "",
        ])
    for severity, stats in report["by_severity"].items():
        lines.extend([f"## {severity.title()}s", "",
                      "| Code | Issues | Groups | Multi-file groups | Issues in multi-file groups |",
                      "|---|---:|---:|---:|---:|"])
        for code, row in [*stats["by_code"].items(), ("Total", stats)]:
            lines.append(f"| {cell(code)} | {row['issues']} | {row['groups']} | "
                         f"{row['multi_file_groups']} | {row['multi_file_issues']} |")
        lines.append("")
        if not stats["issues"]:
            continue
        if layouts:
            row = layouts["by_severity"][severity]
            complete = row["groups"] - row["incomplete_groups"]
            if complete:
                lines.extend([f"{row['multi_variant_groups']:,} of {complete:,} fully resolved repeated "
                              "comparison groups have multiple owner layouts.", ""])
            if row["incomplete_groups"]:
                lines.extend([f"Layout counts exclude {row['incomplete_groups']:,} incomplete "
                              f"group{'s' if row['incomplete_groups'] != 1 else ''} "
                              f"({row['unresolved_sites']:,} unresolved, {row['ambiguous_sites']:,} ambiguous).", ""])
        lines.extend(["| Files | Issues |" + (" Layouts |" if layouts else "")
                      + " Code | Owner | Evidence | Reference | Sample sites |",
                      "|---:|---:|" + ("---:|" if layouts else "") + "---|---|---|---|---|"])
        shown = Counter()
        for i, g in enumerate(report["groups"]):
            code = g["code"]
            if g["severity"] != severity or shown[code] >= top:
                continue
            shown[code] += 1
            evidence = g["message"]
            if code in ODR_CODES:
                evidence = ", ".join(g["differences"])
            elif code == "assert.missing":
                evidence = f"{evidence} (spelling-only)"
            values = [code, g["owner"], evidence, g.get("reference", ""), samples(g)]
            cells = " | ".join(f"<code>{cell(v)}</code>" if v else "" for v in values)
            if layouts:
                count = layout_counts.get(i, "")
                cells = f"{'?' if count is None else count} | {cells}"
            lines.append(f"| {g['file_count']} | {g['count']} | {cells} |")
        lines.append("")
    return "\n".join(lines)


def load_registry(path):
    """Reject ambiguous saved evidence before grouping or comparing it."""
    def unique(pairs):
        result = {}
        for key, value in pairs:
            if key in result:
                raise ValueError(f"duplicate JSON key {key!r}")
            result[key] = value
        return result

    def invalid(token):
        raise ValueError(f"invalid JSON number {token}")

    with path.open(encoding="utf-8-sig") as stream:
        return json.load(stream, object_pairs_hook=unique, parse_constant=invalid)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("registry", type=Path, help="saved JSON from type_registry.py --json")
    fmt = parser.add_mutually_exclusive_group()
    fmt.add_argument("--json", action="store_true", help="emit every candidate and reporting location")
    fmt.add_argument("--markdown", action="store_true", help="emit a ranked summary (default)")
    parser.add_argument("--layout-variants", action="store_true",
                        help="compare owner layouts at repeated comparison sites using the saved definitions")
    parser.add_argument("--top", type=int, default=3, help="Markdown groups per severity and code (default 3)")
    parser.add_argument("--out", type=Path, help="write UTF-8 to this path instead of stdout")
    args = parser.parse_args(argv)
    if args.top < 1:
        parser.error("--top must be positive")
    try:
        if args.out and args.out.exists() and args.out.samefile(args.registry):
            parser.error("--out must differ from the input registry")
        report = triage(load_registry(args.registry), layout_variants=args.layout_variants)
        output = compact(report) + "\n" if args.json else markdown(report, args.top)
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
