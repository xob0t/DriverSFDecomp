"""Remote half of ci_compile_link_diag. Only run compilers in the ocean scratch tree."""
from __future__ import annotations

from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import gzip
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile
import time


SELECTION = {1: "NODUPLICATES", 2: "ANY", 3: "SAME_SIZE", 4: "EXACT_MATCH",
             5: "ASSOCIATIVE", 6: "LARGEST", 7: "NEWEST"}
LINK_FLAGS = ["/nologo", "/dll", "/noentry", "/nodefaultlib", "/opt:noref",
              "/incremental:no", "/machine:x86", "/manifest:no", "/out:probe.dll"]


def read_coff(raw: bytes, matches=None, pe=None) -> dict:
    """Read a regular VC9 x86 object. Section and symbol indices stay COFF-native."""
    if len(raw) < 20:
        raise ValueError("truncated COFF header")
    machine, count, _, table, nsym, opt, _ = struct.unpack_from("<HHIIIHH", raw)
    strings = table + nsym * 18
    if machine != 0x14C or opt or table < 20 + count * 40 or strings + 4 > len(raw):
        raise ValueError("invalid or unsupported i386 COFF object")
    end = strings + struct.unpack_from("<I", raw, strings)[0]
    if not strings + 4 <= end <= len(raw):
        raise ValueError("invalid COFF string table")

    def long_name(offset):
        if not 4 <= offset < end - strings:
            raise ValueError("bad string table offset")
        start = strings + offset
        return raw[start:raw.index(b"\0", start, end)].decode("latin1")

    sections, data, relocs, alternates = [], {}, {}, {}
    for number in range(1, count + 1):
        pos = 20 + (number - 1) * 40
        name, _, _, size, ptr, rp, _, nr, _, flags = struct.unpack_from("<8sIIIIIIHHI", raw, pos)
        name = name.rstrip(b"\0").decode("latin1")
        if name.startswith("/"):
            name = long_name(int(name[1:]))
        if (ptr and ptr + size > len(raw)) or (nr and (not rp or rp + 10 * nr > len(raw))):
            raise ValueError("truncated COFF section or relocations")
        if flags & 0x01000000:
            raise ValueError("extended relocation count unsupported")
        data[number] = raw[ptr:ptr + size] if ptr else b""
        if name == ".drectve":
            # LINK switches are case insensitive, decorated names are not.
            # Quotes can enclose the whole switch or either decorated name.
            for token in re.findall(rb'(?:[^\s"\0]|"[^"\0]*")+', data[number]):
                option = token.replace(b'"', b"").decode("latin1")
                match = re.fullmatch(r"[/\-]alternatename:([^=]+)=([^=]+)", option, re.I)
                if match:
                    alias, target = match.groups()
                    if alternates.setdefault(alias, target) != target:
                        raise ValueError(f"conflicting /alternatename directives for {alias}")
        relocs[number] = list(struct.iter_unpack("<IIH", raw[rp:rp + 10 * nr]))
        sections.append(dict(index=number, name=name, size=size, flags=flags, relocations=nr))

    symbols, definitions, undefined, weak = {}, [], {}, {}
    index = 0
    while index < nsym:
        pos = table + 18 * index
        key, value, sec, typ, storage, aux = struct.unpack_from("<8sIhHBB", raw, pos)
        if index + aux >= nsym or sec > count:
            raise ValueError("invalid COFF symbol or auxiliary record")
        name = (long_name(int.from_bytes(key[4:], "little")) if key[:4] == b"\0" * 4
                else key.rstrip(b"\0").decode("latin1"))
        symbols[index] = name
        section = sections[sec - 1] if sec > 0 else None
        if storage == 3 and aux and section and name == section["name"] and typ == 0:
            # IMAGE_AUX_SYMBOL.Section, including the associated section number.
            checksum, parent, selection = struct.unpack_from("<IHB", raw, pos + 18 + 8)
            if section["flags"] & 0x1000:
                section.update(selection=SELECTION[selection], checksum=checksum)
                if selection == 5:
                    section["parent"] = parent
        elif storage == 105 and aux:
            weak[name] = struct.unpack_from("<I", raw, pos + 18)[0]
        elif storage == 2 and sec == 0 and not value:
            undefined[name] = []
        elif (storage == 2 and sec >= -1) or (storage == 3 and section):
            binding = "static" if storage == 3 else "common" if sec == 0 else "external"
            definitions.append(dict(name=name, section=sec, value=value, binding=binding,
                                    function=bool(typ & 0x20)))
        index += 1 + aux

    sites = {}
    for section in sections:
        n = section["index"]
        if section["flags"] & 0x1000 and "selection" not in section:
            raise ValueError(f"missing COMDAT selection in section {n}")
        if section.get("selection") == "EXACT_MATCH":
            # Relocation indices vary by object. Compare their target names instead.
            targets = [(off, symbols[i], kind) for off, i, kind in relocs[n]]
            section["content_id"] = hashlib.sha256(data[n] + repr(targets).encode()).hexdigest()
        # Keep COFF provenance even for vtable slots, helper bodies and other
        # references outside the functions recorded in progress/matches.json.
        for off, idx, kind in relocs[n]:
            name = symbols[idx]
            if name in undefined or name in weak:
                site = dict(section=n, section_offset=off, type=kind)
                sites[n, off] = site
                undefined.setdefault(name, []).append(site)
    for definition in definitions:
        n = definition["section"]
        if n > 0 and "selection" in sections[n - 1]:
            sections[n - 1].setdefault("key", definition["name"])

    # Recover target VAs only inside previously landed functions whose current
    # non-relocated bytes still agree with the reference image. No disassembly.
    by_section = defaultdict(list)
    for d in definitions:
        if d["function"] and d["section"] > 0 and matches and d["name"] in matches:
            by_section[d["section"]].append((d["value"], matches[d["name"]]))
    for n, entries in by_section.items():
        for start, match in entries:
            va, size = int(match["va"], 16), match["orig_size"]
            code = bytearray(data[n][start:start + size])
            original = pe.get_data(va - pe.OPTIONAL_HEADER.ImageBase, size)
            if len(code) != size or len(original) != size:
                continue
            refs = []
            for off, idx, kind in relocs[n]:
                delta = off - start
                if not 0 <= delta <= size - 4 or kind not in (6, 20):
                    continue
                addend = struct.unpack_from("<I", code, delta)[0]
                operand = struct.unpack_from("<I", original, delta)[0]
                code[delta:delta + 4] = original[delta:delta + 4]
                # IMAGE_REL_I386_DIR32 and IMAGE_REL_I386_REL32 respectively.
                target = (operand - addend + (va + delta + 4 if kind == 20 else 0)) & 0xffffffff
                if (n, off) in sites:
                    refs.append((sites[n, off], target, delta))
            if code == original:
                for site, target, delta in refs:
                    site.update(caller=match["va"], offset=delta, target=f"0x{target:08X}")
    return dict(sections=sections, definitions=definitions, undefined=undefined, alternatename=alternates,
                weak={name: symbols[idx] for name, idx in weak.items()})


