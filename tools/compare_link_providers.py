#!/usr/bin/env python3
"""Compare the reviewed CI/v4 pair with the original 93 archived COFF objects, offline."""
import argparse
from collections import Counter, defaultdict
from hashlib import sha256
from pathlib import Path
import struct
import sys

if __package__:
    from . import ci_compile_link_diag as ci, reconcile_link as rl
    from ._ci_msvc import read_coff
    from .verify_relocs import Coff
else:
    import ci_compile_link_diag as ci
    import reconcile_link as rl
    from _ci_msvc import read_coff
    from verify_relocs import Coff


HASHES = {
    "ci": "2e8c318c554b7d9b1ecd04c7886d6e3968904cad84310bfb9f09e17ba8fa1b9a",
    "audit": "3a1b365c54702f90b86717a6be1292dd6234864cd6c0281f8778ca16c60d9fd5",
    "manifest": "619c2bc91bfd906c982a4578970b4d891dc1dc29d0e7e6e28937a15c1a3bd9ab",
}
FACTORIES = ("FreeObject", "ClassOf", "MakeObject", "GetClassInfo")


def checked(path, expected):
    raw = path.read_bytes()
    rl.require(sha256(raw).hexdigest() == expected, f"SHA-256 mismatch for {path}")
    return raw


def compare_object(path, saved, obj):
    """Only the debug record size may drift. CI adds optional target recovery."""
    undefined = {name: [{k: row[k] for k in ("section", "section_offset", "type")} for row in rows]
                 for name, rows in saved["undefined"].items()}
    sections, drift = [], []
    for old, new in zip(saved["sections"], obj["sections"], strict=True):
        if old["name"] == ".debug$S" and old["size"] != new["size"]:
            drift.append(dict(path=path, index=old["index"], ci=old["size"], archive=new["size"]))
            old = dict(old, size=new["size"])
        sections.append(old)
    rl.same(dict(saved, undefined=undefined, sections=sections), obj, path)
    return drift


def inventory(objects, sites):
    """Keep every physical field. A v4 observation can repeat a field at another base."""
    fields = {}
    for path, obj in objects.items():
        for n, section in obj.sections.items():
            for offset, index, kind in section.relocations(0, len(section.data)):
                symbol = obj.symbols[index]
                key = path, n, offset
                rl.require(key not in fields, f"duplicate field {key}")
                fields[key] = dict(path=path, section=n, source=section.name, offset=offset,
                                   type=kind, name=symbol.name, storage=symbol.storage,
                                   scope=path if symbol.local else "", target_section=symbol.section,
                                   target_offset=symbol.offset, observations=[],
                                   addend=struct.unpack_from("<i", section.data, offset)[0])
    for i, site in enumerate(sites):
        delta = int(site["va"], 16) - int(site["owner_va"], 16)
        key = site["owner_file"], site["owner_section"], site["owner_offset"] + delta
        row = fields.get(key)
        rl.require(row is not None and delta >= 0, f"missing archive field for observation {i}")
        rl.same([row["type"], row["name"], row["addend"]],
                [site["relocation"], site["symbol"], site["addend"]], f"observation {i}")
        rl.require(site["binding_scope"] in (None, row["scope"]), f"wrong linkage at observation {i}")
        row["observations"].append(i)
        for provider in site.get("providers", ()):
            section = objects[provider["file"]].sections[provider["section"]]
            start = provider["offset"]
            end = start + provider["size"]
            rl.require(0 <= start < end <= len(section.data)
                       and section.data[start:end].hex() == provider["payload"]["obj"],
                       f"wrong provider payload at observation {i}")
            offsets = [int(slot, 16) - int(provider["base"], 16) for slot in provider["slots"]]
            rl.same(offsets, [off - start for off, _, _ in section.relocations(start, end)],
                    f"provider slots at observation {i}")
    return fields


def signature(rows):
    # External names remain comparable across objects even when one object
    # defines the target. Internal symbols require the precise local definition.
    return tuple(sorted((r["offset"], r["type"], r["name"], r["scope"],
                         (r["target_section"], r["target_offset"]) if r["scope"] else ())
                        for r in rows))


def classify(providers):
    def varies(key):
        return len({p[key] for p in providers}) > 1
    if varies("metadata"):
        return "metadata"
    if varies("undefined"):
        return "undefined"
    if varies("sha256") or varies("signature"):
        return "archive"
    return "unchanged"


def coverage(rows, sites):
    indices = [i for r in rows for i in r["observations"]]
    observed = [sites[i] for i in indices]
    return dict(fields=len(rows), joined=sum(bool(r["observations"]) for r in rows),
                bases=Counter(o["base"] for o in observed), **rl.verdicts(observed))


