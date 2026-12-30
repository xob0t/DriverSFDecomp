#!/usr/bin/env python3
"""Compile the landed tree on dsf-build and audit x86 COFF link readiness.

    python tools/ci_compile_link_diag.py --check
    python tools/ci_compile_link_diag.py --offline build/ci/snapshot.json --markdown
    python tools/ci_compile_link_diag.py --offline build/ci/snapshot.json --reloc-audit build/relocs/audit.json
    python tools/ci_compile_link_diag.py --check --baseline previous/report.json

--out receives snapshot.json (remote observations), report.json and report.md.
The offline path replays observations only if build inputs are unchanged. The
link probe deliberately omits libraries and an entry point. Expected unresolved
engine/import dependencies do not fail --check. A baseline permits pre-existing
collisions and rejects new unresolved references, missing files and new
/W3 diagnostics per input. Compile failures always fail --check.
Exit 1 indicates a failed check, 2 a tool, transport or input error.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import gzip
import hashlib
import io
from itertools import combinations
import json
import os
from pathlib import Path
import re
import shlex
import subprocess
import sys
import zipfile

if __package__:
    from ._ci_msvc import LINK_FLAGS, SELECTION
    from .match import is_exact_match
else:
    from _ci_msvc import LINK_FLAGS, SELECTION
    from match import is_exact_match


ROOT = Path(__file__).resolve().parents[1]
CONFIG = "builds/compiler-flags.json"
WORKER = "tools/_ci_msvc.py"
ANALYSIS_FILES = ("symbols/functions.jsonl", "symbols/globals.jsonl", "symbols/vtables.jsonl",
                  "builds/tu-atlas.jsonl", "progress/matches.json")


def unique_object(pairs):
    obj = {}
    for key, value in pairs:
        if key in obj:
            raise ValueError(f"duplicate JSON key {key}")
        obj[key] = value
    return obj


def saved_report(data):
    def invalid_number(value):
        raise ValueError(f"invalid JSON number {value}")

    report = json.loads(data, object_pairs_hook=unique_object, parse_constant=invalid_number)
    if not isinstance(report, dict):
        raise ValueError("expected a report object")
    return report


def inputs(root):
    paths, files = [], {}
    for directory in ("decomp/src", "decomp/include", "types/include"):
        for file in (root / directory).rglob("*"):
            if not file.is_file():
                continue
            path = file.relative_to(root).as_posix()
            if directory == "decomp/src" and file.suffix == ".cpp":
                paths.append(path)
            elif directory == "decomp/include" and file.suffix == ".h":
                paths.append(path)
            elif directory == "decomp/src" and file.suffix not in {".h", ".hpp", ".inl", ".inc"}:
                continue
            files[path] = file.read_bytes()
    if not all(any(p.endswith(suffix) for p in paths) for suffix in (".h", ".cpp")):
        raise ValueError("no translation units or standalone headers found")
    for path in (WORKER, CONFIG, "progress/matches.json"):
        files[path] = (root / path).read_bytes()
    digest = hashlib.sha256()
    for path in sorted(files):
        digest.update(path.encode() + b"\0" + hashlib.sha256(files[path].replace(b"\r\n", b"\n")).digest())
    return sorted(paths), files, digest.hexdigest()


def remote(cfg, paths, files, jobs):
    compiler = cfg["compiler"]
    stream = io.BytesIO()
    with zipfile.ZipFile(stream, "w", zipfile.ZIP_DEFLATED) as archive:
        for path, data in files.items():
            archive.writestr(path, data)
        archive.writestr("request.json", json.dumps(dict(cfg=cfg, paths=paths, jobs=jobs)))
    # Only the bootstrap is a shell argument. Sources and paths travel over binary stdin.
    bootstrap = ("import io,sys,zipfile; archive=zipfile.ZipFile(io.BytesIO(sys.stdin.buffer.read())); "
                 f"exec(archive.read('{WORKER}')); run(archive)")
    command = ["ssh", "-T", "-o", "BatchMode=yes", "-o", "ConnectTimeout=15",
               "-o", "ServerAliveInterval=15", os.environ.get("DSF_BUILD_HOST", "dsf-build"),
               shlex.join([compiler["remote_python"], "-c", bootstrap])]
    result = subprocess.run(command, input=stream.getvalue(), capture_output=True, timeout=1800)
    if result.returncode:
        raise RuntimeError(f"SSH/remote exit {result.returncode}: {result.stderr.decode(errors='replace')}")
    return json.loads(gzip.decompress(result.stdout))


def analysis_hashes(root):
    """Fingerprint the local lookup tables independently of the remote build archive."""
    return {name: hashlib.sha256((root / name).read_bytes().replace(b"\r\n", b"\n")).hexdigest()
            for name in ANALYSIS_FILES}


def validate_run(run, label, source=None, *, require_banner=False):
    if not (isinstance(run, dict) and type(run.get("exit")) is int and isinstance(run.get("log"), str)
            and type(run.get("ms")) is int and run["ms"] >= 0):
        raise ValueError(f"invalid worker result for {label}")
    if not source:
        return
    lines = [s.strip() for s in run["log"].splitlines() if s.strip()]
    banners = [s for s in lines if s.casefold().endswith(".cpp") and not MESSAGE.match(s)]
    if len(banners) > 1 or (require_banner and not run["exit"] and not banners):
        raise ValueError(f"wrong compiler input for {label}: {banners}")
    if banners:
        if require_banner and not run["exit"]:
            for line in lines[:lines.index(banners[0])]:
                msg = MESSAGE.match(line)
                if not msg or not msg[3].startswith("D"):
                    raise ValueError(f"wrong compiler input for {label}: {line}")
        banner = banners[0].replace("\\", "/").removeprefix("./").casefold()
        expected = source.casefold()
        if banner not in (expected, expected.rsplit("/", 1)[-1]):
            raise ValueError(f"wrong compiler input for {label}: {banner}")


def validate_compiler_runs(unit, index, compiler, *, baseline=False):
    path = unit["path"]
    header = path.endswith(".h")
    source = f"unit{index:04d}.cpp" if header else path
    # The VC9 worker prints the input even with /nologo. Other captures may
    # lack this banner, and a command-line error can precede input processing.
    vc9 = compiler.get("version", "").startswith("15.")
    for stage in (("w3",) if header else ("compile", "w3")):
        run = unit[stage]
        label = f"{path} /W3" if stage == "w3" else path
        validate_run(run, label, source, require_banner=vc9)
        if not baseline and "diagnostics" not in run and "warnings" not in run:
            continue  # Raw snapshot, before compile_diagnostics.
        parsed = list(diagnostics(run["log"]))
        saved = run.get("diagnostics")
        # Compare the original fields including line numbers. Header dependency
        # annotations depend on old sources and cannot be reproduced here.
        if (not isinstance(saved, list) or len(saved) != len(parsed)
                or any(not isinstance(row, dict) or any(row.get(k) != v for k, v in msg.items())
                       for row, msg in zip(saved, parsed))):
            raise ValueError(f"saved diagnostics disagree with log for {label}")
        counts = Counter(m["code"] for m in parsed if m["level"] == "warning")
        if (run.get("warnings") != dict(counts)
                or any(type(n) is not int for n in run["warnings"].values())):
            raise ValueError(f"saved warning counts disagree with log for {label}")


# I386 COFF field sizes, including data without a worker-recovered address.
# Unknown relocation types still reserve their recorded starting byte.
FIELD_WIDTHS = {1: 2, 2: 2, 6: 4, 7: 4, 9: 2, 10: 2, 11: 4, 12: 4, 13: 1, 20: 4}


def uint32(value):
    return type(value) is int and 0 <= value < 1 << 32


def validate_coff(unit, matches):
    """Check the section, definition and optional worker recovery backing each observation."""
    path, obj = unit["path"], unit["coff"]
    sections = obj["sections"]
    functions, keys, externals = set(), {}, set()
    for d in obj["definitions"]:
        n, value, binding = d["section"], d["value"], d["binding"]
        if not (type(n) is int and -1 <= n <= len(sections) and uint32(value)
                and isinstance(d["name"], str) and d["name"] and (n != 0 or value > 0)
                and binding in ("external", "common", "static") and (binding == "common") == (n == 0)
                and (binding != "static" or n > 0) and type(d["function"]) is bool
                and (n <= 0 or uint32(sections[n - 1]["size"]) and value <= sections[n - 1]["size"])):
            raise ValueError(f"invalid COFF definition in {path}")
        if binding == "external" and n > 0:
            if (n, d["name"]) in externals:
                raise ValueError(f"duplicate external definition in section {n} in {path}")
            externals.add((n, d["name"]))
        keys.setdefault(n, d["name"])
        if d["function"]:
            functions.add((n, value, d["name"]))
    checked = set()
    for n, section in enumerate(sections, 1):
        if not (type(section["index"]) is int and section["index"] == n
                and uint32(section["size"]) and uint32(section["flags"])
                and not section["flags"] & 0x01000000
                and isinstance(section.get("name", ""), str)
                and type(section["relocations"]) is int and 0 <= section["relocations"] < 1 << 16):
            raise ValueError(f"invalid COFF section {n} in {path}")
        if section["flags"] & 0x1000:
            # read_coff uses the first definition in a COMDAT as its key.
            selection = section.get("selection")
            content = section.get("content_id")
            if (selection not in SELECTION.values() or section.get("key") != keys.get(n)
                    or not uint32(section.get("checksum", 0))
                    or ("parent" in section) != (selection == "ASSOCIATIVE")
                    or ("content_id" in section) != (selection == "EXACT_MATCH")
                    or selection == "EXACT_MATCH" and not (
                        isinstance(content, str) and re.fullmatch("[0-9a-f]{64}", content))):
                raise ValueError(f"invalid COMDAT section {n} in {path}")
            if section["selection"] == "ASSOCIATIVE":
                checked.update(section_chain(sections, n, path, checked))
        elif {"selection", "key", "checksum", "parent", "content_id"}.intersection(section):
            raise ValueError(f"unexpected COMDAT metadata in {path}")
    occupied, counts = set(), Counter()
    for name, sites in obj["undefined"].items():
        if not isinstance(name, str) or not name or not isinstance(sites, list):
            raise ValueError(f"invalid undefined symbol in {path}")
        for site in sites:
            n, off, kind = site["section"], site["section_offset"], site["type"]
            if type(kind) is not int or not 0 <= kind <= 0xffff:
                raise ValueError(f"invalid COFF site type for {name} in {path}")
            width = FIELD_WIDTHS.get(kind, 1)
            if not (type(n) is int and 1 <= n <= len(sections) and counts[n] < sections[n - 1]["relocations"]
                    and type(off) is int and 0 <= off <= sections[n - 1]["size"] - width
                    and all((n, off + i) not in occupied for i in range(width))):
                raise ValueError(f"invalid COFF site for {name} in {path}")
            occupied.update((n, off + i) for i in range(width))
            counts[n] += 1
            if not {"caller", "offset", "target"}.intersection(site):
                continue
            caller, delta, target = site.get("caller"), site.get("offset"), site.get("target")
            record = matches.get(caller)
            if not (is_exact_match(record) and record["file"] == path and kind in (6, 20)
                    and type(delta) is int and 0 <= delta <= record["orig_size"] - 4
                    and (n, off - delta, record["symbol"]) in functions
                    and off - delta + record["orig_size"] <= sections[n - 1]["size"]
                    and isinstance(target, str) and re.fullmatch(r"0x[0-9A-F]{8}", target)):
                raise ValueError(f"invalid recovered site for {name} in {path}")


def validate_content_ids(units):
    """Equal EXACT_MATCH digests cover both raw data and all relocation triples."""
    layouts, targets = {}, defaultdict(dict)
    for unit in units:
        obj = unit.get("coff", {})
        ids = {}
        for section in obj.get("sections", ()):
            if section.get("selection") != "EXACT_MATCH":
                continue
            digest = ids[section["index"]] = section["content_id"]
            layout = section["size"], section["relocations"]
            if layouts.setdefault(digest, layout) != layout:
                raise ValueError("inconsistent EXACT_MATCH section layout")
        if not ids:
            continue
        # A local target may be invisible in one object. The union of known
        # fields must still fit a single relocation inventory.
        for name, sites in obj["undefined"].items():
            for site in sites:
                digest = ids.get(site["section"])
                if digest is None:
                    continue
                fields = targets[digest]
                target = site["type"], name
                if (fields.setdefault(site["section_offset"], target) != target
                        or len(fields) > layouts[digest][1]):
                    raise ValueError("inconsistent EXACT_MATCH relocations")
    for fields in targets.values():
        end = 0
        for offset, (kind, _) in sorted(fields.items()):
            if offset < end:
                raise ValueError("overlapping EXACT_MATCH relocations")
            end = offset + FIELD_WIDTHS.get(kind, 1)


def validate_snapshot(data, paths, cfg, matches):
    for key, expected in (("compiler", cfg["compiler"]), ("flags", cfg["flags"]),
                          ("binary_sha256", cfg["sha256"]), ("link_flags", LINK_FLAGS)):
        if data.get(key) != expected:
            raise ValueError(f"stale snapshot, missing or changed {key}")
    if [u["path"] for u in data["units"]] != paths:
        raise ValueError("incomplete or out-of-order build results")
    # The worker numbers the entire sorted request, including standalone headers.
    # Never infer this association from the very LINK log being checked.
    for index, unit in enumerate(data["units"]):
        path = unit["path"]
        validate_compiler_runs(unit, index, cfg["compiler"])
        if path.endswith(".h"):
            if {"compile", "object", "coff"}.intersection(unit):
                raise ValueError(f"standalone header supplied a link object: {path}")
            continue
        if unit["compile"]["exit"]:
            if "coff" in unit:
                raise ValueError(f"failed compile supplied a link object: {path}")
            continue
        if unit.get("object") != f"unit{index:04d}.obj":
            raise ValueError(f"wrong worker object for {path}")
        if "coff" in unit:
            validate_coff(unit, matches)
    validate_content_ids(data["units"])
    if data["link"] is not None:
        validate_run(data["link"], "LINK")


def snapshot(root, jobs, offline=None):
    paths, files, digest = inputs(root)
    tables = analysis_hashes(root)
    cfg = json.loads(files[CONFIG])
    if offline:
        data = saved_report(offline.read_bytes())
        recorded = data.get("analysis_sha256")
        if not isinstance(recorded, dict):
            raise ValueError("stale snapshot, missing analysis fingerprints, recapture without --offline")
        if recorded != tables:
            changed = sorted(k for k in tables.keys() | recorded.keys() if tables.get(k) != recorded.get(k))
            raise ValueError("stale snapshot, missing or changed analysis inputs: " + ", ".join(changed))
        if data["input_sha256"] != digest:
            raise ValueError("stale snapshot, build inputs changed")
    else:
        data = remote(cfg, paths, files, jobs)
        if analysis_hashes(root) != tables:
            raise ValueError("analysis inputs changed during build, rerun the probe")
        data.update(input_sha256=digest, analysis_sha256=tables, compiler=cfg["compiler"], flags=cfg["flags"],
                    binary_sha256=cfg["sha256"])
    validate_snapshot(data, paths, cfg, saved_report(files["progress/matches.json"])["functions"])
    return data


MESSAGE = re.compile(r"^(?:(.*?)\s*:\s*)?(?:Command line\s+)?(fatal error|error|warning)\s+([A-Z]+\d+)\s*:\s*(.*)$")
LINK_DIAGNOSTIC = re.compile(r"\b(?:warning|error)\s+LNK\d+\b", re.I)


def diagnostics(log):
    for line in log.splitlines():
        match = MESSAGE.match(line.strip())
        if match:
            location, level, code, text = match.groups()
            yield dict(location=(location or "").replace("\\", "/"), level=level,
                       code=code, message=text)


def dependency(message, source_line=""):
    """VC9 often diagnoses the *following* token for an unknown type or macro."""
    code, text = message["code"], message["message"]
    if code == "C1083" and "include" in text.lower():
        return "missing_include"
    if code in {"C2027", "C2079", "C2504"}:
        return "incomplete_type"
    identifier = re.search(r"'([a-zA-Z_]\w*)'", text)
    if (code in {"C1017", "C1189", "C4002", "C4003", "C4668"}
            or "macro" in text.lower()
            or (identifier and re.fullmatch(r"[A-Z_][A-Z0-9_]+", identifier[1]))
            or re.match(r"\s*[A-Z_][A-Z0-9_]+\s*\(", source_line)):
        return "macro_dependency"
    if code in {"C2143", "C2146", "C2061", "C2501", "C4430", "C2653"}:
        return "forward_declaration" if "*" in source_line or "&" in source_line else "missing_type"
    if code in {"C2065", "C3861", "C2039", "C2873"}:
        return "missing_declaration"
    return "other"


def compile_diagnostics(root, unit):
    header = unit["path"].endswith(".h")
    lines = None
    for mode in ("compile", "w3"):
        if mode not in unit:
            continue
        run = unit[mode]
        run["diagnostics"] = list(diagnostics(run["log"]))
        for msg in run["diagnostics"]:
            if header and (msg["level"] != "warning" or msg["code"] in {"C4002", "C4003", "C4668"}):
                location = re.match(r"(.+)\((\d+)\)$", msg["location"])
                line = ""
                if location and location[1] == unit["path"]:
                    if lines is None:
                        lines = (root / unit["path"]).read_text(encoding="utf8", errors="replace").splitlines()
                    if 0 < int(location[2]) <= len(lines):
                        line = lines[int(location[2]) - 1].strip()
                msg.update(dependency=dependency(msg, line), source=line)
        run["warnings"] = dict(Counter(m["code"] for m in run["diagnostics"] if m["level"] == "warning"))


def collision(entries):
    """Strong definitions override common symbols. Static symbols never enter this index."""
    strong = [s for s in entries if s["binding"] != "common"]
    if len(strong) < 2:
        return False
    selections = {s.get("selection") for s in strong}
    if None in selections or "NODUPLICATES" in selections:
        return True
    if selections == {"SAME_SIZE"}:
        return len({s["size"] for s in strong}) > 1
    if selections == {"EXACT_MATCH"}:
        return len({s["content_id"] for s in strong}) > 1
    return len(selections) > 1 and selections != {"ANY", "LARGEST"}


def symbol_index(units):
    providers, refs = defaultdict(list), defaultdict(dict)
    for unit in units:
        path = unit["path"]
        obj = unit.get("coff")
        if not obj:
            continue
        for symbol in obj["definitions"]:
            if symbol["binding"] == "static":
                continue
            n = symbol["section"]
            section = obj["sections"][n - 1] if n > 0 else {}
            entry = dict(path=path, binding=symbol["binding"], section=n)
            for field in ("selection", "size", "content_id"):
                if field in section:
                    entry[field] = section[field]
            providers[symbol["name"]].append(entry)
        weak_defaults = set(obj.get("weak", {}).values())
        for name, sites in obj["undefined"].items():
            # A weak external's auxiliary record names a fallback symbol.
            # Its mere presence in the symbol table isn't a direct use.
            if not sites and name in weak_defaults:
                continue
            refs[name][path] = sites
    return providers, refs


def alias_index(units):
    aliases = defaultdict(list)
    for unit in units:
        for kind in ("alternatename", "weak"):
            for name, target in unit.get("coff", {}).get(kind, {}).items():
                aliases[name].append(dict(alias=name, target=target, kind=kind, path=unit["path"]))
    return aliases


def resolve_alias(name, providers, aliases):
    """Search fallback names only when no direct definition exists. Keep the original reference."""
    seen, chain = set(), []
    while name not in providers and name in aliases and name not in seen:
        seen.add(name)
        rules = aliases[name]
        chain.extend(rules)
        targets = {r["target"] for r in rules}
        if len(targets) != 1:
            break  # conflicting fallbacks cannot establish a provider
        name = targets.pop()
    return providers.get(name), chain


def symbol_key(name):
    """Conservative lookup key for simple x86 C and C++ decorations."""
    if not name.startswith("?"):
        return re.sub(r"@\d+$", "", name.lstrip("_@"))
    prefix = name.split("@@", 1)[0]
    if prefix.startswith("??_7"):
        return "vftable_" + prefix[4:]
    if prefix.startswith(("??0", "??1")):
        return prefix[3:] + ("_Ctor" if prefix[2] == "0" else "_Dtor")
    return "_".join(reversed(prefix[1:].split("@")))


OWNERS = ("internal", "external", "unknown")
COVERAGE_LABELS = {
    "complete_single_target": "Complete, single target",
    "partial": "Partial, single observed target",
    "mixed": "Mixed targets",
    "name_only": "Name only",
}


def site_coverage(refs):
    """Count recorded COFF sites before any name-based candidate lookup."""
    sites = sum(len(entries) for entries in refs.values())
    counts = Counter(s["target"] for entries in refs.values() for s in entries if "target" in s)
    covered = sum(counts.values())
    if not counts:
        status = "name_only"
    elif len(counts) > 1:  # A conflict matters even when some sites lack targets.
        status = "mixed"
    elif covered < sites:
        status = "partial"
    else:
        status = "complete_single_target"
    return dict(status=status, sites=sites, sites_with_target=covered, by_target=dict(sorted(counts.items())))


# Byte-exact VC9 SP1 libcmt.lib (SHA-256 bd9700d1...) full-section placements in PC 1.04
# Driver.exe verified via tools/verify_crt.py scan (unique placements, all relocation edges):
#   0x00C28780 = ??2@YAPAXI@Z  (operator new, 101 B, 11/11 edges)
#   0x00C2875A = ??3@YAXPAX@Z  (operator delete, 11 B -> _free 0x00C28F7F)
#   0x00C27A03 = ??_U@YAPAXI@Z (operator new[], 11 B -> ??2@YAPAXI@Z 0x00C28780)
#   0x00C296F2 = ??_V@YAXPAX@Z (operator delete[], 11 B -> ??3@YAXPAX@Z 0x00C2875A)
PROVEN_CRT_OPERATOR_VAS = frozenset({
    "0x00C28780",
    "0x00C2875A",
    "0x00C27A03",
    "0x00C296F2",
})
MIDDLEWARE_NAME_RE = re.compile(r"^[?_]luaL?_|MmDk|Quazal|Hermes|Havok|@AK@@|\?AK_", re.I)
MIDDLEWARE_TARGET_RE = re.compile(
    r"^(?:luaL?_|MmDk|Quazal|Hermes|Havok|AK::|AK_)"
    r"|:(?:MmDk|QuazalHermes|Quazal|Hermes|Wwise|OrbitMg|UbisoftGear)",
    re.I,
)


def classify_unresolved(name, targets):
    if any("landed_symbol" in t for t in targets):
        return "matched_va_mismatch"
    if any(t.get("category") == "reflections-engine" for t in targets):
        # Even one native VA needs investigation, including mixed-target names.
        return "unmatched_native"
    if (name.startswith(("__imp_", "_imp__", "_lua_", "_luaL_"))
            or name in {"__fltused", "__tls_index", "__tls_array", "__purecall", "__chkstk",
                        "_memcpy", "_memset", "_memmove", "_malloc", "_free", "_printf"}
            or name.split("@@", 1)[0].endswith("@std")
            or any(t.get("category") in {"middleware", "runtime-crt", "compiler-generated"}
                   for t in targets)):
        return "import"
    if not targets and re.search(
            r"Anchor|Shim|OpaqueExternal|DummyVMethod|VaListHelper|^\?(?:v?slot\d+|mc\d+_\d+)@",
            name, re.I):
        return "synthetic"
    # Declaration-only virtuals and globals need investigation. Do not
    # invent a VA or pretend that a candidate proves ABI compatibility.
    return "unmatched_native"


def refine_ownership_from_relocations(kb, providers, report, evidence):
    """Upgrade name-only/candidate ownership when paired reloc verification corroborates one VA.

    Leaves COFF-derived targets, evidence, coverage and category untouched so
    baseline validation and COFF invariants remain unchanged. Only upgrades when
    the verifier join has zero unjoined/disagreeing/unobserved sites and every
    COFF site of the symbol is corroborated at a single PC 1.04 VA.
    """
    counts = evidence["summary"]["ci_targets"]
    if evidence["unjoined"] or counts["disagree"] or counts["unobserved"]:
        return False
    changed = False
    for name, record in report["unresolved"].items():
        if (record.get("estimated_owner") != "unknown"
                or record.get("ownership_reason") not in {"unique_name_candidate", "name_only"}):
            continue
        detail = evidence["unresolved"].get(name)
        if not detail:
            continue
        support = detail.get("target_support", {})
        bases = detail.get("bases", ())
        if (detail.get("coverage") != "full" or detail.get("total_sites", 0) <= 0
                or support.get("state") != "corroborated" or len(bases) != 1):
            continue
        target = kb.describe(bases[0], providers)
        category = classify_unresolved(name, [target])
        owner, reason = estimate_ownership(name, category, "relocation", [target],
                                           getattr(kb, "by_va_meta", None))
        if owner != "unknown":
            record["estimated_owner"] = owner
            record["ownership_reason"] = reason
            changed = True
    return changed

def estimate_ownership(name, category, evidence, targets, target_meta=None):
    """Apply the heuristics in research/verification-ef8d561.md independently of the gate."""
    addresses = {t["va"] for t in targets}
    if evidence == "relocation" and addresses == {"0x01224910"}:
        return "external", "msvc_raise_handler"
    if evidence == "relocation" and addresses == {"0x00598590"}:
        return "unknown", "shared_empty_return"
    if category == "import":
        if name in {"__fltused", "__purecall", "__tls_array", "__tls_index",
                    "?_Xran@_String_base@std@@SAXXZ"}:
            return "external", "runtime_symbol"
        if name.startswith("__imp_"):
            return "external", "import_pointer"
        if MIDDLEWARE_NAME_RE.search(name):
            return "external", "middleware_symbol"
        if evidence == "relocation" and targets:
            if addresses <= PROVEN_CRT_OPERATOR_VAS and all(t.get("band") == "TU-37" for t in targets):
                return "external", "crt_symbol"
            if any(t.get("band") == "TU-37" for t in targets) and (
                    "@std@@" in name or name.startswith("_") and not name.startswith("_GameAllocator")):
                return "external", "crt_symbol"
            if all(t.get("category") == "middleware" for t in targets):
                def confirmed_middleware(target):
                    meta = (target_meta or {}).get(target["va"], {})
                    labels = [target.get("name", ""), meta.get("subsystem", ""), *meta.get("aliases", ())]
                    return any(label and MIDDLEWARE_TARGET_RE.search(label) for label in labels)
                if all(confirmed_middleware(t) for t in targets):
                    return "external", "middleware_symbol"
        return "unknown", "unconfirmed_import" if evidence == "relocation" else evidence
    if category == "synthetic":
        return "unknown", "synthetic_name"
    if evidence != "relocation":
        return "unknown", evidence
    if targets and all(t.get("kind") in ("global", "vtable") or
                       t.get("kind") == "function" and t.get("category") == "reflections-engine"
                       for t in targets):
        return "internal", "registered_engine_or_data"
    if any("kind" not in t and "band" not in t for t in targets):
        return "unknown", "unregistered_target_outside_atlas"
    if any("kind" not in t for t in targets):
        return "unknown", "unregistered_target_in_atlas"
    return "unknown", "unconfirmed_target"


class Knowledge:
    def __init__(self, root):
        self.matched = {va: record for va, record in
                        json.loads((root / "progress/matches.json").read_bytes())["functions"].items()
                        if is_exact_match(record)}
        self.by_va, self.by_va_meta, self.by_name = {}, {}, defaultdict(set)
        for file in ("functions", "globals", "vtables"):
            with (root / f"symbols/{file}.jsonl").open(encoding="utf8") as stream:
                for line in stream:
                    if not line.strip():
                        continue
                    row = json.loads(line)
                    va = row["va"]
                    self.by_va[va] = dict(kind=row["kind"], name=row["name"])
                    self.by_va_meta[va] = dict(subsystem=row.get("subsystem", ""),
                                               aliases=tuple(row.get("aliases", ())))
                    for name in [row["name"], *row.get("aliases", [])]:
                        self.by_name[name].add(va)
        self.landed = {}
        for va, record in self.matched.items():
            self.by_name[symbol_key(record["symbol"])].add(va)
            self.landed[(record["file"], record["symbol"])] = va
        self.bands = [json.loads(line) for line in (root / "builds/tu-atlas.jsonl").read_text(
            encoding="utf8").splitlines() if line.strip()]

    def describe(self, va, providers):
        detail = dict(va=va, **self.by_va.get(va, {}))
        for band in self.bands:
            if band["start_va"] <= va < band["end_va"]:
                detail.update(band=band["band_id"], category=band["category"])
                break
        if va in self.matched:
            record = self.matched[va]
            symbol = record["symbol"]
            detail.update(landed_symbol=symbol, landed_file=record["file"],
                          exported=any(p["path"] == record["file"] for p in providers.get(symbol, [])))
        return detail

    def unresolved(self, name, refs, providers):
        coverage = site_coverage(refs)
        addresses = coverage["by_target"].keys()
        evidence = "relocation" if addresses else "name_only"
        if not addresses:
            candidates = self.by_name.get(symbol_key(name), set())
            if len(candidates) == 1:
                addresses, evidence = candidates, "unique_name_candidate"
        targets = [self.describe(va, providers) for va in sorted(addresses)]
        for target in targets:
            if "landed_symbol" in target:
                if target["landed_symbol"] == name:
                    target["mismatch"] = "not_exported"
                elif symbol_key(target["landed_symbol"]) == symbol_key(name):
                    target["mismatch"] = "decoration"
                else:
                    target["mismatch"] = "name"
                target["same_tu"] = target["landed_file"] in refs
        category = classify_unresolved(name, targets)
        owner, reason = estimate_ownership(name, category, evidence, targets, getattr(self, "by_va_meta", None))
        return dict(category=category, evidence=evidence, targets=targets, referrers=sorted(refs),
                    estimated_owner=owner, ownership_reason=reason, coverage=coverage)


def unresolved_diagnostics(unresolved):
    ownership = {owner: dict(names=0, pairs=0, sites=0) for owner in OWNERS}
    unknown = Counter()
    matched = {status: dict(names=0, sites=0, sites_with_target=0) for status in COVERAGE_LABELS}
    for item in unresolved.values():
        owner, coverage = item["estimated_owner"], item["coverage"]
        counts = ownership[owner]
        counts["names"] += 1
        counts["pairs"] += len(item["referrers"])
        counts["sites"] += coverage["sites"]
        if owner == "unknown":
            unknown[item["ownership_reason"]] += 1
        if item["category"] == "matched_va_mismatch":
            row = matched[coverage["status"]]
            row["names"] += 1
            row["sites"] += coverage["sites"]
            row["sites_with_target"] += coverage["sites_with_target"]
    totals = {key: sum(row[key] for row in matched.values())
              for key in ("names", "sites", "sites_with_target")}
    return dict(estimated_ownership=ownership, unknown_reasons=dict(sorted(unknown.items())),
                matched_coverage=dict(by_status=matched, **totals))


def link_name(symbol):
    # MSVC prints either a C symbol or "undecorated signature" (decorated).
    match = re.fullmatch(r'"[^"]+" \(([^()\s"]+)\)|([^()\s"]+)', symbol)
    return (match[1] or match[2]) if match else None


def recovered_link_callers(obj, name, matches):
    """Collect possible LINK callers without letting a raw site erase recovered evidence."""
    sites = obj.get("undefined", {}).get(name)
    if not sites:
        return None
    callers = set()
    for site in sites:
        if "caller" in site and matches is not None:
            callers.add(matches[site["caller"]]["symbol"])
            continue
        n, off = site["section"], site["section_offset"]
        functions = [d for d in obj["definitions"]
                     if d.get("function") and d["section"] == n and d["value"] <= off]
        if "caller" in site:
            # A standalone report still identifies the recovered function start.
            start = off - site["offset"]
        else:
            # Use the preceding function start in this section, retaining aliases.
            start = max((d["value"] for d in functions), default=None)
        callers.update(d["name"] for d in functions if d["value"] == start)
    return callers


def check_link(link, duplicates, unresolved, units=None, matches=None):
    """Cross-check decorated names and referring objects independently of totals."""
    if link is None:
        return ["no objects available to link"]
    errors = []
    for line in link["log"].splitlines():
        markers = LINK_DIAGNOSTIC.findall(line)
        if markers and (len(markers) != 1 or not MESSAGE.match(line.strip())):
            errors.append(f"LINK malformed diagnostic: {line}")
    seen = {"LNK2005": set(), "unresolved": set()}
    objects, pairs, totals = {}, set(), []
    functions, coff, reported = {}, {}, defaultdict(set)

    def source(label):
        obj = label.replace("\\", "/").rsplit("/", 1)[-1].casefold()
        return objects.get(obj, f"<unknown object {obj}>")

    if units is not None:
        for u in units:
            if "coff" not in u:
                continue
            if not isinstance(u.get("object"), str):
                raise ValueError(f"invalid object name for {u['path']}")
            obj = u["object"].replace("\\", "/").rsplit("/", 1)[-1].casefold()
            if not obj or obj in objects:
                raise ValueError(f"missing or duplicate link object for {u['path']}")
            objects[obj] = u["path"]
            coff[u["path"]] = u["coff"]
            functions[u["path"]] = {d["name"] for d in u["coff"].get("definitions", []) if d.get("function")}
    codes = Counter()
    for msg in diagnostics(link["log"]):
        code, text = msg["code"], msg["message"]
        codes[code] += 1
        if code in {"LNK2001", "LNK2019"}:
            prefix = "unresolved external symbol "
            symbol, separator, suffix = text.removeprefix(prefix).partition(" referenced in function")
            if not text.startswith(prefix) or (code == "LNK2001" and separator):
                errors.append(f"LINK malformed {code} in {msg['location']}: {text}")
                continue
            caller = link_name(suffix[1:]) if suffix.startswith(" ") else None
            if code == "LNK2019" and not caller:
                errors.append(f"LINK {code} missing or malformed caller in {msg['location']}: {text}")
            group = "unresolved"
        elif code == "LNK2005":
            symbol, _, other = text.partition(" already defined in ")
            if not other:
                errors.append(f"LINK malformed {code} in {msg['location']}: {text}")
                continue
            group = code
        elif code == "LNK1120":
            match = re.fullmatch(r"([0-9]+) unresolved externals?", text)
            totals.append(int(match[1]) if match and msg["level"] == "fatal error" else None)
            continue
        elif code == "LNK1169":
            if (msg["level"] != "fatal error" or codes[code] > 1
                    or text != "one or more multiply defined symbols found"):
                errors.append("LINK invalid or repeated fatal LNK1169")
            continue
        else:
            if msg["level"] != "warning":
                errors.append(f"{code} {text}")
            continue
        name = link_name(symbol)
        if not name:
            errors.append(f"LINK malformed {code} symbol in {msg['location']}: {symbol}")
            continue
        seen[group].add(name)
        if msg["level"] != "error":
            errors.append(f"LINK unexpected severity for {code} {name}")
        if units is None:
            continue
        path = source(msg["location"])
        if group == "unresolved":
            pairs.add((path, name))
            if not caller or path not in functions:
                continue
            if caller not in functions[path]:
                errors.append(f"LINK {code} {name} unknown caller {caller} in {path}")
            elif name in unresolved and unresolved[name]["referrers"] == [path]:
                # For shared names LINK may choose a different representative function.
                candidates = recovered_link_callers(coff[path], name, matches)
                if candidates is not None and caller not in candidates:
                    errors.append(f"LINK {code} {name} caller {caller} in {path} disagrees with "
                                  f"COFF callers: {', '.join(sorted(candidates))}")
        elif name in duplicates:
            peer = source(other)
            entries = [e for e in duplicates[name] if e["path"] in (path, peer) and e["binding"] != "common"]
            if path == peer or {e["path"] for e in entries} != {path, peer} or not collision(entries):
                errors.append(f"LINK LNK2005 {name} invalid provider pair: {path}, {peer}")
            else:
                reported[name].add((path, peer))
    link["codes"] = dict(codes)
    if codes.get("LNK1169") and (not duplicates or not seen["LNK2005"]):
        errors.append("LNK1169 without duplicate definitions")
    if totals != ([len(seen["unresolved"])] if seen["unresolved"] else []):
        errors.append(f"LNK1120 totals {totals} disagree with {len(seen['unresolved'])} unresolved names")
    if units is not None:
        for name in sorted(seen["LNK2005"] & duplicates.keys()):
            # LINK may select just one member of a coalescible COMDAT group.
            mandatory = {e["path"] for e in duplicates[name] if e["binding"] != "common"
                         and e.get("selection") in (None, "NODUPLICATES")}
            missing = mandatory - {path for pair in reported[name] for path in pair}
            if missing:
                errors.append(f"LINK LNK2005 {name} missing providers: {', '.join(sorted(missing))}")
            # Optional COMDAT providers cannot split the mandatory providers among owners.
            owners = {peer for path, peer in reported[name] if path in mandatory or peer in mandatory}
            if len(owners) > 1:
                errors.append(f"LINK LNK2005 {name} inconsistent owners: {', '.join(sorted(owners))}")
        expected = {(path, name) for name, item in unresolved.items() for path in item["referrers"]}
        link["unresolved_pairs"] = len(pairs)
        for label, delta in (("missing", expected - pairs), ("unexpected", pairs - expected)):
            if delta:
                details = ", ".join(f"{path} {name}" for path, name in sorted(delta))
                errors.append(f"LINK {label} unresolved pairs ({len(delta)}): {details}")
    for group, expected in (("LNK2005", duplicates), ("unresolved", unresolved)):
        diff = seen[group] ^ set(expected)
        if diff:
            errors.append(f"COFF/link disagreement on {group} ({len(diff)}): {', '.join(sorted(diff))}")
    if link["exit"] and not (codes["LNK1120"] or codes["LNK1169"]):
        errors.append(f"link probe failed unexpectedly (exit {link['exit']})")
    # The Linux worker sees the low byte. Generic failure (1) occurs in
    # older fixtures. Keep full Windows error codes valid as well.
    fatal = [n for n in (1120, 1169) if codes[f"LNK{n}"]]
    if fatal and link["exit"] not in {1, *fatal, *(n & 255 for n in fatal)}:
        errors.append(f"LINK exit status {link['exit']} disagrees with fatal codes {fatal}")
    if bool(link["exit"]) != bool(duplicates or unresolved):
        errors.append("link exit status disagrees with COFF analysis")
    return errors


def saved_va(value):
    return isinstance(value, str) and re.fullmatch(r"0x[0-9A-F]{8}", value) is not None


def validate_baseline_coff(unit, origins, callers):
    """Validate old worker observations without attributing them to today's matches."""
    path, obj = unit["path"], unit["coff"]
    # Share the snapshot's physical COFF checks (including occupancy across
    # symbols), but keep the historical recovery separate from live progress.
    raw = {}
    for name, sites in obj["undefined"].items():
        if not isinstance(sites, list):
            raise ValueError(f"invalid baseline COFF sites for {name} in {path}")
        raw[name] = [{k: s[k] for k in ("section", "section_offset", "type")} for s in sites]
    validate_coff(dict(unit, coff=dict(obj, undefined=raw)), {})

    starts = {(d["section"], d["value"]) for d in obj["definitions"] if d["function"]}
    for name, sites in obj["undefined"].items():
        for site in sites:
            if not {"caller", "offset", "target"}.intersection(site):
                continue
            caller, delta = site.get("caller"), site.get("offset")
            if not (saved_va(caller) and saved_va(site.get("target")) and site["type"] in (6, 20)
                    and type(delta) is int and delta >= 0):
                raise ValueError(f"invalid baseline recovered site for {name} in {path}")
            start = (site["section"], site["section_offset"] - delta)
            origin = (path, *start)
            if (start not in starts or origins.setdefault(caller, origin) != origin
                    or callers.setdefault(origin, caller) != caller):
                raise ValueError(f"inconsistent baseline caller for {name} in {path}")