def invoke(command):
    start = time.monotonic()
    proc = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=120)
    log = proc.stdout.decode("cp1252", errors="replace").replace("\r", "")
    return dict(exit=proc.returncode, ms=round((time.monotonic() - start) * 1000),
                log=log.replace(str(Path.cwd()).replace("/", "\\"), ".").strip())


def build(cfg, paths, jobs):
    import pefile  # Installed in the manifest's remote venv only.

    compiler = cfg["compiler"]
    binary = Path(compiler["remote_binary"]).read_bytes()
    if hashlib.sha256(binary).hexdigest().upper() != cfg["sha256"].upper():
        raise ValueError("remote binary digest differs from compiler-flags.json")
    pe = pefile.PE(data=binary, fast_load=True)
    matches = defaultdict(dict)
    for entry in json.loads(Path("progress/matches.json").read_text())["functions"].values():
        if entry["exact"]:
            matches[entry["file"]][entry["symbol"]] = entry
    cl = [compiler["remote_cl"], *cfg["flags"], r"/Idecomp\include", r"/Itypes\include"]

    def compile_one(item):
        index, path = item
        stem = f"unit{index:04d}"
        unit = dict(path=path)
        if path.endswith(".h"):
            src = Path(stem + ".cpp")
            include = Path(path).relative_to("decomp/include").as_posix()
            src.write_text(f'#include "{include}"\n')
            command = [*cl, "/W3", "/Fo" + stem + ".obj", str(src)]
            unit["w3"] = invoke(command)
        else:
            src = path.replace("/", "\\")
            flags = [*cl, "/I" + src.rsplit("\\", 1)[0]]
            obj = Path(stem + ".obj")
            command = [*flags, "/FAsc", "/Fa" + stem + ".cod", "/Fo" + str(obj), src]
            unit["compile"] = invoke(command)
            # Never link the warning pass's object.
            unit["w3"] = invoke([*flags, "/W3", "/Fo" + stem + "w.obj", src])
            if not unit["compile"]["exit"]:
                unit["object"] = str(obj)
                unit["coff"] = read_coff(obj.read_bytes(), matches[path], pe)
        return unit

    with ThreadPoolExecutor(max_workers=jobs) as pool:
        units = list(pool.map(compile_one, enumerate(paths)))
    objects = [u["object"] for u in units if "object" in u]
    link = None
    if objects:
        Path("objects.rsp").write_text("\n".join(objects) + "\n")
        link = invoke([compiler["remote_link"], *LINK_FLAGS, "@objects.rsp"])
    return dict(units=units, link=link, link_flags=LINK_FLAGS)


def run(archive):
    """One SSH batch, isolated even when several checkouts run concurrently."""
    previous = Path.cwd()
    with tempfile.TemporaryDirectory(prefix="dsf_ci_") as scratch:
        archive.extractall(scratch)
        os.chdir(scratch)
        try:
            request = json.loads(Path("request.json").read_text())
            result = build(**request)
            sys.stdout.buffer.write(gzip.compress(json.dumps(result).encode()))
        finally:
            os.chdir(previous)
