"""Read-only x86 declaration evidence from existing reports.

    python -B tools/abi_linkage_evidence.py --abi ABI.json --ci CI.json --audit AUDIT.json [--root ROOT] [--json]

The CI report must identify the exact audit bytes, relocation input digest
and binary. The ABI report must match the source and ledger fingerprint
before and after reading its cited declarations.

The ABI report omits per-site linkage. Source hints below use the cited lines
at global scope and simple extern "C" blocks, without preprocessing. A prior
declaration can change linkage. Exact requires the full predicted spelling
and an independently joined undefined REL32 site. A function definition can
confirm the spelling alone. Neither proves a particular header was used, the
ABI is correct, or the executable exported this name. C decoration erases
parameter and return types. Each supported citation records its VC9 parameter
type codes. Mixed parameter shapes in one linkage finding stay heuristic.
Return differences are separate ABI findings.

The verifier's "call" category describes REL32 transfers, including possible
jumps. No instruction is decoded here. Match each observation to raw CI COFF
by owner TU, section, section offset, relocation and symbol, checking recovered
caller and addend-adjusted target when present. Record same-unit transfers
and unjoined observations separately. Count sites once even if the verifier
observes them repeatedly. The JSON retains each ABI finding in original order
and indexes the evidence by zero-based position.

The summary counts linkage citations and source callback signatures. The
symbol totals deduplicate predicted spellings within each group. Spelling
coverage includes definitions. Only joined transfers contribute bases and
verifier statuses. Database findings only show differences, so candidates
remain heuristic even with a transfer to the cited VA. A Callback identifier
alone is a separate search hint.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
import re

if __package__:
    from .abi_inputs import citation_path, input_digest
    from .ci_compile_link_diag import saved_report, saved_va
    from .ci_reloc_evidence import _locate
else:
    from abi_inputs import citation_path, input_digest
    from ci_compile_link_diag import saved_report, saved_va
    from ci_reloc_evidence import _locate


ROOT = Path(__file__).resolve().parents[1]
REL32 = 20  # IMAGE_REL_I386_REL32
POINTER = re.compile(r"\(\s*(?:__\w+\s+)?(?:\w+::)?\*\s*\)\s*\(")
SOURCE_CODES = {"parameter-count", "parameter-type", "placeholder", "return", "method-cv"}

# Deliberately small VC9 x86 vocabulary. Unknown types stay unknown. These
# typedefs and struct/class tags are specific to this tree and compiler.
TYPES = {
    "void": "X", "int": "H", "int32_t": "H", "float": "M", "uint64_t": "_K",
    "size_t": "I", "uint32_t": "I", "unsigned int": "I", "unsigned char": "E",
    "uint8_t": "E", "void*": "PAX", "const void*": "PBX", "char*": "PAD",
    "const char*": "PBD", "const unsigned short*": "PBG", "lua_State*": "PAUlua_State@@",
    "CallbackHandle*": "PAUCallbackHandle@@", "const CallbackHandle&": "ABUCallbackHandle@@",
    "OnlineDialogCallbackHandle*": "PAUOnlineDialogCallbackHandle@@",
    "const OnlineDialogCallbackHandle&": "ABUOnlineDialogCallbackHandle@@",
    "CallbackTrackerList*": "PAVCallbackTrackerList@@", "OnlineAccessManager*": "PAVOnlineAccessManager@@",
    "SystemMessageDialog*": "PAVSystemMessageDialog@@",
    "unsigned long long*": "PA_K", "const unsigned long long*": "PB_K",
    "DynamicMeshFillCallback*": "PAUDynamicMeshFillCallback@@", "MeshGenRef": "UMeshGenRef@@",
    "DynamicMeshOwnerRef": "UDynamicMeshOwnerRef@@",
    "PtrHandle<DynamicLightGeometryBuilder>": "U?$PtrHandle@UDynamicLightGeometryBuilder@@@@",
    "PtrArg<VehicleShadowMeshDesc>": "U?$PtrArg@VVehicleShadowMeshDesc@@@@",
}


def cpp_spelling(name, result, args, member=False):
    """Predict only simple global cdecl and public nonvirtual thiscall shapes."""
    names = name.split("::")[::-1]
    if len(names) != 1 + member or result not in TYPES:
        return None
    stem = "?" + "@".join(names) + "@@" + ("QAE" if member else "YA")
    backrefs = []

    def params(text):
        if text in ("", "void"):
            return "X"
        out = ""
        # Only one level of parameter lists is supported.
        for arg in re.split(r",\s*(?![^()]*\))", text):
            if arg == "...":
                return out + "Z"
            if arg in backrefs:
                out += str(backrefs.index(arg))
                continue
            callback = re.fullmatch(r"void \(\*\)\(([^()]*)\)", arg)
            method = re.fullmatch(r"void \((\w+)::\*\)\(int\) __attribute__\(\(thiscall\)\)", arg)
            if callback:
                code = "P6AX" + params(callback[1]) + "Z"
            elif method and method[1] in names:
                code = f"P8{names.index(method[1])}@AEXH@Z"
            else:
                code = TYPES[arg]
                tag = re.fullmatch(r"[PA][AB][UV](\w+)@@", code)
                if tag:
                    names.append(tag[1])
            if len(code) > 1 and len(backrefs) < 10:
                backrefs.append(arg)
            out += code
        return out + "@"

    try:
        return stem + TYPES[result] + params(args) + "Z"
    except KeyError:
        return None


# Ignore quoted braces and comments when tracking open scopes.
SOURCE_TOKEN = re.compile(r"""//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""")
SCOPE_TOKEN = re.compile(r'\bextern\s*"C"\s*\{|[{}]|' + SOURCE_TOKEN.pattern)


