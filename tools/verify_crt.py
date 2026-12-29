"""Reproduce the VC9 /MT provider evidence on the configured build host without reading caller addresses.

The remote scan receives only the executable and library identities, COFF reader
and archive symbol names. It returns placements and field constraints, never code.
It does not add trusted names to verify_relocs or write symbol records.
"""
import hashlib
import inspect
import os
import json
from pathlib import Path
import struct
import subprocess

if __package__:
    from . import verify_relocs as vr
else:
    import verify_relocs as vr

LIB = "/opt/msvc2008/vc9/VC/lib/libcmt.lib"
LIB_SHA = "bd9700d126d378f31f32736abc0c88cb08a8e0f0914acb6e2c8cbfd1ab99f411"
PRIMARY = (
    "_memset", "_memcpy", "_memmove", "_memcpy_s", "_memmove_s", "__chkstk",
    "__alloca_probe_16", "__allshl", "__aullshr", "__ftol2_sse", "__ftol2",
)
NAMES = PRIMARY + (
    "__VEC_memzero", "__VEC_memcpy", "__errno", "__invalid_parameter",
    "__get_sse2_info", "___sse2_available_init",
)


# Each additional section is checked against reviewed helper and data locations.
# These constraints stay on the host and are never inputs to the placement scan.
ADDITIONAL = (
    "__stricmp", "__strnicmp", "_strstr", "__invalid_parameter_noinfo", "_atexit",
    "__CIfmod", "__CIacos", "__finite", "_floor", "_fopen", "_fclose", "_fseek",
    "_ftell", "_fread", "_fwrite", "_malloc", "_free", "__aligned_malloc", "__aligned_free",
    "_sscanf", "_sprintf", "_strcpy_s",
)


def member(blob, start):
    if blob[start + 58:start + 60] != b'\x60\n':
        raise ValueError("invalid archive member header")
    length = int(blob[start + 48:start + 58])
    data = blob[start + 60:start + 60 + length]
    if len(data) != length:
        raise ValueError("truncated archive member")
    return data


def providers(blob, names):
    """Require agreement between the two COFF linker member indexes."""
    if not blob.startswith(b"!<arch>\n/ "):
        raise ValueError("missing COFF linker member")
    first = member(blob, 8)
    start = 68 + len(first) + len(first) % 2
    if blob[start:start + 2] != b"/ ":
        raise ValueError("missing second linker member")
    second = member(blob, start)
    count, = struct.unpack_from(">I", first)
    offsets = struct.unpack_from(f">{count}I", first, 4)
    entries = first[4 + count * 4:].decode("latin1").split("\0")
    n, = struct.unpack_from("<I", second)
    members = struct.unpack_from(f"<{n}I", second, 4)
    size, = struct.unpack_from("<I", second, 4 + 4 * n)
    indices = struct.unpack_from(f"<{size}H", second, 8 + 4 * n)
    labels = second[8 + 4 * n + size * 2:].decode("latin1").split("\0")
    if len(entries) <= count or len(labels) <= size or any(not 1 <= i <= n for i in indices):
        raise ValueError("incomplete archive index")
    result = {}
    for name in names:
        left = {off for entry, off in zip(entries, offsets) if entry == name}
        right = {members[i - 1] for entry, i in zip(labels, indices) if entry == name}
        if len(left) != 1 or left != right:
            raise ValueError(f"{name}: missing, ambiguous or inconsistent provider")
        result[name], = left
    return result


def placements(code, section):
    """Search every possible section start, including overlapping placements."""
    spans = []
    cursor = 0
    for pos, _, kind in section.relocations(0, len(section.data)):
        if kind not in (vr.DIR32, vr.REL32):
            raise ValueError(f"unsupported library field {kind}")
        if cursor < pos:
            spans.append((cursor, section.data[cursor:pos]))
        cursor = pos + 4
    if cursor < len(section.data):
        spans.append((cursor, section.data[cursor:]))
    if not spans:
        raise ValueError("no fixed bytes in library section")
    delta, needle = max(spans, key=lambda pair: len(pair[1]))
    index = code.find(needle)
    while index >= 0:
        start = index - delta
        if 0 <= start <= len(code) - len(section.data):
            if all(code.startswith(data, start + off) for off, data in spans):
                yield start
        index = code.find(needle, index + 1)


def candidates(code, base, obj, symbol):
    section = obj.sections[symbol.section]
    if not section.name.startswith(".text") or not 0 <= symbol.offset < len(section.data):
        raise ValueError(f"{symbol.name}: no code at export")
    for start in placements(code, section):
        address = base + start
        edges = []
        for pos, index, kind in section.relocs:
            ref = obj.symbols[index]
            addend = vr.word(section.data, pos)
            pc = address + pos + 4 if kind == vr.REL32 else 0
            target = (vr.word(code, start + pos) + pc - addend) & vr.MASK
            if ref.section == symbol.section:
                if target != address + ref.offset:
                    break
            else:
                edges.append(dict(name=ref.name, offset=pos, target=vr.hx(target),
                                  addend=addend, kind=kind))
        else:
            yield dict(entry=vr.hx(address + symbol.offset), edges=edges)