def validate_baseline_targets(name, item, refs, *, require_coverage):
    coverage = site_coverage(refs)
    recovered = sorted(coverage["by_target"])
    targets = item.get("targets")
    if (not isinstance(targets, list)
            or any(not isinstance(t, dict) or not saved_va(t.get("va")) for t in targets)):
        raise ValueError(f"invalid baseline targets for {name}")
    evidence = item.get("evidence")
    if recovered:
        valid = evidence == "relocation" and [t["va"] for t in targets] == recovered
    else:
        valid = ((evidence == "name_only" and not targets)
                 or (evidence == "unique_name_candidate" and len(targets) == 1))
    if not valid:
        raise ValueError(f"baseline targets disagree with COFF for {name}")
    # Anchored legacy reports predate per-target counts.
    if require_coverage or "coverage" in item:
        saved = item.get("coverage")
        if (saved != coverage or type(saved["sites"]) is not int or type(saved["sites_with_target"]) is not int
                or any(type(n) is not int for n in saved["by_target"].values())):
            raise ValueError(f"baseline coverage disagrees with COFF for {name}")


def validate_baseline_providers(name, entries, actual):
    # Compare the full COFF multiset. Order is not evidence of which provider
    # was selected. Historical progress supplies landed_va independently.
    def identity(entry):
        return json.dumps({k: v for k, v in entry.items() if k != "landed_va"}, sort_keys=True)

    if (not isinstance(entries, list) or len(entries) != len(actual)
            or any(not isinstance(e, dict) or "landed_va" in e and not saved_va(e["landed_va"])
                   for e in entries)
            or Counter(map(identity, entries)) != Counter(map(identity, actual))):
        raise ValueError(f"baseline providers disagree with COFF for {name}")