def linkage_scope(prefix):
    """Support file scope and a single file-scope extern "C" block."""
    scopes = []
    for token in SCOPE_TOKEN.finditer(prefix):
        if token[0] == "}":
            if not scopes:
                return None
            scopes.pop()
        elif token[0] == "{":
            scopes.append(None)
        elif token[0].startswith("extern"):
            scopes.append("C")
    if not scopes:
        return "C++"
    return scopes[0] if len(scopes) == 1 else None


def simple_parameters(text):
    """Recognize only known types with optional identifiers and a final ellipsis."""
    if text.strip() in ("", "void"):
        return []
    args = []
    parts = text.split(",")
    for i, part in enumerate(parts):
        param = " ".join(part.split())
        if param == "..." and i == len(parts) - 1:
            args.append(param)
            continue
        param = re.sub(r"\s*([*&])", r"\1", param)
        if param not in TYPES:
            # A trailing type specifier in "int unsigned" is not a name.
            identifier = re.search(r"(?<=[\s*&])[A-Za-z_]\w*$", param)
            if not identifier or identifier[0] in {"signed", "unsigned", "long", "short"}:
                return None
            param = param[:identifier.start()].strip()
        if param not in TYPES or param == "void":
            return None
        args.append(param)
    return args


def linkage_hint(name, site, files):
    """Read a single simple declaration or definition, preserving stale sites."""
    path, _, number = site.rpartition(":")
    lines = files.get(path, ())
    row = dict(site=site, hint="unknown", expected=None)
    if not number.isdecimal() or not 0 < int(number) <= len(lines):
        return row
    i = int(number) - 1
    line = row["text"] = lines[i].strip()
    decl = re.fullmatch(r'(?:extern\s+("C"\s+)?)?([\w ]+?\s*\*?)\s*(?:__cdecl\s+)?'
                        + r'\b' + re.escape(name) + r'\s*\(([^()]*)\)\s*[;{]', line)
    if not decl or not re.fullmatch(r"[A-Za-z_]\w*", name):
        return row
    prefix = "\n".join(lines[:i])
    scope = linkage_scope(prefix)
    if scope is None:
        row["reason"] = "unsupported enclosing scope"
        return row
    result = re.sub(r"\s*\*", "*", decl[2].strip())
    args = simple_parameters(decl[3])
    if result not in TYPES or args is None:
        row["reason"] = "unsupported signature"
        return row
    is_c = decl[1] or scope == "C" or re.search(r'\bextern\s*"C"\s*\Z', prefix)
    row.update(hint="C" if is_c else "C++",
               parameter_shape=[TYPES.get(arg, arg) for arg in args],
               expected="_" + name if is_c else cpp_spelling(name, result, ", ".join(args)))
    return row


def linkage_sides(name, sites, files):
    sides = [linkage_hint(name, site, files) for site in sites]
    # The ABI audit compares linkage within a parameter group, but omits
    # its key. If the citations disagree we cannot pick the intended group
    # from the COFF inventory, especially given C's erased parameters.
    shapes = {tuple(s["parameter_shape"]) for s in sides if "parameter_shape" in s}
    if len(shapes) > 1:
        for side in sides:
            if "parameter_shape" in side:
                side.update(expected=None, reason="conflicting parameter shapes")
    return sides