def scan(exe, expected, lib, library_hash, names):
    import pefile

    raw = Path(exe).read_bytes()
    archive = Path(lib).read_bytes()
    if hashlib.sha256(raw).hexdigest().upper() != expected or hashlib.sha256(archive).hexdigest() != library_hash:
        raise ValueError("unexpected PE or CRT archive identity")
    pe = pefile.PE(data=raw, fast_load=True)
    text, = [s for s in pe.sections if s.Name.rstrip(b"\0") == b".text"]
    code = text.get_data()[:text.Misc_VirtualSize]
    base = pe.OPTIONAL_HEADER.ImageBase + text.VirtualAddress
    result = {}
    for name, offset in providers(archive, names).items():
        obj = vr.Coff(member(archive, offset))
        sym, = [s for s in obj.symbols.values() if s.name == name and s.section > 0 and s.storage == 2]
        section = obj.sections[sym.section]
        exports = {s.name: s.offset for s in obj.symbols.values()
                   if s.section == sym.section and s.storage == 2}
        result[name] = dict(member=offset, exports=exports, size=len(section.data),
                            fields=len(section.relocs), sha256=hashlib.sha256(section.data).hexdigest(),
                            candidates=list(candidates(code, base, obj, sym)))
    return dict(pe_sha256=expected, library_sha256=library_hash, entries=result)


def edge(candidate, name, kind):
    fields = [field for field in candidate["edges"] if field["name"] == name]
    if not fields or any(field["addend"] or field["kind"] != kind for field in fields):
        raise ValueError(f"missing or unexpected field for {name}")
    target, = {field["target"] for field in fields}
    return target


def resolve(entries):
    """Select the memory routines by their named wrapper fields, never by order."""
    ambiguous = {"_memcpy", "_memmove", "___sse2_available_init"}
    chosen = {}
    for name in NAMES:
        if name not in ambiguous:
            chosen[name], = entries[name]["candidates"]

    for name in ("_memcpy", "_memmove"):
        target = edge(chosen[name + "_s"], name, vr.REL32)
        chosen[name], = [c for c in entries[name]["candidates"] if c["entry"] == target]
    if chosen["_memcpy"]["entry"] == chosen["_memmove"]["entry"]:
        raise ValueError("copy and move were not distinguished")

    flag = edge(chosen["__ftol2_sse"], "___sse2_available", vr.DIR32)
    init = "___sse2_available_init"
    chosen[init], = [c for c in entries[init]["candidates"]
                     if edge(c, "___sse2_available", vr.DIR32) == flag
                     and edge(c, "__get_sse2_info", vr.REL32) == chosen["__get_sse2_info"]["entry"]]
    targets = {name: candidate["entry"] for name, candidate in chosen.items()}
    targets["___sse2_available"] = flag
    # Require every external field of each primary section to agree with a
    # separately located provider or the shared flag. Helpers supply controls.
    for name in PRIMARY:
        for field in chosen[name]["edges"]:
            if field["target"] != targets.get(field["name"]):
                raise ValueError(f"{name}: inconsistent {field['name']} field")
    return {name: targets[name] for name in PRIMARY}


def resolve_additional(entries, targets):
    """Keep exactly one full-section placement per public after checking every field."""
    selected = {}
    used = set()
    for name in ADDITIONAL:
        section = entries[name]
        matches = []
        for candidate in section["candidates"]:
            edges = candidate["edges"]
            if len(edges) != section["fields"]:
                raise ValueError(f"{name}: incomplete external field evidence")
            if all(field["addend"] == 0 and field["target"] == targets.get(field["name"])
                   for field in edges):
                matches.append(candidate["entry"])
                used.update(field["name"] for field in edges)
        if len(matches) != 1:
            raise ValueError(f"{name}: {len(matches)} consistent placements")
        selected[name], = matches
    if used != targets.keys():
        raise ValueError("unused CRT field constraints")
    return selected


def remote_scan():
    flags = json.loads(vr.match.FLAGS_MANIFEST.read_text(encoding="utf-8"))
    cc = flags["compiler"]
    expected = json.loads((vr.ROOT / "builds/pc-1.04.json").read_text(encoding="utf-8"))["sha256"]
    host = os.environ.get("DSF_BUILD_HOST", "dsf-build")
    if not host or host.startswith("-") or "/MT" not in flags["flags"]:
        raise ValueError("expected a build host and the static runtime configuration")
    source = """from __future__ import annotations
from dataclasses import dataclass
from pathlib import Path
import hashlib, json, struct, sys
vr = sys.modules[__name__]
"""
    for key in ("DIR32", "DIR32NB", "SECREL", "REL32", "SHORT_FIELDS", "MASK"):
        source += f"{key} = {getattr(vr, key)!r}\n"
    for item in (vr.hx, vr.word, vr.Symbol, vr.Section, vr.Coff, member, providers, placements, candidates, scan):
        source += inspect.getsource(item) + "\n"
    arguments = (cc["remote_binary"], expected, LIB, LIB_SHA, NAMES + ADDITIONAL)
    source += f"print(json.dumps(scan(*{arguments!r})))\n"
    output = subprocess.check_output(
        ["ssh", "-o", "BatchMode=yes", host, cc["remote_python"], "-B", "-"],
        input=source.encode(), timeout=120)
    return json.loads(output)


if __name__ == "__main__":
    report = remote_scan()
    report["entries_checked"] = resolve(report["entries"])
    constraints = vr.ROOT / "research/vc9-crt-targets.json"
    targets = json.loads(constraints.read_text(encoding="utf-8"), object_pairs_hook=vr.unique_keys)
    report["entries_checked"].update(resolve_additional(report["entries"], targets))
    print(json.dumps(report, indent=2, sort_keys=True))
