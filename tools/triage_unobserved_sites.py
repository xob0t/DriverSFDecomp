#!/usr/bin/env python3
"""Describe unresolved CI COFF sites with no joined v4 relocation observation.

    python tools/triage_unobserved_sites.py --ci report.json --audit audit.json --top 5

Only the two saved files are read. Counts are physical CI sites, including
separate copies of a COMDAT. Section roles and other uses of a decoration
are context only. A preceding function start is a candidate, since the
saved records lack function lengths. The reason for absence is unknown.
"""
import argparse
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path

if __package__:
    from . import ci_compile_link_diag as ci, generate_dashboard as dashboard
    from .abi_linkage_evidence import paired_audit
else:
    import ci_compile_link_diag as ci
    import generate_dashboard as dashboard
    from abi_linkage_evidence import paired_audit


def validated_pair(report, audit_bytes):
    audit = paired_audit(report, audit_bytes)
    if not dashboard.compatible_verifier(audit):
        raise ValueError("expected a v4 relocation audit")
    ci.validate_baseline(report)
    units = report["units"]
    providers, refs = ci.symbol_index(units)
    aliases = ci.alias_index(units)
    unresolved = {s for s in refs if not ci.resolve_alias(s, providers, aliases)[0]}
    if unresolved != report["unresolved"].keys():
        raise ValueError("incomplete CI unresolved inventory")
    tus = {u["path"] for u in units if u["path"].endswith(".cpp")}
    dashboard.check_totals(audit["summary"], dict(units=len(tus), functions=len(audit["functions"]),
                                                  sites=len(audit["sites"])), "audit")
    dashboard.validate_providers(audit["sites"], tus)
    # Replay join_reloc_evidence and compare every saved row, including
    # unjoined observations and site totals, without loading a live ledger.
    inputs = dict(input_digest=audit["input_digest"], audit_sha256=hashlib.sha256(audit_bytes).hexdigest())
    dashboard.validate_ci_audit(report, audit, inputs)
    return report["relocation_evidence"], audit


def attribution(site, starts):
    """Retain aliases. A preceding COFF start alone cannot establish a function extent."""
    off = site["section_offset"]
    if "caller" in site:
        start = off - site["offset"]
        source = "recovered_start"
    else:
        start = max((pos for pos in starts if pos <= off), default=None)
        if start is None:
            return dict(attribution="no_preceding_start")
        source = "sole_function_at_zero" if start == 0 and len(starts) == 1 else "preceding_start"
    names = sorted(starts[start])
    return dict(attribution=source if len(names) == 1 else "ambiguous_start",
                function_start=start, function_candidates=names)


def ranked(rows, key, top):
    counts, examples = Counter(), {}
    for row in rows:
        counts[row[key]] += 1
        examples.setdefault(row[key], row)
    order = sorted(counts, key=lambda k: (-counts[k], k))
    return [dict(value=k, sites=counts[k], example=examples[k]) for k in order[:top]]