def transfer_site(obs, owners, index):
    """Locate a text transfer in raw COFF, independently of CI's saved join."""
    if type(obs.get("relocation")) is not int or obs["relocation"] != REL32:
        return None, "not_rel32"
    if obs.get("source") != ".text" or obs.get("binding_scope") != "":
        return None, "unsupported_source_or_binding"
    if (not all(obs.get(k) for k in ("owner_file", "owner", "file"))
            or "owner_scope" not in obs
            or type(obs.get("owner_section")) is not int or obs["owner_section"] <= 0
            or type(obs.get("owner_offset")) is not int or obs["owner_offset"] < 0
            or not all(saved_va(obs.get(k)) for k in ("owner_va", "va", "function", "base"))):
        return None, "incomplete_identity"
    # The CI worker subtracts the COFF addend before saving its target.
    if "target" in obs:
        if not saved_va(obs["target"]) or type(obs.get("addend")) is not int:
            return None, "incomplete_target"
        base = (int(obs["target"], 16) - obs["addend"]) & 0xffffffff
        if base != int(obs["base"], 16):
            return None, "inconsistent_base"
    site, reason = _locate(obs, owners, index)
    if site is not None and "target" in site and site["target"] != obs["base"]:
        return None, "target_mismatch"
    return site, reason


def inventory(ci, audit):
    rows = defaultdict(lambda: dict(definitions=[], references=[], transfers=[],
                                    same_unit_transfers=[], unjoined=[], aliases=[]))
    owners = defaultdict(list)
    slots = defaultdict(list)
    for unit in ci["units"]:
        coff = unit.get("coff", {})
        path = unit["path"]
        for d in coff.get("definitions", ()):
            if d["section"] > 0 and type(d.get("value")) is int:
                owners[path, d["name"]].append(d)
            if d["function"] and d["binding"] == "external" and d["section"] > 0:
                rows[d["name"]]["definitions"].append(path)
        for symbol, refs in coff.get("undefined", {}).items():
            for ref in refs:
                section, off = ref.get("section"), ref.get("section_offset")
                if type(section) is int and section > 0 and type(off) is int and off >= 0:
                    slots[path, section, off].append((symbol, ref))

    # A COFF slot has one occupant. Index resolved and unresolved symbols
    # alike, without trusting aliases, name candidates or cached comparisons.
    index = {}
    for (path, section, off), occupants in slots.items():
        if len(occupants) != 1:
            continue
        symbol, ref = occupants[0]
        if type(ref.get("type")) is not int or ref["type"] != REL32:
            continue
        site = dict(ref, path=path, observations=0)
        rows[symbol]["references"].append(site)
        if ({"caller", "offset", "target"}.intersection(ref)
                and not (saved_va(ref.get("caller")) and type(ref.get("offset")) is int
                         and saved_va(ref.get("target")))):
            continue
        index[path, section, off, REL32, symbol] = [site]

    for obs in audit["sites"]:
        if obs["kind"] != "call" or obs.get("binding_scope"):
            continue
        row = rows[obs["symbol"]]
        site, reason = transfer_site(obs, owners, index)
        if obs.get("evidence") == "same TU" and reason in (None, "missing_site"):
            off = obs["owner_offset"] + int(obs["va"], 16) - int(obs["owner_va"], 16)
            slot = obs["owner_file"], obs["owner_section"], off
            if slot not in slots and obs["owner_file"] in row["definitions"]:
                row["same_unit_transfers"].append(obs)
                continue
            site, reason = None, "same_unit_mismatch"
        if site is not None:
            site["observations"] += 1
            row["transfers"].append(dict(obs, section_offset=site["section_offset"]))
        else:
            row["unjoined"].append(dict(obs, reason=reason))
    for symbol, resolved in ci.get("resolved", {}).items():
        for alias in resolved.get("aliases", ()):
            if alias["target"] in rows:
                rows[alias["target"]]["aliases"].append(dict(alias, via=symbol))
    for symbol, record in ci.get("unresolved", {}).items():
        if symbol in rows and record["evidence"] == "relocation":
            landed = [t for t in record["targets"] if "landed_symbol" in t]
            if landed:
                rows[symbol]["landed_targets"] = landed
    return rows