def object_counts(units, providers):
    """Count physical inventory independently of resolution and the link outcome."""
    objects = [u["coff"] for u in units if "coff" in u]
    return dict(headers_failed=sum(bool(u["w3"]["exit"]) for u in units if u["path"].endswith(".h")),
                objects=len(objects), sections=sum(len(o["sections"]) for o in objects),
                comdats=sum("selection" in s for o in objects for s in o["sections"]),
                definitions=sum(len(o["definitions"]) for o in objects), external_names=len(providers))


def validate_baseline(baseline):
    if not (isinstance(baseline, dict) and isinstance(baseline.get("duplicates"), dict)
            and isinstance(baseline.get("unresolved"), dict) and isinstance(baseline.get("units"), list)
            and all(isinstance(u, dict) and "path" in u and "w3" in u for u in baseline["units"])
            and all(isinstance(entries, list) and all(isinstance(e, dict) and "path" in e for e in entries)
                    for entries in baseline["duplicates"].values())
            and all(isinstance(r, dict) and isinstance(r.get("referrers"), list)
                    for r in baseline["unresolved"].values())):
        raise ValueError("--baseline requires a full CI report.json with units, duplicates and unresolved "
                         "referrers. The compact dashboard ci-baseline.json lacks this information.")
    units = baseline["units"]
    paths = [u["path"] for u in units]
    if (not paths or any(not isinstance(p, str) or not p.endswith((".cpp", ".h")) for p in paths)
            or len(set(paths)) != len(paths)):
        raise ValueError("invalid or duplicate baseline input")
    # VC9 identifies a header only by its numbered wrapper. Ordinary TU
    # banners name the input directly, unless two files share a basename.
    if baseline["compiler"].get("version", "").startswith("15."):
        basenames = Counter(Path(p).name.casefold() for p in paths)
        for path, expected in zip(paths, sorted(paths)):
            if path.endswith(".h") or basenames[Path(path).name.casefold()] > 1:
                if path != expected:
                    raise ValueError("ambiguous baseline compiler input disagrees with VC9 worker order")
    summary = baseline.get("summary", {})
    if not isinstance(summary, dict):
        raise ValueError("invalid baseline summary")
    for key, suffix in (("tus", ".cpp"), ("headers", ".h")):
        if type(summary.get(key)) is not int or summary[key] != sum(p.endswith(suffix) for p in paths):
            raise ValueError(f"baseline {key} disagree with unit inventory")
    origins, callers = {}, {}
    warnings = Counter()
    for index, u in enumerate(units):
        path = u["path"]
        validate_compiler_runs(u, index, baseline["compiler"], baseline=True)
        warnings.update(u["w3"]["warnings"])
        if path.endswith(".h"):
            if {"compile", "object", "coff"}.intersection(u):
                raise ValueError(f"baseline header supplied a link object: {path}")
        elif u["compile"]["exit"]:
            if "coff" in u:
                raise ValueError(f"failed baseline compile supplied a link object: {path}")
        elif "coff" not in u:
            raise ValueError(f"missing baseline COFF inventory for {path}")
        else:
            validate_baseline_coff(u, origins, callers)
    validate_content_ids(units)
    if (summary.get("warning_codes") != dict(warnings)
            or any(type(n) is not int for n in summary["warning_codes"].values())
            or type(summary.get("warnings")) is not int or summary["warnings"] != sum(warnings.values())):
        raise ValueError("baseline warning summary disagrees with logs")
    providers, refs = symbol_index(units)
    # Both saved report generations carry the complete COFF summary. Smaller
    # unit inventories may omit it, but any supplied counter must agree.
    full = ("input_sha256" in baseline or "baseline_used" in baseline
            or bool({"sections", "comdats", "definitions", "external_names"} & summary.keys()))
    for key, count in object_counts(units, providers).items():
        if (full or key in summary) and (type(summary.get(key)) is not int or summary[key] != count):
            raise ValueError(f"baseline {key} disagrees with compiler and COFF inventory")
    aliases = alias_index(units)
    resolutions = {name: resolve_alias(name, providers, aliases) for name in refs}
    resolved = {name for name, (entries, _) in resolutions.items() if entries}
    repeated = {name for name, entries in providers.items() if len(entries) > 1}
    duplicates = {name for name in repeated if collision(providers[name])}
    for key, expected in (("resolved", resolved), ("coalescible", repeated - duplicates),
                          ("unresolved", refs.keys() - resolved), ("duplicates", duplicates)):
        if not expected and key not in baseline and key not in summary and not full:
            continue
        saved = baseline.get(key)
        check_count = key in summary or full
        if (not isinstance(saved, dict) or saved.keys() != expected
                or check_count and (type(summary.get(key)) is not int or summary[key] != len(expected))):
            raise ValueError(f"baseline {key} inventory disagrees with COFF")
    for name, entries in baseline.get("coalescible", {}).items():
        validate_baseline_providers(name, entries, providers[name])
    for key in ("resolved", "unresolved"):
        for name, item in baseline.get(key, {}).items():
            if (not isinstance(item, dict) or name not in refs or item.get("referrers") != sorted(refs[name])
                    or (key == "unresolved" and name in resolved)):
                raise ValueError(f"baseline {key} referrers disagree with COFF for {name}")
            entries, chain = resolutions[name]
            if ("aliases" in item) != bool(chain) or item.get("aliases", []) != chain:
                raise ValueError(f"baseline {key} aliases disagree with COFF for {name}")
            if entries:
                validate_baseline_providers(name, item.get("providers"), entries)
            else:
                validate_baseline_targets(name, item, refs[name], require_coverage="matched_coverage" in summary)
    for name, entries in baseline["duplicates"].items():
        validate_baseline_providers(name, entries, providers[name])


