#!/usr/bin/env python3
"""Check the relocation fields omitted by match.py against the pc-1.04 PE.

Run without arguments for a single binding pass over all landed TUs. See
research/reloc-verification-audit.md for the interpretation of the results.
"""

from __future__ import annotations

import argparse
import base64
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
import hashlib
import io
import json
import ntpath
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import time
import zipfile
import zlib

if __package__:
    from . import match
else:
    import match

ROOT = match.REPO
DEFAULT_EXE = Path(__file__).resolve().parents[1] / "orig" / "Driver.exe"
DIR32, DIR32NB, SECREL, REL32 = 6, 7, 11, 20
# Other i386 fields are unsupported, but their widths matter when deciding
# whether a relocation immediately before a definition overlaps its bytes.
SHORT_FIELDS = {1: 2, 2: 2, 9: 2, 10: 2, 13: 1}  # DIR16, REL16, SEG12, SECTION, SECREL7
LITERAL_WIDTH = {"float": 4, "double": 8, "simd": 16}
MASK = 0xFFFFFFFF
# v4 checks competing data definitions and records scoped provider inventories.
VERIFIER_VERSION = 4
STATES = ("verified", "unproven", "failed")


def hx(value: int) -> str:
    return f"0x{value:08X}"


def word(data: bytes, offset: int = 0) -> int:
    return struct.unpack_from("<I", data, offset)[0]


def input_digest(root: Path, paths, pe_sha256: str) -> str:
    """Hash the PE identity and sorted path/content pairs for the analyzed sources and context."""
    root = root.resolve()
    files = {(root / p).resolve() for p in paths}
    for directory in {p.parent for p in files}:
        for pattern in ("*.h", "*.hpp"):
            files.update(directory.glob(pattern))
    for directory in ("decomp/include", "types/include"):
        files.update(p for p in (root / directory).rglob("*") if p.is_file())
    files.update((root / "symbols").glob("*.jsonl"))
    files.update(root / name for name in ("progress/matches.json", "builds/compiler-flags.json")
                 if (root / name).is_file())
    digest = hashlib.sha256(pe_sha256.lower().encode("ascii") + b"\0")
    names = {p.relative_to(root).as_posix() if p.is_relative_to(root) else p.as_posix(): p for p in files}
    for name, path in sorted(names.items()):
        digest.update(name.encode() + b"\0" + hashlib.sha256(path.read_bytes().replace(b"\r\n", b"\n")).digest())
    return digest.hexdigest()


# Return the unmodified object and listing. No disassembly or conclusions
# from the masked comparison are used here.
# Each index has its own src_dir, sibling headers and compiler output. The
# shared include paths and all /FAsc arguments stay relative to that directory.
REMOTE = r"""
import base64, io, json, pathlib, subprocess, sys, tarfile, tempfile, zipfile
from contextlib import ExitStack
from concurrent.futures import ThreadPoolExecutor

def compile_one(item):
    index, source = item
    td = directories[index]
    (root / str(index) / "src_dir").rename(td / "src_dir")
    for name in ("decomp", "types"):
        if (root / name).is_dir():
            (td / name).symlink_to(root / name, target_is_directory=True)
    cmd = [job["cl"], *job["flags"], *["/I"+i.replace("/", "\\") for i in job["inc"]],
           "/FAsc", "/Faout.cod", "/Foout.obj", source.replace("/", "\\")]
    p = subprocess.run(cmd, cwd=td, capture_output=True)
    if p.returncode:
        sys.stderr.buffer.write(f"unit {index} ({source}): ".encode() + p.stdout + p.stderr)
        raise SystemExit(1)
    return td

job = json.load(sys.stdin)
with tempfile.TemporaryDirectory(prefix="dsf_batch_") as temp, ExitStack() as stack:
    root = pathlib.Path(temp)
    with tarfile.open(fileobj=io.BytesIO(base64.b64decode(job["tar"]))) as tf:
        tf.extractall(root)
    # Retain the single-unit path shape embedded in COFF and listing records.
    directories = [pathlib.Path(stack.enter_context(tempfile.TemporaryDirectory(prefix="dsf_reloc_")))
                   for _ in job["sources"]]
    with ThreadPoolExecutor(job["jobs"]) as pool:
        outputs = list(pool.map(compile_one, enumerate(job["sources"])))
    with zipfile.ZipFile(sys.stdout.buffer, "w", zipfile.ZIP_DEFLATED) as archive:
        for index, (td, source) in enumerate(zip(outputs, job["sources"])):
            for suffix in (".obj", ".cod"):
                archive.write(td / ("out" + suffix), str(index) + "/" + source + suffix)
"""


def unpack_units(data: bytes, sources: list[str]) -> list[tuple[bytes, str]]:
    names = [f"{i}/{source}" for i, source in enumerate(sources)]
    try:
        with zipfile.ZipFile(io.BytesIO(data)) as archive:
            if archive.namelist() != [n + ext for n in names for ext in (".obj", ".cod")]:
                raise ValueError("unexpected relocation batch inventory")
            result = []
            for name in names:
                raw, listing = archive.read(name + ".obj"), archive.read(name + ".cod")
                if not raw or not listing:
                    raise ValueError(f"empty object or listing for {name}")
                result.append((raw, listing.decode("latin1")))
            return result
    except zipfile.BadZipFile as exc:
        raise ValueError("corrupt relocation batch") from exc


def compile_batch(paths: list[Path], jobs: int) -> list[tuple[bytes, str]]:
    if not paths:
        return []
    if jobs < 1:
        raise ValueError("relocation jobs must be positive")
    cfg = json.loads(match.FLAGS_MANIFEST.read_text(encoding="utf-8"))
    cc = cfg["compiler"]
    tar, packed, inc = match._pack_sources(paths, [], batch=True)
    if len(packed) != len(paths):
        raise ValueError("incomplete relocation source archive")
    sources = [name for name, _ in packed]
    job = dict(tar=base64.b64encode(tar).decode(), sources=sources, inc=inc,
               cl=cc["remote_cl"], flags=cfg["flags"], jobs=min(len(paths), jobs))
    payload = json.dumps(job).encode()
    script = base64.b64encode(REMOTE.encode()).decode()
    cmd = f"{cc['remote_python']} -c \"import base64;exec(base64.b64decode('{script}'))\""
    # Retry only dropped connections, always with the original snapshot.
    for attempt in range(3):
        proc = subprocess.run(
            ["ssh", "-o", "BatchMode=yes", "-o", "ServerAliveInterval=15", os.environ.get("DSF_BUILD_HOST", "dsf-build"), cmd],
            input=payload, capture_output=True, timeout=120,
        )
        if proc.returncode != 255 or attempt == 2:
            break
        time.sleep(1 + attempt)
    if proc.returncode:
        raise ValueError(f"relocation compile failed ({proc.returncode}): {proc.stderr.decode(errors='replace')}")
    return unpack_units(proc.stdout, sources)


def compile_tu(path: Path) -> tuple[bytes, str]:
    return compile_batch([path], 1)[0]


@dataclass(frozen=True)
class Symbol:
    name: str
    offset: int
    section: int
    typ: int
    storage: int

    @property
    def function(self) -> bool:
        return bool(self.typ & 0x20)

    @property
    def local(self) -> bool:
        return self.storage in (3, 6)  # IMAGE_SYM_CLASS_STATIC or LABEL

    def relocation_identity(self, unit):
        """Compare linkable names across objects, but keep local COFF targets distinct."""
        return (unit.path, self) if self.local else self.name


@dataclass
class Section:
    name: str
    data: bytes
    relocs: list[tuple[int, int, int]]
    declared_size: int = 0  # BSS has a size even when its file pointer is zero.

    def relocations(self, start, end, va=None):
        """Yield only complete, supported, non-overlapping fields in this span."""
        cursor = start
        for off, idx, typ in self.relocs:
            if off >= end:
                break
            if off < start:
                if off + SHORT_FIELDS.get(typ, 4) > start:
                    raise ValueError(f"overlapping relocation at {self.name}+{off:#x} before {start:#x}")
                continue
            location = hx(va + off - start) if va is not None else f"{self.name}+{off:#x}"
            if typ not in (DIR32, DIR32NB, SECREL, REL32):
                raise ValueError(f"unsupported i386 relocation {typ} at {location}")
            if off < cursor or off + 4 > end or off + 4 > len(self.data):
                raise ValueError(f"overlapping or truncated relocation at {location}")
            cursor = off + 4
            yield off, idx, typ