def totals(rows, names):
    unsupported = sum(not rows[s]["transfers"] and not rows[s]["definitions"] for s in names)
    refs = [r for s in names for r in rows[s]["references"]]
    joined = sum(r["observations"] > 0 for r in refs)
    transfers = [t for s in sorted(names) for t in rows[s]["transfers"]]
    same_unit = sum(len(rows[s]["same_unit_transfers"]) for s in names)
    unjoined = sum(len(rows[s]["unjoined"]) for s in names)
    return dict(spellings=len(names) - unsupported, unjoined_spellings=unsupported,
                definitions=sum(len(rows[s]["definitions"]) for s in names),
                undefined_sites=len(refs), joined_sites=joined, unobserved_sites=len(refs) - joined,
                verifier_observations=len(transfers) + same_unit + unjoined,
                joined_transfers=len(transfers), same_unit_transfers=same_unit, unjoined_observations=unjoined,
                joined_status=dict(Counter(t["status"] for t in transfers)))


def digest(record, key):
    value = record.get(key) if isinstance(record, dict) else None
    if not isinstance(value, str) or not re.fullmatch(r"[0-9a-fA-F]{64}", value):
        raise ValueError(f"missing or invalid {key}")
    return value.lower()


def paired_audit(ci, audit_bytes):
    """Parse the same bytes that the integrated CI report identifies."""
    if not isinstance(audit_bytes, bytes):
        raise ValueError("expected original relocation audit bytes")
    link = ci.get("relocation_evidence")
    if not isinstance(link, dict):
        raise ValueError("CI report lacks relocation_evidence")
    if digest(link, "report_sha256") != hashlib.sha256(audit_bytes).hexdigest():
        raise ValueError("CI report_sha256 does not match the supplied relocation audit bytes")
    audit = saved_report(audit_bytes)
    if digest(link, "input_digest") != digest(audit, "input_digest"):
        raise ValueError("CI and relocation reports disagree on input_digest")
    if digest(ci, "binary_sha256") != digest(audit.get("summary"), "sha256"):
        raise ValueError("CI and relocation reports identify different binaries")
    if link.get("verifier_version") != audit.get("verifier_version"):
        raise ValueError("CI and relocation reports disagree on verifier_version")
    return audit


def evidence(abi, ci, audit_bytes, files):
    audit = paired_audit(ci, audit_bytes)
    rows = inventory(ci, audit)
    selected = {}
    summary = defaultdict(Counter)
    spellings = defaultdict(set)
    used = set()
    for i, f in enumerate(abi["findings"]):
        code = f["code"]
        if code == "linkage":
            group = "linkage"
        elif code in SOURCE_CODES or code.startswith("symbol-"):
            scope = "source" if code in SOURCE_CODES else "database"
            if POINTER.search(f["detail"]):
                group = scope + "_pointer"
            elif "callback" in (f["name"] + f["detail"]).lower():
                group = scope + "_callback_name"
            else:
                continue
        else:
            continue
        counts = summary[group]
        counts["findings"] += 1
        name = re.sub(r"^0x[\da-fA-F]+ ", "", f["name"])
        stem = "?" + "@".join(name.split("::")[::-1]) + "@@"
        family = {s for s in rows if s == "_" + name or s.startswith(stem) and s.endswith("Z")}
        used.update(family)
        sides = []
        if group == "linkage":
            sides = linkage_sides(name, f["sites"], files)
        elif code in SOURCE_CODES:
            for sig in f["detail"].split(" vs "):
                m = re.fullmatch(r"(.+?) (__thiscall|__cdecl) " + re.escape(name) + r"\((.*)\)", sig)
                expected = cpp_spelling(name, m[1], m[3], m[2] == "__thiscall") if m else None
                sides.append(dict(signature=sig, expected=expected))
        exact, definition_only, unjoined = set(), set(), set()
        for side in sides:
            expected = side["expected"]
            match = rows.get(expected)
            if match and match["transfers"]:
                exact.add(expected)
                side["spelling"] = "exact"
            elif match and match["definitions"]:
                definition_only.add(expected)
                side["spelling"] = "definition_only"
            elif match:
                unjoined.add(expected)
                side["spelling"] = "unjoined"
            else:
                side["spelling"] = "unobserved" if expected else "unknown"
            counts[side["spelling"]] += 1
        supported = exact | definition_only
        other = family - supported - unjoined
        entry = selected[i] = dict(group=group, sides=sides, exact=sorted(exact),
                                   definition_only=sorted(definition_only), unjoined=sorted(unjoined),
                                   heuristic=sorted(other))
        spellings[group].update(supported | unjoined)
        if other:
            counts["with_name_candidates"] += 1
        if not family:
            counts["no_candidates"] += 1
        if group.startswith("database_"):
            va = f["name"].partition(" ")[0]
            paths = {site.rpartition(":")[0] for site in f["sites"]}
            entry["transfers_to_cited_va"] = sorted(s for s in family
                                                     if any(t["base"] == va for t in rows[s]["transfers"]))
            entry["definitions_in_cited_files"] = sorted(s for s in family if paths.intersection(rows[s]["definitions"]))
            entry["pointer_encoding_hint"] = sorted(s for s in family if s.startswith("?") and re.search(r"P[68]", s))
            for key in ("transfers_to_cited_va", "definitions_in_cited_files", "pointer_encoding_hint"):
                counts[key] += bool(entry[key])
        if group == "linkage":
            present = {s["hint"] for s in sides if s["expected"] in supported}
            coverage = {(): "neither", ("C",): "C_only", ("C++",): "C++_only", ("C", "C++"): "both"}
            entry["coverage"] = coverage[tuple(sorted(present))]
            counts[entry["coverage"]] += 1
            transfers = [t for s in exact for t in rows[s]["transfers"]]
            entry["bases"] = sorted({t["base"] for t in transfers})
            entry["transfer_sides"] = sorted({s["hint"] for s in sides if s["expected"] in exact})
            entry["definition_sides"] = sorted({s["hint"] for s in sides
                                                if s["expected"] in supported and rows[s["expected"]]["definitions"]})
            both = len(entry["transfer_sides"]) == 2
            counts["transfers_both"] += both
            counts["transfers_both_one_base_all_verified"] += (
                both and len(entry["bases"]) == 1 and all(t["status"] == "verified" for t in transfers)
                and not any(rows[s]["unjoined"] for s in exact))
            counts["with_definition"] += bool(entry["definition_sides"])
            counts["multiple_bases"] += len(entry["bases"]) > 1
    stats = {group: dict(counts) for group, counts in summary.items()}
    for group, names in spellings.items():
        if group == "linkage":
            stats[group]["C"] = totals(rows, {s for s in names if s.startswith("_")})
            stats[group]["C++"] = totals(rows, {s for s in names if s.startswith("?")})
        if names:
            stats[group]["symbols"] = totals(rows, names)
    used.update({a["via"] for s in used for a in rows[s]["aliases"] if a["via"] in rows})
    return dict(summary=stats, findings=abi["findings"], evidence=selected,
                transfer_kind='Verifier "call" category (REL32). No instruction-level call proof.',
                symbols={s: rows[s] for s in sorted(used)})


