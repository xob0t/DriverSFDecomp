#!/usr/bin/env python3
"""Replay a saved build and reconcile every undefined COFF reference with a v4 audit.

No compiler or remote access. Exit 0 means consistent evidence. The saved
link exit and verification failures are reported independently.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
import sys

if __package__:
    from . import ci_compile_link_diag as ci, ci_reloc_evidence as join
else:
    import ci_compile_link_diag as ci
    import ci_reloc_evidence as join


def require(ok, message):
    if not ok:
        raise ValueError(message)


def encode(obj):
    return json.dumps(obj, sort_keys=True, ensure_ascii=False, separators=(",", ":"), allow_nan=False)


def same(actual, expected, label):
    # Python equality alone cannot distinguish true from 1.
    require(encode(actual) == encode(expected), f"{label} differs from rebuilt evidence")


def linker_rows(report):
    """Keep repeated diagnostics even when the same object names the same symbol."""
    paths = {}
    for u in report["units"]:
        if "coff" in u:
            obj = u["object"].replace("\\", "/").split("/")[-1].casefold()
            require(obj and obj not in paths, "ambiguous link object")
            paths[obj] = u["path"]
    pairs = defaultdict(list)
    for msg in ci.diagnostics(report["link"]["log"]):
        if msg["code"] not in ("LNK2001", "LNK2019"):
            continue
        name = ci.link_name(msg["message"].removeprefix("unresolved external symbol ")
                            .partition(" referenced in function")[0])
        path = paths.get(msg["location"].split("/")[-1].casefold())
        require(path is not None and name, "invalid LINK object or name")
        pairs[path, name].append(msg["code"])
    expected = {(p, n) for n, item in report["unresolved"].items() for p in item["referrers"]}
    require(set(pairs) == expected, "LINK and COFF file/name pairs differ")
    return pairs


def check_walks(units, sites):
    """Use COFF boundaries independently of v4's own payload and slot records."""
    definitions, starts, known = defaultdict(set), defaultdict(set), defaultdict(set)
    sections = {}
    for unit in units:
        path, obj = unit["path"], unit.get("coff", {})
        for section in obj.get("sections", ()):
            starts[path, section["index"]].add(section["size"])
            sections[path, section["index"]] = section.get("name")
        for d in obj.get("definitions", ()):
            if d["section"] <= 0:
                continue
            scope = path if d["binding"] == "static" else ""
            location = path, d["section"], d["value"]
            definitions[scope, d["name"]].add(location)
            if not d["name"].startswith("$LN"):
                starts[location[:2]].add(d["value"])
        for rows in obj.get("undefined", {}).values():
            for row in rows:
                known[path, row["section"]].add(row["section_offset"])

    for site in sites:
        name, scope = site["symbol"], site["binding_scope"]
        local = site.get("local_target")
        if local is not None and scope is not None:
            location = local["scope"], local["section"], local["offset"]
            require(local["scope"] == scope == site["owner_file"] and local["storage"] == 3
                    and definitions[scope, name] == {location}, f"{name}: wrong static target")
        listed = set()
        for provider in site.get("providers", ()):
            path, n, start = location = provider["file"], provider["section"], provider["offset"]
            binding = provider["scope"]
            # The CI extract omits compiler labels and section symbols.
            label = scope is None and (name.startswith("$LN") or name == sections.get((path, n)))
            require(provider["symbol"] == name and provider["base"] == site["base"]
                    and (scope is None or scope == binding)
                    and (label or location in definitions[binding, name]) and location not in listed,
                    f"{name}: inconsistent provider identity")
            listed.add(location)
            end = min((x for x in starts[path, n] if x > start), default=start)
            require(end > start and end - start == provider["size"], f"{name}: wrong provider extent")
            offsets = {start + int(va, 16) - int(provider["base"], 16) for va in provider["slots"]}
            require(all(x in offsets for x in known[path, n] if start <= x < end),
                    f"{name}: missing provider relocation")
        # A writable initializer may be unavailable. Only successful read-only
        # walks promise all providers, including definitions in the caller's TU.
        if (site.get("section") == ".rdata" and site["kind"] in ("global", "vtable")
                and site["target_status"] != "failed"):
            require(listed == definitions[scope, name], f"{name}: incomplete provider inventory")