class Coff:
    """Preserve section numbers (many COMDATs share a name) and auxiliary indices."""

    def __init__(self, raw: bytes):
        machine, count, _, table, total, opt, _ = struct.unpack_from("<HHIIIHH", raw)
        if machine != 0x14C or opt or not table:
            raise ValueError("expected i386 COFF object with symbols")
        strings = table + total * 18
        limit = strings + word(raw, strings)
        if limit > len(raw):
            raise ValueError("truncated COFF string table")

        def long_name(pos):
            if not 4 <= pos < limit - strings:
                raise ValueError("invalid COFF string offset")
            start = strings + pos
            return raw[start : raw.index(b"\0", start, limit)].decode("latin1")

        self.symbols = {}
        i = 0
        while i < total:
            name, off, sec, typ, storage, aux = struct.unpack_from("<8sIhHBB", raw, table + 18 * i)
            label = long_name(word(name, 4)) if not word(name) else name.rstrip(b"\0").decode("latin1")
            if sec > count or i + aux >= total:
                raise ValueError(f"invalid COFF symbol {label}")
            self.symbols[i] = Symbol(label, off, sec, typ, storage)
            i += 1 + aux
        self.sections = {}
        for n in range(1, count + 1):
            name, size, ptr, rp, nr, flags = struct.unpack_from("<8s8xIII4xH2xI", raw, 20 + 40 * (n - 1))
            label = name.rstrip(b"\0").decode("latin1")
            if label.startswith("/"):
                label = long_name(int(label[1:]))
            if ptr + size > len(raw) and ptr:
                raise ValueError(f"truncated COFF section {label}")
            if flags & 0x01000000:  # IMAGE_SCN_LNK_NRELOC_OVFL
                nr, rp = word(raw, rp) - 1, rp + 10
            payload = raw[ptr : ptr + size] if ptr else b""
            rels = []
            for j in range(nr):
                off, idx, kind = struct.unpack_from("<IIH", raw, rp + 10 * j)
                if kind == 0:  # IMAGE_REL_I386_ABSOLUTE is padding
                    continue
                if idx not in self.symbols or off >= size:
                    raise ValueError(f"invalid COFF relocation in {label}+{off:#x}")
                # A lone unannotated provider may never need a body comparison.
                if kind in (DIR32, DIR32NB, SECREL, REL32) and off + 4 > len(payload):
                    raise ValueError(f"truncated COFF relocation in {label}+{off:#x}")
                rels.append((off, idx, kind))
            self.sections[n] = Section(label, payload, sorted(rels), size)

        self.function_symbols = [s for s in self.symbols.values()
                                 if s.section > 0 and s.function and s.storage in (2, 3)]

    def function_end(self, sym):
        limit = len(self.sections[sym.section].data)
        return min((s.offset for s in self.function_symbols
                    if s.section == sym.section and sym.offset < s.offset < limit), default=limit)

    def functions(self):
        # A PROC name in the listing carries no COFF section or linkage.
        defined = {}
        for sym in self.function_symbols:
            if defined.setdefault(sym.name, sym) != sym:
                raise ValueError(f"ambiguous COFF function definition for {sym.name}")
        return defined


@dataclass
class Unit:
    path: str
    obj: Coff
    # Defined COFF symbol -> (original address, annotated byte count)
    functions: dict[Symbol, tuple[int, int]]


def progress_records():
    path = ROOT / "progress/matches.json"
    if not path.exists():
        return ()
    return json.loads(path.read_text(encoding="utf-8"))["functions"].values()


def _source_key(path: str | Path) -> str:
    """Compare Windows paths lexically on any host, preserving report spelling separately."""
    return ntpath.normcase(ntpath.normpath(path)).replace("\\", "/")


def recorded_symbols(records):
    result = defaultdict(dict)
    for item in records:
        if item.get("exact") is True and item.get("symbol"):
            va = int(item["va"], 16)
            key = _source_key(item["file"])
            if result[key].setdefault(va, item["symbol"]) != item["symbol"]:
                raise ValueError(f"conflicting progress symbols for {hx(va)} in {key}")
    return result


def map_unit(path: Path, obj: Coff, listing: str, sizes: dict[int, int], *, symbols=None) -> Unit:
    """Require an unambiguous /FAsc procedure for each annotated function."""
    try:
        annos = match.parse_annotations(path, sizes)
    except SystemExit as exc:
        raise ValueError(str(exc)) from exc
    if not annos:
        raise ValueError(f"{path}: no FUNCTION annotations")

    name = path.resolve()
    expected = {}
    if name.is_relative_to(ROOT):
        name = name.relative_to(ROOT)
        if symbols is None:
            symbols = recorded_symbols(progress_records())
        expected = symbols.get(_source_key(name), {})

    # /FAsc names the staged copy in src_dir, unlike project-relative progress.
    source_base = _source_key(path.name)
    in_source = None
    proc = None
    seen = set()
    headers = set()
    lines = {}
    offsets = {}
    for n, line in enumerate(listing.splitlines(), 1):
        if m := re.match(r"^;\s*File\s+(.+)", line):
            in_source = ntpath.basename(_source_key(m[1].strip())) == source_base
            if proc is not None and in_source:
                # A PROC opened under a header can switch to the TU before
                # its first line. It must then provide a source line of its own.
                headers.discard(proc)
        elif m := re.match(r"^([^;\s]\S*)\s+PROC\b", line):
            if proc is not None:
                raise ValueError(f"{path}: listing line {n}: unterminated PROC {proc} before {m[1]}")
            proc = m[1]
            if proc in seen:
                raise ValueError(f"{path}: listing line {n}: duplicate PROC {proc}")
            seen.add(proc)
            if in_source is False:
                headers.add(proc)
        elif m := re.match(r"^([^;\s]\S*)\s+ENDP\b", line):
            if m[1] != proc:
                raise ValueError(f"{path}: listing line {n}: mismatched ENDP {m[1]} for PROC {proc}")
            proc = None
        elif proc and in_source and (m := re.match(r"^;\s*(?:Line\s+(\d+)|(\d+)\s*:)", line)):
            lines.setdefault(proc, int(m[1] or m[2]))
        elif proc and proc not in offsets:
            # VC9 prints a section offset before the first emitted byte, sometimes
            # before the source marker. Continuation rows have only byte pairs.
            if m := re.match(r"^\s*([0-9a-fA-F]{5,8})\s+[0-9a-fA-F]{2}(?:\s|$)", line):
                offsets[proc] = int(m[1], 16)
    if proc is not None:
        raise ValueError(f"{path}: unterminated PROC {proc}")

    defined = obj.functions()
    entries = {label: (s.section, s.offset) for label, s in defined.items()}
    for label, offset in offsets.items():
        if label in defined and offset != defined[label].offset:
            raise ValueError(f"{path}: PROC {label} listing offset {offset:#x} "
                             f"disagrees with COFF offset {defined[label].offset:#x}")
    # Without a recorded symbol, an omitted PROC or source marker can make
    # a later helper look like the first function. Headers are outside the
    # annotation intervals. Multiple labels may share one physical entry.
    if any(int(a["va"], 16) not in expected for a in annos):
        listed = {entries[label] for label in headers | lines.keys() if label in entries}
        for label, entry in entries.items():
            if entry not in listed:
                raise ValueError(f"{path}: missing PROC or source marker for COFF function {label}")

    functions = {}
    mapped_entries = {}
    for i, a in enumerate(annos):
        end = annos[i + 1]["line"] if i + 1 < len(annos) else sys.maxsize
        candidates = sorted((line, s) for s, line in lines.items() if a["line"] <= line < end)
        where = f"{path}:{a['line']}: {a['va']}"
        if not candidates:
            raise ValueError(f"{where}: no PROC")
        first, label = candidates[0]
        if label not in defined:
            raise ValueError(f"{where}: PROC {label} has no COFF function")
        for line, other in candidates[1:]:
            if line == first and entries.get(other) != entries[label]:
                raise ValueError(f"{where}: ambiguous PROC at line {first}: {label}, {other}")
        va = int(a["va"], 16)
        recorded = expected.get(va, label)
        if entries.get(recorded) != entries[label]:
            raise ValueError(f"{where}: PROC {label} disagrees with exact progress symbol {recorded}")
        entry = entries[recorded]
        if entry in mapped_entries:
            raise ValueError(f"{where}: repeated mapping for PROC {recorded}, "
                             f"same COFF entry as {mapped_entries[entry]}")
        mapped_entries[entry] = recorded
        functions[defined[recorded]] = va, a["size"]
    return Unit(name.as_posix(), obj, functions)