def provider_selections(entries):
    return Counter((e["path"], e.get("binding"), e.get("selection")) for e in entries)


def collision_pairs(entries):
    """SAME_SIZE and EXACT_MATCH can change which providers conflict without changing selection."""
    return {tuple(sorted((a["path"], b["path"]))) for a, b in combinations(entries, 2) if collision([a, b])}


def strong_collision(entries):
    return all(e.get("selection") in (None, "NODUPLICATES") for e in entries if e.get("binding") != "common")


def section_chain(sections, n, path="object", checked=()):
    """Walk from a section to its primary COMDAT or an already validated ancestor."""
    chain, seen = [], set()
    while True:
        if (type(n) is not int or not 1 <= n <= len(sections)
                or (chain and sections[n - 1].get("selection") not in SELECTION.values())):
            raise ValueError(f"invalid COMDAT parent {n!r} in {path}")
        if n in seen:
            raise ValueError(f"cyclic COMDAT parent at section {n} in {path}")
        if n in checked:
            return chain
        chain.append(n)
        section = sections[n - 1]
        if section.get("selection") != "ASSOCIATIVE":
            if "parent" in section:
                raise ValueError(f"unexpected COMDAT parent at section {n} in {path}")
            return chain
        seen.add(n)
        n = section.get("parent")


