#!/usr/bin/env python3
"""Generate the offline PC 1.04 matching dashboard. No compiler or game required.

  python tools/generate_dashboard.py                  # write all three reports
  python tools/generate_dashboard.py --validate       # check only
  python tools/generate_dashboard.py --validate --out-dir out --html --json
  python tools/generate_dashboard.py --prev-dashboard previous/dashboard.json
  python tools/generate_dashboard.py --verify-baselines audit.json report.json

To refresh the two snapshots, run the following in the same clean source checkout.
The relocation verifier exits 1 for completed audits with findings. Exit 2 is an error.
  python tools/verify_relocs.py --jobs 3 --json > build/relocs/audit_93.json
  python tools/ci_compile_link_diag.py --jobs 4
  python tools/ci_compile_link_diag.py --offline build/ci/snapshot.json --reloc-audit build/relocs/audit_93.json
  python tools/generate_dashboard.py --capture-baselines build/relocs/audit_93.json build/ci/report.json

This command refreshes only relocation coverage and leaves CI unpaired.
  python tools/generate_dashboard.py --capture-reloc build/relocs/audit_93.json

All writes require valid input. The atlas supplies native code sizes, the PE manifest
bounds .text, and an available AOT index or function export verifies each band.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import hashlib
from io import BytesIO
import json
import math
import os
from pathlib import Path
import re
import subprocess
import sys

if __package__:
    from . import audit_decomp_quality as quality, ci_compile_link_diag as ci_diag, verify_relocs
    from .ci_reloc_evidence import join_reloc_evidence
    from .match import AOT_INDEX, FUNC_ANNO_RE, is_exact_match, valid_measurement
else:
    import audit_decomp_quality as quality, ci_compile_link_diag as ci_diag, verify_relocs
    from ci_reloc_evidence import join_reloc_evidence
    from match import AOT_INDEX, FUNC_ANNO_RE, is_exact_match, valid_measurement

ROOT = Path(__file__).resolve().parents[1]
NATIVE = "reflections-engine"
NATIVE_IDS = {f"TU-{n:02d}" for n in [*range(1, 12), *range(13, 29), 35]}
TOTALS = (18242, 4117174)
FLAGS = ("SIZE", "volatile", "_ReadWriteBarrier", "noinline")
UNKNOWN = "unknown"
STATES = ("verified", "unproven", "failed")
BUCKETS = {"matched_va_mismatch": "Landed VA mismatch", "unmatched_native": "Unmatched native",
           "import": "Expected CRT / Win32 / middleware", "synthetic": "Synthetic"}
LITERALS = {"string", "float", "double", "constant", "simd", "table"}
VERIFIER_VERSION = verify_relocs.VERIFIER_VERSION
CAPTURE_HASHES = ("audit_sha256", "ci_report_sha256")
# The last v3 report can be shown as history only. Never use it for v4 gates.
ARCHIVED_V3 = "44b602954cfa7d9892b3aedbc6b7be02f09f86461bfe9fd6b3301a1ce50784ec"
RELOC_COLUMNS = ["bytes", *("code_" + k for k in STATES), *("table_" + k for k in STATES), "vtable_deps"]
DIFFICULTY = ("Heuristic points = (remaining functions + remaining bytes / 256) × "
              "(1 + mean remaining bytes / 512) + 2 per unmatched indexed function ≥ 512 B. "
              "Without an index the large-function term is unknown and omitted. "
              "Control flow, EH and SIMD complexity are unknown. Atlas bands define the subsystem "
              "denominators. Source folders have no measured remaining totals.")
COMMENTS_AND_LITERALS = re.compile(r"""//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""", re.S)


def require(ok, message):
    if not ok:
        raise ValueError(message)


unique_object = ci_diag.unique_object


def load(path):
    # json.loads recognizes BOMs from Windows PowerShell's redirected audit output.
    return json.loads(path.read_bytes(), object_pairs_hook=unique_object)


def rows(path):
    with path.open(encoding="utf-8") as stream:
        for number, line in enumerate(stream, 1):
            if line.strip():
                try:
                    yield json.loads(line, object_pairs_hook=unique_object)
                except ValueError as exc:
                    raise ValueError(f"{path.name}:{number}: {exc}") from exc


def address(value):
    require(isinstance(value, str) and re.fullmatch(r"0[xX][0-9a-fA-F]{1,8}", value),
            f"invalid VA {value!r}")
    return int(value, 16)


def va(number):
    return f"0x{number:08X}"


def percent(value, total):
    return round(100.0 * value / total, 4)


def read_bands(root):
    build = load(root / "builds/pc-1.04.json")
    pe = build["pe"]
    sections = {s["name"]: s for s in pe["sections"]}
    text = sections[".text"]
    base = address(pe["image_base"])
    start = address(text["va"])
    end = start + text["virtual_size"]
    limit = address(sections[".rdata"]["va"])  # page-aligned end used by build_tu_atlas
    require(build["build_id"] == "pc-1.04" and text["executable"] is True
            and start == base + address(text["virtual_address"]) == 0x401000
            and ((end + 4095) & ~4095) == limit == 0xDC9000, "unexpected PE .text bounds")
    previous = start
    native = {}
    band_count = 0
    for i, band in enumerate(rows(root / "builds/tu-atlas.jsonl"), 1):
        key = band["band_id"]
        lo, hi = address(band["start_va"]), address(band["end_va"])
        require(band["build"] == "pc-1.04" and key == f"TU-{i:02d}", f"invalid or duplicate band {key}")
        band_count = i
        require(lo == previous and lo < hi <= limit and hi - lo == band["byte_span"]
                and lo == base + address(band["start_rva"]) and hi == base + address(band["end_rva"]),
                f"{key}: gap, overlap or inconsistent .text range")
        previous = hi
        if band["category"] == NATIVE:
            count, size = band["function_count"], band["code_bytes"]
            require(hi <= end and type(count) is type(size) is int and 0 < count <= size <= hi - lo,
                    f"{key}: invalid native coverage")
            native[key] = dict(id=key, name=band["subsystem"], start_va=va(lo), end_va=va(hi),
                               total_funcs=count, total_bytes=size)
    require(previous == limit and band_count == 41 and native.keys() == NATIVE_IDS,
            "incomplete .text or native band set")
    totals = sum(b["total_funcs"] for b in native.values()), sum(b["total_bytes"] for b in native.values())
    require(totals == TOTALS, f"native denominator drift: atlas {totals}, expected {TOTALS}")
    return native, totals


def read_index(root, explicit):
    """No dependency on an untracked export for a clean checkout."""
    path = explicit or AOT_INDEX
    export = root / "work/exports/functions.jsonl"
    if explicit or (root == ROOT and path.is_file()):
        entries = load(path)["functions"].items()
        source = "AOT"
    elif export.is_file():
        entries = ((r["va"], r) for r in rows(export))
        source = "export"
    else:
        return None, None
    sizes = {}
    for key, entry in entries:
        a = address(key)
        require(a not in sizes and a == address(entry.get("va", key)), f"duplicate or invalid index VA {key}")
        sizes[a] = entry["size"]
    return source, sizes


def read_sources(root):
    rematch = defaultdict(list)
    for number, line in enumerate((root / "docs/REMATCH.md").read_text(encoding="utf-8").splitlines(), 1):
        cells = line.split("|", 4)
        if line.startswith("|") and len(cells) == 5 and "0x" in cells[1]:
            for name in set(re.findall(r"[\w.-]+\.cpp\b", cells[3])):
                rematch[name].append(number)

    markers, files = {}, {}
    for path in sorted((root / "decomp/src").rglob("*.cpp")):
        rel = path.relative_to(root).as_posix()
        code = path.read_text(encoding="utf-8")
        counts = Counter(re.findall(r"\b(volatile|_ReadWriteBarrier|noinline)\b",
                                    COMMENTS_AND_LITERALS.sub(" ", code)))
        for line, text in enumerate(code.splitlines(), 1):
            match = FUNC_ANNO_RE.search(text)
            if not match:
                continue
            a = address(match[1])
            require(a not in markers, f"{rel}:{line}: duplicate source VA {va(a)}")
            override = int(match[2], 0) if match[2] else None
            markers[a] = (rel, override)
            counts["SIZE"] += override is not None
        files[rel] = dict(file=rel, indicators={k: counts[k] for k in FLAGS},
                          rematch_lines=rematch[path.name])
    return markers, files


def validate_records(db, bands, markers, sizes):
    by_band = defaultdict(list)
    by_file = defaultdict(list)
    tracked_counts = Counter()
    tracked_bytes = Counter()
    spans = [(address(b["start_va"]), address(b["end_va"]), k) for k, b in bands.items()]
    records = {}
    for key, row in db["functions"].items():
        a = address(key)
        require(a not in records, f"duplicate VA {key}")
        require(a == address(row["va"]), f"{key}: key/VA mismatch")
        size, compiled = row["orig_size"], row["compiled_size"]
        require(type(size) is int and size > 0 and type(compiled) is int and compiled >= 0,
                f"{key}: invalid size")
        band = next((k for lo, hi, k in spans if lo <= a < hi), None)
        require(band and a + size <= address(bands[band]["end_va"]), f"{key}: outside native .text band")
        tracked_counts[band] += 1
        tracked_bytes[band] += size
        require(tracked_counts[band] <= bands[band]["total_funcs"]
                and tracked_bytes[band] <= bands[band]["total_bytes"], f"{band}: tracked coverage exceeds band")
        require(a in markers, f"{key}: missing source annotation in {row['file']}")
        path, override = markers[a]
        require(path == row["file"], f"{key}: source file mismatch, expected {path}")
        if override is not None:
            require(override == size, f"{key}: SIZE override disagrees with orig_size")
        elif sizes is not None:
            require(sizes.get(a) == size, f"{key}: orig_size differs from index without SIZE override")
        exact, fuzzy, diffs = row["exact"], row["fuzzy_pct"], row["byte_diffs"]
        require(type(exact) is bool and type(fuzzy) in (float, int) and 0 <= fuzzy <= 100,
                f"{key}: invalid exact or fuzzy_pct")
        require(diffs is None or (type(diffs) is int and 0 <= diffs <= max(size, compiled)),
                f"{key}: invalid byte_diffs")
        if exact:
            require(is_exact_match(row),
                    f"{key}: exact requires a symbol, consistent status, zero byte_diffs, 100 fuzzy_pct and equal sizes")
            by_band[band].append(a)
            by_file[path].append(a)
        records[a] = row
    extra = markers.keys() - records.keys()
    if extra:
        raise ValueError(f"{va(min(extra))}: source annotation missing from matches.json")
    previous_end = 0
    for a in sorted(records):
        require(a >= previous_end, f"{va(a)}: overlapping tracked byte ranges")
        previous_end = a + records[a]["orig_size"]
    return records, by_band, by_file


def summary(db, records, totals):
    funcs, size = totals
    exact = [r for r in records.values() if r["exact"]]
    matched = sum(r["orig_size"] for r in exact)
    fuzzy = sum(r["orig_size"] * (r["fuzzy_pct"] / 100.0) for r in records.values())
    result = dict(native_engine_total_funcs=funcs, native_engine_total_bytes=size,
                  tracked_funcs=len(records), exact_match_funcs=len(exact), exact_match_bytes=matched,
                  perfect_match_pct_funcs=percent(len(exact), funcs),
                  perfect_match_pct_bytes=percent(matched, size), fuzzy_match_pct_bytes=percent(fuzzy, size))
    for key, expected in result.items():
        actual = db.get(key)
        require(type(actual) is type(expected) and actual == expected,
                f"matches.json {key}: got {actual!r}, recomputed {expected}")
    result.update(exact_match_basis="relocation-masked", fuzzy_weighted_bytes=round(fuzzy, 4),
                  fuzzy_only_funcs=len(records) - len(exact),
                  fuzzy_only_bytes=sum(r["orig_size"] for r in records.values() if not r["exact"]))
    return result