class Image:
    def __init__(self, path: Path):
        manifest = json.loads((ROOT / "builds/pc-1.04.json").read_text(encoding="utf-8"))
        self.raw = path.read_bytes()
        self.sha256 = hashlib.sha256(self.raw).hexdigest().upper()
        if self.sha256 != manifest["sha256"]:
            raise ValueError(f"{path}: wrong pc-1.04 SHA-256 ({self.sha256})")
        import pefile

        pe = pefile.PE(data=self.raw, fast_load=True)
        self.base = pe.OPTIONAL_HEADER.ImageBase
        self.sections = {
            s.Name.rstrip(b"\0").decode(): (
                self.base + s.VirtualAddress,
                s.Misc_VirtualSize,
                s.PointerToRawData,
                s.SizeOfRawData,
            )
            for s in pe.sections
        }
        pe.parse_data_directories(
            directories=[
                pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"],
                pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_TLS"],
            ]
        )
        self.tls_index = pe.DIRECTORY_ENTRY_TLS.struct.AddressOfIndex
        self.imports = {
            i.address: i.name.decode() if i.name else f"#{i.ordinal}"
            for d in pe.DIRECTORY_ENTRY_IMPORT
            for i in d.imports
        }

    def section(self, va: int) -> str:
        for name, (start, size, _, _) in self.sections.items():
            if start <= va < start + size:
                return name
        return ""

    def read(self, va: int, size: int) -> bytes:
        # The virtual tail of .data is BSS. Never read it as adjacent file data.
        name = self.section(va)
        if name:
            start, length, ptr, raw_size = self.sections[name]
            off = va - start
            if 0 <= size and off + size <= min(length, raw_size):
                return self.raw[ptr + off : ptr + off + size]
        raise ValueError(f"no raw PE bytes at {hx(va)} + {size}")


def identifier(name: str) -> str:
    """Match ordinary VC9 Class::Method to Class_Method, preserving decorated
    names for overloads, operators, templates and all COFF binding checks."""
    if name.startswith("__imp_"):
        name = name[6:]
    if name.startswith("??_7"):
        cls, _, base = name[4:].partition("@@6B")
        if "?$" not in cls:
            cls = "_".join(reversed(cls.split("@")))
        base = base.rstrip("@")
        if base and "?$" not in base:
            base = "_".join(reversed(base.split("@")))
        return (cls + "_" + base).rstrip("_")
    head = name.split("@@", 1)[0]
    if name.startswith("??") or "?$" in head:
        return name
    if name.startswith("?"):
        return "_".join(reversed(head[1:].split("@")))
    return re.sub(r"@\d+$", "", name.removeprefix("_").removeprefix("@"))


class Index:
    """Independent anchors, never populated from observed relocation values."""

    def __init__(self):
        self.names = defaultdict(set)
        self.records = defaultdict(list)
        self.definitions = {}
        self.by_va = {}
        self.partial = defaultdict(set)
        self.local_bss = {}
        self.local_rdata = {}

    def add_record(self, row):
        va = int(row["va"], 16)
        kind = row["kind"]
        self.records[va].append(row)
        if not row["status"].startswith("confirmed-"):
            return
        for field in ("local_bss", "local_rdata"):
            if field not in row:
                continue
            local = row[field]
            keys = {"file", "symbol", "size"}
            if field == "local_rdata":
                keys.add("element_size")
            if (kind != "global" or not isinstance(local, dict) or set(local) != keys
                    or not isinstance(local["file"], str) or not local["file"].endswith(".cpp")
                    or not isinstance(local["symbol"], str) or not local["symbol"].startswith("?")
                    or type(local["size"]) is not int or local["size"] <= 0):
                raise ValueError(f"invalid {field} record at {hx(va)}")
            key = local["file"], local["symbol"]
            if key in self.local_bss or key in self.local_rdata or ("local_bss" in row and "local_rdata" in row):
                raise ValueError(f"duplicate local storage record for {key}")
            if field == "local_bss":
                self.local_bss[key] = va, local["size"]
            else:
                width = local["element_size"]
                if type(width) is not int or width not in (1, 2, 4, 8) or local["size"] % width or va % width:
                    raise ValueError(f"invalid local element size or alignment at {hx(va)}")
                self.local_rdata[key] = va, local["size"], width
        for label in [row["name"], *(row.get("aliases") or [])]:
            if isinstance(label, str):
                self.names[kind, label].add(va)
        if kind == "vtable" and row.get("class_name"):
            self.names[kind, row["class_name"]].add(va)

    def define(self, name: str, va: int):
        if va in self.by_va or name in self.definitions:
            raise ValueError(f"duplicate FUNCTION definition: {name} at {hx(va)}")
        self.definitions[name] = va
        self.by_va[va] = name

    @classmethod
    def load(cls, units):
        index = cls()
        for table in ("functions", "globals", "vtables"):
            with (ROOT / f"symbols/{table}.jsonl").open(encoding="utf-8") as f:
                for line in f:
                    if line.strip():
                        row = json.loads(line)
                        if row.get("va") and row["build"] == "pc-1.04":
                            index.add_record(row)
        # Progress does not record COFF linkage. Keep names for review, but
        # never export a potentially static function from an absent TU.
        covered = {u.path for u in units}
        selected = {va for u in units for va, _ in u.functions.values()}
        progress = ROOT / "progress/matches.json"
        if progress.exists():
            for item in json.loads(progress.read_text(encoding="utf-8"))["functions"].values():
                va = int(item["va"], 16)
                if item["file"] not in covered and va not in selected and item["exact"] and item["symbol"]:
                    index.by_va[va] = item["symbol"]
                    index.partial[item["symbol"]].add(va)
        return index


@dataclass
class Site:
    file: str
    function: int
    va: int
    symbol: str
    relocation: int
    addend: int
    target: int
    section: str
    kind: str = ""
    source: str = ".text"
    owner: str = ""
    owner_file: str = ""
    owner_va: int = 0
    owner_scope: str = ""
    owner_section: int = 0
    owner_offset: int = 0
    binding_scope: str | None = None
    evidence: str = ""
    target_errors: list[str] = field(default_factory=list)
    binding_error: str = ""
    review: list[str] = field(default_factory=list)
    payload: dict = field(default_factory=dict)
    table: TableCheck | None = field(default=None, repr=False)
    tables: list[TableCheck] = field(default_factory=list, repr=False)
    local_target: Symbol | None = field(default=None, repr=False)

    @property
    def coff_field(self):
        return self.owner_file, self.owner_section, self.owner_offset + self.va - self.owner_va

    @property
    def base(self):
        return (self.target - self.addend) & MASK

    @property
    def target_status(self):
        if self.target_errors:
            return "failed"
        return "verified" if self.evidence else "unproven"

    @property
    def errors(self):
        return self.target_errors + ([self.binding_error] if self.binding_error else [])

    @property
    def status(self):
        return "failed" if self.binding_error else self.target_status

    def as_dict(self):
        row = dict(
            {k: v for k, v in vars(self).items() if k not in ("table", "tables", "local_target")},
            function=hx(self.function),
            va=hx(self.va),
            owner_va=hx(self.owner_va),
            target=hx(self.target),
            base=hx(self.base),
            errors=self.errors,
            target_status=self.target_status,
            status=self.status,
            providers=[dict(t.provider, slots=[hx(s.va) for s in t.slots], status=t.status,
                            error=t.error, payload=t.payload) for t in self.tables],
        )
        if self.local_target is not None:
            sym = self.local_target
            row["local_target"] = dict(scope=self.owner_file, section=sym.section, offset=sym.offset,
                                       type=sym.typ, storage=sym.storage)
        return row


