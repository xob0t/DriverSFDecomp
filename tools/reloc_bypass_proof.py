#!/usr/bin/env python3
"""Audit VC9 x86 relocations independently of match.py. See docs/RELOC_BYPASS_PROOF.md."""

from __future__ import annotations

import argparse
import base64
from collections import Counter, defaultdict
from dataclasses import asdict, dataclass
import hashlib
import io
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tarfile
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]
MASK = 0xFFFFFFFF
TYPES = {6: "DIR32", 7: "DIR32NB", 11: "SECREL", 20: "REL32"}


class Image:
    """Read only file-backed bytes. A pointer into BSS can still have a known VA."""

    def __init__(self, binary, sections, base=0x400000):
        self.binary = binary
        self.base = base
        self.ranges = [
            (int(s["va"], 16), int(s["raw_offset"], 16), min(s["virtual_size"], s["raw_size"]))
            for s in sections
        ]

    def read(self, va, size):
        for start, raw, length in self.ranges:
            if start <= va and va + size <= start + length:
                pos = raw + va - start
                if pos + size <= len(self.binary):
                    return self.binary[pos : pos + size]
        return None


@dataclass
class Symbol:
    name: str
    value: int
    section: int
    kind: int
    storage: int


@dataclass
class Section:
    name: str
    data: bytes
    relocs: list


def parse_coff(raw):
    """Preserve one-based section indices, original symbol indices and auxiliary gaps."""
    machine, count, _, symbols_at, nsyms, optional, _ = struct.unpack_from("<HHIIIHH", raw)
    if machine != 0x14C or optional:
        raise ValueError("expected an i386 COFF object")
    strings = symbols_at + nsyms * 18
    (string_size,) = struct.unpack_from("<I", raw, strings)

    def long_name(offset):
        if not 4 <= offset < string_size:
            raise ValueError("bad COFF name offset")
        end = raw.index(b"\0", strings + offset, strings + string_size)
        return raw[strings + offset : end].decode("latin1")

    symbols = {}
    i = 0
    while i < nsyms:
        name, val, sec, kind, storage, aux = struct.unpack_from("<8sIhHBB", raw, symbols_at + 18 * i)
        if name[:4] == bytes(4):
            name = long_name(int.from_bytes(name[4:], "little"))
        else:
            name = name.rstrip(b"\0").decode("latin1")
        symbols[i] = Symbol(name, val, sec, kind, storage)
        i += 1 + aux

    sections = {}
    for i in range(count):
        name, size, data, rel, nrel, flags = struct.unpack_from("<8s8xIII4xH2xI", raw, 20 + 40 * i)
        name = name.rstrip(b"\0").decode("latin1")
        if name.startswith("/"):
            name = long_name(int(name[1:]))
        if flags & 0x01000000:  # IMAGE_SCN_LNK_NRELOC_OVFL
            nrel = struct.unpack_from("<I", raw, rel)[0] - 1
            rel += 10
        if data and data + size > len(raw):
            raise ValueError("truncated COFF section")
        relocs = [struct.unpack_from("<IIH", raw, rel + j * 10) for j in range(nrel)]
        sections[i + 1] = Section(name, raw[data : data + size] if data else b"", relocs)
    return sections, symbols


@dataclass
class Relocation:
    source: str
    section: str
    section_index: int
    offset: int
    reloc_type: str
    symbol_name: str
    inline_addend: int | None
    target_va_in_exe: int | None
    function_va: int | None
    site_va: int | None
    external: bool
    target_status: str = "unresolved"
    target_reason: str = "no mapped site"
    binding_error: str = ""

    @property
    def base(self):
        if self.target_va_in_exe is not None:
            return (self.target_va_in_exe - self.inline_addend) & MASK
        return None

    @property
    def status(self):
        # Preserve the proof's per-site verdict for independently anchored
        # uses. Conflicting bases disprove consistency even without an anchor.
        if self.target_status == "unresolved" and self.binding_error:
            return "contradictory"
        return self.target_status

    @property
    def reason(self):
        if self.target_status == "unresolved" and self.binding_error:
            return self.binding_error
        return self.target_reason

    def record(self):
        return dict(asdict(self), inferred_base=self.base, status=self.status, reason=self.reason)