def span_accounting(root, source, sizes, markers, records, stats):
    """Reconcile atlas entry sizes with the extents compared by the landing gate."""
    exact = {a for a, r in records.items() if r["exact"]}
    overrides = {a for a, (_, size) in markers.items() if size is not None}
    path = root / quality.PROOF
    parts = dict.fromkeys(("switch_table_count", "switch_table_bytes", "switch_alignment_bytes",
                           "gap_bytes", "code_extension_bytes", "tail_exclusion_bytes"), UNKNOWN)
    indexed = sizes
    if path.is_file():
        proof = load(path)
        require(proof["sha256"] == load(root / "builds/pc-1.04.json")["sha256"],
                "size boundaries reference a different PE")
        require(proof["functions"].keys() == {va(a) for a in overrides}, "size boundary inventory mismatch")
        lengths = {va(a): records[a]["orig_size"] for a in sorted(overrides)}
        for key, error in quality.boundary_errors(proof["functions"], lengths).items():
            raise ValueError(f"{key}: invalid size boundary: {error}")
        parts = dict.fromkeys(parts, 0)
        # Without a local index, ordinary annotations retain the size supplied by
        # match.load_size_map(). The boundary ledger records the original SIZE exceptions.
        indexed = {a: records[a]["orig_size"] for a in exact - overrides}
        for a in sorted(overrides):
            row = proof["functions"][va(a)]
            size, code, aot = records[a]["orig_size"], row["code"], row["aot"]
            gap, table, tail = (row.get(k, 0) for k in ("gap", "table", "target_bytes"))
            align = (-code) % 4 if table else 0
            require(sizes is None or sizes.get(a) == aot, f"{va(a)}: size boundary disagrees with index")
            if a not in exact or aot is None:
                continue  # Unindexed spans are counted in full, exactly once.
            indexed[a] = aot
            extension = code - gap + tail - aot
            require(extension >= 0, f"{va(a)}: unexplained indexed tail exclusion")
            parts["switch_table_count"] += bool(table)
            parts["switch_table_bytes"] += table
            parts["switch_alignment_bytes"] += align
            parts["gap_bytes"] += gap
            parts["code_extension_bytes"] += extension
            parts["tail_exclusion_bytes"] += tail

        # An export can confirm individual extents, but only the AOT index
        # has the exact inventory used to generate the boundary fingerprint.
        probe = quality.digest((root / quality.REMOTE).read_text(encoding="utf-8"))
        snapshot = quality.digest(path.read_text(encoding="utf-8-sig"))
        pinned = (probe, snapshot) == quality.REVALIDATED_SNAPSHOT
        require(pinned or proof.get("probe") == probe, "stale size boundary probe or snapshot")
        if source == "AOT":
            index = {quality.address(a): size for a, size in sizes.items()}
            require(proof.get("index") == quality.digest(json.dumps(index, sort_keys=True)),
                    "stale size boundary index fingerprint")
        elif sizes is None:
            require(pinned, "unverified size boundary snapshot without an independent index")

    audit = dict(index=source, size_overrides=len(exact & overrides), **parts)
    stats.update(matched_span_bytes=stats["exact_match_bytes"], matched_span_pct_bytes=stats["perfect_match_pct_bytes"],
                 indexed_code_bytes=UNKNOWN, indexed_code_pct_bytes=UNKNOWN)
    if indexed is None:
        audit.update(indexed_match_funcs=UNKNOWN, indexed_match_bytes=UNKNOWN, byte_delta=UNKNOWN,
                     unindexed_funcs=UNKNOWN, unindexed_vas=UNKNOWN, unindexed_files=UNKNOWN, unindexed_bytes=UNKNOWN)
    else:
        missing = sorted(exact - indexed.keys())
        size = sum(indexed[a] for a in exact & indexed.keys())
        stats.update(indexed_code_bytes=size, indexed_code_pct_bytes=percent(size, stats["native_engine_total_bytes"]))
        audit.update(indexed_match_funcs=len(exact) - len(missing), indexed_match_bytes=size,
                     byte_delta=stats["matched_span_bytes"] - size, unindexed_funcs=len(missing),
                     unindexed_vas=[va(a) for a in missing], unindexed_files=sorted({records[a]["file"] for a in missing}),
                     unindexed_bytes=sum(records[a]["orig_size"] for a in missing))
    return audit


def reconcile_spans(s, audit):
    total = s["native_engine_total_bytes"]
    span = s["matched_span_bytes"]
    require(span == s["exact_match_bytes"] and s["matched_span_pct_bytes"] == s["perfect_match_pct_bytes"]
            == percent(span, total), "matched-span coverage totals disagree")
    indexed = s["indexed_code_bytes"]
    require(indexed == audit["indexed_match_bytes"], "indexed code totals disagree")
    if indexed == UNKNOWN:
        require(audit["index"] is None and s["indexed_code_pct_bytes"] == UNKNOWN
                and audit["byte_delta"] == UNKNOWN, "unexpected indexed code coverage")
        return
    require(type(indexed) is int and 0 <= indexed <= total and s["indexed_code_pct_bytes"] == percent(indexed, total)
            and audit["unindexed_vas"] == sorted(set(audit["unindexed_vas"]))
            and audit["unindexed_funcs"] == len(audit["unindexed_vas"]) <= audit["size_overrides"]
            and audit["indexed_match_funcs"] + audit["unindexed_funcs"] == s["exact_match_funcs"]
            and 0 <= audit["unindexed_bytes"] <= span and span - indexed == audit["byte_delta"],
            "indexed code coverage totals disagree")
    additions = ("switch_table_bytes", "switch_alignment_bytes", "gap_bytes", "code_extension_bytes")
    components = (*additions, "tail_exclusion_bytes", "switch_table_count")
    if all(audit[k] == UNKNOWN for k in components):
        return
    require(all(type(audit[k]) is int and audit[k] >= 0 for k in components)
            and audit["switch_alignment_bytes"] <= 3 * audit["switch_table_count"]
            and audit["switch_table_count"] <= audit["size_overrides"]
            and sum(audit[k] for k in additions) - audit["tail_exclusion_bytes"] + audit["unindexed_bytes"]
            == audit["byte_delta"], "matched-span reconciliation totals disagree")


def relocation_digest(root, files, pe_sha256):
    if hasattr(verify_relocs, "input_digest"):
        return verify_relocs.input_digest(root, files, pe_sha256)
    # Keep the fallback consistent with the verifier's normalized digest.
    paths = {root / name for name in files}
    for directory in {p.parent for p in paths}:
        for pattern in ("*.h", "*.hpp"):
            paths.update(directory.glob(pattern))
    for directory in ("decomp/include", "types/include"):
        paths.update(p for p in (root / directory).rglob("*") if p.is_file())
    paths.update((root / "symbols").glob("*.jsonl"))
    paths.update(root / name for name in ("progress/matches.json", "builds/compiler-flags.json")
                 if (root / name).is_file())
    digest = hashlib.sha256(pe_sha256.lower().encode("ascii") + b"\0")
    for name, path in sorted((p.relative_to(root).as_posix(), p) for p in paths):
        digest.update(name.encode() + b"\0" + hashlib.sha256(path.read_bytes().replace(b"\r\n", b"\n")).digest())
    return digest.hexdigest()


def snapshot_inputs(root, files, records, commit, *, relocation=True):
    """Bind a source revision to normalized TU hashes and the verifier's own input digest."""
    def digest(path):
        return hashlib.sha256(path.read_bytes().replace(b"\r\n", b"\n")).digest()

    shared = [root / p for p in ("builds/tu-atlas.jsonl", "builds/compiler-flags.json",
                                 "symbols/functions.jsonl", "symbols/globals.jsonl", "symbols/vtables.jsonl")]
    for directory in ("decomp/include", "types/include", "decomp/src"):
        shared.extend(p for p in (root / directory).rglob("*") if p.is_file() and p.suffix != ".cpp")
    context = hashlib.sha256(commit.encode())
    for p in sorted(shared, key=lambda p: p.as_posix()):
        if p.is_file():
            context.update(p.relative_to(root).as_posix().encode() + b"\0" + digest(p))
    tus = {path: hashlib.sha256(digest(root / path)) for path in files}
    for a, row in sorted(records.items()):
        tus[row["file"]].update(json.dumps(row, sort_keys=True).encode())
    inputs = dict(snapshot_commit=commit, pe_sha256=load(root / "builds/pc-1.04.json")["sha256"],
                  context_sha256=context.hexdigest(), tu_sha256={p: h.hexdigest() for p, h in tus.items()})
    if relocation:
        inputs["input_digest"] = relocation_digest(root, files, inputs["pe_sha256"])
    return inputs


def compatible_verifier(data):
    return type(data.get("verifier_version")) is int and data["verifier_version"] == VERIFIER_VERSION >= 4


def valid_sha256(value):
    return isinstance(value, str) and re.fullmatch("[0-9a-f]{64}", value) is not None


def audit_identity(data):
    return compatible_verifier(data) and all(valid_sha256(data.get(key)) for key in ("input_digest", "audit_sha256"))


def same_capture(reloc, ci):
    commit = reloc.get("snapshot_commit")
    return (isinstance(commit, str) and re.fullmatch("[0-9a-f]{40}", commit) is not None
            and commit == ci.get("snapshot_commit")
            and all(valid_sha256(reloc.get(k)) and reloc[k] == ci.get(k) for k in CAPTURE_HASHES))


def check_current_inputs(root, files, records, reloc, ci):
    """Close the gap between the initial input hashes and publishing the accepted snapshots."""
    snapshot = reloc or ci
    if not snapshot:
        return
    current = {p.relative_to(root).as_posix() for p in (root / "decomp/src").rglob("*.cpp")}
    require(current == files.keys(), "TU inputs changed during dashboard generation")
    inputs = snapshot_inputs(root, current, records, snapshot["snapshot_commit"], relocation=bool(reloc))
    require(all(snapshot[k] == v for k, v in inputs.items())
            and (not ci or ci_diag.inputs(root)[2] == ci["input_sha256"]),
            "inputs changed during dashboard generation")


def coverage(items):
    result = {k: dict(funcs=0, bytes=0) for k in (*STATES, UNKNOWN)}
    for state, size in items:
        result[state]["funcs"] += 1
        result[state]["bytes"] += size
    return result


def field_counts(row, vtables):
    return [row[i + 1] + row[i + 4] + sum(vtables[key][i] for key in row[7]) for i in range(3)]


def verdict(counts):
    return "failed" if counts[2] else "unproven" if counts[1] else "verified"


def reloc_totals(functions, vtables):
    """Count shared slots once per rollup but apply them to every dependent function."""
    code, extra = Counter(), Counter()
    all_results, code_results = [], []
    referenced = set()
    empty = 0
    for a, row in functions.items():
        require(va(address(a)) == a and len(row) == len(RELOC_COLUMNS)
                and all(type(n) is int and n >= 0 for n in row[:7]) and row[0] > 0
                and 4 * sum(row[1:4]) <= row[0] and (any(row[1:4]) or not any(row[4:]))
                and isinstance(row[7], list) and row[7] == sorted(set(row[7]))
                and set(row[7]) <= vtables.keys(), f"invalid relocation row {a}")
        code.update(dict(zip(STATES, row[1:4])))
        extra.update(dict(zip(STATES, row[4:7])))
        referenced.update(row[7])
        counts = field_counts(row, vtables)
        empty += not any(counts)
        code_results.append((verdict(row[1:4]), row[0]))
        all_results.append((verdict(counts), row[0]))
    for key in referenced:
        extra.update(dict(zip(STATES, vtables[key])))
    return dict(masked_exact_functions=len(functions), masked_exact_bytes=sum(r[0] for r in functions.values()),
                no_relocations=empty,
                code_fields={k: code[k] for k in STATES}, extra_fields={k: extra[k] for k in STATES},
                fields={k: code[k] + extra[k] for k in STATES},
                coverage=coverage(all_results), code_coverage=coverage(code_results))


def validate_site(site, record):
    """Recompute the derived fields of an observation before using its verdict."""
    key = site["function"]
    location, start, owner = address(site["va"]), address(key), address(site["owner_va"])
    require(site["symbol"] and site["owner"] and type(site["addend"]) is int
            and -(1 << 31) <= site["addend"] < 1 << 31
            and site["relocation"] in (verify_relocs.DIR32, verify_relocs.REL32,
                                       verify_relocs.DIR32NB, verify_relocs.SECREL)
            and isinstance(site["binding_error"], str) and isinstance(site["evidence"], str)
            and all(isinstance(site[k], list) and all(isinstance(x, str) and x for x in site[k])
                    for k in ("review", "target_errors")), f"{key}: malformed relocation evidence")
    check = verify_relocs.Site(site["file"], start, location, site["symbol"], site["relocation"],
                               site["addend"], address(site["target"]), site["section"],
                               evidence=site["evidence"], target_errors=site["target_errors"],
                               binding_error=site["binding_error"])
    require(site["base"] == va(check.base) and site["target_status"] == check.target_status
            and site["status"] == check.status and site["errors"] == check.errors,
            f"{key}: inconsistent relocation evidence at {site['va']}")
    binding = site["binding_error"]
    require(not any(e.startswith("contradictory binding") for e in site["target_errors"])
            and (not binding or re.fullmatch(r"contradictory binding 0x[0-9A-F]{8}(, 0x[0-9A-F]{8})+", binding)
                 and site["base"] in binding and site["kind"] not in LITERALS),
            f"{key}: invalid binding evidence")
    if site["kind"] in LITERALS:
        require(site["section"] == ".rdata" or "expected .rdata literal" in site["target_errors"],
                f"{key}: invalid literal section")
    if site["source"] == ".text":
        require(site["owner_file"] == record["file"] and owner == start
                and site["owner"] == record.get("symbol", site["owner"])
                and start <= location <= start + record["orig_size"] - 4,
                f"{key}: invalid code relocation owner or extent")
    elif site["source"] == "vtable":
        require(location >= owner and (location - owner) % 4 == 0,
                f"{key}: invalid vtable slot offset")


def scoped(scope, name):
    return f"{scope}::{name}" if scope else name


def slot_owner(site):
    # The verifier walks an ordinary table per caller and a vtable once.
    # Archived v3 slots lack the COFF section, offset and linkage.
    caller = None if site["source"] == "vtable" else site["function"]
    return (site["owner_file"], site.get("owner_section"), site.get("owner_offset"),
            site.get("owner_scope"), site["owner"], site["owner_va"], caller)


def validate_literal(site, provider):
    """Replay the verifier's literal bounds using a validated provider inventory."""
    kind, addend, path = site["kind"], site["addend"], provider["file"]
    width = verify_relocs.LITERAL_WIDTH.get(kind, 0)
    unit = 0
    if kind == "string":
        layout = verify_relocs.string_extent(site["symbol"])
        if layout is None:
            require(not site["evidence"] and f"unknown string literal extent in {path}" in site["review"],
                    "unreported unknown string literal extent")
            return
        width, unit = layout
        require((addend < width and addend % unit == 0)
                or f"invalid string literal addend in {path}" in site["target_errors"],
                "unreported invalid string literal addend")

    # A failed comparison takes precedence over the provider's width checks.
    if provider["error"] or not width:
        return
    base = address(provider["base"])
    offsets = [address(slot) - base for slot in provider["slots"]]
    require(provider["size"] >= width, f"unreported truncated {kind} literal")
    require(all(offset >= width for offset in offsets), f"unreported relocated {kind} literal")
    if unit:
        payload = bytes.fromhex(provider["payload"]["obj"])
        require(not any(payload[width - unit:width]), "unreported missing string literal terminator")
    elif addend:
        # A shifted read can fail even when the shared provider passed at its base.
        detail = f"{kind} literal at addend {addend} in {path}"
        if addend + width > provider["size"]:
            require(f"truncated {detail}" in site["target_errors"], f"unreported truncated {detail}")
        elif any(offset < addend + width and offset + 4 > addend for offset in offsets):
            require(f"relocated {detail}" in site["target_errors"], f"unreported relocated {detail}")