def section_owner(sections, n):
    """Identify the primary COMDAT and every associated child along the path."""
    chain = section_chain(sections, n)
    root = chain.pop()
    primary = sections[root - 1]
    key = primary.get("key")
    unique = key and sum(s.get("key") == key for s in sections) == 1
    owner = f"COMDAT {key!r}" if key else primary["name"]
    if not unique:
        owner = f"section {root} ({owner})"
    if not chain:
        return owner

    # Child roles only need to be unique among siblings under the same parent.
    siblings = Counter((s["parent"], s["name"], s.get("key")) for s in sections
                       if s.get("selection") == "ASSOCIATIVE")
    parts = [owner]
    for index in reversed(chain):
        section = sections[index - 1]
        name, key = section["name"], section.get("key")
        unique = unique and siblings[section["parent"], name, key] == 1
        child = f"{name!r}" + (f" ({key!r})" if key else "")
        parts.append(child if unique else f"section {index} {child}")
    return " / ".join(parts)


def unrecovered_owner(obj, n, offset):
    """Supplement the section anchor with local COFF evidence, never an inferred VA."""
    owner = section_owner(obj["sections"], n)
    section = obj["sections"][n - 1]
    definitions = obj.get("definitions", ())
    preceding = [d for d in definitions if d["section"] == n and d["value"] <= offset and d["name"]]
    if not preceding:
        return owner
    # As in recovered_link_callers, keep aliases and prefer function starts
    # over intervening labels. Data sections can have named definitions too.
    candidates = [d for d in preceding if d["function"]] or preceding
    start = max(d["value"] for d in candidates)
    names = sorted({d["name"] for d in candidates if d["value"] == start})
    if start == 0 and names == [section.get("key")]:
        return owner
    # Only a unique definition can replace a plain section's unstable index.
    # Keep COMDAT ancestry and numbered ambiguous sections intact.
    if ("selection" not in section and len(names) == 1
            and sum(d["name"] == names[0] for d in definitions) == 1):
        owner = f"section {section['name']!r}"
    return f"{owner} ({', '.join(map(repr, names))} at {start:#x})"