def literal_bytes(sym, sections, symbols):
    """Use the symbol value within its section. /GF strings occupy their own COMDAT."""
    section = sections.get(sym.section)
    data = section.data[sym.value :] if section else b""
    real = re.fullmatch(r"__real@([0-9a-fA-F]{8}|[0-9a-fA-F]{16})", sym.name)
    if real:
        bits = bytes.fromhex(real[1])[::-1]
        if section and data[: len(bits)] != bits:
            raise ValueError(f"COFF constant disagrees with {sym.name}")
        return bits
    if sym.name.startswith("??_C@_") and data:
        end = min((s.value for s in symbols.values() if s.section == sym.section
                   and s.value > sym.value and s.storage in (2, 3) and not s.name.startswith("$LN")),
                  default=len(section.data))
        return section.data[sym.value:end]
    return None


def map_functions(sections, symbols, functions, image):
    """Require a unique function symbol, correct size and all non-relocated bytes."""
    by_section = defaultdict(list)
    for sym in symbols.values():
        if sym.kind == 0x20 and sym.section > 0 and sym.storage in (2, 3):
            by_section[sym.section].append(sym)
    mapped = defaultdict(list)
    found = set()
    for index, entries in by_section.items():
        section = sections[index]
        entries.sort(key=lambda s: s.value)
        for i, sym in enumerate(entries):
            if sym.name not in functions:
                continue
            spec = functions[sym.name]
            va, size = spec["va"], spec["size"]
            start = sym.value
            end = entries[i + 1].value if i + 1 < len(entries) else len(section.data)
            code = section.data[start:end]
            if sym.name in found or len(code) < size or code[size:].strip(b"\xcc"):
                raise ValueError(f"ambiguous symbol or changed size at {va:#x} {sym.name}")
            found.add(sym.name)
            original = image.read(va, size)
            relocs = [
                (off - start, symbols[idx].name, kind)
                for off, idx, kind in section.relocs
                if start <= off < end
            ]
            masked = {off + k for off, _, kind in relocs if kind in TYPES for k in range(4)}
            if not original or any(
                a != b and j not in masked for j, (a, b) in enumerate(zip(code, original))
            ):
                raise ValueError(f"unmasked bytes changed at {va:#x}")
            if "code" in spec and (
                code[:size].hex() != spec["code"] or relocs != [tuple(r) for r in spec["relocs"]]
            ):
                raise ValueError(f"proof recompile differs from match.py at {va:#x}")
            mapped[index].append((start, start + size, va))
    if found != set(functions):
        raise ValueError(f"missing function symbols: {sorted(set(functions) - found)}")
    return mapped


def extract(raw, image, functions, source):
    sections, symbols = parse_coff(raw)
    mapped = map_functions(sections, symbols, functions, image)
    rows = []
    for index, sec in sections.items():
        for off, sym_idx, kind in sec.relocs:
            sym = symbols[sym_idx]
            fn = site = target = addend = None
            if kind in TYPES:
                (addend,) = struct.unpack_from("<i", sec.data, off)
                for start, end, va in mapped[index]:
                    if start <= off < end:
                        if off + 4 > end:
                            raise ValueError(f"relocation crosses function boundary at {va:#x}")
                        fn, site = va, va + off - start
                        (word,) = struct.unpack("<I", image.read(site, 4))
                        if kind == 6:
                            target = word
                        elif kind == 7:
                            target = (image.base + word) & MASK
                        elif kind == 20:
                            target = (site + 4 + word) & MASK
                        break
            row = Relocation(
                source,
                sec.name,
                index,
                off,
                TYPES.get(kind, f"0x{kind:04X}"),
                sym.name,
                addend,
                target,
                fn,
                site,
                sym.storage == 2,
            )
            rows.append(row)
            if kind not in TYPES:
                row.target_reason = "unsupported relocation"
            elif kind == 11:
                row.target_reason = "SECREL needs the linked target section"
            elif site is not None:
                row.target_reason = "no independent address"
                payload = literal_bytes(sym, sections, symbols)
                if payload:
                    if not 0 <= addend < len(payload):
                        row.target_status = "contradictory"
                        row.target_reason = f"literal addend {addend:+d} outside {len(payload)} bytes"
                        continue
                    original = image.read(row.base, len(payload))
                    if original is None:
                        row.target_reason = "literal outside file-backed image"
                    elif original != payload:
                        row.target_status = "contradictory"
                        row.target_reason = f"literal obj={payload.hex()} exe={original.hex()}"
                    else:
                        row.target_status, row.target_reason = "verified", "literal bytes"
    return rows