def partition(report, audit):
    """Extend the existing exact COFF join to resolved uses, including fallback names."""
    require(audit["verifier_version"] == 4, "requires v4 scope and section identity")
    resolved, unresolved = report["resolved"], report["unresolved"]
    require(resolved.keys().isdisjoint(unresolved), "overlapping resolution classes")
    names = {**resolved, **unresolved}
    providers, refs = ci.symbol_index(report["units"])
    require(refs.keys() == names.keys(), "undefined name inventory differs from COFF")
    aliases = ci.alias_index(report["units"])
    for name, info in names.items():
        definitions, chain = ci.resolve_alias(name, providers, aliases)
        require(bool(definitions) == (name in resolved), f"{name}: resolution disagrees with COFF")
        same(info.get("aliases", []), chain, name + " alias chain")
        if definitions:
            # The annotation VA is added by analyze(), outside the COFF inventory.
            actual = [{k: v for k, v in d.items() if k != "landed_va"} for d in info["providers"]]
            same(actual, definitions, name + " providers")
    owners, index, fields, _ = join._inventory(dict(units=report["units"], unresolved=names))
    check_walks(report["units"], audit["sites"])
    occupied = {key[:3] for key in index}
    defined = {(d["path"], n) for n, ds in providers.items() for d in ds}
    buckets = defaultdict(list)
    for i, obs in enumerate(audit["sites"]):
        path, name = obs["owner_file"], obs["symbol"]
        key = path, name
        scope = obs["binding_scope"]
        if scope != "" or path not in refs.get(name, {}):
            exact, reason = join._owner_key(obs, owners)
            require(not reason, f"{path} {name}: {reason}")
            require(exact[:3] not in occupied, f"{name}: undefined field masked by another binding")
        if scope != "":
            if scope is None:
                require(obs["kind"] in join._UNBOUND, f"{name}: unknown unbound observation")
                group = "unbound"
            else:
                require(scope == path and join._has_static(owners, key), f"{name}: missing static definition")
                group = "static"
        elif name in refs and path in refs[name]:
            field, reason = join._locate(obs, owners, index)
            require(not reason, f"{path} {name}: {reason}")
            field["observations"].append(i)
            group = "resolved" if name in resolved else "unresolved"
        else:
            require(key in defined, f"{path} {name}: no external declaration or definition")
            group = "defined_here"
        buckets[group].append(i)
    for name, sites in fields.items():
        for field in sites:
            if "target" in field:
                bases = {audit["sites"][i]["base"] for i in field["observations"]}
                require(bases == {field["target"]}, f"{name}: recovered target lacks exact agreement")
    return fields, buckets


def verdicts(observations):
    counts = Counter(o["status"] for o in observations)
    require(counts.keys() <= {"verified", "unproven", "failed"}, "unsupported observation status")
    local = sum(o["target_status"] == "failed" for o in observations)
    binding = sum(bool(o["binding_error"]) for o in observations)
    both = sum(o["target_status"] == "failed" and bool(o["binding_error"]) for o in observations)
    require(local + binding - both == counts["failed"], "inconsistent failure accounting")
    return dict(observations=len(observations), statuses=counts, local_failed=local,
                binding_failed=binding, both_failed=both)