def validate_providers(sites, tus, *, historical=False):
    """Join every v4 slot to its serialized COFF definition and verify binding scope."""
    legacy_targets = historical and not any("local_target" in s for s in sites)

    def slot_target(slot):
        scope = slot["binding_scope"]
        # Labels and literal pools bypass named bindings. Switch labels are
        # local, while an external pool can be shared by different objects.
        if scope is None and (slot["kind"] in ("switch_base", "switch_entry", "constant", "table")
                              or any(p["scope"] for p in slot["providers"])):
            scope = slot["owner_file"]
        identity = None
        if "local_target" in slot:
            local = slot["local_target"]
            require(isinstance(local, dict) and local.keys() == {"scope", "section", "offset", "type", "storage"}
                    and local["scope"] == slot["owner_file"]
                    and (scope == local["scope"] or scope is None and not slot["providers"])
                    and all(type(local[k]) is int for k in ("section", "offset", "type", "storage"))
                    and 0 < local["section"] <= 0x7FFF and 0 <= local["offset"] <= verify_relocs.MASK
                    and 0 <= local["type"] <= 0xFFFF and local["storage"] in (3, 6),
                    "invalid local target identity")
            require(all(p[k] == local[k] for p in slot["providers"] for k in ("scope", "section", "offset")),
                    "local target disagrees with COFF provider")
            scope = local["scope"]
            identity = local["section"], local["offset"], local["type"], local["storage"]
        return (scope, slot["symbol"], slot["addend"], slot["kind"]), identity

    bindings, owners, slots = defaultdict(list), {}, defaultdict(list)
    table_sets, outgoing = {}, defaultdict(list)
    definitions, fields, physical, image = {}, {}, Counter(), {}
    for s in sites:
        scope, name = s["binding_scope"], s["symbol"]
        require(s["owner_file"] in tus and s["owner_scope"] in ("", s["owner_file"])
                and type(s["owner_section"]) is int and s["owner_section"] > 0
                and type(s["owner_offset"]) is int and s["owner_offset"] >= 0, "invalid owner identity")
        require(s["source"] != ".text" or "local_target" not in s, "local target identity on code site")
        if s["kind"] == "switch_entry" and "unresolved provider label" in s["review"]:
            require(not s["evidence"], "unresolved provider label cannot establish a target")
        if s["kind"] not in LITERALS | {"switch_base", "switch_entry"}:
            require(scope in ("", s["owner_file"]), "invalid binding scope")
            bindings[scope, name].append(s)
        else:
            require(scope is None and not s["binding_error"], "invalid local binding")
        providers = s["providers"]
        require(isinstance(providers, list) and (not providers or s["kind"] in LITERALS | {"global", "vtable"}),
                "invalid provider inventory")
        if not providers and s["target_status"] == "verified":
            require(s["kind"] != "vtable", "verified vtable lacks provider")
            require(s["kind"] not in LITERALS, "verified literal lacks provider")
        seen = set()
        for p in providers:
            caller = None if s["kind"] == "vtable" else s["function"]
            key = (p["file"], p["section"], p["offset"], p["scope"], p["symbol"], p["base"], caller)
            require(p["file"] in tus and p["symbol"] == name and p["base"] == s["base"]
                    and type(p["section"]) is int and p["section"] > 0
                    and type(p["offset"]) is int and p["offset"] >= 0
                    and p["scope"] in ("", p["file"]) and isinstance(p["error"], str)
                    and (p["scope"] == scope if scope is not None else
                         not p["scope"] or p["file"] == s["owner_file"] == p["scope"])
                    and (not scope or p["file"] == scope)
                    and key not in seen and owners.setdefault(key, p) == p,
                    "inconsistent provider identity")
            seen.add(key)
            outgoing[id(s)].append(key)
            require(type(p["size"]) is int and 0 <= s["addend"] < p["size"],
                    "invalid provider extent or addend")
            require(not p["error"] or p["error"] in s["target_errors"], "unreported provider failure")
        if s["source"] != ".text":
            slots[slot_owner(s)].append(s)
            offset = s["owner_offset"] + address(s["va"]) - address(s["owner_va"])
            field = s["owner_file"], s["owner_section"], offset
            encoding = s["relocation"], slot_target(s)
            require(fields.setdefault(field, encoding) == encoding, "inconsistent shared COFF field")
            physical[field] += 1
            if s["source"] == "vtable" and s["target_status"] != "failed":
                require(s["relocation"] == verify_relocs.DIR32 and s["section"] == ".text"
                        and s["kind"] == "function_pointer" and not s["addend"],
                        "vtable slot requires an absolute code pointer")
        if s["kind"] in ("vtable", "global"):
            group = scope, name, s["base"], s["addend"], s["kind"]
            inventory = {k[:3] for k in seen}
            require(table_sets.setdefault(group, inventory) == inventory, "inconsistent set of COFF providers")
            # Failed references can stop before a walk, e.g. an out-of-range
            # addend. Every successful walk must cover the same definitions.
            if s["target_status"] != "failed":
                group = scope, name, s["kind"], s["section"]
                require(table_sets.setdefault(group, inventory) == inventory, "inconsistent set of COFF providers")
    for key, uses in bindings.items():
        bases = sorted({s["base"] for s in uses})
        expected = "contradictory binding " + ", ".join(bases) if len(bases) > 1 else ""
        require(all(s["binding_error"] == expected for s in uses), f"{key}: inconsistent scoped binding")
    # A group of mutually referring tables cannot establish its own reachability.
    reached = set()
    pending = [s for s in sites if s["source"] == ".text"]
    while pending:
        for key in outgoing[id(pending.pop())]:
            if key not in reached:
                reached.add(key)
                pending.extend(slots[key])
    require(slots.keys() <= reached, "unreachable provider slots")
    layouts, targets = {}, {}
    for key, p in owners.items():
        entries = sorted(slots[key], key=lambda s: address(s["va"]))
        size = p["size"]
        start = address(p["base"])
        obj, pe = (bytes.fromhex(p["payload"][k]) for k in ("obj", "pe"))
        require(type(size) is int and size > 0 and p["status"] in STATES
                and len(obj) == len(pe) == size
                and p["slots"] == [s["va"] for s in entries]
                and all(start <= address(s["va"]) <= start + size - 4 for s in entries),
                "provider extent or slot inventory mismatch")
        layouts[key] = tuple((address(s["va"]) - start, s["relocation"]) for s in entries)
        targets[key] = tuple(map(slot_target, entries))
        definition = (size, obj, layouts[key])
        require(definitions.setdefault(key[:3], definition) == definition,
                "inconsistent shared COFF provider contents")
        previous = image.get(start, b"")
        require(pe.startswith(previous) or previous.startswith(pe), "inconsistent provider image bytes")
        if len(pe) > len(previous):
            image[start] = pe
        cursor = 0
        for entry in entries:
            offset = address(entry["va"]) - start
            require(offset >= cursor and (p["error"] or obj[cursor:offset] == pe[cursor:offset]),
                    "overlapping provider slots or unreported payload mismatch")
            cursor = offset + 4
            require(int.from_bytes(obj[offset:cursor], "little", signed=True) == entry["addend"],
                    "provider addend disagrees with object bytes")
            if entry["relocation"] in (verify_relocs.DIR32, verify_relocs.REL32):
                displacement = start + cursor if entry["relocation"] == verify_relocs.REL32 else 0
                target = (int.from_bytes(pe[offset:cursor], "little") + displacement) & verify_relocs.MASK
                require(va(target) == entry["target"], "provider target disagrees with image bytes")
        require(p["error"] or obj[cursor:] == pe[cursor:], "unreported provider payload mismatch")
        if key[-1] is None and not p["error"]:
            require(size % 4 == 0 and p["slots"] == [va(start + i) for i in range(0, size, 4)],
                    "incomplete vtable provider")
        expected = "failed" if p["error"] else verify_relocs.worst(
            state for s in entries for state in (s["status"], *(item["status"] for item in s["providers"])))
        require(p["status"] == expected, "provider verdict disagrees with slots")
    for s in sites:
        providers = s["providers"]
        if len(providers) > 1:
            # Match Audit.check_providers in priority order. A scoped spelling
            # alone cannot establish equality of two local COFF symbols.
            keys = outgoing[id(s)]
            reason = ""
            if len({p["size"] for p in providers}) > 1:
                reason = "competing provider extents differ"
            elif len({layouts[k] for k in keys}) > 1:
                reason = "competing provider relocation layouts differ"
            elif not legacy_targets:
                for column in zip(*(targets[k] for k in keys)):
                    names, identities = zip(*column)
                    if len(set(names)) == 1:
                        scope, _, _, _ = names[0]
                        require(not scope or None not in identities,
                                f"{s['va']}: missing competing local target identity")
                if len({targets[k] for k in keys}) > 1:
                    reason = "competing provider relocation targets or addends differ"
            if reason:
                require(not s["evidence"] and reason in s["review"],
                        f"{s['va']}: expected cleared evidence and review '{reason}'")
        require(s["payload"] == (providers[0]["payload"] if len(providers) == 1 else {}),
                "site payload disagrees with provider inventory")
        if s["kind"] in LITERALS:
            for p in providers:
                validate_literal(s, p)
    # A COFF field checked for several callers is distinct from several
    # providers checked against one PE address. Preserve both multiplicities.
    by_pe = Counter(s["va"] for s in sites)
    code = sum(s["source"] == ".text" for s in sites)
    histogram = Counter(physical.values())
    if code:
        histogram[1] += code
    return dict(physical_field_count=code + len(physical), pe_field_count=len(by_pe),
                physical_repeats=[[*key, n] for key, n in sorted(physical.items()) if n > 1],
                pe_repeats=[[key, n] for key, n in sorted(by_pe.items()) if n > 1],
                physical_multiplicity=sorted([n, count] for n, count in histogram.items()),
                pe_multiplicity=sorted([n, count] for n, count in Counter(by_pe.values()).items()))


def compact_reloc(raw, inputs, records, *, historical=False):
    """Only archive comparisons may read v3 or v4 verdicts predating slot target checks."""
    archived = historical and type(raw.get("verifier_version")) is int and raw["verifier_version"] == 3
    require(archived or compatible_verifier(raw), "missing or incompatible relocation verifier_version")
    if archived:
        v4_fields = {"owner_scope", "owner_section", "owner_offset", "binding_scope", "providers", "local_target"}
        require(all(v4_fields.isdisjoint(s) for s in raw["sites"]), "v3 label on v4 relocation sites")
    require(raw.get("input_digest") == inputs["input_digest"], "missing or stale relocation input_digest")
    inventory = raw.get("functions")
    require(isinstance(inventory, dict) and inventory.keys() == {va(a) for a in records},
            "incomplete relocation function inventory")
    summary = raw["summary"]
    tus = {p: {} for p in sorted(inputs["tu_sha256"])}
    require(all(type(summary.get(k)) is int for k in ("units", "functions", "sites"))
            and isinstance(raw["sites"], list) and summary["sha256"] == inputs["pe_sha256"]
            and summary["units"] == len(tus)
            and summary["functions"] == len(records) and summary["sites"] == len(raw["sites"]),
            "incomplete relocation audit or wrong PE")
    functions, vtables = {}, {}
    for a, record in sorted(records.items()):
        key = va(a)
        item = inventory[key]
        require(is_exact_match(record), f"capture requires masked-exact annotations at {key}")
        require(isinstance(item, dict) and item.get("file") == record["file"] and record["file"] in tus
                and all(type(item.get(k)) is int and item[k] >= 0 for k in ("code_sites", *STATES))
                and item.get("status") in STATES and isinstance(item.get("vtable_deps"), list),
                f"{key}: incomplete or mismatched relocation function record")
        deps = sorted(item["vtable_deps"])
        require(len(deps) == len(set(deps)) and all(va(address(d)) == d for d in deps),
                f"{key}: invalid vtable dependencies")
        for dep in deps:
            vtables.setdefault(dep, [0, 0, 0])
        functions[key] = tus[record["file"]][key] = [record["orig_size"]] + [0] * 6 + [deps]
    literals, contradictions, code_contradictions = [], set(), set()
    groups = defaultdict(Counter)
    seen_sites = set()
    physical, occupied = {}, set()
    references = defaultdict(set)
    required_tables = defaultdict(set)
    providers = defaultdict(list)
    for site in raw["sites"]:
        key = site["function"]
        require(key in functions and site["file"] == inventory[key]["file"]
                and site["source"] in (".text", "table", "vtable"), f"{key}: invalid relocation site")
        function = functions[key]
        code = site["source"] == ".text"
        index = STATES.index(site["status"])
        group = groups[site["kind"] if code else site["source"] + "_slot"]
        group[site["status"]] += 1
        group["review"] += bool(site["review"])
        symbol = scoped(site.get("binding_scope"), site["symbol"])
        if site["kind"] == "vtable":
            require(site.get("base") in function[7], f"{key}: missing vtable dependency")
            if site["source"] != "vtable":
                references[key].add((symbol, site["base"]))
        location = va(address(site["va"]))
        if site["source"] == "vtable":
            require(site.get("owner_file") in tus, f"{key}: missing or unknown vtable owner_file")
            dep = site.get("owner_va")
            require(dep in function[7], f"{key}: undeclared vtable dependency")
            vtables[dep][index] += 1
            owner = scoped(site.get("owner_scope"), site["owner"])
            providers[owner, dep].append(site)
            required_tables[key].add((owner, dep))
        else:
            function[(1 if code else 4) + index] += 1
        identity = (site["source"], key if code else slot_owner(site), location)
        require(identity not in seen_sites, f"{key}: duplicate relocation site at {location}")
        seen_sites.add(identity)
        validate_site(site, records[address(key)])
        if code:
            pos = address(location)
            require(occupied.isdisjoint(range(pos, pos + 4)), f"{key}: overlapping relocation fields")
            occupied.update(range(pos, pos + 4))
        require(physical.setdefault((location, site["relocation"]), site["target"]) == site["target"],
                f"{key}: contradictory physical target at {location}")
        if site["status"] != "failed":
            continue
        if site["kind"] in LITERALS:
            # Keep the identity of every mismatch, never the PE or object payload.
            literals.append({k: site[k] for k in ("file", "function", "va", "kind", "symbol", "target")})
        if site["binding_error"]:
            contradictions.add(symbol)
            if code:
                code_contradictions.add(symbol)
    differences, callers = {}, defaultdict(list)
    for key, row in functions.items():
        item = inventory[key]
        # The verifier follows a named COFF table at a PE address. The
        # conservative address rollup includes other names at that address.
        local = verdict([x + y for x, y in zip(row[1:4], row[4:7])])
        full = verdict(field_counts(row, vtables))
        named = local
        pending, seen = list(references[key]), set()
        while pending:
            table = pending.pop()
            if table in seen:
                continue
            seen.add(table)
            for slot in providers.get(table, ()):
                named = max(named, slot["status"], key=STATES.index)
                if slot["kind"] == "vtable":
                    pending.append((scoped(slot.get("binding_scope"), slot["symbol"]), slot["base"]))
        # A slot records the first caller that caused that provider to be
        # checked. A different caller at the same PE base cannot vouch for it.
        require(required_tables[key] <= seen, f"{key}: unreachable vtable provider")
        for table in seen:
            callers[table].append(key)
        require(item["code_sites"] == sum(row[1:4]) and [item[k] for k in STATES] == row[1:4]
                and (item["code_sites"] or not any(row[4:]))
                and {base for _, base in seen} == set(row[7]) and item["status"] == named,
                f"{key}: relocation function totals disagree")
        if item["status"] != full:
            differences[key] = item["status"]
    totals = reloc_totals(functions, vtables)
    if not archived:
        totals.update(validate_providers(raw["sites"], tus, historical=historical))
    require(groups.keys() == summary["counts"].keys()
            and all(type(summary["counts"][group].get(k, 0)) is int
                    and summary["counts"][group].get(k, 0) == counts[k]
                    for group, counts in groups.items() for k in (*STATES, "review"))
            and sum(totals["fields"].values()) == summary["sites"],
            "relocation audit field totals disagree")
    named_totals = coverage((item["status"], functions[key][0]) for key, item in inventory.items())
    named_tables = defaultdict(dict)
    for (name, base), users in sorted(callers.items()):
        slots = Counter(s["status"] for s in providers[name, base])
        named_tables[base][name] = dict(callers=users, counts=[slots[state] for state in STATES])
    return dict(inputs, **totals, verifier_version=raw["verifier_version"], tu_count=len(tus),
                named_tables=named_tables,
                verifier_coverage=named_totals,
                verifier_differences=differences,
                annotated_functions=len(records), vtables=vtables,
                field_count=summary["sites"], contradictory_symbols=len(contradictions),
                contradictory_code_symbols=len(code_contradictions),
                literal_failure_count=len(literals),
                literal_failures=sorted(literals, key=lambda r: (r["function"], r["va"])),
                function_columns=RELOC_COLUMNS,
                tus={p: dict(reloc_totals(rows, vtables), functions=rows) for p, rows in tus.items()})