def anchors():
    """Keep only unique confirmed names. Avoid approximate demangling of class members."""
    names = defaultdict(set)
    for kind in ("functions", "globals", "vtables"):
        with (ROOT / "symbols" / f"{kind}.jsonl").open(encoding="utf-8") as f:
            for line in f:
                r = json.loads(line)
                if r["build"] == "pc-1.04" and r["status"].startswith("confirmed-"):
                    names[r["name"]].add(int(r["va"], 16))
                    if kind == "vtables" and r.get("class_name"):
                        names[f"??_7{r['class_name']}@@6B@"].add(int(r["va"], 16))
    for r in landed().values():
        names[r["symbol"]].add(int(r["va"], 16))
    return {name: next(iter(vas)) for name, vas in names.items() if len(vas) == 1}


def lookup(name, addresses):
    if name in addresses:
        return addresses[name]
    plain = re.match(r"^\?(\w+)@@[Y3]|^_(\w+)(?:@\d+)?$", name)
    if plain:
        return addresses.get(plain[1] or plain[2])
    return None


def verify(rows, addresses):
    """Keep individual target evidence independent of symbol-wide conflicts."""
    groups = defaultdict(list)
    for r in rows:
        r.binding_error = ""
        if r.base is None or r.symbol_name.startswith(("??_C@", "__real@", "__xmm@", "__mask@@")):
            continue
        if not r.external:
            continue
        groups[r.symbol_name].append(r)
        expected = lookup(r.symbol_name, addresses)
        if r.reloc_type == "REL32" and r.inline_addend:
            r.target_status = "contradictory"
            r.target_reason = f"nonzero function entry addend {r.inline_addend:+d}"
        elif expected is not None:
            r.target_status = "verified" if r.base == expected else "contradictory"
            r.target_reason = f"anchor={expected:#010x} inferred={r.base:#010x}"
        else:
            r.target_status, r.target_reason = "unresolved", "no independent address"
    for uses in groups.values():
        bases = sorted({r.base for r in uses})
        if len(bases) > 1:
            conflict = "conflicting bases " + ", ".join(f"{b:#010x}" for b in bases)
            for r in uses:
                r.binding_error = conflict


def landed():
    # The standalone remote worker does not ship with the host matcher.
    if __package__:
        from .match import is_exact_match
    else:
        from match import is_exact_match
    records = json.loads((ROOT / "progress/matches.json").read_bytes())["functions"]
    return {va: row for va, row in records.items() if is_exact_match(row)}


def worker():
    """Run serially on dsf-build. No executable, objects or listings are saved locally."""
    request = json.loads(Path("request.json").read_bytes())
    compiler = request["config"]["compiler"]
    binary = Path(compiler["remote_binary"]).read_bytes()
    manifest = request["build"]
    if hashlib.sha256(binary).hexdigest() != manifest["sha256"].lower():
        raise ValueError("wrong Driver.exe build")
    image = Image(binary, manifest["pe"]["sections"], int(manifest["pe"]["image_base"], 16))
    rows = []
    for src, functions in request["sources"].items():
        command = [
            compiler["remote_cl"],
            *request["config"]["flags"],
            "/Idecomp\\include",
            "/Itypes\\include",
            "/FAsc",
            "/Faout.cod",
            "/Foout.obj",
            src.replace("/", "\\"),
        ]
        Path("out.obj").unlink(missing_ok=True)
        proc = subprocess.run(command, capture_output=True, text=True)
        if proc.returncode:
            raise RuntimeError(f"{src}: {proc.stdout} {proc.stderr}")
        rows.extend(extract(Path("out.obj").read_bytes(), image, functions, src))
    print(json.dumps([asdict(r) for r in rows]))


BOOTSTRAP = """
import io, os, runpy, sys, tarfile, tempfile
with tempfile.TemporaryDirectory(prefix="dsf_reloc_") as directory:
    with tarfile.open(fileobj=io.BytesIO(sys.stdin.buffer.read()), mode="r:gz") as archive:
        archive.extractall(directory, filter="data")
    os.chdir(directory)
    runpy.run_path("tools/reloc_bypass_proof.py")["worker"]()
"""