def reference_sites(unit, name):
    """Prefer the recovered caller VA and offset over COFF provenance."""
    obj = unit["coff"]
    sites = Counter()
    for s in obj["undefined"][name]:
        if "caller" in s:
            owner, offset = s["caller"], s["offset"]
        else:
            offset = s["section_offset"]
            owner = unrecovered_owner(obj, s["section"], offset)
        sites[owner, offset, s["type"], s.get("target")] += 1
    return sites


def warning_signatures(run):
    # Inserting unrelated lines shifts VC9 line numbers without changing the diagnostic.
    return Counter((m["code"], re.sub(r"\(\d+\)$", "", m["location"]), m["message"])
                   for m in diagnostics(run.get("log", "")) if m["level"] == "warning")


def regressions(report, baseline, landed=()):
    """With a baseline, grandfather specific known collisions, never compile failures."""
    if baseline is not None:
        validate_baseline(baseline)
    failures = []
    old = {u["path"]: u for u in baseline["units"]} if baseline else {}
    current = {u["path"]: u for u in report["units"]}
    tus = {p for p in current if p.endswith(".cpp")}
    missing = (old.keys() - current.keys()) | ({path for path, _ in landed} - tus)
    failures.extend(f"missing input {path}" for path in sorted(missing))
    functions = defaultdict(set)
    for u in report["units"]:
        for stage in (["w3"] if u["path"].endswith(".h") else ["compile", "w3"]):
            if u[stage]["exit"] or any(m["level"] != "warning" for m in u[stage]["diagnostics"]):
                failures.append(f"{u['path']} failed {stage}")
        if u["path"].endswith(".cpp") and not u["compile"]["exit"] and not u.get("coff"):
            failures.append(f"{u['path']} missing object inventory")
        for d in u.get("coff", {}).get("definitions", []):
            if d.get("function") and d["section"] > 0:
                functions[d["name"]].add(u["path"])
    for path, name in sorted(landed):
        if path not in current or not current[path].get("coff") or path in functions[name]:
            continue
        other = ", ".join(sorted(functions[name]))
        failures.append(f"{path} missing landed function {name}" + (f" (defined in {other})" if other else ""))
    for name, entries in report["duplicates"].items():
        previous = baseline["duplicates"].get(name, []) if baseline else []
        if {e["path"] for e in entries} - {e["path"] for e in previous}:
            failures.append(f"LNK2005 {name}")
        elif strong_collision(entries) and not strong_collision(previous):
            failures.append(f"LNK2005 {name} upgraded to strong collision")
        elif provider_selections(entries) - provider_selections(previous):
            failures.append(f"LNK2005 {name} changed provider binding or COMDAT selection")
        else:
            for first, second in sorted(collision_pairs(entries) - collision_pairs(previous)):
                failures.append(f"LNK2005 {name} new provider conflict: {first}, {second}")
    if baseline is not None:
        for u in report["units"]:
            previous = old.get(u["path"], {}).get("w3", {})
            increased = set()
            for code, count in u["w3"]["warnings"].items():
                if count > previous.get("warnings", {}).get(code, 0):
                    failures.append(f"{u['path']} increased /W3 {code} count to {count}")
                    increased.add(code)
            added = warning_signatures(u["w3"]) - warning_signatures(previous)
            for (code, location, message), count in added.items():
                if code not in increased:
                    failures.append(f"{u['path']} new /W3 {code} in {location}: {message} (count {count})")
        for name, record in report["unresolved"].items():
            previous = baseline["unresolved"].get(name, {})
            for path in record["referrers"]:
                if path not in previous.get("referrers", []):
                    failures.append(f"{path} new unresolved external {name}")
                    continue
                added = reference_sites(current[path], name) - reference_sites(old[path], name)
                for (caller, offset, kind, target), count in added.items():
                    failures.append(f"{path} new unresolved site {name} at {caller}+{offset:#x} "
                                    f"(type {kind}, target {target or 'unknown'}, count {count})")
    return failures