@dataclass(eq=False)
class TableCheck:
    """One physical comparison. Bindings of its slots can still change later in the audit."""
    payload: dict
    provider: dict = field(default_factory=dict)
    slots: list[Site] = field(default_factory=list)
    error: str = ""
    status: str = "unproven"
    targets: list[tuple] = field(default_factory=list)


def walk_sites(sites):
    """Traverse indirect references, including shared or cyclic table graphs, once per walk."""
    seen = set()
    pending = list(sites)
    while pending:
        site = pending.pop()
        yield site
        for table in site.tables:
            if table not in seen:
                seen.add(table)
                pending.extend(table.slots)


def worst(statuses):
    return max(statuses, key=STATES.index, default="verified")


def literal_kind(sym, sec):
    """Only VC9 pool symbols may use content as their sole identity."""
    name = sym.name
    if name.startswith("??_C@"):
        return "string"
    if name.startswith(("__xmm@", "__mask@@")):
        return "simd"
    if re.fullmatch(r"__real@(?:[0-9a-fA-F]{8}|[0-9a-fA-F]{16})", name):
        return "double" if len(name.partition("@")[2]) == 16 else "float"
    if sym.local and (name in ("", sec.name) or name.startswith(("$SG", "$LN"))
                      or (name == "$table" and sec.relocs)):
        return "table" if sec.relocs else "constant"
    return None


def string_extent(name):
    """VC9 encodes the byte count including the narrow or UTF-16 terminator."""
    match = re.match(r"\?\?_C@_([01])([0-9]|[A-P]{1,8}@)", name)
    if not match:
        return None
    unit = 2 if match[1] == "1" else 1
    encoded = match[2]
    if encoded.isdigit():
        size = int(encoded) + 1
    else:
        # A through P are hexadecimal digits 0 through F, most significant first.
        size = 0
        for digit in encoded[:-1]:
            size = size * 16 + ord(digit) - ord("A")
    return (size, unit) if size and size % unit == 0 else None


def extent(obj, sym):
    """End at the next data definition, excluding section symbols and labels."""
    limit = len(obj.sections[sym.section].data)
    return min(
        (
            other.offset
            for other in obj.symbols.values()
            if other.section == sym.section
            and sym.offset < other.offset < limit
            and other.storage in (2, 3)
            and not other.name.startswith("$LN")
        ),
        default=limit,
    )


def function_body(unit, sym):
    """Compare competing code including relocation identities, independent of symbol indices."""
    sec = unit.obj.sections[sym.section]
    end = unit.obj.function_end(sym)
    fields = []
    for off, idx, typ in sec.relocations(sym.offset, end):
        target = unit.obj.symbols[idx]
        fields.append((off - sym.offset, typ, target.relocation_identity(unit)))
    return sec.data[sym.offset:end], tuple(fields)