def compact_link(raw):
    """Replay the probe before trusting any of the report's derived LINK counts."""
    require(raw.get("link_flags") == ci_diag.LINK_FLAGS, "missing or changed CI link_flags")
    require("link" in raw, "missing CI link result")
    link = raw["link"]
    if link is None:
        return dict(link_status=UNKNOWN, link_unresolved_total=UNKNOWN, link_lnk2005_count=UNKNOWN)
    ci_diag.validate_run(link, "LINK")
    require(link["exit"] >= 0, "invalid CI link exit status")
    replay = dict(link)
    findings = ci_diag.check_link(replay, raw["duplicates"], raw["unresolved"], raw["units"])
    # A recorded COFF/LINK difference can be genuine. A malformed or inconsistent
    # fatal total, exit status or diagnostic is never evidence for a baseline.
    differences = ("COFF/link disagreement on unresolved ", "LINK missing unresolved pairs ",
                   "LINK unexpected unresolved pairs ")
    for finding in findings:
        require(finding.startswith(differences) and finding in raw["failures"], f"invalid CI link: {finding}")
    require([f for f in raw["failures"] if f.startswith(differences)] == findings,
            "CI link disagreements do not match the log")
    check_totals(link, {k: replay[k] for k in ("codes", "unresolved_pairs")}, "CI link")
    # check_link requires one well-formed fatal total for the distinct unresolved names.
    total = next((int(m["message"].split()[0]) for m in ci_diag.diagnostics(link["log"])
                  if m["code"] == "LNK1120"), 0)
    return dict(link_status="failed" if link["exit"] else "passed", link_unresolved_total=total,
                link_lnk2005_count=link["codes"].get("LNK2005", 0))


def validate_link_counts(ci, counts):
    """Apply the same consistency checks before capture and on compact readback."""
    status, total = ci["link_status"], ci["link_unresolved_total"]
    findings = ci.get("gate_findings")
    require(isinstance(findings, list) and all(isinstance(f, str) and f.strip() and f.splitlines() == [f]
                                               for f in findings), "invalid CI gate_findings")
    differences = [f for f in findings if f.startswith("COFF/link disagreement on unresolved")]
    require(not differences or (status == "failed" and len(differences) == 1),
            "invalid CI gate_findings for unresolved disagreement")
    if not counts["tus_compiled"]:
        require(status == total == ci["link_lnk2005_count"] == UNKNOWN
                and not (counts["lnk2005_count"] or counts["unresolved_total"]), "CI link without objects")
        return
    require(status in ("passed", "failed"), "missing or invalid CI link status")
    require(type(ci["link_lnk2005_count"]) is int and ci["link_lnk2005_count"] == counts["lnk2005_count"],
            "LNK2005 count mismatch")
    require(type(total) is int and total >= 0, "invalid LNK1120 unresolved total")
    if status == "passed":
        require(not (total or counts["lnk2005_count"] or counts["unresolved_total"]),
                "link passed with unresolved items")
    else:
        require(counts["lnk2005_count"] or total, "failed link without diagnostic evidence")
    # check_link lists the symmetric difference once, including names only LINK saw.
    expected = counts["unresolved_total"]
    if differences:
        match = re.fullmatch(r"COFF/link disagreement on unresolved \(([0-9]+)\): (\S+(?:, \S+)*)",
                             differences[0])
        require(match, "invalid CI gate_findings disagreement")
        names = match[2].split(", ")
        require(str(len(names)) == match[1] and len(set(names)) == len(names),
                "invalid CI gate_findings disagreement names")
        coff = {name for bucket in ci["unresolved"].values() for name in bucket}
        expected = len(coff.symmetric_difference(names))
    require(total == expected, "unexplained CI unresolved count mismatch")


def ci_rollup(ci):
    """Count distinct names globally. Each referring TU gets its own incidence count."""
    headers, tus = ci.get("headers"), ci.get("tus")
    require(isinstance(headers, dict) and isinstance(tus, dict), "invalid CI unit inventory")
    units = [*headers.values(), *tus.values()]
    require(all(isinstance(u, dict) and type(u.get("compiled")) is bool
                and type(u.get("warning_count")) is int and u["warning_count"] >= 0 for u in units),
            "invalid CI observation")
    paths = sorted(tus)
    compiled = {path for path, unit in tus.items() if unit["compiled"]}
    refs, collisions = Counter(), Counter()
    seen = set()
    unresolved = ci["unresolved"]
    require(unresolved.keys() == BUCKETS.keys(), "unexpected unresolved categories")
    for names in unresolved.values():
        for name, indices in names.items():
            require(name not in seen and isinstance(indices, list) and indices
                    and all(type(i) is int and 0 <= i < len(paths) and paths[i] in compiled for i in indices)
                    and indices == sorted(set(indices)),
                    f"invalid unresolved reference {name}")
            seen.add(name)
            refs.update(paths[i] for i in indices)
    kinds = Counter()
    require(isinstance(ci.get("collisions"), dict), "invalid CI collisions")
    for name, item in ci["collisions"].items():
        require(isinstance(name, str) and name.strip() and isinstance(item, dict)
                and item.get("kind") in ("strong", "comdat_mismatch"), f"invalid collision {name}")
        members = item.get("files")
        require(isinstance(members, list) and len(members) >= 2
                and all(isinstance(p, str) and p in compiled for p in members)
                and len(set(members)) == len(members), f"invalid collision {name}")
        kinds[item["kind"]] += 1
        collisions.update(members)
    details = {}
    for path, unit in tus.items():
        ready = ("compile_failed" if not unit["compiled"] else "collision" if collisions[path]
                 else "unresolved" if refs[path] else "no_local_blockers")
        details[path] = dict(lnk2005_count=collisions[path], unresolved_total=refs[path], readiness=ready)
    hc = sum(u["compiled"] for u in headers.values())
    tc = len(compiled)
    counts = dict(headers_compiled=hc, headers_failed=len(headers) - hc, tus_compiled=tc, tus_failed=len(paths) - tc,
                  warning_count=sum(u["warning_count"] for u in units),
                  lnk2005_count=len(ci["collisions"]), strong_duplicates=kinds["strong"],
                  comdat_mismatches=kinds["comdat_mismatch"], unresolved_total=len(seen),
                  unresolved_references=sum(refs.values()),
                  unresolved_by_category={k: len(unresolved[k]) for k in BUCKETS})
    validate_link_counts(ci, counts)
    return counts, details


def validate_ci_code_owner(site, record, objects, origins, callers):
    """Check a code field independently of CI's coverage of its relocation target."""
    caller, path, name = site["function"], site["owner_file"], site["owner"]
    number, offset, scope = site["owner_section"], site["owner_offset"], site["owner_scope"]
    entry = path, number, offset
    identity = entry, name, scope
    error = (f"{caller}: {name} code owner missing or inconsistent in CI COFF inventory "
             f"({path}, section {number}, offset {offset})")
    delta = address(site["va"]) - address(caller)
    require(path in objects and record and path == site["file"] == record["file"]
            and name == record.get("symbol", name) and address(site["owner_va"]) == address(caller)
            and type(number) is int and number > 0 and type(offset) is int and offset >= 0
            and scope in ("", path) and delta >= 0, error)
    # A raw audit alone has field positions. Paired capture also has the
    # complete annotated span from the same ledger bytes hashed by CI.
    size = record.get("orig_size", delta + 4)
    require(delta + 4 <= size and origins.setdefault(caller, identity) == identity
            and callers.setdefault(entry, caller) == caller, error)
    if objects[path] is None:
        # A failed compile supplies no independent evidence about this TU.
        return

    sections, by_section = objects[path]
    require(number <= len(sections), error)
    section = sections[number - 1]
    require(type(section["index"]) is int and section["index"] == number
            and section["name"].partition("$")[0] == ".text" and type(section["size"]) is int, error)
    functions = by_section.get(number, ())
    binding = "static" if scope else "external"
    require(any(d["name"] == name and d["binding"] == binding and type(d["section"]) is int
                and type(d["value"]) is int and d["value"] == offset for d in functions), error)
    # As in Coff.function_end, aliases at this entry and non-function
    # labels do not end the body. CI cannot prove the contents of padding.
    limit = section["size"]
    end = min((d["value"] for d in functions if offset < d["value"] < limit), default=limit)
    require(offset + size <= end, f"{caller}: {name} code owner extent exceeds CI COFF function")


def validate_ci_audit(report, audit, inputs, *, records=None):
    """Check the CI join and the independent COFF inventory before discarding raw observations."""
    evidence = report.get("relocation_evidence")
    require(isinstance(evidence, dict), "missing CI relocation evidence, replay with --reloc-audit")
    require(compatible_verifier(evidence) and evidence.get("input_digest") == inputs["input_digest"]
            and evidence.get("report_sha256") == inputs["audit_sha256"],
            "CI relocation evidence refers to a different audit")
    check_totals(evidence, join_reloc_evidence(report, audit), "CI relocation evidence")
    validate_ci_definitions(report, audit, records=records)


def validate_ci_definitions(report, audit, *, records=None):
    """Check code owners and providers against the independent COFF definitions."""

    # CI serializes external and static definitions, but omits section symbols
    # and local labels. Only external names identify *all* competing objects.
    definitions, sections, objects = defaultdict(set), {}, {}
    for unit in report["units"]:
        if "coff" not in unit:
            if unit.get("compile", {}).get("exit"):
                objects[unit["path"]] = None
            continue
        path, coff = unit["path"], unit["coff"]
        functions = defaultdict(list)
        objects[path] = coff["sections"], functions
        for section in coff["sections"]:
            sections[path, section["index"]] = section
        for definition in coff["definitions"]:
            if definition["section"] > 0:
                scope = path if definition["binding"] == "static" else ""
                definitions[scope, definition["name"]].add((path, definition["section"], definition["value"]))
                if definition.get("function") is True:
                    functions[definition["section"]].append(definition)
    if records is None:
        records = audit.get("functions", {})
    origins, callers = {}, {}
    for site in audit["sites"]:
        if site["source"] == ".text":
            validate_ci_code_owner(site, records.get(site["function"]), objects, origins, callers)
        name = site["symbol"]
        observed = set()
        for provider in site["providers"]:
            key = provider["file"], provider["section"], provider["offset"]
            section = sections.get(key[:2])
            require(section and key[2] + provider["size"] <= section["size"]
                    and (key in definitions[provider["scope"], name]
                         or site["kind"] in LITERALS and (name == section["name"] or name.startswith("$LN"))),
                    f"{name}: provider missing or inconsistent in CI COFF inventory")
            if not provider["scope"]:
                observed.add(key)
        # A failed reference can legitimately stop before the verifier walks
        # a table. A single writable definition need not have an initializer.
        if (site["target_status"] != "failed" and site["section"] == ".rdata"
                and (site["binding_scope"] == "" and site["kind"] in ("global", "vtable")
                     or site["kind"] in LITERALS and observed)):
            require(observed == definitions["", name], f"{name}: incomplete CI provider inventory")