def triage(report, audit_bytes, top=5):
    if top < 0:
        raise ValueError("--top must be nonnegative")
    evidence, audit = validated_pair(report, audit_bytes)
    sections = {}
    functions = defaultdict(lambda: defaultdict(list))
    for unit in report["units"]:
        path, obj = unit["path"], unit.get("coff", {})
        for section in obj.get("sections", ()):
            sections[path, section["index"]] = section
        for d in obj.get("definitions", ()):
            if d["function"]:
                functions[path, d["section"]][d["value"]].append(d["name"])

    owners = {(s["owner_file"], s["owner_section"]) for s in audit["sites"]}
    providers = {(p["file"], p["section"]) for s in audit["sites"] for p in s["providers"]}
    totals = Counter()
    missing = defaultdict(list)
    for symbol, record in sorted(evidence["unresolved"].items()):
        observed_files = {s["owner_file"] for s in record["sites"] if s["observations"]}
        for site in record["sites"]:
            path = site["owner_file"]
            key = path, site["section"]
            section = sections[key]
            family = section["name"].partition("$")[0]
            totals[family] += 1
            if site["observations"]:
                continue
            other = "other_file_only" if observed_files else "none"
            if path in observed_files:
                other = "same_file"
            context = attribution(site, functions[key]) if family == ".text" else dict(attribution="non_text")
            if "target" in site:
                context.update(caller=site["caller"], offset=site["offset"], target=site["target"])
            missing[family].append(dict(
                symbol=symbol, owner_file=path, section=site["section"], section_name=section["name"],
                section_offset=site["section_offset"], type=site["type"], comdat_key=section.get("key"),
                selection=section.get("selection", "no_comdat"),
                relocation={6: "DIR32", 20: "REL32"}.get(site["type"], str(site["type"])),
                ci_recovery="recovered" if "target" in site else "no_target",
                same_decoration_joined=other,
                audit_owner_section=key in owners, audit_provider_section=key in providers, **context))

    counts = evidence["summary"]
    summary = {k: counts[k] for k in ("sites", "joined_sites", "uncovered_sites", "observations",
                                      "unjoined_observations", "coverage", "ci_targets", "ci_target_sites",
                                      "multiple_observation_sites")}
    gaps = [row for family in sorted(missing) for row in missing[family]]
    summary["missing_reason"] = "unknown"
    summary["uncovered_symbols"] = len({s["symbol"] for s in gaps})
    summary["same_decoration_joined"] = dict(Counter(s["same_decoration_joined"] for s in gaps))
    summary["by_family"] = {}
    for family, total in sorted(totals.items()):
        rows = missing[family]
        summary["by_family"][family] = dict(
            sites=total, joined_sites=total - len(rows), uncovered_sites=len(rows),
            uncovered_sections=len({(s["owner_file"], s["section"]) for s in rows}),
            uncovered_symbols=len({s["symbol"] for s in rows}),
            uncovered_with_vftable_key_prefix=sum((s["comdat_key"] or "").startswith("??_7") for s in rows),
            uncovered_by={k: dict(Counter(s[k] for s in rows)) for k in
                          ("section_name", "selection", "relocation", "attribution", "ci_recovery",
                           "same_decoration_joined")},
            uncovered_in_audit_owner_sections=sum(s["audit_owner_section"] for s in rows),
            uncovered_in_audit_provider_sections=sum(s["audit_provider_section"] for s in rows),
            top_symbols=ranked(rows, "symbol", top), top_files=ranked(rows, "owner_file", top))
    summary["top_symbols_without_any_join"] = ranked(
        (s for s in gaps if s["same_decoration_joined"] == "none"), "symbol", top)
    return dict(summary=summary, uncovered=gaps)


def print_summary(summary):
    def counts(values):
        return ", ".join(f"{key} {n:,}" for key, n in sorted(values.items())) or "none"

    print(f"{summary['uncovered_sites']:,} of {summary['sites']:,} unresolved COFF sites have no joined "
          f"observation ({summary['joined_sites']:,} sites joined, {summary['observations']:,} observations).")
    print("The reason is unknown. Preceding function starts are candidates only.")
    print("Unjoined observations by reason  ", counts(summary["unjoined_observations"]))
    print(f"CI recovered targets  {summary['ci_target_sites']:,}  ({counts(summary['ci_targets'])})")
    print(f"Exact decorations with gaps  {summary['uncovered_symbols']:,}  "
          f"({summary['coverage']['partial']} partial, {summary['coverage']['none']} without a join)")
    print("Joined use of the exact decoration per uncovered site  ", counts(summary["same_decoration_joined"]))
    for family, group in summary["by_family"].items():
        if not group["uncovered_sites"]:
            continue
        print(f"\n{family}  {group['uncovered_sites']:,} of {group['sites']:,} sites uncovered in "
              f"{group['uncovered_sections']} sections across {group['uncovered_symbols']} symbols")
        for key, values in group["uncovered_by"].items():
            print(f"  {key.replace('_', ' ')}  {counts(values)}")
        if group["uncovered_with_vftable_key_prefix"]:
            print("  Sites with a ??_7 COMDAT key prefix", group["uncovered_with_vftable_key_prefix"])
        print("  Uncovered sites in audit owner sections", group["uncovered_in_audit_owner_sections"])
        print("  Uncovered sites in audit provider sections", group["uncovered_in_audit_provider_sections"])
        for key in ("top_symbols", "top_files"):
            if group[key]:
                print("  " + key.replace("_", " "))
                for entry in group[key]:
                    print(f"  {entry['sites']:5}  {entry['value']}")
    if summary["top_symbols_without_any_join"]:
        print("\nDecorations with no joined sites")
        for entry in summary["top_symbols_without_any_join"]:
            print(f"  {entry['sites']:5}  {entry['value']}")


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--ci", required=True, type=Path, help="full CI report with integrated relocation evidence")
    parser.add_argument("--audit", required=True, type=Path, help="original v4 relocation audit")
    parser.add_argument("--top", type=int, default=5, help="examples per ranking (default 5)")
    parser.add_argument("--json", action="store_true", help="emit summary, examples and all uncovered sites as JSON")
    args = parser.parse_args(argv)
    try:
        result = triage(ci.saved_report(args.ci.read_bytes()), args.audit.read_bytes(), args.top)
    except (OSError, ValueError, KeyError, TypeError, AttributeError, IndexError) as exc:
        parser.error(str(exc))
    if args.json:
        print(json.dumps(result, indent=2, sort_keys=True))
    else:
        print_summary(result["summary"])


if __name__ == "__main__":
    main()