def retry_ssh(command, **kwargs):
    for delay in (1, 2, 4, None):
        proc = subprocess.run(command, capture_output=True, **kwargs)
        if not proc.returncode:
            return proc.stdout
        # match.py reports SSH failures in JSON and exits 1.
        if delay is None or (proc.returncode != 255 and b"SSH/remote failed (255)" not in proc.stdout):
            raise RuntimeError((proc.stderr or proc.stdout).decode(errors="replace"))
        time.sleep(delay)


def remote(sources, paths):
    """One SSH session for the entire batch, even for the full landed scan."""
    config = json.loads((ROOT / "builds/compiler-flags.json").read_bytes())
    compiler = config["compiler"]
    build = json.loads((ROOT / "builds/pc-1.04.json").read_bytes())
    request = json.dumps(dict(config=config, build=build, sources=sources)).encode()
    buf = io.BytesIO()
    with tarfile.open(fileobj=buf, mode="w:gz") as archive:
        for name in ("tools/reloc_bypass_proof.py", "decomp/include", "types/include"):
            archive.add(ROOT / name, arcname=name)
        for name, path in paths.items():
            archive.add(path, arcname=name)
        info = tarfile.TarInfo("request.json")
        info.size = len(request)
        archive.addfile(info, io.BytesIO(request))
    loader = base64.b64encode(BOOTSTRAP.encode()).decode()
    command = f"{compiler['remote_python']} -c \"import base64; exec(base64.b64decode('{loader}'))\""
    output = retry_ssh(
        ["ssh", "-o", "BatchMode=yes", "-o", "ServerAliveInterval=15", os.environ.get("DSF_BUILD_HOST", "dsf-build"), command],
        input=buf.getvalue(),
    )
    return [Relocation(**r) for r in json.loads(output)]


def scan():
    paths = {p.relative_to(ROOT).as_posix(): p for p in sorted((ROOT / "decomp/src").rglob("*.cpp"))}
    sources = {name: {} for name in paths}
    for r in landed().values():
        sources[r["file"]][r["symbol"]] = dict(va=int(r["va"], 16), size=r["orig_size"])
    rows = remote(sources, paths)
    verify(rows, anchors())
    mapped = [r for r in rows if r.site_va is not None]
    nonzero = [r for r in mapped if r.inline_addend]
    return dict(
        files=len(paths),
        functions=sum(map(len, sources.values())),
        relocations=len(rows),
        mapped=len(mapped),
        nonzero=len(nonzero),
        conflicting_symbols=len({r.symbol_name for r in rows if r.binding_error}),
        **Counter(r.status for r in rows),
        mapped_status=Counter(r.status for r in mapped),
        nonzero_status=Counter(r.status for r in nonzero),
    ), rows


# Each pair differs only in its return expression. The offsets in View and Audio
# come from SceneRenderView.h and AudioManager.h. Both versions use the same VAs.
CASES = {
    0x006C2EA0: ("callee", "SplitScreenViewport_GetX(index)", "SplitScreenViewport_GetY(index)"),
    0x00BAAF30: ("global", "return g_BackbufferWidth", "return g_BackbufferHeight"),
    0x00BA9560: ("addend", "g_RenderStateStack_DepthA - 1", "g_RenderStateStack_DepthA - 2"),
    0x008482B0: ("float", "0.8912f", "0.70789796f"),
    0x0074BD80: ("string", '"ttt"', '"ttv"'),
}

CONTROL = """
extern float SplitScreenViewport_GetX(int);
extern float SplitScreenViewport_GetY(int);
struct View { int index; float x() const; };
// FUNCTION: DRIVER 0x006C2EA0 SIZE 12
float View::x() const { return SplitScreenViewport_GetX(index); }

extern int g_BackbufferWidth, g_BackbufferHeight;
// FUNCTION: DRIVER 0x00BAAF30 SIZE 6
int Width() { return g_BackbufferWidth; }

extern unsigned char g_RenderStateStack_LayerA[12];
extern int g_RenderStateStack_DepthA;
// FUNCTION: DRIVER 0x00BA9560 SIZE 12
unsigned char Top() { return g_RenderStateStack_LayerA[g_RenderStateStack_DepthA - 1]; }

struct Audio { char pad[0x50]; float user[4], mix[3]; float volume() const; };
// FUNCTION: DRIVER 0x008482B0 SIZE 13
float Audio::volume() const { return mix[1] * user[1] * 0.8912f; }

// FUNCTION: DRIVER 0x0074BD80 SIZE 6
const char *Format() { return "ttt"; }
"""