def validate_ci_compiler(raw, matches):
    """Replay compiler evidence and the checks that apply even with a CI baseline."""
    units, failures = raw["units"], raw.get("failures")
    require(isinstance(failures, list) and all(isinstance(f, str) for f in failures), "invalid CI failures")
    ci_diag.validate_baseline(raw)
    require(all(r.get("exact") is False or is_exact_match(r) for r in matches.values()),
            "invalid landed function measurement")

    # Duplicate conflicts can be grandfathered. Compile errors and missing
    # landed functions cannot, even for functions without relocation sites.
    landed = {(r["file"], r["symbol"]) for r in matches.values() if r["exact"]}
    for finding in ci_diag.regressions(dict(units=units, duplicates={}), None, landed):
        require(finding in failures, f"missing CI failure: {finding}")


def compact_ci(raw, inputs, root, *, audit=None):
    paths, files, digest = ci_diag.inputs(root)
    require(raw.get("input_sha256") == digest, "stale CI report")
    require(raw.get("analysis_sha256") == ci_diag.analysis_hashes(root), "stale CI analysis fingerprints")
    require(raw["binary_sha256"] == inputs["pe_sha256"], "wrong CI binary")
    config = json.loads(files[ci_diag.CONFIG], object_pairs_hook=unique_object)
    require(config["sha256"] == raw["binary_sha256"]
            and all(raw.get(k) == config[k] for k in ("compiler", "flags")), "stale CI compiler settings")
    headers, tus = {}, {}
    for u in raw["units"]:
        require(u["path"] not in headers and u["path"] not in tus, f"duplicate CI unit {u['path']}")
        header = u["path"].endswith(".h")
        primary = u.get("w3" if header else "compile")
        require(isinstance(primary, dict) and type(primary.get("exit")) is int
                and isinstance(u.get("w3"), dict) and isinstance(u["w3"].get("warnings"), dict),
                f"{u['path']}: incomplete CI compiler result")
        passed = not primary["exit"]
        if header:
            require(not {"compile", "object", "coff"}.intersection(u), f"{u['path']}: invalid CI header result")
        else:
            require(isinstance(u.get("coff"), dict) if passed else "coff" not in u,
                    f"{u['path']}: inconsistent CI COFF result")
        (headers if header else tus)[u["path"]] = dict(compiled=passed, warning_count=sum(u["w3"]["warnings"].values()))
    require(tus.keys() == inputs["tu_sha256"].keys(), "CI TU inventory mismatch")
    require(headers.keys() == {p for p in paths if p.endswith(".h")}, "CI header inventory mismatch")
    matches = ci_diag.saved_report(files["progress/matches.json"])["functions"]
    if audit is not None:
        validate_ci_audit(raw, audit, inputs, records={va(address(k)): r for k, r in matches.items()})
    else:
        require("relocation_evidence" not in raw, "CI relocation evidence requires the raw audit")
    validate_ci_compiler(raw, matches)
    inputs = {key: value for key, value in inputs.items() if key != "input_digest"}
    collisions = {}
    for name, entries in raw["duplicates"].items():
        strong = [e for e in entries if e["binding"] != "common"]
        selections = {e.get("selection") for e in strong}
        kind = "strong" if selections <= {None, "NODUPLICATES"} else "comdat_mismatch"
        collisions[name] = dict(kind=kind, files=sorted(e["path"] for e in strong))
    # Store the sorted TU indices once per unique external, instead of repeating paths and COFF data.
    index = {p: i for i, p in enumerate(sorted(tus))}
    unresolved = {k: {} for k in BUCKETS}
    for name, u in sorted(raw["unresolved"].items()):
        unresolved[u["category"]][name] = sorted(index[p] for p in u["referrers"])
    s = raw["summary"]
    ci = dict(inputs, input_sha256=digest, analysis_sha256=raw["analysis_sha256"],
              headers=headers, tus=tus, collisions=collisions, unresolved=unresolved,
              referrers="Zero-based indices in sorted TU paths",
              **compact_link(raw),
              gate_findings=[f for f in raw["failures"] if not f.startswith("LNK2005 ")])
    counts, details = ci_rollup(ci)
    require(len(headers) == s["headers"] and len(tus) == s["tus"]
            and counts["headers_failed"] == s["headers_failed"] and counts["tus_compiled"] == s["objects"]
            and same_values(counts["warning_count"], s["warnings"]) and counts["lnk2005_count"] == s["duplicates"]
            and counts["unresolved_total"] == s["unresolved"]
            and counts["unresolved_by_category"] == {k: s["categories"].get(k, 0) for k in BUCKETS},
            "CI report totals disagree")
    for path, row in details.items():
        tus[path].update(row)
    return dict(ci, **counts)


def capture_baselines(root, paths):
    commit = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=root, text=True).strip()
    require(not subprocess.check_output(["git", "status", "--porcelain", "--", "builds", "decomp",
                                         "symbols", "types/include", "progress/matches.json"], cwd=root),
            "capture requires a clean source snapshot")
    snapshots = rebuild_baselines(root, paths, commit)
    folder = root / "progress/baselines"
    folder.mkdir(parents=True, exist_ok=True)
    for name, baseline in snapshots.items():
        (folder / f"{name}-baseline.json").write_text(baseline_text(baseline), encoding="utf-8", newline="\n")


def rebuild_baselines(root, paths, commit):
    """Recompute all compact evidence from the current sources and saved raw bytes."""
    markers, files = read_sources(root)
    db = load(root / "progress/matches.json")
    bands, totals = read_bands(root)
    source, sizes = read_index(root, None)
    records, _, _ = validate_records(db, bands, markers, sizes)
    span_accounting(root, source, sizes, markers, records, summary(db, records, totals))
    inputs = snapshot_inputs(root, files, records, commit)
    # Hash exactly the bytes consumed by the CI join, including BOM and line endings.
    audit_bytes = paths[0].read_bytes()
    audit = ci_diag.saved_report(audit_bytes)
    capture = dict(inputs, audit_sha256=hashlib.sha256(audit_bytes).hexdigest())
    snapshots = {"reloc": compact_reloc(audit, capture, records)}
    if len(paths) == 2:
        ci_bytes = paths[1].read_bytes()
        snapshots["ci"] = compact_ci(ci_diag.saved_report(ci_bytes), capture, root, audit=audit)
        report_digest = hashlib.sha256(ci_bytes).hexdigest()
        for snapshot in snapshots.values():
            snapshot["ci_report_sha256"] = report_digest
    check_current_inputs(root, files, records, snapshots["reloc"], snapshots.get("ci"))
    return snapshots


def baseline_text(baseline):
    data = json.dumps(baseline, indent=2, allow_nan=False)
    # Keep each numeric vector, including its optional vtable VA list, on one line.
    vector = r'\[\n\s*\d+(?:,\n\s*\d+)*(?:,\s*\[[\s,"0-9A-Fx]*\])?\n\s*\]'
    return re.sub(vector, lambda m: json.dumps(json.loads(m[0])), data) + "\n"


def verify_baselines(root, paths, reloc_path=None, ci_path=None):
    """Check a prior capture without recapturing at the current Git revision."""
    folder = root / "progress/baselines"
    saved = {"reloc": reloc_path or folder / "reloc-baseline.json",
             "ci": ci_path or folder / "ci-baseline.json"}
    originals = {name: path.read_bytes() for name, path in saved.items()}
    recorded = {name: ci_diag.saved_report(data) for name, data in originals.items()}
    require(same_capture(recorded["reloc"], recorded["ci"]), "unpaired compact baselines")
    expected = rebuild_baselines(root, paths, recorded["reloc"]["snapshot_commit"])
    for name, path in saved.items():
        # Compare the JSON representation, including vector order and scalar types.
        rebuilt = json.loads(json.dumps(expected[name], allow_nan=False))
        actual = recorded[name]
        require(actual.keys() == rebuilt.keys(), f"{name} baseline keys differ from raw evidence")
        for key in rebuilt:
            require(same_values(actual[key], rebuilt[key]), f"{name} baseline differs at {key}")
        require(path.read_bytes() == originals[name], f"{name} baseline changed during verification")


def read_baseline(root, path, files, records, *, relocation=False):
    if not path.is_file():
        return None, set(), dict(status=UNKNOWN, reason="missing baseline", snapshot_commit=UNKNOWN)
    content = path.read_bytes()
    data = ci_diag.saved_report(content)
    commit = data.get("snapshot_commit", UNKNOWN)
    require(isinstance(commit, str), "invalid snapshot commit")
    stale = dict(status=UNKNOWN, reason="stale snapshot", snapshot_commit=commit)
    if relocation and not compatible_verifier(data):
        if (data.get("verifier_version") == 3 and VERIFIER_VERSION == 4
                and hashlib.sha256(content.replace(b"\r\n", b"\n")).hexdigest() == ARCHIVED_V3):
            return None, set(), dict(stale, reason="stale v3 baseline, awaiting v4 provider checks",
                                     previous_audit={k: data[k] for k in
                                                     ("verifier_version", "coverage", "verifier_coverage", "fields")})
        return None, set(), dict(stale, reason="stale baseline, missing or incompatible verifier_version")
    for key in CAPTURE_HASHES:
        if relocation and key == "ci_report_sha256" and key not in data:
            continue  # A relocation-only capture is valid, but cannot certify any CI results.
        if not valid_sha256(data.get(key)):
            return None, set(), dict(stale, reason=f"stale baseline, missing or malformed {key}")
    if relocation and not {"verifier_differences", "verifier_coverage", "named_tables"} <= data.keys():
        return None, set(), dict(stale, reason="stale baseline, missing named vtable verdicts")
    inputs = snapshot_inputs(root, files, records, commit, relocation=relocation)
    if relocation and data.get("input_digest") != inputs["input_digest"]:
        return None, set(), dict(stale, reason="stale baseline, missing or mismatched input_digest")
    if (not re.fullmatch("[0-9a-f]{40}", commit) or inputs["pe_sha256"] != data["pe_sha256"]
            or inputs["context_sha256"] != data["context_sha256"]):
        return None, set(), stale
    require(data["tus"].keys() == data["tu_sha256"].keys(), "inconsistent baseline TU inventory")
    covered = {p for p, digest in inputs["tu_sha256"].items() if data["tu_sha256"].get(p) == digest}
    if not covered:
        return None, set(), stale
    if covered != files.keys() or covered != data["tus"].keys():
        if relocation:
            return None, set(), dict(stale, reason="stale baseline, changed TU inventory or source")
        return data, covered, dict(stale, status="partial", reason="changed TU inventory or source")
    if not relocation:
        try:
            current = (data.get("input_sha256") == ci_diag.inputs(root)[2]
                       and data.get("analysis_sha256") == ci_diag.analysis_hashes(root))
        except FileNotFoundError:
            current = False
        if not current:
            return None, set(), dict(stale, reason="stale CI build or analysis fingerprints")
    result = dict(status="measured", snapshot_commit=commit)
    for key in CAPTURE_HASHES:
        if key in data:
            result[key] = data[key]
    return data, covered, result


def check_totals(row, expected, label):
    for key, value in expected.items():
        require(key in row and same_values(row[key], value), f"{label}: {key} totals disagree")


def same_values(actual, expected):
    """JSON booleans and floats cannot stand in for integer counts, even in nested rollups."""
    if type(actual) is not type(expected):
        return False
    if isinstance(expected, dict):
        return actual.keys() == expected.keys() and all(same_values(actual[k], v) for k, v in expected.items())
    if isinstance(expected, list):
        return len(actual) == len(expected) and all(same_values(a, b) for a, b in zip(actual, expected))
    return actual == expected


def named_verdicts(functions, vtables, tables):
    """Replay every named dependency independently of the saved exception map."""
    require(tables.keys() == vtables.keys(), "named vtable inventory mismatch")
    named = {k: [a + b for a, b in zip(row[1:4], row[4:7])] for k, row in functions.items()}
    expected = defaultdict(set)
    for key, row in functions.items():
        for base in row[7]:
            expected[base].add(key)
    for base, owners in tables.items():
        users, total = set(), [0, 0, 0]
        for owner, item in owners.items():
            counts, callers = item["counts"], item["callers"]
            require(owner and len(counts) == 3 and all(type(n) is int and n >= 0 for n in counts)
                    and callers and callers == sorted(set(callers)), f"{base}: invalid named vtable")
            total = [a + b for a, b in zip(total, counts)]
            for key in callers:
                require(key in named and base in functions[key][7], f"{base}: inconsistent named caller")
                users.add(key)
                named[key] = [a + b for a, b in zip(named[key], counts)]
        require(total == vtables[base] and users == expected[base],
                f"{base}: named vtable counts or callers disagree")
    return {key: verdict(counts) for key, counts in named.items()
            if verdict(counts) != verdict(field_counts(functions[key], vtables))}