def file_inventory(units, names):
    """Count each object's undefined entries before and after weak fallback filtering."""
    files = {}
    gaps = defaultdict(Counter)
    for unit in units:
        if "coff" not in unit:
            continue
        path, obj = unit["path"], unit["coff"]
        defaults = set(obj.get("weak", {}).values())
        ignored = sorted(n for n in defaults if obj["undefined"].get(n) == [])
        files[path] = dict(object=unit["object"], entries=len(obj["undefined"]),
                           weak_defaults=ignored, pairs=Counter(), sites=Counter())
    for record in names.values():
        state = "unresolved" if record["group"] == "unresolved" else "resolved"
        for path in record["referrers"]:
            files[path]["pairs"][state] += 1
        for site in record["sites"]:
            files[site["owner_file"]]["sites"][state] += 1
            if not site["observations"]:
                gaps[state][site["section_name"], site["type"]] += 1
    for path, file in files.items():
        require(file["pairs"].total() + len(file["weak_defaults"]) == file["entries"],
                f"{path}: missing undefined entry")
    return files, {k: [dict(section=s, type=t, sites=n) for (s, t), n in sorted(v.items())]
                   for k, v in gaps.items()}


def aggregate(records, observations):
    fields = [s for r in records for s in r["sites"]]
    rows = [observations[i] for s in fields for i in s["observations"]]
    return dict(names=len(records), files=len({p for r in records for p in r["referrers"]}),
                pairs=sum(len(r["referrers"]) for r in records), sites=len(fields),
                targets=sum("target" in s for s in fields),
                observed=sum(bool(s["observations"]) for s in fields),
                site_types=Counter(str(s["type"]) for s in fields),
                unobserved_types=Counter(str(s["type"]) for s in fields if not s["observations"]),
                **verdicts(rows))


def reconcile(report, audit):
    fields, buckets = partition(report, audit)
    diagnostics = linker_rows(report)
    groups, owners, reasons = defaultdict(list), defaultdict(list), defaultdict(list)
    names = {}
    observations = audit["sites"]
    sections = {u["path"]: u["coff"]["sections"] for u in report["units"] if "coff" in u}
    for state in ("resolved", "unresolved"):
        for name, item in report[state].items():
            if state == "resolved":
                group = ("fallback" if item.get("aliases") else "direct")
                group += "_multiple" if len(item["providers"]) > 1 else "_single"
            else:
                group = "unresolved"
            row = names[name] = dict(item, group=group, sites=fields[name])
            for site in row["sites"]:
                site["section_name"] = sections[site["owner_file"]][site["section"] - 1]["name"]
            groups[group].append(row)
            if state == "unresolved":
                owners[item["estimated_owner"]].append(row)
                reasons[item["ownership_reason"]].append(row)
                row["link_codes"] = {p: diagnostics[p, name] for p in item["referrers"]}
    totals = {k: aggregate([names[n] for n in report[k]], observations) for k in ("resolved", "unresolved")}
    summary = report["summary"]
    for group in totals:
        same(totals[group]["names"], summary[group], group + " count")
    for owner, records in owners.items():
        counts = aggregate(records, observations)
        same({k: counts[k] for k in ("names", "pairs", "sites")}, summary["estimated_ownership"][owner],
             owner + " totals")
    saved = report["relocation_evidence"]["summary"]
    for k, attr in (("sites", "sites"), ("joined_sites", "observed"), ("observations", "observations"),
                    ("ci_target_sites", "targets"), ("referrer_pairs", "pairs")):
        same(totals["unresolved"][attr], saved[k], "unresolved " + k)
    units = report["units"]
    files, gaps = file_inventory(units, names)
    compiler = {}
    for label, stage, suffix in (("compile", "compile", ".cpp"), ("tu_w3", "w3", ".cpp"),
                                 ("header_w3", "w3", ".h")):
        runs = [u[stage] for u in units if u["path"].endswith(suffix)]
        compiler[label] = dict(runs=len(runs), failed=sum(bool(r["exit"]) for r in runs),
                               warning_files=sum(bool(r["warnings"]) for r in runs),
                               warnings=sum(sum(r["warnings"].values()) for r in runs))
    same(compiler["tu_w3"]["warnings"] + compiler["header_w3"]["warnings"], summary["warnings"], "/W3")
    link = report["link"]
    repeats = [dict(path=p, name=n, codes=codes) for (p, n), codes in sorted(diagnostics.items()) if len(codes) > 1]
    link_summary = dict(exit=link["exit"], succeeded=link["exit"] == 0, flags=report["link_flags"],
                        codes=link["codes"], pairs=len(diagnostics), repeated_pairs=repeats)
    def summarize(groups):
        return {k: aggregate(v, observations) for k, v in groups.items()}
    scope = {k: verdicts([observations[i] for i in ids]) for k, ids in buckets.items()}
    return dict(version=1, compiler=compiler, link=link_summary, gate_findings=report["failures"],
                files=files, unobserved=gaps,
                totals=totals, by_resolution=summarize(groups), by_owner=summarize(owners),
                by_reason=summarize(reasons), by_scope=scope, names=names, observation_indices=buckets)