def analyze(root, data, baseline=None):
    kb = Knowledge(root)
    units = data["units"]
    for u in units:
        compile_diagnostics(root, u)
    providers, refs = symbol_index(units)
    aliases = alias_index(units)
    for name, entries in providers.items():
        for entry in entries:
            va = kb.landed.get((entry["path"], name))
            if va:
                entry["landed_va"] = va
    repeated = {k: v for k, v in sorted(providers.items()) if len(v) > 1}
    duplicates = {k: v for k, v in repeated.items() if collision(v)}
    unresolved, resolved = {}, {}
    for name, callers in sorted(refs.items()):
        definitions, chain = resolve_alias(name, providers, aliases)
        if definitions:
            record = resolved[name] = dict(referrers=sorted(callers), providers=definitions)
        else:
            record = unresolved[name] = kb.unresolved(name, callers, providers)
        if chain:
            record["aliases"] = chain
    warnings = Counter()
    for u in units:
        warnings.update(u["w3"]["warnings"])
    headers = [u for u in units if u["path"].endswith(".h")]
    summary = dict(
        headers=len(headers), tus=len(units) - len(headers), warnings=sum(warnings.values()),
        warning_codes=dict(warnings), **object_counts(units, providers),
        coalescible=len(repeated) - len(duplicates), duplicates=len(duplicates),
        resolved=len(resolved), unresolved=len(unresolved),
        categories=dict(Counter(u["category"] for u in unresolved.values())),
        matched_evidence=dict(Counter(u["evidence"] for u in unresolved.values()
                                      if u["category"] == "matched_va_mismatch")),
        multiple_targets=sum(len(u["targets"]) > 1 for u in unresolved.values()),
        no_va=sum(not u["targets"] for u in unresolved.values()),
        **unresolved_diagnostics(unresolved),
    )
    coalescible = {name: entries for name, entries in repeated.items() if name not in duplicates}
    report = dict(data, summary=summary, duplicates=duplicates, coalescible=coalescible,
                  resolved=resolved, unresolved=unresolved)
    # A report reused as a snapshot cannot certify a join from a different invocation.
    report.pop("relocation_evidence", None)
    report["failures"] = (check_link(data["link"], duplicates, unresolved, units, kb.matched)
                          + regressions(report, baseline, kb.landed))
    report["baseline_used"] = baseline is not None
    return report


def overview(s):
    return (f"{s['headers'] - s['headers_failed']}/{s['headers']} headers, "
            f"{s['objects']}/{s['tus']} TUs, {s['warnings']} /W3 warnings, "
            f"{s['duplicates']} duplicate symbols, {s['resolved']} resolved and "
            f"{s['unresolved']} unresolved external names")


def ownership_markdown(summary):
    lines = ["## Estimated ownership", "",
             "These estimates describe likely providers. They do not affect the link categories or gate.", "",
             "| Estimated owner | Names | File/name pairs | Recorded sites |", "| --- | ---: | ---: | ---: |"]
    totals = Counter()
    for owner in OWNERS:
        row = summary["estimated_ownership"][owner]
        totals.update(row)
        lines.append(f"| {owner.title()} | {row['names']} | {row['pairs']} | {row['sites']} |")
    lines.append(f"| Total | {totals['names']} | {totals['pairs']} | {totals['sites']} |")
    if summary["unknown_reasons"]:
        lines.extend(["", "| Reason ownership is unknown | Names |", "| --- | ---: |"])
        for reason, count in sorted(summary["unknown_reasons"].items(), key=lambda pair: (-pair[1], pair[0])):
            lines.append(f"| {reason.replace('_', ' ').capitalize()} | {count} |")

    matched = summary["matched_coverage"]
    lines.extend(["", "## Landed VA mismatches", "",
                  "Coverage counts recorded COFF sites with target addresses. A name lookup adds no covered "
                  "sites. Multiple observed targets count as mixed even when some sites lack addresses.", "",
                  "| Coverage | Names | Recorded sites | Sites with targets |", "| --- | ---: | ---: | ---: |"])
    for status, label in COVERAGE_LABELS.items():
        row = matched["by_status"][status]
        lines.append(f"| {label} | {row['names']} | {row['sites']} | {row['sites_with_target']} |")
    lines.extend([f"| Total | {matched['names']} | {matched['sites']} | {matched['sites_with_target']} |", ""])
    return lines


def check_inputs_unchanged(root, report):
    if analysis_hashes(root) != report["analysis_sha256"] or inputs(root)[2] != report["input_sha256"]:
        raise ValueError("CI inputs changed during analysis")


def attach_relocations(root, report, path):
    """Compare saved observations only after both source inventories have been validated."""
    if __package__:
        from . import generate_dashboard as dashboard
        from .ci_reloc_evidence import join_reloc_evidence
    else:
        import generate_dashboard as dashboard
        from ci_reloc_evidence import join_reloc_evidence
    data = path.read_bytes()
    raw = saved_report(data)
    matches = dashboard.load(root / "progress/matches.json")
    records = {int(k, 16): v for k, v in matches["functions"].items()}
    files = {u["path"] for u in report["units"] if u["path"].endswith(".cpp")}
    sha = dashboard.load(root / "builds/pc-1.04.json")["sha256"]
    if report["binary_sha256"] != sha:
        raise ValueError("CI binary does not match PE manifest")
    context = dict(pe_sha256=sha, tu_sha256=dict.fromkeys(files),
                   input_digest=dashboard.relocation_digest(root, files, sha))
    dashboard.compact_reloc(raw, context, records, historical=raw.get("verifier_version") == 3)
    evidence = join_reloc_evidence(report, raw)
    kb = Knowledge(root)
    providers, _ = symbol_index(report["units"])
    if refine_ownership_from_relocations(kb, providers, report, evidence):
        report["summary"].update(unresolved_diagnostics(report["unresolved"]))
        evidence = join_reloc_evidence(report, raw)
    evidence.update(verifier_version=raw["verifier_version"], input_digest=raw["input_digest"],
                    report_sha256=hashlib.sha256(data).hexdigest())
    report["relocation_evidence"] = evidence
    if evidence["unjoined"]:
        report["failures"].append(f"Unjoined verifier observations ({len(evidence['unjoined'])})")
    check_inputs_unchanged(root, report)
    for state in ("disagree", "unobserved"):
        count = evidence["summary"]["ci_targets"][state]
        if count:
            report["failures"].append(f"CI/relocation comparison {state} at {count} recovered sites")