def proof():
    """Require real CLI verdicts and byte-for-byte identical independent recompiles."""
    if __package__:
        from .match import is_exact_match
    else:
        from match import is_exact_match

    bad = CONTROL
    for _, good, wrong in CASES.values():
        if bad.count(good) != 1:
            raise ValueError(f"expected exactly one occurrence of {good}")
        bad = bad.replace(good, wrong)
    with tempfile.TemporaryDirectory(prefix="dsf_proof_") as td:
        paths, sources, results = {}, {}, {}
        for name, source in (("control.cpp", CONTROL), ("defect.cpp", bad)):
            paths[name] = path = Path(td) / name
            path.write_text(source, encoding="utf-8")
            output = retry_ssh(
                [sys.executable, str(ROOT / "tools/match.py"), str(path), "--json", "--disasm"]
            )
            response = json.loads(output)
            if response.get("compile_ok") is not True:
                raise ValueError("missing successful match.py compilation")
            results[name] = response["results"]
            if [int(r["va"], 16) for r in results[name]] != list(CASES):
                raise ValueError("missing or unexpected match.py results")
            sources[name] = {}
            for r in results[name]:
                if not is_exact_match(r, live=True):
                    raise ValueError(f"masked comparison failed for {r['va']}")
                sources[name][r["symbol"]] = dict(
                    va=int(r["va"], 16),
                    size=r["orig_size"],
                    code="".join(ins["hex"] for ins in r["comp_ins"]),
                    relocs=[(rel["off"], rel["sym"], rel["type"]) for rel in r["relocs"]],
                )
        rows = remote(sources, paths)
    evidence = []
    addresses = anchors()
    for name, matches in results.items():
        # The control and mutation are alternative builds of the same functions.
        # A mutated operand must never create a binding conflict in the control.
        variant = [r for r in rows if r.source == name]
        verify(variant, addresses)
        for match in matches:
            va = int(match["va"], 16)
            uses = [r for r in variant if r.function_va == va]
            conflicts = [r for r in uses if r.target_status == "contradictory"]
            if (
                not uses
                or len(uses) != match["reloc_count"]
                or len(conflicts) != int(name == "defect.cpp")
                or any(r.target_status == "unresolved" or r.binding_error for r in uses)
            ):
                raise ValueError(f"unexpected {name} verdict at {va:#x}: {uses}")
            evidence.append(
                dict(
                    case=CASES[va][0],
                    source=name,
                    va=match["va"],
                    masked=match["status"],
                    byte_diffs=match["byte_diffs"],
                    verification="FAIL" if conflicts else "PASS",
                    rows=[r.record() for r in uses],
                )
            )
    return evidence


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mode", choices=("proof", "scan"))
    parser.add_argument("--json", action="store_true", help="include every relocation")
    args = parser.parse_args()
    if args.mode == "proof":
        evidence = proof()
        if args.json:
            print(json.dumps(evidence, indent=2))
        else:
            for e in evidence:
                print(
                    f"{e['source']:11} {e['case']:7} {e['va']}  match.py {e['masked']} "
                    f"({e['byte_diffs']} byte diffs)  verifier {e['verification']}"
                )
                for r in e["rows"]:
                    if r["status"] == "contradictory":
                        print(
                            f"  {r['reloc_type']} {r['symbol_name']} {r['inline_addend']:+d} "
                            f"target={r['target_va_in_exe']:#010x} {r['reason']}"
                        )
        return 0
    counts, rows = scan()
    if args.json:
        print(json.dumps(dict(summary=counts, rows=[r.record() for r in rows])))
    else:
        print(json.dumps(counts, indent=2))
        for r in rows:
            if r.status == "contradictory" or (r.site_va and r.inline_addend):
                target = "unknown" if r.target_va_in_exe is None else f"{r.target_va_in_exe:#010x}"
                print(
                    f"{r.status:13} {r.source} {r.function_va:#010x}+{r.site_va - r.function_va:#x} "
                    f"{r.reloc_type} {r.symbol_name} {r.inline_addend:+d} "
                    f"target={target} {r.reason}"
                )
    return int(bool(counts.get("contradictory")))


if __name__ == "__main__":
    raise SystemExit(main())