def markdown(data):
    link, build = data["link"], data["compiler"]
    probe = "succeeded" if link["succeeded"] else "failed"
    lines = ["# Offline build and link reconciliation", "",
             f"The link probe **{probe}** with exit {link['exit']}. "
             f"The baseline comparison recorded {len(data['gate_findings'])} findings. "
             "Agreement checks verify the saved reports. They cannot certify a working build.", "",
             "| Compiler pass | Runs | Failed | Inputs with warnings | Warning occurrences |",
             "|---|---:|---:|---:|---:|"]
    for key, label in (("compile", "Object"), ("tu_w3", "Translation unit /W3"), ("header_w3", "Header /W3")):
        c = build[key]
        lines.append(f"| {label} | {c['runs']} | {c['failed']} | {c['warning_files']} | {c['warnings']} |")
    files = data["files"].values()
    entries = sum(f["entries"] for f in files)
    ignored = sum(len(f["weak_defaults"]) for f in files)
    lines += ["", "## Undefined COFF references", "",
              f"The {len(files)} objects contain {entries} undefined entries. Removing {ignored} weak fallback "
              f"entries without direct references leaves {entries - ignored} file/name pairs.", "",
              "Files count distinct referring translation units within each row. Pairs count each file "
              "and exact decorated name once, including references without sites. "
              "A fallback follows the recorded alias chain. Multiple providers leave selection open.", "",
              "| Group | Names | Files | Pairs | Sites | Observed sites | Recovered targets | Observations | Failed |",
              "|---|---:|---:|---:|---:|---:|---:|---:|---:|"]
    for group, records in ((data["by_resolution"], ["direct_single", "direct_multiple", "fallback_single",
                                                      "fallback_multiple"]), (data["totals"], ["resolved", "unresolved"])):
        for name in records:
            if name in group:
                g = group[name]
                lines.append(f"| {name.replace('_', ' ').capitalize()} | {g['names']} | {g['files']} | {g['pairs']} | "
                             f"{g['sites']} | {g['observed']} | {g['targets']} | {g['observations']} | "
                             f"{g['statuses'].get('failed', 0)} |")
    lines += ["", f"LINK recorded {link['codes'].get('LNK2001', 0)} LNK2001 and "
              f"{link['codes'].get('LNK2019', 0)} LNK2019 diagnostics across {link['pairs']} distinct pairs.", ""]
    for pair in link["repeated_pairs"]:
        lines.append(f"- `{pair['path']}` and `{pair['name']}` occurred {len(pair['codes'])} times.")
    lines += ["", "## Sites without verifier observations", "",
              "Section names come from the referring COFF object. Empty coverage alone cannot establish a failure.", "",
              "| Resolution | COFF section | I386 relocation | Sites |", "|---|---|---|---:|"]
    kinds = {6: "DIR32", 7: "DIR32NB", 11: "SECREL", 20: "REL32"}
    for state, gaps in sorted(data["unobserved"].items()):
        for g in gaps:
            kind = kinds.get(g["type"], f"other ({g['type']})")
            lines.append(f"| {state.capitalize()} | `{g['section']}` | {kind} | {g['sites']} |")
    lines += ["", "## Relocation observations", "",
              "Defined here means that the owning object supplies an external definition. Static references "
              "and unbound data stay separate. Local and binding failures overlap.", "",
              "| Scope | Verified | Unproven | Failed | Local failures | Binding failures | Both |",
              "|---|---:|---:|---:|---:|---:|---:|"]
    for key, g in sorted(data["by_scope"].items()):
        s = g["statuses"]
        lines.append(f"| {key.replace('_', ' ').capitalize()} | {s.get('verified', 0)} | {s.get('unproven', 0)} | "
                     f"{s.get('failed', 0)} | {g['local_failed']} | {g['binding_failed']} | {g['both_failed']} |")
    lines += ["", "## Estimated ownership of unresolved names", "",
              "These categories preserve the original CI estimates. Every row still contributes to the failed probe.", "",
              "| Reason | Names | Files | Pairs | Sites | Observed sites | Failed observations |",
              "|---|---:|---:|---:|---:|---:|---:|"]
    for reason, g in sorted(data["by_reason"].items(), key=lambda x: (-x[1]["sites"], x[0])):
        lines.append(f"| {reason.replace('_', ' ')} | {g['names']} | {g['files']} | {g['pairs']} | "
                     f"{g['sites']} | {g['observed']} | {g['statuses'].get('failed', 0)} |")
    lines += ["", "## Input SHA-256", ""]
    for name, digest in sorted(data["inputs"].items()):
        lines.append(f"- {name} `{digest}`")
    return "\n".join(lines) + "\n"