def relocation_report(snapshot, files, records, by_file, by_band, bands):
    data, covered, result = snapshot
    functions, vtables = {}, {}
    if data:
        result["reason"] = f"verifier v{data['verifier_version']}"
        vtables = data["vtables"]
        for key, counts in vtables.items():
            require(key == va(address(key)) and len(counts) == 3 and all(type(n) is int and n >= 0 for n in counts),
                    f"invalid vtable counts at {key}")
        require(data["tu_count"] == len(data["tus"]) and data["function_columns"] == RELOC_COLUMNS,
                "relocation TU count or column mismatch")
        for p, tu in data["tus"].items():
            rows = tu["functions"]
            require(functions.keys().isdisjoint(rows), f"{p}: duplicate audit VA")
            check_totals(tu, reloc_totals(rows, vtables), p)
            functions.update(rows)
            require({va(a): records[a]["orig_size"] for a in by_file[p]} == {a: r[0] for a, r in rows.items()},
                    f"{p}: relocation VA or size disagrees with matches.json")
        require(functions.keys() == {va(a) for a in records}, "incomplete relocation function inventory")
        require(vtables.keys() == {dep for row in functions.values() for dep in row[7]},
                "vtable inventory mismatch")
        totals = reloc_totals(functions, vtables)
        check_totals(data, totals, "relocation baseline")
        require(len(functions) == data["annotated_functions"] and sum(totals["fields"].values()) == data["field_count"],
                "relocation baseline annotated function or field count mismatch")
        for kind in ("physical", "pe"):
            histogram = data.get(f"{kind}_multiplicity")
            count = data.get(f"{kind}_field_count")
            repeats = data.get(f"{kind}_repeats")
            require(isinstance(repeats, list), f"missing {kind} field repeats")
            seen = set()
            for row in repeats:
                require(isinstance(row, list) and len(row) == (4 if kind == "physical" else 2)
                        and type(row[-1]) is int and row[-1] > 1, f"invalid {kind} field repeats")
                if kind == "physical":
                    require(row[0] in data["tus"] and type(row[1]) is int and row[1] > 0
                            and type(row[2]) is int and row[2] >= 0, "invalid physical field identity")
                else:
                    require(row[0] == va(address(row[0])), "invalid pe field identity")
                identity = tuple(row[:-1])
                require(identity not in seen, f"duplicate {kind} field repeats")
                seen.add(identity)
            require(type(count) is int and isinstance(histogram, list)
                    and all(isinstance(row, list) and len(row) == 2
                            and all(type(n) is int and n > 0 for n in row) for row in histogram)
                    and [n for n, _ in histogram] == sorted({n for n, _ in histogram})
                    and {n: c for n, c in histogram if n > 1} == Counter(row[-1] for row in repeats)
                    and sum(c for _, c in histogram) == count
                    and sum(n * c for n, c in histogram) == data["field_count"],
                    f"invalid {kind} field count or multiplicity")
        require(dict(data["physical_multiplicity"]).get(1, 0) >= sum(totals["code_fields"].values()),
                "invalid physical field count")
        require(len(data["literal_failures"]) == data["literal_failure_count"]
                == len({(x["function"], x["va"]) for x in data["literal_failures"]}),
                "literal failure count mismatch")
        for literal in data["literal_failures"]:
            row = data["tus"][literal["file"]]["functions"][literal["function"]]
            require(literal["kind"] in LITERALS and field_counts(row, vtables)[2] > 0, "invalid literal failure")
        require(0 <= data["contradictory_code_symbols"] <= data["contradictory_symbols"] <= totals["fields"]["failed"],
                "invalid contradictory symbol count")

    def status(a, code_only=False):
        if not data:
            return UNKNOWN
        row = functions[va(a)]
        return verdict(row[1:4] if code_only else field_counts(row, vtables))

    def tally(addresses, code_only=False):
        return coverage((status(a, code_only), records[a]["orig_size"]) for a in addresses)

    for p, tu in files.items():
        tu["relocations"] = tally(by_file[p])
        tu["reloc_status"] = "measured" if p in covered else UNKNOWN
        tu["failed_vas"] = sorted(va(a) for a in by_file[p] if status(a) == "failed") if p in covered else UNKNOWN
    for key, band in bands.items():
        band["relocations"] = tally(by_band[key])
    exact = [a for a, row in records.items() if row["exact"]]
    result.update(coverage=tally(exact), code_coverage=tally(exact, True), covered_tus=len(covered))
    differences = data["verifier_differences"] if data else {}
    require(isinstance(differences, dict) and differences.keys() <= functions.keys(),
            "invalid named vtable verdict inventory")
    for key, state in differences.items():
        row = functions[key]
        local = verdict([x + y for x, y in zip(row[1:4], row[4:7])])
        require(state in STATES and STATES.index(local) <= STATES.index(state) < STATES.index(status(address(key))),
                f"{key}: inconsistent named vtable verdict")
    result["verifier_coverage"] = coverage((differences.get(va(a), status(a)), records[a]["orig_size"])
                                           for a in exact)
    if data:
        require(differences == named_verdicts(functions, vtables, data["named_tables"]),
                "named vtable verdicts disagree with dependency inventory")
        check_totals(data["verifier_coverage"], result["verifier_coverage"], "named vtable verdicts")
    result["verifier_differences"] = differences if data else UNKNOWN
    for unit, total in zip(("funcs", "bytes"), TOTALS):
        result["verified_pct_" + unit] = (percent(result["coverage"]["verified"][unit], total)
                                         if result["status"] == "measured" else UNKNOWN)
    for key in ("verifier_version", "input_digest", "fields", "code_fields", "extra_fields", "field_count",
                "physical_field_count", "pe_field_count",
                "no_relocations", "literal_failures",
                "contradictory_symbols", "contradictory_code_symbols"):
        result[key] = data[key] if result["status"] == "measured" else UNKNOWN
    return result


def ci_report(root, snapshot, files, reloc):
    ci, _, result = snapshot
    if result["status"] == "measured" and (reloc["status"] != "measured" or not same_capture(reloc, ci)):
        result.update(status=UNKNOWN, reason="missing matching relocation baseline or different capture")
    # Unlike a per-function observation, link results are only meaningful for the full object set.
    if result["status"] != "measured":
        result["status"] = UNKNOWN
        for field in ("headers_compiled", "headers_failed", "tus_compiled", "tus_failed", "warning_count",
                      "lnk2005_count", "strong_duplicates", "comdat_mismatches", "unresolved_total",
                      "unresolved_by_category", "link_lnk2005_count", "link_unresolved_total", "link_status",
                      "compile_pct", "header_warnings", "collisions", "unresolved", "unresolved_references",
                      "gate_findings"):
            result[field] = UNKNOWN
        for tu in files.values():
            tu["ci"] = dict(readiness=UNKNOWN, compiled=UNKNOWN, warning_count=UNKNOWN,
                            lnk2005_count=UNKNOWN, unresolved_total=UNKNOWN)
        return result
    headers = {p.relative_to(root).as_posix() for p in (root / "decomp/include").rglob("*.h")}
    counts, details = ci_rollup(ci)
    require(headers == ci["headers"].keys(), "CI header inventory mismatch")
    require(files.keys() == details.keys(), "CI TU inventory mismatch")
    check_totals(ci, counts, "CI baseline")
    header_warnings = sum(h["warning_count"] for h in ci["headers"].values())
    if "header_warnings" in ci:
        check_totals(ci, dict(header_warnings=header_warnings), "CI baseline")
    for p, detail in details.items():
        check_totals(ci["tus"][p], detail, p)
        files[p]["ci"] = ci["tus"][p]
    for key in ("link_lnk2005_count", "link_unresolved_total", "link_status", "collisions", "gate_findings"):
        result[key] = ci[key]
    result.update(counts, compile_pct=percent(counts["tus_compiled"], len(files)),
                  header_warnings=header_warnings,
                  unresolved={k: sorted(ci["unresolved"][k]) for k in BUCKETS})
    return result


def regressions(report, previous):
    if not previous or not previous.is_file():
        return dict(status=UNKNOWN, reason="no previous dashboard", changes=[])
    prior = ci_diag.saved_report(previous.read_bytes())
    stats, old = report["summary"], prior["summary"]
    require(prior["target"] == report["target"] and all(stats[k] == old[k] for k in
            ("native_engine_total_funcs", "native_engine_total_bytes")), "incompatible previous dashboard")
    changes, unavailable = [], []

    def compare(key, now, before, higher_is_worse=False):
        if any(value in (None, UNKNOWN) for value in (now, before)):
            unavailable.append(key)
            return
        for value in (now, before):
            valid = (type(value) is int and value >= 0)
            if key == "fuzzy_match_pct_bytes":
                valid = type(value) in (int, float) and 0 <= value <= 100 and math.isfinite(value)
            require(valid, f"invalid comparison metric {key}")
        if (now > before if higher_is_worse else now < before):
            changes.append(dict(metric=key, previous=before, current=now))

    def units(data):
        rows = [tu for group in data["subsystems"] for tu in group["tus"]]
        by_path = {tu["file"]: tu for tu in rows}
        require(len(rows) == len(by_path), "duplicate dashboard TU in comparison")
        return by_path

    for key in ("exact_match_funcs", "exact_match_bytes", "fuzzy_match_pct_bytes"):
        compare(key, stats[key], old.get(key))
    reloc, was = report["relocations"], prior.get("relocations", {})
    if reloc["status"] == was.get("status") == "measured" and audit_identity(was):
        for state in STATES:
            for unit in ("funcs", "bytes"):
                compare(f"reloc_{state}_{unit}", reloc["coverage"][state][unit],
                        was["coverage"][state][unit], state != "verified")
        for state in STATES:
            compare(f"{state}_fields", reloc["fields"][state], was["fields"][state], state != "verified")

        def failed_vas(dashboard):
            return {a for group in dashboard["subsystems"] for tu in group["tus"] for a in tu["failed_vas"]}

        for a in sorted(failed_vas(report) - failed_vas(prior)):
            changes.append(dict(metric="Failed relocation " + a, previous="absent", current="present"))
    else:
        unavailable.append("relocations")
    ci, old_ci = report["ci"], prior.get("ci", {})
    if ci["status"] == old_ci.get("status") == was.get("status") == "measured" and same_capture(was, old_ci):
        for key in ("headers_failed", "tus_failed", "warning_count", "lnk2005_count", "unresolved_total"):
            compare(key, ci[key], old_ci[key], True)
        for key in BUCKETS:
            compare(key, ci["unresolved_by_category"][key], old_ci["unresolved_by_category"][key], True)
        if old_ci["link_status"] == "passed" and ci["link_status"] == "failed":
            changes.append(dict(metric="link_status", previous="passed", current="failed"))
        for name in sorted(ci["collisions"].keys() - old_ci["collisions"].keys()):
            changes.append(dict(metric="LNK2005 " + name, previous="absent", current="present"))
        for name in sorted(ci["collisions"].keys() & old_ci["collisions"].keys()):
            current, previous_collision = ci["collisions"][name], old_ci["collisions"][name]
            if current["kind"] == "strong" and previous_collision["kind"] == "comdat_mismatch":
                changes.append(dict(metric="LNK2005 " + name, previous="comdat_mismatch", current="strong"))
            for path in sorted(set(current["files"]) - set(previous_collision["files"])):
                changes.append(dict(metric=f"LNK2005 {name} in {path}", previous="absent", current="present"))
        # A disappearing warning, failure or referrer in one TU can hide a
        # new one elsewhere. The dashboard retains counts per TU, not names.
        current_units, prior_units = units(report), units(prior)
        for path in sorted(prior_units.keys() - current_units.keys()):
            changes.append(dict(metric="Missing TU " + path, previous="present", current="absent"))
        for path in sorted(prior_units.keys() & current_units.keys()):
            new, before = current_units[path]["ci"], prior_units[path]["ci"]
            require(type(before["compiled"]) is bool, f"invalid previous compile status for {path}")
            if before["compiled"] and not new["compiled"]:
                changes.append(dict(metric="Compile " + path, previous="passed", current="failed"))
            for key in ("warning_count", "unresolved_total"):
                compare(f"{key} in {path}", new[key], before.get(key), True)
        compare("header_warnings", ci["header_warnings"], old_ci.get("header_warnings"), True)
        compare("unresolved_references", ci["unresolved_references"], old_ci.get("unresolved_references"), True)
        if "gate_findings" in old_ci:
            for data in (ci, old_ci):
                require(isinstance(data["gate_findings"], list)
                        and all(isinstance(f, str) and f.strip() for f in data["gate_findings"]),
                        "invalid CI gate findings in comparison")
            now, prior_counts = Counter(ci["gate_findings"]), Counter(old_ci["gate_findings"])
            for finding in sorted(now - prior_counts):
                changes.append(dict(metric="CI gate " + finding, previous=prior_counts[finding], current=now[finding]))
        else:
            unavailable.append("gate_findings")
        for key in BUCKETS:
            for name in sorted(set(ci["unresolved"][key]) - set(old_ci["unresolved"][key])):
                changes.append(dict(metric=f"{BUCKETS[key]} · {name}", previous="absent", current="present"))
    else:
        unavailable.append("CI")
    return dict(status="partial" if unavailable else "compared", unknown=unavailable, changes=changes)


def difficulty(remaining, size, large):
    mean = size / remaining if remaining else 0
    score = (remaining + size / 256) * (1 + mean / 512)
    if large != UNKNOWN:
        score += 2 * large
    return dict(heuristic_points=round(score, 2), remaining_mean_bytes=round(mean, 2),
                unmatched_large_funcs=large, control_flow=UNKNOWN, eh=UNKNOWN, simd=UNKNOWN)