class Audit:
    def __init__(self, pe: Image, index: Index, digest=None):
        self.pe = pe
        self.index = index
        self.input_digest = digest
        self.sites = []
        self.bindings = defaultdict(list)
        self.placements = defaultdict(list)
        self.tables = {}
        self.definitions = defaultdict(list)
        self.defined_sections = defaultdict(set)
        self.local_functions = {}
        self.ambiguous_locals = set()
        self.functions = 0
        self.function_results = {}

    def run(self, units):
        units = sorted(units, key=lambda u: u.path)
        self.unit_count = len(units)
        self.definitions = defaultdict(list)
        self.defined_sections = defaultdict(set)
        entries = {}
        for i, u in enumerate(units):
            if i and units[i - 1].path == u.path:
                raise ValueError(f"duplicate COFF unit path: {u.path}")
            seen = set()
            local_positions = {}
            for s in u.obj.symbols.values():
                if s.local and s.section > 0 and s.name and s.name != u.obj.sections[s.section].name:
                    position = s.section, s.offset
                    if local_positions.setdefault(s.name, position) != position:
                        self.ambiguous_locals.add((u.path, s.name))
                if s.storage == 2 and s.section > 0:
                    # A second symbol record need not be a second definition.
                    key = s.name, s.section, s.offset, s.function
                    if key in seen:
                        continue
                    seen.add(key)
                    sec_name = u.obj.sections[s.section].name.partition("$")[0]
                    self.defined_sections[s.name].add(sec_name)
                    self.definitions[s.name].append((u, s))
            for sym, (va, _) in u.functions.items():
                if va in entries:
                    raise ValueError(f"duplicate annotated VA {hx(va)}")
                entries[va] = u.path
                if sym.storage == 2:
                    self.index.define(sym.name, va)
                else:
                    # Retain the signature for address review, never as an export.
                    self.index.by_va[va] = sym.name
                    self.local_functions[va] = u.path
        self.functions = len(entries)
        if not entries:
            raise ValueError("nothing to check")
        for u in units:
            for fn, (va, size) in sorted(u.functions.items(), key=lambda item: item[1][0]):
                sec = u.obj.sections[fn.section]
                end = u.obj.function_end(fn)
                tail = sec.data[fn.offset + size : end]
                if (
                    size <= 0
                    or fn.offset + size > end
                    or tail.strip(b"\xcc")
                    or any(fn.offset + size <= off < end for off, _, _ in sec.relocs)
                    or self.pe.section(va) != ".text"
                ):
                    raise ValueError(f"{u.path}: incompatible function extent {hx(va)} {fn.name}")
                # Also protect the unrelocated switch index maps in .text. A
                # different instruction layout makes the site correspondence invalid.
                if not self.compare(u, fn, fn, va, size, ".text"):
                    raise ValueError(f"{u.path}: non-relocation bytes differ at {hx(va)}")
        self.check_bindings()
        self.check_providers()
        self.finish_tables(entries)
        return self

    def finish_tables(self, entries):
        # Physical slot counts live in self.sites only. Each function's counters
        # cover its code fields, and its verdict also includes all dependencies.
        for table in self.tables.values():
            table.status = "failed" if table.error else worst(s.status for s in walk_sites(table.slots))
        code = defaultdict(list)
        for site in self.sites:
            if site.source == ".text":
                code[site.function].append(site)
        for va, path in sorted(entries.items()):
            sites = code[va]
            counts = Counter(s.status for s in sites)
            deps = {hx(s.base) for s in walk_sites(sites) if s.kind == "vtable"}
            verdict = worst([*counts, *(t.status for s in sites for t in s.tables)])
            self.function_results[hx(va)] = dict(
                file=path, code_sites=len(sites), vtable_deps=sorted(deps),
                verified=counts["verified"], unproven=counts["unproven"], failed=counts["failed"],
                status=verdict,
            )

    def compare(self, u, fn, owner, va, size, source, table=None, caller_u=None):
        """Check a COFF span against raw bytes, following each relocation separately."""
        fn_u = caller_u or u
        sec = u.obj.sections[owner.section]
        start = owner.offset
        raw = self.pe.read(va, size)
        cursor = start
        equal = True
        for off, idx, typ in sec.relocations(start, start + size, va):
            equal &= sec.data[cursor:off] == raw[cursor - start : off - start]
            cursor = off + 4
            sym = u.obj.symbols[idx]
            pos = va + off - start
            target = word(raw, off - start)
            if typ == REL32:
                target = (target + pos + 4) & MASK
            elif typ == DIR32NB:
                target = (target + self.pe.base) & MASK
            elif typ == SECREL:
                # VC9 emits SECREL for __declspec(thread) variables.
                if sym.section <= 0 and sym.name not in self.defined_sections and "tls" not in sym.name.lower():
                    raise ValueError(f"unknown SECREL section at {hx(pos)}")
                if ".tls" in self.pe.sections:
                    target += self.pe.sections[".tls"][0]
            site = Site(
                fn_u.path,
                fn_u.functions[fn][0],
                pos,
                sym.name,
                typ,
                struct.unpack_from("<i", sec.data, off)[0],
                target,
                self.pe.section(target),
                source=source,
                owner=owner.name,
                owner_file=u.path,
                owner_va=va,
                owner_scope=u.path if owner.local else "",
                owner_section=owner.section,
                owner_offset=owner.offset,
            )
            self.sites.append(site)
            if table is not None:
                table.slots.append(site)
                table.targets.append((sym.relocation_identity(u), site.addend))
                if sym.local:
                    site.local_target = sym
            self.check_target(site, u, fn, sym, fn_u)
            if source == "vtable" and (typ != DIR32 or site.section != ".text" or site.kind != "function_pointer"):
                site.target_errors.append("vtable slot requires an absolute code pointer")
        return equal and sec.data[cursor : start + size] == raw[cursor - start :]

    def providers(self, u, sym):
        if sym.storage == 2:
            return self.definitions.get(sym.name, ())
        return [(u, sym)] if sym.section > 0 else []

    def check_target(self, site, u, fn, sym, fn_u=None):
        fn_u = fn_u or u
        sec = u.obj.sections.get(sym.section)
        name = sym.name
        start, size = fn_u.functions[fn]
        if site.relocation == SECREL:
            # An external reference may bind to a different COMDAT even when
            # the referencing object contains a definition of its own.
            defined_secs = {sec.name.partition("$")[0]} if sec else set()
            if sym.storage == 2:
                defined_secs.update(self.defined_sections.get(name, ()))
            bad_secs = sorted(s for s in defined_secs if s != ".tls")
            site.kind = "tls"
            if bad_secs:
                site.target_errors.append(f"SECREL requires .tls, COFF symbol defined in {', '.join(bad_secs)}")
            elif ".tls" not in self.pe.sections or site.section != ".tls" or self.pe.section(site.base) != ".tls":
                site.target_errors.append("expected .tls")
            else:
                self.check_name(site, "global")
            if not defined_secs and not site.target_errors:
                # A suggestive name and a matching VA cannot prove the COFF section.
                site.review.append("unresolved SECREL definition")
                site.evidence = ""
        elif sym.local and not sym.function and site.source != "vtable" and (
                (u is fn_u and sym.section == fn.section) or (site.source == "table" and sym.storage == 6)):
            site.kind = "switch_entry" if sym.storage == 6 or site.source != ".text" else "switch_base"
            if u is not fn_u:
                labels = [(owner, bounds) for owner, bounds in u.functions.items()
                          if sym.section == owner.section and 0 <= sym.offset - owner.offset < bounds[1]]
                if len(labels) != 1:
                    site.review.append("unresolved provider label")
                    return
                fn, (start, size) = labels[0]
            delta = (sym.offset - fn.offset + site.addend) & MASK
            if sym.section != fn.section or delta >= size or site.target != start + delta:
                site.target_errors.append(f"wrong local destination, expected {hx(start + delta)}")
            else:
                site.evidence = "function-relative offset"
            return
        elif name in ("__tls_array", "__tls_index"):
            site.kind = "tls"
            if name == "__tls_array":
                # This link-time constant is an x86 TEB offset, not a VA.
                site.section = "TEB"
                self.expect(site, {0x2C}, "TEB.ThreadLocalStoragePointer")
            else:
                self.expect(site, {self.pe.tls_index}, "PE TLS directory")
        elif name.startswith("__imp_"):
            site.kind = "import"
            actual = self.pe.imports.get(site.base)
            if not actual or actual != identifier(name) or site.addend:
                site.target_errors.append(f"wrong IAT entry ({actual})")
            else:
                site.evidence = "PE import"
        elif sym.function or site.relocation == REL32:
            site.kind = "call" if site.relocation == REL32 else "function_pointer"
            if sym.storage == 2 and name not in self.index.definitions and name in self.index.partial:
                site.review.append("unavailable COFF linkage for an omitted definition")
                if site.base not in self.index.partial[name]:
                    self.expect(site, self.index.partial[name], "omitted definition")
            definitions = self.providers(u, sym)
            bodies = set()
            for provider, definition in definitions:
                section = provider.obj.sections[definition.section]
                if section.name.partition("$")[0] != ".text":
                    site.target_errors.append(f"non-code function provider in {provider.path}")
                elif definition.offset >= len(section.data):
                    site.target_errors.append(f"function outside code section in {provider.path}")
                elif not definition.function:
                    site.review.append(f"untyped code provider in {provider.path}")
                elif len(definitions) > 1:
                    bodies.add(function_body(provider, definition))
            if site.section != ".text" or self.pe.section(site.base) != ".text":
                site.target_errors.append("expected .text")
            if site.addend:
                site.target_errors.append(f"nonzero function entry addend {site.addend:+d}")
            if sym in u.functions:
                expected = u.functions[sym][0]
                self.expect(site, {expected}, "same TU")
            elif sym.storage == 2 and name in self.index.definitions:
                self.expect(site, {self.index.definitions[name]}, "cross TU")
            else:
                self.check_name(site, "function")
                if not site.addend and site.section == ".text" and self.pe.imports:
                    self.check_import_thunk(site)
            if sym.storage == 2 and site.base in self.local_functions:
                site.review.append("external reference reaches a static function")
                site.evidence = ""
            elif sym.local and sym not in u.functions and site.base in self.index.by_va:
                site.review.append("static reference reaches a different function definition")
                site.evidence = ""
            if len(bodies) > 1:
                site.review.append("competing function definitions differ")
                site.evidence = ""
            if site.base in self.index.by_va and self.index.by_va[site.base] != name:
                known = self.index.by_va[site.base]
                reason = "signature" if identifier(name) == identifier(known) else "callee name"
                site.review.append(f"{reason} differs from definition {known}")
        elif name.startswith("??_7") or re.search(r"vf?table", name, re.I):
            site.kind = "vtable"
            if site.addend % 4:
                site.target_errors.append("misaligned vtable addend")
            elif site.addend:
                site.review.append("interior vtable pointer")
            if site.section != ".rdata" or self.pe.section(site.base) != ".rdata":
                site.target_errors.append("expected .rdata vtable")
            elif self.pe.section(word(self.pe.read(site.base, 4))) != ".text":
                site.target_errors.append("first vtable entry is not code")
            if not site.errors:
                for def_u, def_sym in self.providers(u, sym):
                    if def_u.obj.sections[def_sym.section].name.partition("$")[0] != ".rdata":
                        site.target_errors.append(f"non-.rdata vtable provider in {def_u.path}")
                        continue
                    self.follow(site, def_u, fn, def_sym, "vtable", caller_u=fn_u)
            self.check_name(site, "vtable")
            if not site.tables and not site.target_errors:
                site.review.append("no vtable provider available for slot checks")
                site.evidence = ""
        elif (sec and sec.name.partition("$")[0] == ".rdata" or
              sym.storage == 2 and self.definitions.get(name)) and (kind := literal_kind(sym, sec)):
            site.kind = kind
            if site.section != ".rdata" or self.pe.section(site.base) != ".rdata":
                site.target_errors.append("expected .rdata literal")
            else:
                for def_u, def_sym in self.providers(u, sym):
                    if def_u.obj.sections[def_sym.section].name.partition("$")[0] != ".rdata":
                        site.target_errors.append(f"non-.rdata literal provider in {def_u.path}")
                    else:
                        self.follow(site, def_u, fn, def_sym, "table", caller_u=fn_u)
            return  # pooled copies of the same literal may have distinct addresses
        else:
            site.kind = "global"
            section = self.pe.section(site.base)
            if site.section not in (".data", ".rdata") or section != site.section:
                site.target_errors.append("expected .data or .rdata")
            if site.base in self.pe.imports:
                site.target_errors.append("global points into IAT")
            definitions = self.providers(u, sym)
            missing_initializer = False
            for def_u, def_sym in definitions:
                provider_section = def_u.obj.sections[def_sym.section]
                expected = provider_section.name.partition("$")[0]
                if expected == ".bss":
                    expected = ".data"
                if section != expected:
                    site.target_errors.append(f"expected {expected} from {def_u.path}")
                elif site.section == section:
                    # Check all competing writable initializers, including
                    # a zero-filled definition competing with a pointer.
                    initialized = False
                    if section == ".data" and len(definitions) > 1:
                        initialized = len(provider_section.data) > def_sym.offset
                        if not initialized:
                            missing_initializer = True
                            site.review.append(f"unavailable competing initializer in {def_u.path}")
                    elif section == ".data" and provider_section.relocs:
                        end = extent(def_u.obj, def_sym)
                        initialized = any(provider_section.relocations(def_sym.offset, end))
                    if section == ".rdata" or initialized:
                        self.follow(site, def_u, fn, def_sym, "table", caller_u=fn_u)
            if sym.local and (u.path, name) in self.index.local_bss:
                self.check_local_bss(site, u, sym)
            elif sym.local and (u.path, name) in self.index.local_rdata:
                self.check_local_rdata(site, u, sym)
            else:
                self.check_name(site, "global")
            if missing_initializer:
                site.evidence = ""
            if site.section == ".rdata" and not site.evidence and re.search(r"@@[23].*A$", name):
                site.review.append("non-const declaration in read-only data")
        # Internal-linkage names are local to a TU. Full decorations distinguish
        # valid overloads. Never use the spelling of a compiler label as a key.
        site.binding_scope = u.path if sym.local else ""
        key = (site.binding_scope, name)
        # Compiler labels and pooled literals return above. For named bindings
        # a TU and spelling must identify one physical local definition.
        if key in self.ambiguous_locals:
            raise ValueError(f"{u.path}: ambiguous local COFF definition for {name}")
        self.bindings[key].append(site)
        if site.kind in ("global", "vtable"):
            for provider, definition in self.providers(u, sym):
                self.placements[provider.path, definition.section, definition.offset].append(site)

    def check_local_rdata(self, site, unit, sym):
        """Bind only dedicated, fully compared arrays of unrelocated scalar data."""
        va, size, width = self.index.local_rdata[unit.path, sym.name]
        section = unit.obj.sections.get(sym.section)
        ordinary = self.index.names.get(("global", identifier(sym.name)), set())
        if ordinary and ordinary != {va}:
            site.target_errors.append("conflicting global and local read-only records")
        elif (sym.storage != 3 or sym.offset or not section or section.name != ".rdata"
              or section.declared_size != size or len(section.data) != size or section.relocs
              or any(other.section == sym.section and other.storage in (2, 3)
                     and other != sym and other.name != section.name for other in unit.obj.symbols.values())):
            site.target_errors.append("expected dedicated local read-only definition")
        elif (site.source != ".text" or site.relocation != DIR32 or site.section != ".rdata"
              or site.base != va or not 0 <= site.addend <= size - width or site.addend % width
              or self.pe.section(va + size - 1) != ".rdata"):
            site.target_errors.append(f"local read-only data expected {hx(va)} and complete element")
        elif (len(site.tables) != 1 or site.table.slots or site.table.error
              or site.table.provider["scope"] != unit.path or site.table.provider["size"] != size
              or site.payload["obj"] != section.data.hex() or site.payload["pe"] != site.payload["obj"]):
            site.target_errors.append("expected one complete matching local read-only payload")
        elif not site.target_errors:
            site.evidence = "scoped read-only DB"

    def check_local_bss(self, site, unit, sym):
        """Require a dedicated zero-initialized section and the full TU-local name."""
        va, size = self.index.local_bss[unit.path, sym.name]
        section = unit.obj.sections.get(sym.section)
        ordinary = self.index.names.get(("global", identifier(sym.name)), set())
        if ordinary and ordinary != {va}:
            site.target_errors.append("conflicting global and local BSS records")
        elif (sym.storage != 3 or sym.offset or not section or section.name != ".bss"
              or section.declared_size != size or section.data or section.relocs
              or any(other.section == sym.section and other.storage in (2, 3)
                     and other != sym and other.name != section.name for other in unit.obj.symbols.values())):
            site.target_errors.append("expected dedicated local BSS definition")
        elif (site.source != ".text" or site.relocation != DIR32 or site.section != ".data"
              or site.base != va or not 0 <= site.addend < size):
            site.target_errors.append(f"local BSS expected {hx(va)} and in-bounds addend")
        else:
            start, length, _, raw_size = self.pe.sections[".data"]
            # The file-backed prefix may end in the middle of a zero-initialized object.
            backed = min(size, max(0, start + raw_size - va))
            if va < start or va + size > start + length:
                site.target_errors.append("local BSS extends outside .data")
            elif backed and self.pe.read(va, backed) != bytes(backed):
                site.target_errors.append("nonzero or truncated local BSS initializer")
            elif not site.target_errors:
                site.evidence = "scoped BSS DB"

    def check_import_thunk(self, site):
        """An FF 25 jump to a PE import occupies six bytes. Only the first is callable."""
        for offset in range(6):
            start = site.target - offset
            if self.pe.section(start) != ".text" or self.pe.section(start + 5) != ".text":
                continue
            if self.pe.read(start, 2) != b"\xff\x25":
                continue
            imported = self.pe.imports.get(word(self.pe.read(start + 2, 4)))
            if not imported:
                continue
            if offset:
                site.target_errors.append(f"interior import thunk destination ({imported}+{offset})")
            elif imported != identifier(site.symbol):
                site.target_errors.append(f"wrong import thunk ({imported})")
            else:
                site.evidence = "PE import thunk"
            return

    @staticmethod
    def expect(site, addresses, evidence):
        if site.base not in addresses:
            site.target_errors.append(f"{evidence} expected " + "/".join(map(hx, sorted(addresses))))
        elif len(addresses) == 1:
            site.evidence = evidence
        else:
            site.review.append(f"ambiguous {evidence} binding")

    def check_name(self, site, kind):
        targets = self.index.names.get((kind, site.symbol), set())
        if not targets:
            targets = self.index.names.get((kind, identifier(site.symbol)), set())
        if targets:
            self.expect(site, targets, f"{kind} DB")
        elif site.base in self.index.records:
            actual = self.index.records[site.base]
            site.review.append("DB label " + "/".join(r["name"] for r in actual))
        if kind == "function" and targets and site.base not in targets and site.section == ".text":
            jump = self.pe.read(site.base, 5)
            if jump[0] == 0xE9 and (site.base + 5 + word(jump, 1)) & MASK in targets:
                site.review.append("direct JMP thunk to expected function")

    def follow(self, site, u, fn, sym, source, caller_u=None):
        sec = u.obj.sections[sym.section]
        end = extent(u.obj, sym)
        payload = sec.data[sym.offset : end]
        if not 0 <= site.addend < len(payload):
            site.target_errors.append("invalid payload extent or addend")
            return
        width = LITERAL_WIDTH.get(site.kind, 0)
        terminator = 0
        if site.kind == "string":
            layout = string_extent(sym.name)
            if layout is None:
                site.review.append(f"unknown string literal extent in {u.path}")
            else:
                width, terminator = layout
                if site.addend >= width or site.addend % terminator:
                    site.target_errors.append(f"invalid string literal addend in {u.path}")
        # A section can contain both relocated tables and plain literals.
        # Walk each vtable once, but recheck switch entries relative to each
        # referencing function even if the compiler reuses a table.
        key = (u.path, sym.section, sym.offset, sym.local, sym.name, site.base,
               (site.file, fn) if source == "table" else None)
        table = self.tables.get(key)
        if table is None:
            original = self.pe.read(site.base, len(payload))
            provider = dict(file=u.path, symbol=sym.name, section=sym.section, offset=sym.offset,
                            scope=u.path if sym.local else "", base=hx(site.base), size=len(payload))
            table = self.tables[key] = TableCheck(dict(obj=payload.hex(), pe=original.hex()), provider)
            if not self.compare(u, fn, sym, site.base, len(payload), source, table, caller_u=caller_u):
                table.error = f"payload {payload.hex()} != {original.hex()}"
            elif len(payload) < width:
                table.error = f"truncated {site.kind} literal in {u.path}"
            elif terminator and any(payload[width - terminator : width]):
                table.error = f"missing string literal terminator in {u.path}"
            elif table.slots and table.slots[0].va - site.base < width:
                table.error = f"relocated {site.kind} literal in {u.path}"
            elif source == "vtable":
                if len(payload) % 4 or [s.va - site.base for s in table.slots] != list(range(0, len(payload), 4)):
                    table.error = "incomplete vtable slot relocation coverage"
                for row in self.index.records.get(site.base, ()):
                    count = row.get("slot_count") or len(row.get("slots") or ())
                    if (row["kind"] != "vtable" or not row["status"].startswith("confirmed-")
                            or not count or identifier(sym.name) not in
                            (row["name"], row.get("class_name"), *(row.get("aliases") or []))):
                        continue
                    if len(payload) != count * 4:
                        table.error = f"expected {count} vtable slots in {u.path}"
                    elif not table.error:
                        for expected in row.get("slots", ()):
                            slot = table.slots[expected["index"]]
                            if expected.get("va") and slot.target != int(expected["va"], 16):
                                slot.target_errors.append(f"vtable DB expected {expected['va']}")
        if site.table is None:
            site.table = table
        if table not in site.tables:
            site.tables.append(table)
        # A single payload cannot represent several competing definitions.
        site.payload = table.payload if len(site.tables) == 1 else {}

    def check_providers(self):
        # A back edge can encounter a table before its last slot or payload
        # error is known. Only use the completed comparisons as evidence.
        needed = set()
        for site in self.sites:
            if not site.tables:
                continue
            site.target_errors.extend(t.error for t in site.tables if t.error)
            # The cached comparison is shared by references with different addends.
            # Each shifted read must fit entirely in raw provider bytes.
            if site.addend and (width := LITERAL_WIDTH.get(site.kind)):
                for table in site.tables:
                    if table.error:
                        continue
                    detail = f"{site.kind} literal at addend {site.addend} in {table.provider['file']}"
                    if site.addend + width > table.provider["size"]:
                        site.target_errors.append(f"truncated {detail}")
                    elif any(s.va < site.target + width and s.va + 4 > site.target for s in table.slots):
                        site.target_errors.append(f"relocated {detail}")
            if site.kind not in ("global", "vtable") and not site.target_errors and not site.review:
                if all(not t.slots for t in site.tables):
                    site.evidence = "raw payload"
                elif all(s.kind == "switch_entry" and s.evidence for t in site.tables for s in t.slots):
                    site.evidence = "switch entries and raw bytes"
            if len(site.tables) < 2:
                continue
            if len({t.provider["size"] for t in site.tables}) > 1:
                # A matching prefix does not establish the full extent.
                site.review.append("competing provider extents differ")
                site.evidence = ""
            elif len({tuple((s.va, s.relocation) for s in t.slots) for t in site.tables}) > 1:
                site.review.append("competing provider relocation layouts differ")
                site.evidence = ""
            else:
                # Preserve the full local symbol for a tie, even when the
                # underlying COFF records really are identical.
                for slots in zip(*(t.slots for t in site.tables)):
                    if all(s.local_target for s in slots) and len({
                            (s.owner_file, s.symbol, s.addend, s.kind) for s in slots}) == 1:
                        needed.update(s.coff_field for s in slots)
                if any(t.targets != site.tables[0].targets for t in site.tables[1:]):
                    site.review.append("competing provider relocation targets or addends differ")
                    site.evidence = ""

        # Keep v4 unchanged elsewhere. A single-provider alias of a competing
        # field must carry the same identity on every walk.
        for slot in self.sites:
            if slot.local_target and slot.coff_field not in needed:
                slot.local_target = None

        # Distinct names (even static and external aliases) can refer to one
        # COFF definition. A rejected address cannot displace a valid alias.
        for (path, section, offset), sites in self.placements.items():
            candidates = [s for s in sites if not s.errors]
            if len({s.base for s in candidates}) > 1:
                for site in candidates:
                    site.review.append(f"conflicting alias addresses for {path} section {section}+{offset:#x}")
                    site.evidence = ""

    def check_bindings(self):
        reverse = defaultdict(set)
        spellings = defaultdict(list)
        for key, sites in self.bindings.items():
            if not key[0]:
                spellings[identifier(key[1])].extend(sites)
            addresses = {s.base for s in sites}
            for va in addresses:
                reverse[va].add(key)
            if len(addresses) > 1:
                message = "contradictory binding " + ", ".join(map(hx, sorted(addresses)))
                for site in sites:
                    site.binding_error = message
        # Distinct C++ overloads can have distinct addresses. Flag C/C++
        # linkage drift separately, without conflating real C++ overloads.
        for sites in spellings.values():
            if len({s.base for s in sites}) > 1 and len({s.symbol.startswith("?") for s in sites}) > 1:
                for site in sites:
                    site.review.append("C and C++ declarations point to different addresses")
        self.aliases = {}
        for va, keys in reverse.items():
            if len(keys) > 1:
                self.aliases[hx(va)] = sorted(f"{path}::{name}" if path else name for path, name in keys)
                for key in keys:
                    for site in self.bindings[key]:
                        if site.base == va:
                            site.review.append("multiple COFF symbols at " + hx(va))

    def failed(self, strict=False):
        return any(s.errors or (strict and (s.review or not s.evidence)) for s in self.sites)

    def binding_conflicts(self):
        """Describe each binding in its COFF scope. Frequency is never target evidence."""
        result = []
        for (scope, name), sites in sorted(self.bindings.items()):
            if not any(s.binding_error for s in sites):
                continue
            by_base = defaultdict(list)
            seen = set()
            # An alias can impose stricter requirements on the very same
            # field (e.g. a vtable slot). Retain the worst local observation.
            for site in sorted(sites, key=lambda s: (-STATES.index(s.target_status), s.source, s.owner, s.owner_va)):
                # A data table is traversed per caller to check local labels.
                # Its physical COFF field still contributes only once here.
                identity = (*site.coff_field, site.va, site.base)
                if identity in seen:
                    continue
                seen.add(identity)
                by_base[site.base].append(site)
            destinations = []
            for base, uses in sorted(by_base.items()):
                counts = Counter(s.target_status for s in uses)
                row = dict(base=hx(base), sites=len(uses),
                           local={state: counts[state] for state in STATES})
                if len(uses) == 1:
                    s = uses[0]
                    row["singleton"] = dict(file=s.owner_file or s.file, source=s.source, va=hx(s.va),
                                            owner=s.owner, owner_va=hx(s.owner_va))
                destinations.append(row)
            result.append(dict(scope=scope, symbol=name, sites=len(seen), observations=len(sites),
                               destinations=destinations))
        return result

    def summary(self):
        counts = defaultdict(Counter)
        for site in self.sites:
            group = site.kind if site.source == ".text" else site.source + "_slot"
            counts[group][site.status] += 1
            if site.review:
                counts[group]["review"] += 1
        return dict(
            sha256=self.pe.sha256,
            functions=self.functions,
            sites=len(self.sites),
            counts=dict(sorted(counts.items())),
            aliases=len(self.aliases),
        )

    def as_dict(self):
        return dict(
            verifier_version=VERIFIER_VERSION,
            input_digest=self.input_digest,
            summary=dict(self.summary(), units=self.unit_count),
            functions=self.function_results,
            aliases=self.aliases,
            binding_conflicts=self.binding_conflicts(),
            sites=[s.as_dict() for s in self.sites],
        )