def compare(report, audit, objects):
    sites = audit["sites"]
    undefined, _ = rl.partition(report, audit)
    fields = inventory(objects, sites)
    by_section, by_name, by_owner, listed = (defaultdict(list) for _ in range(4))
    for (path, n, _), row in fields.items():
        by_section[path, n].append(row)
        if not row["scope"] and not row["source"].startswith(".debug"):
            by_name[row["name"]].append(row)
    for i, site in enumerate(sites):
        by_owner[site["owner_file"], site["owner_section"], site["owner"]].append(i)
        for d in site["providers"]:
            listed[d["file"], d["section"], d["symbol"]].append(i)
    for name, rows in undefined.items():
        for ref in rows:
            key = ref["owner_file"], ref["section"], ref["section_offset"]
            row = fields[key]
            rl.same([name, ref["type"], ref["observations"]], [row["name"], row["type"], row["observations"]],
                    f"CI field {key}")
            row["undefined"] = True

    aliases = defaultdict(list)
    for name, info in report["resolved"].items():
        if info.get("aliases"):
            aliases[info["aliases"][-1]["target"]].append(name)
    units = {u["path"]: u["coff"] for u in report["units"] if "coff" in u}
    counts, results = Counter(), {}
    for name, entries in sorted(report["coalescible"].items()):
        providers = []
        for d in sorted(entries, key=lambda d: (d["path"], d["section"])):
            path, n = key = d["path"], d["section"]
            s = units[path]["sections"][n - 1]
            raw = objects[path].sections[n].data
            rows = by_section[key]
            rl.require(s["key"] == name and s["selection"] == "ANY" and len(raw) == s["size"]
                       and len(rows) == s["relocations"], f"unsupported provider {name} {key}")
            providers.append(dict(path=path, section=n, kind=s["name"], flags=s["flags"],
                                  metadata=(s["size"], s["checksum"], s["relocations"]),
                                  sha256=sha256(raw).hexdigest(), signature=signature(rows),
                                  undefined=signature(r for r in rows if r.get("undefined")),
                                  outgoing=rows, listed=listed[path, n, name], owners=by_owner[path, n, name]))
        cohort = classify(providers)
        counts[cohort] += 1
        if cohort == "unchanged":
            continue
        outgoing = [r for p in providers for r in p["outgoing"]]
        incoming = by_name[name]
        fallback = {alias: dict(coverage(by_name[alias], sites), references=by_name[alias])
                    for alias in sorted(aliases[name])}
        results[name] = dict(cohort=cohort, providers=providers, incoming=coverage(incoming, sites),
                             references=incoming, direct=len(undefined.get(name, [])), aliases=fallback,
                             outgoing=coverage(outgoing, sites))
    return dict(cohorts=counts, names=results, fields=len(fields), observations=len(sites),
                listings=sum(len(s["providers"]) for s in sites),
                factories=factory_rows(by_name, sites))


def factory_rows(by_name, sites):
    # Select declarations by decoration before looking at any observed base.
    groups = {}
    for operation in FACTORIES:
        names = {n: rows for n, rows in sorted(by_name.items()) if n.startswith(f"?ClassFactory_{operation}@@")}
        rows = [r for refs in names.values() for r in refs]
        callers = {sites[i]["function"] for r in rows for i in r["observations"]}
        groups[operation] = dict(names=names, files=len({r["path"] for r in rows}), callers=len(callers),
                                 pairs=len({(r["path"], r["name"]) for r in rows}), **coverage(rows, sites))
    return groups


def rebuild(ci_path, audit_path, archive):
    report = ci.saved_report(checked(ci_path, HASHES["ci"]))
    audit = ci.saved_report(checked(audit_path, HASHES["audit"]))
    manifest = ci.saved_report(checked(archive / "manifest.json", HASHES["manifest"]))
    ci.validate_baseline(report)
    evidence = report["relocation_evidence"]
    rl.require(manifest["input_digest"] == audit["input_digest"] == evidence["input_digest"]
               and evidence["report_sha256"] == HASHES["audit"], "unpaired inputs")
    units = {u["path"]: u["coff"] for u in report["units"] if "coff" in u}
    rl.require(units.keys() == manifest["units"].keys(), "archive path inventory differs")
    objects, drift = {}, []
    for path, obj in units.items():
        raw = checked(archive / (path + ".obj"), manifest["units"][path][".obj"])
        drift.extend(compare_object(path, obj, read_coff(raw)))
        objects[path] = Coff(raw)
    return dict(hashes=HASHES, objects=len(objects), debug_sizes=drift,
                **compare(report, audit, objects))


def status(row):
    counts = row["statuses"]
    return "/".join(str(counts.get(k, 0)) for k in ("verified", "unproven", "failed"))


def field_counts(row):
    return f"{row['joined']}/{row['fields']}"