def hashes(paths):
    return {k: hashlib.sha256(v.read_bytes()).hexdigest() for k, v in paths.items()}


def rebuild(paths):
    initial = hashes(paths)
    baseline = ci.saved_report(paths["baseline"].read_bytes()) if "baseline" in paths else None
    if baseline is not None:
        ci.validate_baseline(baseline)
    snapshot = ci.snapshot(ci.ROOT, 1, offline=paths["snapshot"])
    report = ci.analyze(ci.ROOT, snapshot, baseline)
    ci.attach_relocations(ci.ROOT, report, paths["audit"])
    same(ci.saved_report(paths["ci"].read_bytes()), report, "CI report")
    audit = ci.saved_report(paths["audit"].read_bytes())
    result = reconcile(report, audit)
    same(hashes(paths), initial, "input hashes")
    result["inputs"] = initial
    return result


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__)
    for key in ("snapshot", "ci", "audit", "baseline"):
        p.add_argument("--" + key, type=Path, required=key != "baseline")
    mode = p.add_mutually_exclusive_group()
    mode.add_argument("--out", type=Path)
    mode.add_argument("--verify", type=Path)
    p.add_argument("--markdown", action="store_true", help="use Markdown instead of the full JSON index")
    args = p.parse_args(argv)
    paths = {k: v for k, v in vars(args).items() if k in ("snapshot", "ci", "audit", "baseline") and v}
    try:
        if args.out:
            require(all(args.out.resolve() != path.resolve() and
                        not (args.out.exists() and args.out.samefile(path)) for path in paths.values()),
                    "output must differ from the evidence inputs")
        result = rebuild(paths)
        text = markdown(result) if args.markdown else encode(result) + "\n"
        if args.verify:
            require(args.verify.read_text(encoding="utf-8") == text, "saved reconciliation differs")
        elif args.out:
            args.out.write_text(text, encoding="utf-8", newline="\n")
        else:
            sys.stdout.buffer.write(text.encode("utf-8"))
        return 0
    except (OSError, ValueError, TypeError, KeyError, RuntimeError, IndexError, AttributeError) as exc:
        p.error(str(exc))


if __name__ == "__main__":
    sys.exit(main())