def unique_keys(pairs):
    data = {}
    for key, value in pairs:
        if key in data:
            raise ValueError(f"duplicate artifact key {key}")
        data[key] = value
    return data


class Artifacts:
    """A private capture is usable only after a complete, stable audit."""

    def __init__(self, directory, paths, digest, replay):
        self.directory = Path(directory)
        self.manifest = self.directory / "manifest.json"
        self.names = {p: p.relative_to(ROOT).as_posix() for p in paths}
        if not self.names or len(paths) != len(self.names):
            raise ValueError("empty or duplicate artifact source inventory")
        self.digest = digest
        self.replay = replay
        if replay:
            data = json.loads(self.manifest.read_text(encoding="utf-8"), object_pairs_hook=unique_keys)
            if (not isinstance(data, dict) or type(data.get("version")) is not int or data["version"] != 1
                    or data.get("input_digest") != digest or not isinstance(data.get("units"), dict)
                    or data["units"].keys() != set(self.names.values())):
                raise ValueError("stale or incomplete relocation artifact manifest")
            self.records = data["units"]
        else:
            self.directory.mkdir(parents=True, exist_ok=False)
            self.records = {}

    def load(self, path):
        name = self.names[path]
        payloads = []
        for suffix in (".obj", ".cod"):
            file = self.directory / (name + suffix)
            if not file.resolve().is_relative_to(self.directory.resolve()):
                raise ValueError(f"artifact outside capture directory: {file}")
            payloads.append(file.read_bytes())
        return payloads[0], payloads[1].decode("latin1")

    def check(self, path, raw, listing):
        name = self.names[path]
        payloads = {".obj": raw, ".cod": listing.encode("latin1")}
        if not all(payloads.values()):
            raise ValueError(f"empty object or listing for {name}")
        hashes = {suffix: hashlib.sha256(data).hexdigest() for suffix, data in payloads.items()}
        if self.replay:
            expected = self.records[name]
            if not isinstance(expected, dict) or any(expected.get(k) != v for k, v in hashes.items()):
                raise ValueError(f"relocation artifact digest mismatch for {name}")
        else:
            for suffix, data in payloads.items():
                file = self.directory / (name + suffix)
                file.parent.mkdir(parents=True, exist_ok=True)
                with file.open("xb") as output:
                    output.write(data)
        return hashes

    def finish(self, hashes):
        if self.replay:
            return
        units = dict(zip(self.names.values(), hashes, strict=True))
        data = dict(version=1, input_digest=self.digest, units=units)
        with self.manifest.open("x", encoding="utf-8", newline="\n") as output:
            json.dump(data, output, sort_keys=True, indent=2)
            output.write("\n")