def clusters(candidates, sizes, names):
    """Rank 4 KiB windows by small-function count, then potential code bytes."""
    windows = defaultdict(list)
    for a in candidates:
        windows[a // 4096].append(a)
    groups = []
    for addresses in windows.values():
        small = [a for a in addresses if sizes is not None and sizes[a] <= 256]
        first = (small or addresses)[0]
        groups.append(dict(first_va=va(addresses[0]), last_va=va(addresses[-1]),
                           candidate_funcs=len(addresses), lead_va=va(first), name=names.get(first, va(first)),
                           small_funcs=len(small) if sizes is not None else None,
                           code_bytes=sum(sizes[a] for a in addresses) if sizes is not None else None))
    groups.sort(key=lambda g: (-(g["small_funcs"] or 0), -(g["code_bytes"] or g["candidate_funcs"]),
                               g["first_va"]))
    return groups[:2]


def band_stats(bands, by_band, records, sizes, names, entries):
    for key, band in bands.items():
        lo, hi = address(band["start_va"]), address(band["end_va"])
        native = sorted(a for a in (sizes if sizes is not None else entries) if lo <= a < hi)
        if sizes is not None:
            require(all(type(sizes[a]) is int and sizes[a] > 0 for a in native)
                    and len(native) == band["total_funcs"]
                    and sum(sizes[a] for a in native) == band["total_bytes"],
                    f"{key}: function index disagrees with atlas denominator")
        landed = sorted(by_band[key], key=lambda a: (-records[a]["orig_size"], a))
        count = len(landed)
        size = sum(records[a]["orig_size"] for a in landed)
        large = (sum(sizes[a] >= 512 and (a not in records or not records[a]["exact"]) for a in native)
                 if sizes is not None else UNKNOWN)
        band["difficulty"] = difficulty(band["total_funcs"] - count, band["total_bytes"] - size, large)
        candidates = [a for a in native if a not in records and (a not in names or a in entries)]
        largest = [dict(va=va(a), name=names.get(a) or records[a]["symbol"] or va(a),
                        bytes=records[a]["orig_size"], file=records[a]["file"]) for a in landed[:3]]
        band.update(matched_funcs=count, matched_bytes=size, remaining_funcs=band["total_funcs"] - count,
                    remaining_bytes=band["total_bytes"] - size, function_pct=percent(count, band["total_funcs"]),
                    byte_pct=percent(size, band["total_bytes"]), average_bytes=round(size / count, 2) if count else 0,
                    largest=largest, clusters=clusters(candidates, sizes, names))


def sum_coverage(items):
    return {k: {u: sum(i["relocations"][k][u] for i in items) for u in ("funcs", "bytes")}
            for k in (*STATES, UNKNOWN)}


def subsystem_stats(by_file, records, files):
    groups = defaultdict(list)
    for path, addresses in sorted(by_file.items()):
        tu = files[path]
        tu.update(matched_funcs=len(addresses), matched_bytes=sum(records[a]["orig_size"] for a in addresses))
        groups[Path(path).parts[2]].append(tu)
    return [dict(name=name, tus=tus, matched_funcs=sum(t["matched_funcs"] for t in tus),
                 matched_bytes=sum(t["matched_bytes"] for t in tus),
                 relocations=sum_coverage(tus), remaining_difficulty=UNKNOWN,
                 indicators={k: sum(t["indicators"][k] for t in tus) for k in FLAGS})
            for name, tus in groups.items()]


def reconcile(report):
    s = report["summary"]
    reconcile_spans(s, report["accounting"])
    expected = s["exact_match_funcs"], s["exact_match_bytes"]

    def totals(items):
        return sum(i["matched_funcs"] for i in items), sum(i["matched_bytes"] for i in items)

    for label in ("bands", "subsystems"):
        require(totals(report[label]) == expected, f"{label}: totals disagree with matches.json")
    for group in report["subsystems"]:
        require(totals(group["tus"]) == totals([group]), f"{group['name']}: TU totals disagree with subsystem")
        require(sum_coverage(group["tus"]) == group["relocations"], f"{group['name']}: TU relocations disagree")

    reloc = report["relocations"]
    for key in ("coverage", "verifier_coverage", "code_coverage"):
        require(tuple(sum(x[u] for x in reloc[key].values()) for u in ("funcs", "bytes")) == expected,
                f"relocation {key} totals disagree with masked matches")
    tus = [tu for group in report["subsystems"] for tu in group["tus"]]
    require(sum(t["reloc_status"] == "measured" for t in tus) == reloc["covered_tus"]
            and sum(bool(t["matched_funcs"]) for t in tus) == s["landed_tus"], "TU inventory totals disagree")
    if reloc["status"] == "measured":
        require(sum(reloc["fields"].values()) == reloc["field_count"]
                and all(reloc["fields"][k] == reloc["code_fields"][k] + reloc["extra_fields"][k] for k in STATES)
                and sum(len(t["failed_vas"]) for t in tus) == reloc["coverage"]["failed"]["funcs"],
                "relocation field totals disagree")
    for label, items in (("bands", report["bands"]), ("subsystems", report["subsystems"]), ("TUs", tus)):
        require(sum_coverage(items) == reloc["coverage"], f"{label}: relocation totals disagree")
        for row in items:
            require(all(sum(x[u] for x in row["relocations"].values()) == row["matched_" + u]
                        for u in ("funcs", "bytes")), f"{label}: local relocation totals disagree")
    ci = report["ci"]
    if ci["status"] == "measured":
        require(sum(t["ci"]["compiled"] for t in tus) == ci["tus_compiled"]
                and len(tus) == ci["tus_compiled"] + ci["tus_failed"]
                and sum(t["ci"]["warning_count"] for t in tus) + ci["header_warnings"] == ci["warning_count"]
                and ci["lnk2005_count"] == ci["strong_duplicates"] + ci["comdat_mismatches"] == len(ci["collisions"])
                and sum(ci["unresolved_by_category"].values()) == ci["unresolved_total"]
                and sum(t["ci"]["unresolved_total"] for t in tus) == ci["unresolved_references"]
                and all(len(ci["unresolved"][k]) == ci["unresolved_by_category"][k] for k in BUCKETS),
                "CI totals disagree")


def history_totals(snapshot):
    """Derive milestones from the saved inventory without assuming today's source layout."""
    rows = snapshot.get("functions") if isinstance(snapshot, dict) else None
    require(isinstance(rows, dict) and rows and snapshot.get("tracked_funcs", len(rows)) == len(rows),
            "missing or incomplete function inventory")
    funcs = size = 0
    seen = set()
    for key, row in rows.items():
        a = address(key)
        require(isinstance(row, dict) and row.get("va") == key and a not in seen, f"invalid record at {key}")
        seen.add(a)
        require(valid_measurement(row), f"invalid result at {key}")
        if row["exact"]:
            funcs += 1
            size += row["orig_size"]
    return funcs, size


def history(root):
    """Read first-parent milestones in order, using snapshots instead of subject totals."""
    if not (root / ".git").exists():
        return []

    def git(*args, data=None):
        return subprocess.run(["git", *args], cwd=root, input=data, env={**os.environ, "GIT_NO_LAZY_FETCH": "1"},
                              stdout=subprocess.PIPE,
                              stderr=subprocess.PIPE, check=True).stdout

    try:
        log = git("log", "--first-parent", "--reverse", "--format=%H%x09%cs%x09%s",
                  "--diff-filter=AM", "--", "progress/matches.json")
        commits = [line.split("\t", 2) for line in log.decode("utf-8", "replace").splitlines()]
        request = "".join(f"{sha}:progress/matches.json\n" for sha, _, _ in commits)
        snapshots = BytesIO(git("cat-file", "--batch=%(objectsize)", data=request.encode()))
    except (FileNotFoundError, subprocess.CalledProcessError):
        print("dashboard: Git history unavailable", file=sys.stderr)
        return []
    milestones = []
    previous = None
    for sha, date, subject in commits:
        length = int(snapshots.readline())
        blob = snapshots.read(length)
        snapshots.readline()  # Git's newline after the blob
        try:
            funcs, size = history_totals(json.loads(blob, object_pairs_hook=unique_object))
        except ValueError as exc:
            print(f"dashboard: skipping unverifiable snapshot {sha[:8]}: {exc}", file=sys.stderr)
            continue
        if previous == (funcs, size):
            continue
        label = re.search(r"\b(F\d+)(?: \(Batch (\d+)\))?", subject)
        name = " · ".join(filter(None, label.groups())) if label else sha[:8]
        milestones.append(dict(commit=sha, date=date, label=name, matched_funcs=funcs, matched_bytes=size,
                               delta_funcs=funcs - previous[0] if previous else None,
                               delta_bytes=size - previous[1] if previous else None))
        previous = funcs, size
    return milestones


def build_report(root, aot_index=None, reloc_baseline=None, ci_baseline=None, prev_dashboard=None):
    db = load(root / "progress/matches.json")
    bands, totals = read_bands(root)
    source, sizes = read_index(root, aot_index)
    markers, files = read_sources(root)
    records, by_band, by_file = validate_records(db, bands, markers, sizes)
    stats = summary(db, records, totals)
    names, entries = {}, set()
    for symbol in rows(root / "symbols/functions.jsonl"):
        a = address(symbol["va"])
        require(a not in names, f"duplicate symbol VA {va(a)}")
        names[a] = symbol["name"]
        if symbol.get("classification") in (None, "function_entry", "function_entry_unindexed"):
            entries.add(a)
    catalog = {"functions": len(names)}
    for key in ("fields", "globals", "vtables", "lua"):
        directory = "bindings" if key == "lua" else "symbols"
        catalog[key] = sum(1 for _ in rows(root / directory / f"{key}.jsonl"))

    band_stats(bands, by_band, records, sizes, names, entries)
    baselines = root / "progress/baselines"
    audit = read_baseline(root, reloc_baseline or baselines / "reloc-baseline.json", files, records, relocation=True)
    build = read_baseline(root, ci_baseline or baselines / "ci-baseline.json", files, records)
    reloc = relocation_report(audit, files, records, by_file, by_band, bands)
    ci = ci_report(root, build, files, reloc)
    groups = subsystem_stats(by_file, records, files)
    stats.update(landed_tus=sum(bool(a) for a in by_file.values()),
                 landed_subsystems=sum(bool(g["matched_funcs"]) for g in groups),
                 active_bands=sum(bool(b["matched_funcs"]) for b in bands.values()))
    accounting = span_accounting(root, source, sizes, markers, records, stats)

    report = dict(target=db["target"], summary=stats, accounting=accounting, catalog=catalog,
                  relocations=reloc, ci=ci, difficulty_method=DIFFICULTY,
                  bands=list(bands.values()), subsystems=groups, history=history(root))
    reconcile(report)
    report["regressions"] = regressions(report, prev_dashboard)
    check_current_inputs(root, files, records, audit[0], build[0] if ci["status"] == "measured" else None)
    return report


def audit_markdown(report):
    reloc, ci, diff = report["relocations"], report["ci"], report["regressions"]

    def source(data):
        reason = " · " + data["reason"] if "reason" in data else ""
        return f"{data['status']} · `{data['snapshot_commit'][:8]}`{reason}"

    lines = ["## Relocation verification", "", source(reloc), "",
             "A failed field takes precedence over an unproven one. Verified functions have neither. "
             "The verifier follows each named vtable at its PE address. The dashboard also counts failures "
             "from other table names at that address. Shared vtable slots count once. "
             "The code-only columns exclude table slots. Review flags can overlap any outcome.", "",
             "| Outcome | Dashboard functions | Dashboard bytes | Verifier functions | Verifier bytes | Code-only functions | Code-only bytes |",
             "|---|---:|---:|---:|---:|---:|---:|"]
    for key, row in reloc["coverage"].items():
        code = reloc["code_coverage"][key]
        named = reloc["verifier_coverage"][key]
        lines.append(f"| {key} | {row['funcs']:,} | {row['bytes']:,} | {named['funcs']:,} | {named['bytes']:,} "
                     f"| {code['funcs']:,} | {code['bytes']:,} |")
    if reloc["status"] == "measured":
        lines += ["", f"**Relocation-verified coverage** · {reloc['verified_pct_funcs']:.4f}% of native functions "
                  f"and {reloc['verified_pct_bytes']:.4f}% by matched span. "
                  f"{reloc['no_relocations']:,} verified functions have no relocation fields. "
                  f"{reloc['contradictory_symbols']} symbols have contradictory bindings "
                  f"({reloc['contradictory_code_symbols']} in code). "
                  f"{len(reloc['literal_failures'])} failed literal or constant checks.", "",
                  f"{reloc['field_count']:,} observations cover {reloc['physical_field_count']:,} COFF fields "
                  f"at {reloc['pe_field_count']:,} distinct PE addresses. "
                  "Several providers can share an address, and one COFF field can appear at several addresses.", "",
                  "| Observations | Verified | Unproven | Failed |", "|---|---:|---:|---:|"]
        for key, label in (("code_fields", "Annotated code"), ("extra_fields", "Additional slots"), ("fields", "Total")):
            lines.append(f"| {label} | " + " | ".join(f"{reloc[key][k]:,}" for k in STATES) + " |")
        if reloc["literal_failures"]:
            lines += ["", "| Literal / constant | Function | Field | Target | Source |", "|---|---|---|---|---|"]
            for item in reloc["literal_failures"]:
                lines.append(f"| {item['kind']} | `{item['function']}` | `{item['va']}` | `{item['target']}` "
                             f"| `{Path(item['file']).name}` |")
    else:
        lines += ["", "Full-tree field counts and literal failures are unknown."]
        if prev := reloc.get("previous_audit"):
            lines += ["", "### Archived v3 measurements", "",
                      "These counts predate the v4 checks for competing data providers, table extents and linkage. "
                      "They are excluded from current coverage and regression comparisons.", "",
                      "| Scope | Verified | Unproven | Failed |", "|---|---:|---:|---:|"]
            for key, label in (("verifier_coverage", "Named verifier"), ("coverage", "Address grouping")):
                lines.append(f"| {label} | " + " | ".join(f"{prev[key][k]['funcs']:,}" for k in STATES) + " |")
    lines += ["", "## CI and link readiness", "", source(ci), ""]
    if ci["status"] == "measured":
        linked = ci["link_unresolved_total"]
        linked_text = f"{linked:,}" if type(linked) is int else UNKNOWN
        lines += [f"**{ci['tus_compiled']} / {ci['tus_compiled'] + ci['tus_failed']} TUs compiled "
                  f"({ci['compile_pct']:.2f}%)** · {ci['headers_compiled']} / "
                  f"{ci['headers_compiled'] + ci['headers_failed']} standalone headers · "
                  f"{ci['warning_count']} `/W3` warnings ({ci['header_warnings']} in headers).", "",
                  f"**Link probe {ci['link_status']}** · {ci['lnk2005_count']} LNK2005 symbols "
                  f"({ci['strong_duplicates']} strong duplicates, {ci['comdat_mismatches']} COMDAT mismatches). "
                  f"The probe omits libraries and an entry point. The linker reported {linked_text} "
                  f"unresolved externals. COFF identified {ci['unresolved_total']:,} distinct names "
                  f"across {ci['unresolved_references']:,} file/name pairs.", "",
                  "| Unresolved COFF names | Count |", "|---|---:|"]
        for key, label in BUCKETS.items():
            lines.append(f"| {label} | {ci['unresolved_by_category'][key]:,} |")
        lines += [""] + [f"- `{finding}`" for finding in ci["gate_findings"]]
        if ci["collisions"]:
            lines += ["", "| LNK2005 | Kind | Definitions |", "|---|---|---|"]
            for name, item in sorted(ci["collisions"].items()):
                paths = ", ".join(f"`{Path(p).name}`" for p in item["files"])
                lines.append(f"| `{name}` | {item['kind'].replace('_', ' ')} | {paths} |")
    else:
        lines += ["Compile results, warnings, link status and unresolved items are unknown."]
    lines += ["", "## Regressions", ""]
    if diff["status"] == UNKNOWN:
        lines += ["**Unknown** · Supply `--prev-dashboard previous/dashboard.json` to compare snapshots."]
    else:
        lines += [f"{len(diff['changes'])} regressions in comparable metrics."]
        if diff["unknown"]:
            lines.append("Unavailable comparisons · " + ", ".join(diff["unknown"]))
        lines += [f"- `{d['metric']}` · {d['previous']} → {d['current']}" for d in diff["changes"]]
    return lines + [""]


def markdown(report):
    s, audit = report["summary"], report["accounting"]
    total = s["native_engine_total_bytes"]
    indexed = ("unknown" if s["indexed_code_bytes"] == UNKNOWN else
               f"{s['indexed_code_bytes']:,} / {total:,} B ({s['indexed_code_pct_bytes']:.4f}%) "
               f"across {audit['indexed_match_funcs']:,} indexed functions")
    lines = [
        "# Driver: San Francisco · PC 1.04 matching progress", "",
        "Regenerate with `python tools/generate_dashboard.py`. Run `python tools/generate_dashboard.py --validate` to check without writing.",
        "Open [the interactive dashboard](dashboard.html) offline or read [the JSON report](dashboard.json).", "",
        f"- **Indexed code coverage** · {indexed}",
        f"- **Matched-span coverage** · {s['matched_span_bytes']:,} / {total:,} B "
        f"({s['matched_span_pct_bytes']:.4f}%) with relocations masked",
        f"- **Fuzzy coverage** · {s['fuzzy_match_pct_bytes']:.4f}% by weighted span",
        "",
        f"**{s['exact_match_funcs']:,} / {s['native_engine_total_funcs']:,} functions** "
        f"({s['perfect_match_pct_funcs']:.4f}%) · {s['tracked_funcs']:,} tracked · "
        f"{s['landed_tus']} landed source files · {s['landed_subsystems']} subsystems · "
        f"{s['active_bands']} / {len(report['bands'])} active bands", "",
        f"{s['fuzzy_only_funcs']:,} fuzzy-only functions ({s['fuzzy_only_bytes']:,} B). "
        f"Weighted fuzzy coverage totals {s['fuzzy_weighted_bytes']:,} B.", "",
        "## Span reconciliation", "",
        "The denominator sums Reflections engine code in the TU atlas within the PE `.text` section. "
        "The landing gate compares original spans with relocation fields masked. "
        "Remaining counts subtract landed spans and functions from atlas totals.", "",
    ]
    if s["indexed_code_bytes"] != UNKNOWN:
        basis = (f"The {audit['index']} index agrees with the atlas in every native band." if audit["index"] else
                 "Indexed sizes come from landing records and the boundary ledger. No local index was available.")
        lines += [f"{basis} {audit['size_overrides']} `SIZE` annotations account for "
                  f"{audit['byte_delta']:+,} B net.", "",
                  "| Component | Bytes |", "|---|---:|", f"| Indexed code | {s['indexed_code_bytes']:,} |"]
        if audit["switch_table_bytes"] != UNKNOWN:
            lines += [f"| Switch-table data ({audit['switch_table_count']} tables) | +{audit['switch_table_bytes']:,} |",
                      f"| Switch-table alignment | +{audit['switch_alignment_bytes']:,} |",
                      f"| Internal alignment gaps | +{audit['gap_bytes']:,} |",
                      f"| Additional code beyond indexed sizes | +{audit['code_extension_bytes']:,} |",
                      f"| Tail exclusions | −{audit['tail_exclusion_bytes']:,} |"]
        else:
            lines += ["| Switch-table data, alignment, gaps, code extensions and tail exclusions | unknown |"]
        lines += [f"| Unindexed functions ({audit['unindexed_funcs']}) | +{audit['unindexed_bytes']:,} |",
                  f"| **Matched spans** | **{s['matched_span_bytes']:,}** |", ""]
        if audit["unindexed_vas"]:
            lines += ["Unindexed entries · " + " ".join(f"`{a}`" for a in audit["unindexed_vas"]),
                      " · ".join(f"`{p}`" for p in audit["unindexed_files"]), ""]
    else:
        lines += ["Indexed sizes, switch-table data, alignment, gaps, code extensions, tail exclusions and "
                  "unindexed spans are unknown without an index or boundary ledger.", ""]
    lines += [
        *audit_markdown(report),
        "## Native bands", "",
        "| Band | Area | Functions | Left | Func % | Span B | Left | Span % | Mean B |",
        "|---|---|---:|---:|---:|---:|---:|---:|---:|",
    ]
    for b in report["bands"]:
        lines.append(f"| {b['id']} | {b['name']} | {b['matched_funcs']:,} / {b['total_funcs']:,} | "
                     f"{b['remaining_funcs']:,} | {b['function_pct']:.2f}% | {b['matched_bytes']:,} / "
                     f"{b['total_bytes']:,} | {b['remaining_bytes']:,} | {b['byte_pct']:.2f}% | {b['average_bytes']:.1f} |")
    lines += [
        "", "## Estimated remaining difficulty by native subsystem", "",
        report["difficulty_method"], "",
        "| Band | Subsystem | Functions left | Bytes left | Mean left (B) | ≥ 512 B | Heuristic points |",
        "|---|---|---:|---:|---:|---:|---:|",
    ]
    for b in report["bands"]:
        d = b["difficulty"]
        lines.append(f"| {b['id']} | {b['name']} | {b['remaining_funcs']:,} | {b['remaining_bytes']:,} | "
                     f"{d['remaining_mean_bytes']:.2f} | {d['unmatched_large_funcs']} | {d['heuristic_points']:,.2f} |")
    lines += [
        "", "## Largest matches and next clusters", "",
        "Candidate windows span 4 KiB and exclude tracked VAs. Indexed windows rank by the number of functions "
        "up to 256 B, then total bytes. With symbols alone they rank by entry count. These are leads for review.", "",
        "| Band | Largest landed functions | Candidates by address window |", "|---|---|---|",
    ]
    for b in report["bands"]:
        top = "<br>".join(f"`{t['name']}` ({t['bytes']} B)" for t in b["largest"])
        leads = "<br>".join(f"`{c['first_va']}–{c['last_va']}` · {c['candidate_funcs']} funcs · `{c['name']}`"
                             for c in b["clusters"])
        lines.append(f"| {b['id']} | {top or '—'} | {leads or '—'} |")
    lines += [
        "", "## Subsystems and translation units", "",
        "Counts show `SIZE` annotations and C++ token occurrences in source files. "
        "Log references point to lines in [REMATCH.md](../docs/REMATCH.md).", "",
        "| Subsystem / source | Functions | Bytes | SIZE | volatile | _ReadWriteBarrier | noinline | Log |",
        "|---|---:|---:|---:|---:|---:|---:|---|",
    ]
    for group in report["subsystems"]:
        for row in [group, *group["tus"]]:
            title = f"**{group['name']}**" if row is group else f"`{Path(row['file']).name}`"
            flags = " | ".join(str(row["indicators"][k]) for k in FLAGS)
            links = ", ".join(f"[{n}](../docs/REMATCH.md#L{n})" for n in row.get("rematch_lines", []))
            lines.append(f"| {title} | {row['matched_funcs']:,} | {row['matched_bytes']:,} | {flags} | {links} |")
    lines += ["", "## Verification and integration by source file", "",
              "Outcome counts cover masked-exact functions. External names and collisions may affect several files. "
              "The global counts deduplicate names.", "",
              "| Source | Verified | Unproven | Failed | Unknown | CI | /W3 | LNK2005 | Unresolved |",
              "|---|---:|---:|---:|---:|---|---:|---:|---:|"]
    for group in report["subsystems"]:
        for tu in group["tus"]:
            outcomes = " | ".join(str(v["funcs"]) for v in tu["relocations"].values())
            ci = tu["ci"]
            lines.append(f"| `{tu['file'][11:]}` | {outcomes} | {ci['readiness'].replace('_', ' ')} | "
                         f"{ci['warning_count']} | {ci['lnk2005_count']} | {ci['unresolved_total']} |")
    lines += ["", "## Progress by commit", "",
              "| Milestone | Date | Commit | Functions | Δ funcs | Bytes | Δ bytes |",
              "|---|---|---|---:|---:|---:|---:|"]
    for h in report["history"]:
        df = "—" if h["delta_funcs"] is None else f"{h['delta_funcs']:+,}"
        db = "—" if h["delta_bytes"] is None else f"{h['delta_bytes']:+,}"
        lines.append(f"| {h['label']} | {h['date']} | `{h['commit'][:8]}` | {h['matched_funcs']:,} | "
                     f"{df} | {h['matched_bytes']:,} | {db} |")
    if not report["history"]:
        lines.append("\nGit history unavailable.")
    lines += ["", "## Knowledge base", "",
              " · ".join(f"{count:,} {name}" for name, count in report["catalog"].items()) + " records"]
    return "\n".join(lines) + "\n"


def html(report):
    template = Path(__file__).with_name("dashboard_template.html").read_text(encoding="utf-8")
    payload = json.dumps(report, separators=(",", ":"), allow_nan=False).replace("<", r"\u003c")
    return template.replace("<!--REPORT-->", payload)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--root", type=Path, default=ROOT, help="repository to inspect")
    parser.add_argument("--aot-index", type=Path, help="check this AOT index against the atlas")
    parser.add_argument("--reloc-baseline", type=Path, help="relocation snapshot (default: progress/baselines)")
    parser.add_argument("--ci-baseline", type=Path, help="CI snapshot (default: progress/baselines)")
    parser.add_argument("--prev-dashboard", type=Path, help="previous dashboard.json for regression checks")
    capture = parser.add_mutually_exclusive_group()
    capture.add_argument("--verify-baselines", type=Path, nargs=2, metavar=("AUDIT", "CI_REPORT"),
                         help="rebuild both compact baselines in memory and compare all saved values")
    capture.add_argument("--capture-baselines", type=Path, nargs=2, metavar=("AUDIT", "CI_REPORT"),
                         help="compact fresh full-tree audit and CI JSON from this checkout, then exit")
    capture.add_argument("--capture-reloc", type=Path, metavar="AUDIT",
                         help="capture only a fresh full-tree relocation audit, then exit")
    parser.add_argument("--out-dir", type=Path, help="destination directory (default: progress)")
    parser.add_argument("--validate", action="store_true", help="check only unless a destination or format is given")
    for key in ("json", "html", "markdown"):
        parser.add_argument("--" + key, action="store_true", help=f"emit {key} (repeat with other formats)")
    args = parser.parse_args(argv)
    root = args.root.resolve()
    formats = {"json": ("dashboard.json", lambda r: json.dumps(r, indent=2, allow_nan=False) + "\n"),
               "markdown": ("PROGRESS.md", markdown), "html": ("dashboard.html", html)}
    selected = [key for key in formats if getattr(args, key)]
    try:
        if args.verify_baselines:
            require(not (args.out_dir or selected or args.prev_dashboard or args.aot_index),
                    "--verify-baselines is a standalone read-only check")
            verify_baselines(root, args.verify_baselines, args.reloc_baseline, args.ci_baseline)
            print("Both compact baselines match the paired raw evidence and current source inputs.")
            return 0
        if args.capture_baselines or args.capture_reloc:
            require(not args.validate, "capture writes snapshots and cannot be used with --validate")
            capture_baselines(root, args.capture_baselines or [args.capture_reloc])
            return 0
        report = build_report(root, args.aot_index, args.reloc_baseline, args.ci_baseline, args.prev_dashboard)
        s = report["summary"]
        indexed = UNKNOWN if s["indexed_code_bytes"] == UNKNOWN else f"{s['indexed_code_pct_bytes']:.4f}%"
        print(f"Validated {s['exact_match_funcs']:,}/{s['native_engine_total_funcs']:,} functions, "
              f"{indexed} indexed code, {s['matched_span_bytes']:,}/{s['native_engine_total_bytes']:,} bytes, "
              f"{s['matched_span_pct_bytes']:.4f}% matched spans, {s['fuzzy_match_pct_bytes']:.4f}% fuzzy, "
              f"{s['landed_tus']} TUs, {s['landed_subsystems']} subsystems, {len(report['bands'])} bands "
              f"({report['accounting']['index'] or 'atlas + PE only'}).")
        reloc, ci = report["relocations"], report["ci"]
        for label, key in (("Dashboard", "coverage"), ("Verifier", "verifier_coverage")):
            print(f"{label} relocations {reloc['status']} - " + ", ".join(
                f"{v['funcs']:,} {k}" for k, v in reloc[key].items()))
        print(f"CI {ci['status']}, link {ci['link_status']}, regressions {report['regressions']['status']}.")
        if selected or args.out_dir or not args.validate:
            out = args.out_dir or root / "progress"
            out.mkdir(parents=True, exist_ok=True)
            for key in selected or formats:
                name, render = formats[key]
                (out / name).write_text(render(report), encoding="utf-8", newline="\n")
                print(f"Wrote {out / name}")
    except (ValueError, KeyError, TypeError, OSError, AttributeError, IndexError, subprocess.CalledProcessError) as exc:
        print(f"dashboard validation failed: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