def markdown(data):
    counts = data["cohorts"]
    lines = ["# Repeated COFF providers", "",
             f"The {data['objects']} archived objects contain {data['fields']:,} relocation fields including debug "
             f"records. All {data['observations']:,} saved v4 observations agree on the owning file, section, "
             "field offset, type, symbol and signed addend. "
             f"All {data['listings']:,} provider listings agree on object payload and slot offsets. "
             f"The only section metadata drift is in {len(data['debug_sizes'])} `.debug$S` sizes.", "",
             f"The first two groups reproduce the [original comparison](../research/link-provider-ambiguity.md). "
             f"Complete target names expose {counts['archive']} additional differences. The remaining "
             f"{counts['unchanged']} names agree on these measures. No test chooses a provider or proves an ABI.", "",
             "**Reading the tables**", "",
             "- In and out give observed fields / total non-debug fields, by exact name and provider section respectively. "
             "The two V/U/F columns count verified, unproven and failed observations. One field can have several observations.",
             "- Listed counts distinct provider sections in v4. Bytes and targets count distinct raw section hashes and "
             "outgoing signatures. The latter use offset, type and symbol identity, regardless of external declaration visibility.",
             "- The detail rows group identical section data and outgoing signatures. Coordinates are relative to "
             "`decomp/src/` with the one-based COFF section after #. Sizes and offsets are decimal, checksums hexadecimal. "
             "U counts CI undefined fields per section. Each target shows offset/type and exact name. "
             "The JSON also retains storage, target coordinates, addends, full SHA-256 and v4 indices.", ""]
    for cohort, title in (("metadata", "Different section metadata"),
                          ("undefined", "Different undefined references at equal metadata"),
                          ("archive", "Additional differences in archived objects")):
        rows = {n: r for n, r in data["names"].items() if r["cohort"] == cohort}
        lines += [f"## {title} ({len(rows)})", "",
                  "| Symbol | Listed / sections | Bytes | Targets | In | V/U/F | Out | V/U/F |",
                  "|---|---:|---:|---:|---:|---:|---:|---:|"]
        for name, r in rows.items():
            ps, inc, out = r["providers"], r["incoming"], r["outgoing"]
            lines.append(f"| `{name}` | {sum(bool(p['listed']) for p in ps)}/{len(ps)} | "
                         f"{len({p['sha256'] for p in ps})} | {len({p['signature'] for p in ps})} | "
                         f"{field_counts(inc)} | {status(inc)} | {field_counts(out)} | {status(out)} |")
        lines.append("")
    lines += ["## Weak references", "",
              "Fallback spellings stay separate from exact incoming evidence. Counts at each base are observations.", "",
              "| Original name | Fallback | Joined | V/U/F | Observed bases |",
              "|---|---|---:|---:|---|"]
    for name, r in data["names"].items():
        for alias, row in r["aliases"].items():
            bases = ", ".join(f"`{base}` ({count})" for base, count in sorted(row["bases"].items()))
            lines.append(f"| `{alias}` | `{name}` | {field_counts(row)} | {status(row)} | {bases or 'None'} |")
    lines += ["", "## ClassFactory", "",
              "Grouped by [declared operation](../research/provider-factories.md) before comparing bases. "
              "Only observed fields contribute callers.", "",
              "| Operation | Files | Names | Callers | Joined | V/U/F | Observed bases |",
              "|---|---:|---:|---:|---:|---:|---|"]
    for name, r in data["factories"].items():
        lines.append(f"| {name} | {r['files']} | {len(r['names'])} | {r['callers']} | {field_counts(r)} | "
                     f"{status(r)} | {', '.join(sorted(r['bases']))} |")
    lines += ["", "## Provider sections", ""]
    for name, r in data["names"].items():
        groups = defaultdict(list)
        for p in r["providers"]:
            groups[p["metadata"], p["sha256"], p["signature"], p["undefined"]].append(p)
        lines += [f"### `{name}`", "",
                  "| File and section | Size | Checksum | U | Outgoing fields |",
                  "|---|---:|---|---:|---|"]
        for ((size, checksum, _), _, signature_rows, undefined), ps in groups.items():
            paths = ", ".join(f"`{p['path'].removeprefix('decomp/src/')}#{p['section']}`" for p in ps)
            targets = ", ".join(f"{off}/{kind} `{target}`" for off, kind, target, _, _ in signature_rows)
            lines.append(f"| {paths} | {size} | `{checksum:08X}` | {len(undefined)} | {targets or 'None'} |")
        lines.append("")
    lines += ["## Input SHA-256", ""]
    lines.extend(f"- {k} `{v}`" for k, v in sorted(data["hashes"].items()))
    return "\n".join(lines) + "\n"


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--ci", type=Path, default=Path("build/ci_v4_integrity23/report.json"))
    parser.add_argument("--audit", type=Path, default=Path("build/relocs/v4_local_slots_5.json"))
    parser.add_argument("--archive", type=Path, default=Path("build/relocs/archive_07eb825"))
    parser.add_argument("--markdown", action="store_true")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--out", type=Path, help="write a new file, refusing to replace existing evidence")
    mode.add_argument("--verify", type=Path)
    args = parser.parse_args(argv)
    try:
        data = rebuild(args.ci, args.audit, args.archive)
        text = markdown(data) if args.markdown else rl.encode(data) + "\n"
        if args.verify:
            rl.require(args.verify.read_text(encoding="utf-8") == text, "comparison differs")
        elif args.out:
            with args.out.open("x", encoding="utf-8", newline="\n") as stream:
                stream.write(text)
        else:
            sys.stdout.buffer.write(text.encode("utf-8"))
    except (OSError, ValueError, TypeError, KeyError, IndexError, struct.error) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