def effective_sizes(paths, records):
    """Only implicitly sized annotations depend on optional AOT/export indexes."""
    sizes = match.load_size_map()
    landed = {int(row["va"], 16): row["orig_size"] for row in records}
    selected = {}
    for path in paths:
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            marker = match.FUNC_ANNO_RE.search(line)
            if not marker or marker[2]:
                continue
            va = int(marker[1], 16)
            size = sizes.get(va, landed.get(va))
            if type(size) is not int or size <= 0:
                raise ValueError(f"{path}: no valid size for {hx(va)}")
            if va in landed and (type(landed[va]) is not int or landed[va] != size):
                raise ValueError(f"{path}: index and landed size disagree for {hx(va)}")
            selected[va] = size
    return selected


def source_inventory():
    return sorted((ROOT / "decomp/src").rglob("*.cpp"))


def verify(paths, exe=DEFAULT_EXE, jobs=4, *, save_artifacts=None, offline_artifacts=None,
           full_tree=False) -> Audit:
    """Check all supplied TUs together. For a gate use result.failed(strict=True)."""
    image = Image(exe)
    paths = [p.resolve() for p in paths]
    digest = input_digest(ROOT, paths, image.sha256)
    if save_artifacts is not None and offline_artifacts is not None:
        raise ValueError("choose capture or replay")
    folder = offline_artifacts if offline_artifacts is not None else save_artifacts
    artifacts = Artifacts(folder, paths, digest, offline_artifacts is not None) if folder is not None else None
    records = progress_records()
    sizes = effective_sizes(paths, records)
    symbols = recorded_symbols(records)

    def build(path, compiled):
        raw, listing = compiled
        hashes = artifacts.check(path, raw, listing) if artifacts else None
        unit = map_unit(path, Coff(raw), listing, sizes, symbols=symbols)
        if artifacts:
            # Optional AOT indexes can supply sizes absent from annotations.
            spans = sorted((sym.name, va, size) for sym, (va, size) in unit.functions.items())
            hashes["spans"] = hashlib.sha256(json.dumps(spans).encode()).hexdigest()
            if artifacts.replay and hashes != artifacts.records[artifacts.names[path]]:
                raise ValueError(f"relocation artifact function spans changed for {path}")
        return unit, hashes

    with ThreadPoolExecutor(jobs) as pool:
        if offline_artifacts is not None:
            compiled = pool.map(artifacts.load, paths)
        elif len(paths) == 1:
            compiled = [compile_tu(paths[0])]
        else:
            compiled = compile_batch(paths, jobs)
        built = list(pool.map(build, paths, compiled))
    if len(built) != len(paths):
        raise ValueError("incomplete relocation build")
    units = [unit for unit, _ in built]
    audit = Audit(image, Index.load(units), digest).run(units)
    if full_tree and sorted(paths) != sorted(p.resolve() for p in source_inventory()):
        raise ValueError("source inventory changed during audit, rerun verification")
    if sizes != effective_sizes(paths, progress_records()):
        raise ValueError("effective function spans changed during audit, rerun verification")
    if digest != input_digest(ROOT, paths, image.sha256):
        raise ValueError("verification inputs changed during audit, rerun verification")
    if artifacts:
        artifacts.finish([hashes for _, hashes in built])
    return audit


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("files", nargs="*", type=Path, help="default: all decomp/src/**/*.cpp")
    parser.add_argument("--exe", type=Path, default=DEFAULT_EXE, help="local pc-1.04 Driver.exe")
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--json", action="store_true", help="include every site, binding and payload")
    archive = parser.add_mutually_exclusive_group()
    archive.add_argument("--save-artifacts", type=Path, help="retain COFF and listings in a new private directory")
    archive.add_argument("--offline-artifacts", type=Path, help="replay a complete saved capture without SSH")
    parser.add_argument("--strict", action="store_true", help="also reject unproven targets and review flags")
    args = parser.parse_args(argv)
    paths = args.files or source_inventory()
    try:
        audit = verify(paths, args.exe, args.jobs, save_artifacts=args.save_artifacts,
                       offline_artifacts=args.offline_artifacts, full_tree=not args.files)
    except (ValueError, OSError, struct.error, zlib.error, subprocess.TimeoutExpired, ImportError) as exc:
        print(f"verify_relocs: {exc}", file=sys.stderr)
        return 2
    if args.json:
        print(json.dumps(audit.as_dict()))
    else:
        summary = audit.summary()
        print(f"{len(paths)} TUs, {audit.functions} functions, {len(audit.sites)} relocation checks")
        print("kind               verified  unproven    failed   review*")
        for group, counts in summary["counts"].items():
            print(
                f"{group:18} {counts['verified']:8} {counts['unproven']:9}"
                f" {counts['failed']:9} {counts['review']:9}"
            )
        print(f"* Review flags can overlap any result. {len(audit.aliases)} VAs have multiple symbols.")
        for conflict in audit.binding_conflicts():
            scope = conflict["scope"]
            name = (scope + "::" if scope else "") + conflict["symbol"]
            destinations = []
            for row in conflict["destinations"]:
                text = f"{row['base']} x {row['sites']}"
                if "singleton" in row:
                    use = row["singleton"]
                    text += f" ({use['file']} {use['va']})"
                destinations.append(text)
            print(f"Binding conflict {name}: {', '.join(destinations)}")
        for s in audit.sites:
            if s.errors or (args.strict and (s.review or not s.evidence)):
                reasons = s.errors + s.review
                if s.target_status == "unproven":
                    reasons.append("no independent anchor")
                print(
                    f"{s.file} {hx(s.function)} {s.source} {hx(s.va)} -> {hx(s.target)}"
                    f" {s.section} {s.symbol} [local {s.target_status}, overall {s.status}]: {', '.join(reasons)}"
                )
    return int(audit.failed(args.strict))


if __name__ == "__main__":
    raise SystemExit(main())