def read_citations(abi, root):
    files = {}
    for f in abi["findings"]:
        if f["code"] != "linkage":
            continue
        for site in f["sites"]:
            path = site.rpartition(":")[0]
            if path in files:
                continue
            file = citation_path(root, path)
            text = file.read_text(encoding="utf-8-sig")
            text = SOURCE_TOKEN.sub(lambda m: " " + "\n" * m[0].count("\n")
                                    if m[0].startswith("/") else m[0], text)
            # Clang does not increment line numbers for form feed, vertical
            # tab or Unicode line separators, unlike str.splitlines().
            files[path] = text.split("\n")
    return files


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--abi", type=Path, required=True, help="ABI findings JSON")
    parser.add_argument("--ci", type=Path, required=True, help="CI report with integrated relocation evidence")
    parser.add_argument("--audit", type=Path, required=True, help="original relocation audit JSON")
    parser.add_argument("--root", type=Path, default=ROOT, help="source root for cited declarations")
    parser.add_argument("--json", action="store_true", help="include all findings, symbols and transfer observations")
    args = parser.parse_args(argv)
    try:
        abi_bytes = args.abi.read_bytes()
        abi = saved_report(abi_bytes)
        root = args.root.resolve()
        if abi.get("input_digest") != input_digest(root):
            raise ValueError("ABI input_digest is missing or stale. Re-run the ABI audit")
        ci_bytes = args.ci.read_bytes()
        ci = saved_report(ci_bytes)
        audit_bytes = args.audit.read_bytes()
        report = evidence(abi, ci, audit_bytes, read_citations(abi, root))
        if abi["input_digest"] != input_digest(root):
            raise ValueError("ABI inputs changed while reading citations")
        report["abi_input_digest"] = abi["input_digest"]
        report["report_sha256"] = dict(abi=hashlib.sha256(abi_bytes).hexdigest(),
                                       ci=hashlib.sha256(ci_bytes).hexdigest(),
                                       audit=hashlib.sha256(audit_bytes).hexdigest())
    except (OSError, ValueError, KeyError, TypeError) as exc:
        parser.error(str(exc))
    print(json.dumps(report if args.json else report["summary"], indent=2))


if __name__ == "__main__":
    main()