def evidence_markdown(report):
    evidence = report["relocation_evidence"]
    summary = evidence["summary"]
    counts = summary["ci_targets"]
    lines = ["## Saved relocation evidence", "",
             f"Verifier v{evidence['verifier_version']} report SHA-256 `{evidence['report_sha256']}`.",
             f"CI input SHA-256 `{report['input_sha256']}`.", "",
             f"The verifier covers {summary['joined_sites']:,} of {summary['sites']:,} recorded COFF sites. "
             f"Multiple observations occur at {summary['multiple_observation_sites']} sites. "
             f"{len(evidence['unjoined']):,} observations could not be joined. "
             f"Of {summary['ci_target_sites']:,} CI sites with recovered addresses, {counts['agree']:,} agree, "
             f"{counts['disagree']:,} disagree and {counts['unobserved']:,} lack a comparison.", "",
             f"Observations contradict {summary['contradicted_candidates']} of {summary['name_candidates']} "
             f"name-derived candidates, including {summary['contradicted_landed_candidates']} of "
             f"{summary['landed_candidates']} landed candidates. Agreement alone cannot prove ABI compatibility.", "",
             "| Contradicted candidate | Landed | Name-derived VA | Other observed bases |",
             "|---|---|---|---|"]
    for name, entry in evidence["unresolved"].items():
        candidate = entry.get("candidate")
        if candidate and candidate["contradicted"]:
            addresses = ", ".join(f"`{va}`" for va in candidate["contradicting_bases"])
            lines.append(f"| `{name}` | {'yes' if candidate['landed'] else 'no'} | `{candidate['va']}` | {addresses} |")
    return lines + [""]


def markdown(report):
    s = report["summary"]
    categories = s["categories"]
    matched = s["matched_evidence"]
    lines = ["# VC9 compile and link diagnostics", "", overview(s), "",
             f"{s['definitions']} definitions across {s['sections']} sections "
             f"({s['comdats']} COMDATs). {s['external_names']} distinct external definitions. "
             f"{s['coalescible']} repeated names accepted by COMDAT/common rules.", "",
             "The /NODEFAULTLIB /NOENTRY probe includes unreferenced code. "
             "It checks the landed objects without supplying engine or library dependencies.", "",
             "| Unresolved external names | Count |", "| --- | ---: |",
             f"| Landed VA from relocation | {matched.get('relocation', 0)} |",
             f"| Possible landed VA from name alone | {matched.get('unique_name_candidate', 0)} |",
             f"| Remaining native code and data | {categories.get('unmatched_native', 0)} |",
             f"| CRT, Win32 and middleware | {categories.get('import', 0)} |",
             f"| Likely synthetic anchors and shims | {categories.get('synthetic', 0)} |", "",
             f"{s['multiple_targets']} names have multiple target VAs. {s['no_va']} have no VA. "
             "Name-based classifications are provisional. A shared VA does not establish ABI compatibility.", "",
             *ownership_markdown(s),
             *(evidence_markdown(report) if "relocation_evidence" in report else []),
             "## Gate", "", "Baseline comparison" if report["baseline_used"] else "Strict collision check", ""]
    lines.extend(f"- {reason}" for reason in report["failures"])
    if not report["failures"]:
        lines.append("Passed.")
    lines.extend(["", "## Duplicate definitions", ""])
    for name, entries in report["duplicates"].items():
        paths = ", ".join(f"`{e['path']}` ({e.get('selection', 'strong')})" for e in entries)
        lines.append(f"- `{name}` in {paths}")
    lines.extend(["", "## Compilation", "", "| Input | Compile ms | /W3 ms | Warnings | Result |",
                  "| --- | ---: | ---: | ---: | --- |"])
    details = []
    for u in report["units"]:
        run, w3 = u.get("compile", {}), u["w3"]
        state = "failed" if run.get("exit") or w3["exit"] else "ok"
        lines.append(f"| {u['path']} | {run.get('ms', '-')} | {w3['ms']} | "
                     f"{sum(w3['warnings'].values())} | {state} |")
        for stage in ([run] if run.get("exit") else []) + [w3]:
            for msg in stage["diagnostics"]:
                dep = f" ({msg['dependency']})" if msg.get("dependency", "other") != "other" else ""
                details.append(f"- {u['path']} — {msg['location']} {msg['code']}{dep} {msg['message']}")
            if stage["exit"] and not stage["diagnostics"]:
                details.append(f"- {u['path']} — exit {stage['exit']} {stage['log']}")
    lines.extend(["", *details, "", "## Unresolved externals", "",
                  "See report.json for reference sites, matched providers, and full object inventories.", ""])
    for category, count in sorted(s["categories"].items()):
        lines.extend([f"### {category} ({count})", ""])
        for name, record in report["unresolved"].items():
            if record["category"] != category:
                continue
            targets = ", ".join(t["va"] + " " + t.get("landed_symbol", t.get("name", ""))
                                for t in record["targets"])
            coverage = record["coverage"]
            sites = (f"{coverage['sites_with_target']}/{coverage['sites']} sites with targets"
                     if coverage["sites"] else "no recorded sites")
            owner, reason = record["estimated_owner"], record["ownership_reason"]
            if owner == "unknown" and reason != record["evidence"]:
                owner += " due to " + reason.replace("_", " ")
            evidence = record["evidence"]
            if coverage["status"] != "name_only":
                evidence += ", " + COVERAGE_LABELS[coverage["status"]].lower()
            lines.append(f"- `{name}` ({evidence}, {sites}, estimated owner {owner}) {targets}".rstrip())
        lines.append("")
    return "\n".join(lines)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--jobs", type=int, default=12, help="concurrent jobs on dsf-build (1-48)")
    parser.add_argument("--out", type=Path, default=ROOT / "build/ci", help="output directory")
    parser.add_argument("--offline", type=Path, metavar="SNAPSHOT", help="replay a captured batch without SSH")
    parser.add_argument("--reloc-audit", type=Path, help="join a saved relocation audit during offline replay")
    parser.add_argument("--baseline", type=Path, metavar="REPORT", help="prior report.json to compare")
    parser.add_argument("--check", action="store_true", help="exit 1 on build failures or regressions")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--json", action="store_true", help="also print report JSON to stdout")
    mode.add_argument("--markdown", action="store_true", help="also print report Markdown to stdout")
    args = parser.parse_args(argv)
    if args.reloc_audit and not args.offline:
        parser.error("--reloc-audit requires --offline")
    if not 1 <= args.jobs <= 48:
        parser.error("--jobs must be between 1 and 48")
    try:
        baseline = saved_report(args.baseline.read_bytes()) if args.baseline else None
        if args.baseline:
            validate_baseline(baseline)
        data = snapshot(ROOT, args.jobs, args.offline)
        args.out.mkdir(parents=True, exist_ok=True)
        if not args.offline:
            (args.out / "snapshot.json").write_text(json.dumps(data) + "\n", encoding="utf8", newline="\n")
        report = analyze(ROOT, data, baseline)
        evidence_path = args.out / "evidence.md"
        if args.reloc_audit:
            attach_relocations(ROOT, report, args.reloc_audit)
            notes = ["# Offline link evidence", "", overview(report["summary"]), "",
                     "The link probe " + ("failed." if not report["link"] or report["link"]["exit"] else "passed."),
                     "", *ownership_markdown(report["summary"]), *evidence_markdown(report)]
            evidence_path.write_text("\n".join(notes), encoding="utf8", newline="\n")
        else:
            check_inputs_unchanged(ROOT, report)
            # Reusing --out must not leave a previous join beside the new report.
            if evidence_path.is_file() and not evidence_path.is_symlink():
                previous = evidence_path.read_bytes()
                if (previous.startswith(b"# Offline link evidence\n\n")
                        and b"\n## Saved relocation evidence\n\nVerifier v" in previous):
                    evidence_path.write_text("# Offline link evidence\n\nNo relocation audit supplied for this run.\n",
                                             encoding="utf8", newline="\n")
        output = json.dumps(report, indent=2, sort_keys=True) + "\n"
        md = markdown(report)
        (args.out / "report.json").write_text(output, encoding="utf8", newline="\n")
        (args.out / "report.md").write_text(md, encoding="utf8", newline="\n")
        if args.json or args.markdown:
            sys.stdout.buffer.write((output if args.json else md).encode("utf8"))
        else:
            print(overview(report["summary"]))
            print(f"Gate findings: {len(report['failures'])}. Reports in {args.out}")
        return int(args.check and bool(report["failures"]))
    except (OSError, EOFError, RuntimeError, KeyError, TypeError, ValueError, AttributeError, IndexError,
            subprocess.TimeoutExpired) as error:
        print(f"ci_compile_link_diag: {error}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
