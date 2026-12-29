#!/usr/bin/env python3
"""Offline x86 ABI checks for landed Driver declarations. Requires libclang 18.1.1."""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import ctypes
from dataclasses import dataclass
from itertools import combinations
import json
import os
from pathlib import Path
import re
import sys

if __package__:
    from .abi_inputs import INCLUDE_DIRS, PRELUDE, SOURCES, SYSTEM, input_digest, source_files
    from .audit_decomp_quality import ANNOTATION, _definition_follows, mask
else:
    from abi_inputs import INCLUDE_DIRS, PRELUDE, SOURCES, SYSTEM, input_digest, source_files
    from audit_decomp_quality import ANNOTATION, _definition_follows, mask

try:
    from clang import cindex as ci
except ImportError:
    raise SystemExit("Install the Python wheel libclang==18.1.1 to run the ABI audit.")

ROOT = Path(__file__).resolve().parents[1]
CC = {1: "__cdecl", 2: "__stdcall", 3: "__fastcall", 4: "__thiscall"}
FUNC = {"FUNCTION_DECL", "FUNCTION_TEMPLATE", "CXX_METHOD", "CONSTRUCTOR",
        "DESTRUCTOR", "CONVERSION_FUNCTION"}
RECORD = {"CLASS_DECL", "STRUCT_DECL", "UNION_DECL", "CLASS_TEMPLATE"}
SCOPES = RECORD | {"NAMESPACE", "LINKAGE_SPEC", "UNEXPOSED_DECL"}
ALIGN = re.compile(r"__declspec\s*\(\s*align\s*\(\s*(\w+)\s*\)\s*\)")
PACK = re.compile(r"^[ \t]*#\s*pragma\s+pack\s*\(([^)]*)\)", re.M)

# Explicit ledger pairs only. A nearby count, even on a normalized owner
# alias, cannot establish which array it describes.
FIELD_ARRAY_COUNTS = {
    ("dsf_HighLevelAIRouteManager", "active_requests"): "active_count",
    ("dsf_CameraSceneManager", "spline_nodes"): "spline_node_count",
}

# Both declaration audits must use the same VC9 /MT storage model.
STDINT = """
typedef signed char int8_t; typedef unsigned char uint8_t;
typedef short int16_t; typedef unsigned short uint16_t;
typedef int int32_t; typedef unsigned int uint32_t;
typedef long long int64_t; typedef unsigned long long uint64_t;
"""


def rows(root, table):
    path = f"symbols/{table}.jsonl"
    with (root / path).open(encoding="utf-8-sig") as stream:
        for line, text in enumerate(stream, 1):
            if text.strip():
                item = json.loads(text)
                if item.get("build", "pc-1.04") == "pc-1.04":
                    yield f"{path}:{line}", item


def number(value):
    value = int(value, 0) if isinstance(value, str) else value
    if type(value) is not int or value < 0:
        raise ValueError("expected a nonnegative integer")
    return value


def qualified(cursor):
    names = []
    while cursor and cursor.kind != ci.CursorKind.TRANSLATION_UNIT:
        if cursor.spelling:
            names.append(cursor.displayname if cursor.kind.name in RECORD else cursor.spelling)
        cursor = cursor.semantic_parent
    return "::".join(reversed(names))


def canonical(t):
    return t.get_canonical().spelling.replace(" *", "*").replace(" &", "&")


def scalar(t):
    return bool(re.fullmatch(r"(?:const )?(?:(?:unsigned |signed )?(?:char|short|int|long|long long)"
                             r"|void|bool|float|double|wchar_t)(?:\*|&)*", t))


def weak(t):
    return t.removeprefix("const ") in {"void*", "unsigned int", "uint32_t", "ptr32_t"}


def weak_only(types):
    # Different qualifiers on void itself do not stand in for a concrete
    # pointee. Keep the distinction in parameters, returns and global types.
    if {"void*", "const void*", "volatile void*", "const volatile void*"}.issuperset(types):
        return False
    # A placeholder cannot reconcile two mutually incompatible concrete types.
    return placeholder(types) and len({t for t in types if not weak(t)}) == 1


def placeholder(types):
    return any(weak(t) for t in types) and any(
        not weak(t) and ("*" in t or "&" in t) for t in types)


@dataclass(frozen=True)
class Function:
    name: str
    site: str
    va: int | None
    cc: str
    result: str
    args: tuple
    qualifiers: str
    linkage: str
    external_decl: bool
    cleanup: int | None
    internal: bool
    receiver: str
    template: tuple

    @property
    def shape(self):
        return self.args, self.qualifiers

    @property
    def signature(self):
        return f"{self.linkage}{self.result} {self.cc} {self.name}({', '.join(self.args)}){self.qualifiers}"


# Measured VC9 retail record layouts (size, alignment). The parser prelude
# also contains incomplete models, so a positive Clang size alone is not proof.
VC9_ITERATORS = {
    "std::_String_const_iterator<char, std::char_traits<char>, std::allocator<char> >",
    "std::_String_iterator<char, std::char_traits<char>, std::allocator<char> >",
    "std::_Vector_const_iterator<FixedString68, std::allocator<FixedString68> >",
    "std::_Vector_iterator<FixedString68, std::allocator<FixedString68> >",
}


def vc9_member_record(t, *, result, marked):
    """Only admit independently measured prelude types in the observed role."""
    if t.spelling in VC9_ITERATORS:
        layout = (8, 4)
    elif marked and result and t.spelling == "std::basic_string<wchar_t>":
        layout = (28, 4)
    elif marked and not result and t.spelling == "std::forward_iterator_tag":
        layout = (1, 1)
    else:
        return False
    if (t.get_size(), t.get_align()) != layout:
        return False
    decl = t.get_declaration()
    origin = decl.location.file
    return bool(decl.is_definition() and origin and Path(origin.name).resolve() == PRELUDE.resolve())


def stack_bytes(cc, params, result, member, *, marked=False):
    """x86 stack bytes popped by the callee, or None for unknown lowering."""
    if cc == "__cdecl":
        return 0
    if cc not in CC.values():
        return None
    registers = 2 if cc == "__fastcall" else 0
    total = 0
    if member and cc == "__stdcall":
        total += 4
    elif member and registers:
        registers -= 1
    thiscall = member and cc == "__thiscall"
    if result.kind == ci.TypeKind.RECORD:
        if result.get_size() < 0 or registers:
            return None
        if "std" in result.spelling and not (
                thiscall and vc9_member_record(result, result=True, marked=marked)):
            return None
        # VC9 returns even small thiscall records through a hidden stack pointer.
        if member or result.get_size() not in (1, 2, 4, 8) or not result.is_pod():
            total += 4
    for t in params:
        kind = t.kind.name
        if kind in {"LVALUEREFERENCE", "RVALUEREFERENCE", "CONSTANTARRAY", "INCOMPLETEARRAY"}:
            size = 4
        else:
            size = t.get_size()
        if size <= 0:
            return None
        if kind == "RECORD" and "std" in t.spelling and not (
                thiscall and vc9_member_record(t, result=False, marked=marked)):
            return None
        if registers and size <= 4 and kind not in {"FLOAT", "RECORD"}:
            registers -= 1
        else:
            total += (size + 3) & ~3
    return total


def read_function(cur, site, va):
    kind = cur.kind.name
    method = kind in {"CXX_METHOD", "CONSTRUCTOR", "DESTRUCTOR", "CONVERSION_FUNCTION"}
    if kind == "FUNCTION_TEMPLATE" and cur.semantic_parent.kind.name in RECORD:
        method = True
    member = method and not cur.is_static_method()
    cc_id = ci.conf.lib.clang_getFunctionTypeCallingConv(cur.type)
    cc = CC.get(cc_id, f"unknown({cc_id})")
    # The canonical function type applies parameter array decay and drops
    # top-level cv without changing references to arrays or pointee cv.
    proto = cur.type.get_canonical()
    params = list(proto.argument_types())
    args = [canonical(t) for t in params]
    if proto.is_function_variadic():
        args.append("...")
        cc = "__cdecl"
    qualifiers = " const" if method and cur.is_const_method() else ""
    if method and re.search(r"\bvolatile$", cur.type.spelling):
        qualifiers += " volatile"
    # C linkage has an undecorated USR (no C++ overload suffix).
    is_c = kind == "FUNCTION_DECL" and "#" not in cur.get_usr()
    template = ()
    if kind == "FUNCTION_TEMPLATE":
        # Primary identity includes the template parameter kinds, independently
        # of the function parameter types and the parameter names.
        template = ("primary", tuple((c.kind.name, canonical(c.type)) for c in cur.get_children()
                                     if c.kind.name.startswith("TEMPLATE_") and c.kind.name.endswith("PARAMETER")))
    elif cur.get_num_template_arguments() >= 0 or (method and ci.conf.lib.clang_getSpecializedCursorTemplate(cur)):
        template = ("specialization", cur.get_usr())
    return Function(qualified(cur), site, va, cc, canonical(cur.result_type), tuple(args),
                    qualifiers, 'extern "C" ' if is_c else "",
                    kind == "FUNCTION_DECL" and (cur.storage_class == ci.StorageClass.EXTERN or is_c),
                    stack_bytes(cc, params, cur.result_type.get_canonical(), member, marked=va is not None),
                    cur.linkage != ci.LinkageKind.EXTERNAL,
                    "instance" if member else "static" if method else "", template)


def extern_positions(source, code):
    """Find whole tokens on spliced lines, with Clang's physical UTF-8 columns."""
    lines = source.split("\n")
    continued = []
    for line, text in enumerate(code, 1):
        if line < len(lines) and lines[line - 1].endswith("\\"):
            continued.append(text[:-1])  # mask replaced the backslash with a space
            continue
        for match in re.finditer(r"\bextern\b", "".join(continued) + text):
            start, column = line - len(continued), match.start()
            for part in continued:
                # A splice immediately before the token belongs to its extent.
                if column <= len(part):
                    break
                start += 1
                column -= len(part)
            yield start, len(lines[start - 1][:column].encode("utf-8")) + 1
        continued.clear()


class SourceRangeList(ctypes.Structure):
    """CXSourceRangeList is missing from the libclang 18 Python bindings."""
    _fields_ = [("count", ctypes.c_uint), ("ranges", ctypes.POINTER(ci.SourceRange))]


def inactive_lines(tu, file):
    get = ci.conf.lib.clang_getSkippedRanges
    get.argtypes = [ci.TranslationUnit, ci.File]
    get.restype = ctypes.POINTER(SourceRangeList)
    dispose = ci.conf.lib.clang_disposeSourceRangeList
    dispose.argtypes = [get.restype]
    dispose.restype = None
    result = get(tu, file)
    if not result:
        return set()
    try:
        ranges = result.contents
        return {line for region in ranges.ranges[:ranges.count]
                for line in range(region.start.line, region.end.line + 1)}
    finally:
        dispose(result)


@dataclass(frozen=True, order=True)
class FieldRange:
    offset: int
    size: int
    name: str
    site: str
    confirmed: bool
    type: str


class Audit:
    def __init__(self):
        self.counts = Counter()
        self.issues = []
        self.events = []
        self.stack_checks = []
        self.functions = defaultdict(set)  # declaration -> translation units that saw it
        self.globals = defaultdict(set)
        self.global_arrays = {}  # canonical spelling -> (array kind, qualified element)
        self.global_definitions = set()
        self.records = defaultdict(set)
        self.seen_records = defaultdict(set)
        self.fields = defaultdict(lambda: defaultdict(list))
        self.field_ranges = defaultdict(list)
        self.errors = set()
        self.includes = set()

    def add(self, level, code, name, detail, sites):
        self.issues.append(dict(level=level, code=code, name=name, detail=detail,
                                sites=sorted(set(sites))))
        return self.issues[-1]

    def global_decl(self, cur, site):
        # Language linkage and definitions need not have an extern storage class.
        # Static class members can also have external linkage. A dependent
        # template member has no concrete MSVC mangling to query.
        if (cur.spelling and cur.linkage == ci.LinkageKind.EXTERNAL
                and cur.semantic_parent.kind.name in {"TRANSLATION_UNIT", "NAMESPACE", "LINKAGE_SPEC"}):
            name = qualified(cur)
            linkage = 'extern "C"' if cur.mangled_name.startswith("_") else "extern"
            t = cur.type.get_canonical()
            spelling = canonical(t)
            if t.kind in {ci.TypeKind.INCOMPLETEARRAY, ci.TypeKind.CONSTANTARRAY}:
                # Clang carries the canonical element's top-level qualifiers on the array.
                element = (canonical(t.get_array_element_type()), t.is_const_qualified(),
                           t.is_volatile_qualified(), t.is_restrict_qualified())
                self.global_arrays[spelling] = t.kind, element
            self.globals[name].add((spelling, field_size(cur.type), linkage, site))
            if cur.is_definition():
                self.global_definitions.add(name)

    def packing(self, path, source):
        stack = []
        current = 8
        changed = None
        for match in PACK.finditer(source):
            site = f"{path}:{source.count(chr(10), 0, match.start()) + 1}"
            args = [a.strip() for a in match[1].split(",")]
            op = args[0]
            label = args[1] if len(args) > 1 and not args[1].isdigit() else ""
            if op == "push":
                stack.append((label, current, site))
            elif op == "pop":
                index = next((i for i in reversed(range(len(stack)))
                              if not label or stack[i][0] == label), None)
                if index is None:
                    self.add("confirmed", "pack-pop", path, "No matching pack push", [site])
                else:
                    current = stack[index][1]
                    del stack[index:]
            elif not op:
                current = 8
            if args[-1].isdigit():
                current = int(args[-1])
                changed = site
            self.events.append(dict(kind="pack", site=site, value=match[1], effective=current))
        for _, _, site in stack:
            self.add("confirmed", "pack-push", path, "Missing pack pop", [site])
        if path.endswith(".h") and current != 8 and changed and not stack:
            self.add("confirmed", "pack-leak", path, f"Header leaves pack({current}) active", [changed])
        for match in ALIGN.finditer(source):
            self.events.append(dict(kind="align", site=f"{path}:{source.count(chr(10), 0, match.start()) + 1}",
                                    value=match[1]))

    def record(self, cur, path, site):
        # Clang includes the absolute source path in anonymous record names.
        name = qualified(cur).replace(os.path.normpath(cur.location.file.name), path)
        align, size = cur.type.get_align(), cur.type.get_size()
        template = cur.kind == ci.CursorKind.CLASS_TEMPLATE
        fields = ([c for c in cur.get_children() if c.kind == ci.CursorKind.FIELD_DECL]
                  if template else list(cur.type.get_fields()))
        members = tuple((f.spelling, canonical(f.type), -1 if template else f.get_field_offsetof(),
                         field_size(f.type), f.get_bitfield_width() if f.is_bitfield() else None)
                        for f in fields)
        layout = (align, size, members, site)
        if layout in self.seen_records[name]:
            return
        self.seen_records[name].add(layout)
        if cur.spelling and not cur.is_anonymous() and align > 0:
            self.records[name].add(layout)
        source_fields = defaultdict(dict)
        end = None
        for field, (_, _, bit_offset, width, _) in zip(fields, members):
            field_site = f"{path}:{field.location.line}"
            t = field.type.get_canonical()
            offset = bit_offset // 8
            if offset >= 0 and width > 0 and field.spelling and not field.is_bitfield():
                key = field_key(name, field.spelling)
                if key in self.fields:
                    source_fields[key][field.spelling] = (field_site, offset, width, t)
            while t.kind.name in {"CONSTANTARRAY", "DEPENDENTSIZEDARRAY"}:
                t = t.get_array_element_type()
            if t.kind.name in {"LONGLONG", "ULONGLONG", "DOUBLE", "LONGDOUBLE"}:
                gap = max(offset - end, 0) if end is not None and offset >= 0 else None
                self.events.append(dict(kind="wide", site=field_site, name=f"{name}.{field.spelling}",
                                        type=canonical(t), offset=offset, padding=gap, alignment=align))
                if offset < 0:
                    self.add("uncertain", "wide-dependent", f"{name}.{field.spelling}",
                             "Check the offset in each template instantiation", [field_site])
                elif offset % 8 or align < 8:
                    self.add("uncertain", "packed-wide", f"{name}.{field.spelling}",
                             f"8-byte member at {offset:#x}, enclosing alignment {align}", [field_site])
            end = offset + width if offset >= 0 and width > 0 else None
        for key, source in source_fields.items():
            for db_owner, rows in self.fields[key].items():
                self.compare_fields(name, source, db_owner, rows)

    def field_evidence(self, issue, owner, offset, width, record):
        """Keep exact nested boundaries separate from array review evidence."""
        if record.kind != ci.TypeKind.RECORD:
            return
        rows = sorted(r for r in self.field_ranges[owner]
                      if r.offset < offset + width and r.offset + max(r.size, 1) > offset)
        fields = list(record.get_fields())
        if len(rows) < 2 or len(rows) != len(fields):
            return
        if any(not r.size or not r.confirmed or f.is_bitfield() for r, f in zip(rows, fields)):
            return
        parts = field_parts(offset, width, rows, fields)
        if parts:
            issue["field_parts"] = parts
            self.counts["field_parts"] += 1
        elif len(rows) == 2:
            # A second slot for either symbol can lie outside this member.
            names = {r.name for r in rows}
            if sum(r.name in names for r in self.field_ranges[owner]) != len(rows):
                return
            evidence = field_array(owner, offset, width, rows, fields)
            if evidence:
                issue["field_array"] = evidence
                self.counts["field_array"] += 1

    def compare_fields(self, owner, source, db_owner, rows):
        # Each database owner has its own slots. Keep all evidence at a selected
        # slot, even if the spelling varies. Never select by the source layout.
        names = {n for n, _, _, _ in rows}
        for member, (field_site, offset, width, t) in source.items():
            spellings = field_spellings(member, names)
            slots = {o for n, _, o, _ in rows if n in spellings}
            for db_member, db_site, db_offset, db_size in rows:
                if db_offset not in slots or member not in field_spellings(db_member, source):
                    continue
                self.counts["field_joins"] += 1
                if offset != db_offset:
                    self.counts["field_offset_mismatches"] += 1
                if db_size and width != db_size:
                    self.counts["field_size_mismatches"] += 1
                if offset != db_offset or (db_size and width != db_size):
                    issue = self.add("uncertain", "field-layout", f"{owner}.{member}",
                                     f"offset/size {offset:#x}/{width} vs database {db_offset:#x}/{db_size}",
                                     [field_site, db_site])
                    if offset == db_offset and 0 < db_size < width:
                        self.field_evidence(issue, db_owner, offset, width, t)

    def scan(self, root):
        from dataclasses import replace

        files = {}
        markers = {}
        extern_lines = {}
        directives = {}
        for folder, suffix, key in SOURCES:
            for p in sorted(source_files(root, folder, suffix)):
                path = p.relative_to(root).as_posix()
                files[os.path.normcase(str(p))] = path
                self.counts[key] += 1
                source = p.read_text(encoding="utf-8")
                if source.startswith("\ufeff"):
                    source = "   " + source[1:]  # Clang includes the BOM's three bytes in column numbers.
                masked, comments = mask(source)
                code = masked.split("\n")
                if PACK.search(masked) or ALIGN.search(masked):
                    directives[path] = code
                if positions := set(extern_positions(source, code)):
                    extern_lines[path] = positions
                line, previous = 1, 0
                for pos, comment in comments:
                    if not re.match(r"//\s*FUNCTION\b", comment, re.I):
                        continue
                    line += source.count("\n", previous, pos)
                    previous = pos
                    m = ANNOTATION.fullmatch(comment)
                    beginning = source.rfind("\n", 0, pos) + 1
                    if (not m or source[beginning:pos].strip()
                            or source.endswith("\\\n", 0, beginning)):
                        self.errors.add((f"{path}:{line}", "Malformed FUNCTION marker"))
                        continue
                    newline = source.find("\n", pos)
                    if newline < 0 or not _definition_follows(masked, newline + 1):
                        self.errors.add((f"{path}:{line}", "FUNCTION marker requires a definition on the next line"))
                        continue
                    markers[path, line] = number(m[1])
        if not files:
            self.errors.add((".", "No input .cpp files under decomp/src or .h files under "
                                   "decomp/include or types/include"))
        self.counts["markers"] = len(markers)
        index = ci.Index.create()
        options = ["-x", "c++", "-std=c++98", "-target", "i686-pc-windows-msvc",
                   "-fms-compatibility-version=15.00", "-fms-extensions", "-ferror-limit=0",
                   "-nostdinc", *("-I" + str(root / folder) for folder in INCLUDE_DIRS),
                   "-include", str(PRELUDE)]
        unsaved = [(str(root / inc), STDINT if inc == "stdint.h" else "") for inc in SYSTEM]
        packing_seen = set()
        parsed = set()
        definitions = set()

        def plain_prototype(cur):
            # Skipping bodies ends the cursor before either ';' or the body.
            # A macro invocation can also end in ');' and hide a definition,
            # so the closing parenthesis must belong to the function itself.
            end = cur.extent.end
            if not end.file or not end.offset:
                return False
            extent = tu.get_extent(end.file.name, (end.offset - 1, end.offset + 1))
            tokens = list(tu.get_tokens(extent=extent))
            return [t.spelling for t in tokens] == [")", ";"] and tokens[0].cursor == cur

        def visit(parent):
            for cur in parent.get_children():
                kind = cur.kind.name
                if kind not in SCOPES and kind not in FUNC and kind != "VAR_DECL":
                    continue
                loc = cur.location
                path = files.get(os.path.normcase(loc.file.name)) if loc.file else None
                if not path:
                    continue
                parsed.add(path)
                site = f"{path}:{loc.line}"
                if missing.get(path):
                    start = cur.extent.start
                    missing[path].discard((start.line, start.column))
                # A location can expand to different declarations. Only deduplicate
                # canonical values, and always visit methods in repeated records.
                if kind in SCOPES:
                    if kind in RECORD and cur.is_definition():
                        self.record(cur, path, site)
                    visit(cur)
                elif kind == "VAR_DECL":
                    self.global_decl(cur, site)
                else:
                    va = None
                    marker = path, cur.extent.start.line - 1
                    if marker in markers and matched.setdefault(marker, loc.offset) == loc.offset:
                        va = markers[marker]
                    if va is not None or cur.linkage == ci.LinkageKind.EXTERNAL:
                        f = read_function(cur, site, va)
                        self.functions[f].add(tu.spelling)
                        if f.external_decl and va is None and not plain_prototype(cur):
                            check_definitions[path, loc.offset, cur.spelling].add(f)

        matched = {}
        for path in files.values():
            if path in parsed and path.lower().endswith(".h"):
                continue
            tu = index.parse(str(root / path), args=options, unsaved_files=unsaved,
                             options=ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES |
                                     ci.TranslationUnit.PARSE_DETAILED_PROCESSING_RECORD)
            includes = Counter()
            for inc in tu.get_includes():
                name = os.path.normcase(inc.include.name)
                self.includes.add(name)
                includes[files.get(name)] += 1
            sources = includes.keys() | {path}
            parsed.update(sources)
            missing = {p: extern_lines[p].copy() for p in extern_lines.keys() & sources}
            check_definitions = defaultdict(set)
            for source_path in directives.keys() & sources:
                inactive = inactive_lines(tu, tu.get_file(str(root / source_path)))
                active = "\n".join(text if line not in inactive and (PACK.search(text) or ALIGN.search(text))
                                   else "" for line, text in enumerate(directives[source_path], 1))
                if (source_path, active) not in packing_seen:
                    packing_seen.add((source_path, active))
                    self.packing(source_path, active)
            for d in tu.diagnostics:
                if d.severity >= ci.Diagnostic.Error:
                    filename = d.location.file
                    where = files.get(os.path.normcase(filename.name), path) if filename else path
                    self.errors.add((f"{where}:{d.location.line}", d.spelling))
            visit(tu.cursor)
            # Recover all skipped externs and check possible definitions in one
            # full parse of this TU, preserving the includer's macros and types.
            for p, positions in missing.items():
                # A skipped line in one inclusion can be active in another.
                if positions and includes[p] <= 1:
                    inactive = inactive_lines(tu, tu.get_file(str(root / p)))
                    missing[p] = {pos for pos in positions if pos[0] not in inactive}
            if not check_definitions and not any(missing.values()):
                continue
            # The SDK stubs cover declarations only. Ignore expression diagnostics.
            tu = index.parse(str(root / path), args=options, unsaved_files=unsaved)
            self.includes.update(inc.include.name for inc in tu.get_includes())
            for cur in tu.cursor.walk_preorder():
                if cur.kind.name not in {"VAR_DECL", "FUNCTION_DECL"}:
                    continue
                loc = cur.location
                source_path = files.get(os.path.normcase(loc.file.name)) if loc.file else None
                if check_definitions and cur.kind == ci.CursorKind.FUNCTION_DECL and cur.is_definition():
                    definitions.update(check_definitions.get((source_path, loc.offset, cur.spelling), ()))
                if not missing.get(source_path) or cur.storage_class != ci.StorageClass.EXTERN:
                    continue
                start = cur.extent.start
                if (start.line, start.column) not in missing[source_path]:
                    continue
                site = f"{source_path}:{loc.line}"
                if cur.kind == ci.CursorKind.FUNCTION_DECL:
                    self.functions[read_function(cur, site, None)].add(tu.spelling)
                else:
                    self.global_decl(cur, site)
        # A definition still participates in ABI comparisons, but its source
        # site must never be offered for declaration consolidation.
        for f in definitions:
            self.functions[replace(f, external_decl=False)].update(self.functions.pop(f))
        for path, line in markers.keys() - matched:
            self.errors.add((f"{path}:{line}", f"Unparsed FUNCTION marker 0x{markers[path, line]:08X}"))
        for site, message in self.errors:
            self.add("uncertain", "parse", site, message, [site])
        self.counts["functions"] = len(self.functions)
        self.counts["marked"] = sum(f.va is not None for f in self.functions)
        self.counts["globals"] = sum(map(len, self.globals.values()))
        self.counts["records"] = sum(map(len, self.records.values()))


def field_size(t):
    # Clang reports sizeof(referent) for a reference. Its i686 storage is one pointer.
    if t.get_canonical().kind in {ci.TypeKind.LVALUEREFERENCE, ci.TypeKind.RVALUEREFERENCE}:
        return 4
    return t.get_size()


def field_parts(offset, width, rows, fields):
    parts = []
    pos = offset
    for row, field in zip(rows, fields):
        if (row.offset != pos or field.get_field_offsetof() != (pos - offset) * 8
                or field_size(field.type) != row.size):
            return []
        parts.append(dict(member=field.spelling, symbol=row.name, site=row.site, offset=pos, size=row.size))
        pos += row.size
    return parts if pos == offset + width else []


def raw_array_element(storage):
    """Require a direct product of a count and sizeof(T) for byte storage."""
    bounds = [c for c in storage.get_children() if c.kind.is_expression()]
    if len(bounds) != 1 or bounds[0].kind != ci.CursorKind.BINARY_OPERATOR:
        return
    # sizeof(T *) exposes the same TYPE_REF as sizeof(T). Check the complete
    # operand and require the multiplication to be the outermost operation.
    tokens = [t for t in bounds[0].get_tokens() if t.kind != ci.TokenKind.COMMENT]
    match [t.spelling for t in tokens]:
        case [_, "*", "sizeof", "(", _, ")"]:
            op, ref = tokens[1].cursor, tokens[4].cursor
        case ["sizeof", "(", _, ")", "*", _]:
            op, ref = tokens[4].cursor, tokens[2].cursor
        case _:
            return
    if op == bounds[0] and ref.kind == ci.CursorKind.TYPE_REF:
        return ref.type.get_canonical()


def field_array(owner, offset, width, rows, fields):
    """Compare storage in ledger-sized slots, without assigning a usable limit."""
    db_array, db_count = rows
    if (db_array.offset != offset or FIELD_ARRAY_COUNTS.get((owner, db_array.name)) != db_count.name
            or db_count.type not in ("uint32_t", "int32_t") or db_count.size != 4):
        return
    match = re.fullmatch(r"([a-zA-Z_]\w*)\s*(\*?)\s*\[([1-9][0-9]{0,9})\]", db_array.type)
    if not match:
        return
    slots = int(match[3])
    stride, remainder = divmod(db_array.size, slots)
    storage, count = fields
    array = storage.type.get_canonical()
    if (remainder or not stride or array.kind != ci.TypeKind.CONSTANTARRAY
            or storage.get_field_offsetof() != 0 or count.spelling.removeprefix("m_") != "count"
            or count.type.get_canonical().kind.name not in {"UINT", "INT", "ULONG", "LONG"}
            or field_size(count.type) != db_count.size):
        return
    data_size = field_size(array)
    source_pos = offset + data_size
    if (data_size + db_count.size != width or count.get_field_offsetof() != data_size * 8
            or data_size <= db_array.size or data_size % stride
            or db_count.offset not in (offset + db_array.size, source_pos)):
        return
    element = array.get_array_element_type()
    if bool(match[2]) != (element.kind == ci.TypeKind.POINTER):
        return
    if element.kind == ci.TypeKind.UCHAR:
        element = raw_array_element(storage)
    if element is None or element.get_size() != stride:
        return
    record = element.get_pointee() if match[2] else element
    if record.kind != ci.TypeKind.RECORD or record.spelling != match[1].removeprefix("dsf_"):
        return
    return dict(kind="count-offset-mismatch" if db_count.offset != source_pos else "capacity-mismatch",
                owner=owner, stride=stride, source_slots=data_size // stride, ledger_slots=slots,
                source_count_offset=source_pos, ledger_count_offset=db_count.offset,
                array_symbol=db_array.name, array_site=db_array.site,
                count_symbol=db_count.name, count_site=db_count.site)


def field_key(name, member):
    # Only unqualified C names use the portable prefix, as in type_registry.
    owner = name if "::" in name else name.removeprefix("dsf_")
    return (owner, member.removeprefix("m_").replace("_", "").lower())


def field_spellings(member, names):
    # Within a normalized key, prefer literal spelling on both sides, then ignore
    # m_. Keep unresolved ties and every row for each spelling, regardless of layout.
    if member in names:
        return (member,)
    stem = member.removeprefix("m_")
    return [n for n in names if n.removeprefix("m_") == stem] or names


def group(items, key):
    groups = defaultdict(list)
    for item in items:
        groups[key(item)].append(item)
    return groups


def compare_functions(audit, key, funcs, same_va=False):
    shapes = group(funcs, lambda f: f.shape)
    if len({(f.signature, f.receiver) for f in funcs}) == 1:
        return
    # A single C symbol or VA cannot be an overload set. For C++ only
    # compare like parameter lists as definite identities.
    if same_va or all(f.linkage for f in funcs):
        shapes = {None: funcs}
    for batch in shapes.values():
        here = [f.site for f in batch]
        variants = sorted({f.cc for f in batch})
        if len(variants) > 1:
            audit.add("confirmed", "calling-convention", key, " vs ".join(variants), here)
        elif len({f.receiver for f in batch}) > 1:
            audit.add("confirmed", "receiver", key, "Different implicit receivers", here)
        if len({f.linkage for f in batch}) > 1:
            audit.add("confirmed", "linkage", key, "C and C++ name decoration", here)
        results = sorted({f.result for f in batch})
        if len(results) > 1:
            dependent = any("type-parameter" in t for t in results)
            uncertain = weak_only(results) or dependent or "<" in key.rpartition("::")[0]
            audit.add("uncertain" if uncertain else "confirmed",
                      "placeholder" if weak_only(results) else "return", key, " vs ".join(results), here)
        if len({f.shape for f in batch}) > 1:
            weak_batch = weak_difference(batch)
            code = "parameter-count" if len({len(f.args) for f in batch}) > 1 else "parameter-type"
            audit.add("uncertain" if weak_batch else "confirmed", "placeholder" if weak_batch else code,
                      key, " vs ".join(sorted({f.signature for f in batch})), here)
    if len(shapes) < 2:
        return
    # Compare pairs, since a third declaration need not share their overload evidence.
    visible = {shape: set().union(*(audit.functions[f] for f in batch))
               for shape, batch in shapes.items()}
    landed = {shape: {f.va for f in batch if f.va is not None} for shape, batch in shapes.items()}
    unresolved = defaultdict(set)
    for left, right in combinations(shapes, 2):
        pair = shapes[left] + shapes[right]
        if all(f.linkage for f in pair):
            continue  # checked independently by C symbol
        if left[0] == right[0] and {f.receiver for f in pair} == {"static", "instance"}:
            # A static method cannot overload an instance method on cv alone.
            audit.add("confirmed", "receiver", key, "Static and instance methods with identical parameters",
                      [f.site for f in pair])
            continue
        if visible[left] & visible[right] or (landed[left] and landed[right]):
            continue
        if len({f.cc for f in pair}) > 1:
            unresolved["calling-convention"].update(pair)
        if len(left[0]) != len(right[0]):
            code = "parameter-count"
        elif weak_difference(pair):
            code = "placeholder"
        else:
            code = "method-cv" if left[0] == right[0] else "parameter-type"
        unresolved[code].update(pair)
    for code, batch in unresolved.items():
        variants = {f.cc if code == "calling-convention" else f.signature for f in batch}
        audit.add("uncertain", code, key, " vs ".join(sorted(variants)), [f.site for f in batch])


def weak_difference(funcs):
    if len({(len(f.args), f.qualifiers) for f in funcs}) > 1:
        return False
    diffs = [types for types in zip(*(f.args for f in funcs)) if len(set(types)) > 1]
    return bool(diffs) and all(weak_only(types) for types in diffs)


def global_groups(audit):
    # C storage has a single linker identity across namespaces. Retain
    # scoped groups for C++ declarations and mixed-decoration checks.
    c_symbols = defaultdict(set)
    c_owners = defaultdict(set)
    for name, items in audit.globals.items():
        for item in items:
            if item[2] == 'extern "C"':
                symbol = name.split("::")[-1]
                c_symbols[symbol].add(item)
                c_owners[symbol].add(name)
    for name, items in audit.globals.items():
        shared = len(c_owners[name.split("::")[-1]]) > 1
        if not shared or any(item[2] == "extern" for item in items):
            yield name, items, not shared
    for symbol, owners in c_owners.items():
        if len(owners) > 1:
            yield symbol, c_symbols[symbol], False


def compare_sources(audit):
    external = [f for f in audit.functions if not f.internal]
    c_names = group((f for f in external if f.linkage), lambda f: f.name.split("::")[-1])
    c_storage = defaultdict(list)
    for name, items in audit.globals.items():
        for _, _, linkage, site in items:
            if linkage == 'extern "C"':
                c_storage[name.split("::")[-1]].append(site)
    collisions = c_storage.keys() & c_names.keys()
    for symbol in collisions:
        audit.add("confirmed", "symbol-kind", symbol, "C function and global storage",
                  c_storage[symbol] + [f.site for f in c_names[symbol]])
    for name, items, consolidatable in global_groups(audit):
        sites = [s for _, _, _, s in items]
        types = {t for t, _, _, _ in items}
        sizes = {size for _, size, _, _ in items if size >= 0}
        linkages = {linkage for _, _, linkage, _ in items}
        if len(linkages) > 1:
            audit.add("confirmed", "global-linkage", name, "C and C++ name decoration", sites)
        if len(sizes) > 1 or len(types) > 1:
            # Only the outer bound of an array object can be completed. Two
            # different known bounds conflict even when sizeof is unavailable.
            if len(sizes) <= 1 and len(types) == 2 and types <= audit.global_arrays.keys():
                (kind_a, elem_a), (kind_b, elem_b) = (audit.global_arrays[t] for t in types)
                if kind_a != kind_b and elem_a == elem_b:
                    continue
            weak_global = weak_only(types) and len(sizes) < 2
            code = "global-size" if len(sizes) > 1 else "global-type"
            variants = {f"{t} ({n if n >= 0 else '?'} B)" for t, n, _, _ in items}
            audit.add("uncertain" if weak_global else "confirmed", code, name,
                      " vs ".join(sorted(variants)), sites)
        elif (consolidatable and name not in collisions and name not in audit.global_definitions and len(linkages) == 1
              and len({s.split(":")[0] for s in sites}) > 1
              and scalar(next(iter(types))) and "::" not in name):
            audit.add("safe", "global", name, f"{next(iter(linkages))} {next(iter(types))} {name}", sites)
    for name, layouts in audit.records.items():
        sites = [site for _, _, _, site in layouts]
        # Partial views often omit data members. Only the same definition
        # under two include contexts proves a layout disagreement.
        shared = len(sites) != len(set(sites))
        if shared or len({align for align, _, _, _ in layouts}) > 1:
            detail = ", ".join(f"{a}/{s}" for a, s in sorted({(a, s) for a, s, _, _ in layouts}))
            if shared:
                variants = sorted({", ".join(f"{n} {t} bit {p} ({w} B)" +
                                             (f":{b}" if b is not None else "")
                                             for n, t, p, w, b in fields) for _, _, fields, _ in layouts})
                if len(variants) > 1:
                    detail += ", members " + " vs ".join(variants)
            audit.add("confirmed" if shared else "uncertain", "alignment", name,
                      "alignment/size " + detail, sites)
    by_name = group(external, lambda f: f.name)
    by_va = group((f for f in audit.functions if f.va is not None), lambda f: f.va)
    for name, funcs in by_name.items():
        if len({f.va for f in funcs}) == 1 and funcs[0].va is not None:
            continue
        for batch in group(funcs, lambda f: f.template).values():
            if not all(f.linkage for f in batch):
                compare_functions(audit, name, batch)
    # C linkage ignores C++ namespaces and cannot be overloaded. Check the
    # C subset even if unrelated C++ overloads share its source spelling.
    for name, funcs in c_names.items():
        if len({f.va for f in funcs}) == 1 and funcs[0].va is not None:
            continue
        if len({f.shape for f in funcs}) == 1 and len({f.name for f in funcs}) == 1:
            if any(not f.linkage and not f.template for f in by_name[funcs[0].name]):
                continue  # checked together with same-scope C++ declarations
        compare_functions(audit, name, funcs)
    for va, funcs in by_va.items():
        compare_functions(audit, f"0x{va:08X}", funcs, same_va=True)
    return by_name, by_va


# The database uses C-style prototypes, with the receiver spelled out even
# for __thiscall. Keep this parser separate from Clang's source declarations.
ALIASES = {"int8_t": "signed char", "uint8_t": "unsigned char", "int16_t": "short",
           "uint16_t": "unsigned short", "int32_t": "int", "uint32_t": "unsigned int",
           "int64_t": "long long", "uint64_t": "unsigned long long", "bool8_t": "unsigned char",
           "size_t": "unsigned int"}


def parameters(text):
    if text.strip() in {"", "void"}:
        return ()
    pairs = {"(": ")", "[": "]", "<": ">"}
    stack, args, start = [], [], 0
    for i, c in enumerate(text + ","):
        if c in pairs:
            stack.append(pairs[c])
        elif c in ")>]":
            if not stack or stack.pop() != c:
                return None
        elif c == "," and not stack:
            arg = text[start:i].strip()
            if not arg:
                return None
            parsed = db_type(arg, True)
            if not parsed or parsed in CC.values():
                return None
            args.append(parsed)
            start = i + 1
    return None if stack else tuple(args)


def db_type(text, parameter=False):
    text = re.sub(r"/\*.*?\*/|@<[^>]*>|\b(?:struct|class|enum)\s+", "", text).strip()
    if parameter and "(" in text:
        # Match Clang's canonical spelling for ordinary callback pointers.
        # Keep non-default calling conventions and all nested parameter types.
        callback = re.fullmatch(
            r"([^()]+?)\s*\(\s*(?:(__cdecl|__stdcall|__fastcall|__thiscall)\s*)?"
            r"((?:\*\s*)+)(?:[a-zA-Z_]\w*)?\s*\)\s*\((.*)\)", text)
        if callback:
            result, cc, pointers, params = callback.groups()
            args = parameters(params)
            if args is None:
                return None
            attr = f" __attribute__(({cc[2:]}))" if cc and cc != "__cdecl" else ""
            # Clang attaches the callback declarator to a pointer or reference result.
            result = db_type(result)
            space = "" if result.endswith(("*", "&")) else " "
            return f"{result}{space}({'*' * pointers.count('*')})({', '.join(args)}){attr}"
        array_ptr = re.fullmatch(r"([^()]+?)\s*\(\s*([*&])\s*(?:[a-zA-Z_]\w*)?\s*\)\s*((?:\[[^]]*])+)", text)
        if array_ptr:
            return f"{db_type(array_ptr[1])} ({array_ptr[2]}){array_ptr[3]}"
        # Unsupported declarators must not disappear as implicit receivers.
        return None
    if parameter and "(" not in text:
        text = re.sub(r"]\s+\[", "][", text)
        array = re.search(r"(?:\[[^]]*])+$", text)
        if array:
            text = text[:array.start()].strip()
        # Strip the declarator name only when a complete type precedes it.
        base = re.sub(r"^(?:(?:const|volatile)\s+)+", "", text)
        name = re.search(r"(?<=[\s*&])[a-zA-Z_]\w*$", base)
        if name and name[0] not in {"const", "volatile", "char", "short", "int", "long",
                                   "signed", "unsigned", "float", "double", "__int64"}:
            text = text[:-len(name[0])].strip()
        if array:
            # Only the outermost array bound decays.
            inner = array[0].partition("]")[2]
            if inner:
                return db_type(text) + " (*)" + inner
            text += "*"
        elif "&" not in text:
            if "*" not in text:
                text = re.sub(r"^(?:(?:const|volatile)\s+)+", "", text)
            text = re.sub(r"(?:(?<=\*)|\s)(?:const|volatile)(?:\s+(?:const|volatile))*$", "", text).strip()
    # East and west cv qualifiers on the base type have identical meaning.
    text = re.sub(r"^([^*&<>]+?)\s+(const|volatile)(?=\s*[*&]|$)", r"\2 \1", text)
    text = re.sub(r"\s*([*&])\s*", r"\1", " ".join(text.split()))
    return re.sub(r"\b(?:u?int(?:8|16|32|64)_t|bool8_t|size_t)\b",
                  lambda m: ALIASES[m[0]], text)


def signature(row):
    text = re.sub(r"/\*.*?\*/", "", row.get("signature") or "").strip()
    m = re.match(r"^(.*?)(?:(__\w+)\s+)?([\w:~]+)\s*\((.*)\)\s*;?$", text)
    if not m:
        return None
    result, cc, _, params = m.groups()
    if not result or "undefined" in result or "Engine+" in params:
        return None
    args = parameters(params)
    if args is None:
        return None
    if ((cc or row.get("calling_conv")) == "__thiscall" and args
            and (re.search(r"\bthis\b", params.partition(",")[0]) or
                 ("::" not in m[3] and "*" in args[0]))):
        args = args[1:]
    return db_type(result), cc, args


# Accept an instruction at a statement boundary or in a documented stub.
# A mention in arbitrary prose can describe a caller or a rejected hypothesis.
RET = re.compile(
    r"(?:^|[;:(,]|\b(?:verifies|confirms)\b|\b(?:single|1)[ -]byte\b|\b3-byte empty\b)"
    r"\s*\bretn?\b(?:\s+(0x[0-9a-f]+|\d[0-9a-f]*h|\d+))?"
    r"(?=\s*(?:$|[;),]|\.(?!\d)|stub\b|no-op\b))", re.I)


def immediate(value):
    """The x86 RET operand is an unsigned 16-bit immediate."""
    if isinstance(value, str):
        text = value.strip().lower()
        if not re.fullmatch(r"0x[0-9a-f]+|\d[0-9a-f]*h|\d+", text):
            return None
        try:
            value = int(text[:-1], 16) if text.endswith("h") else int(text, 16 if text.startswith("0x") else 10)
        except ValueError:
            return None
    return value if type(value) is int and 0 <= value <= 0xffff else None


def ret_values(row):
    """Only explicit cleanup metadata and documented static returns count."""
    values = set()
    lines = [row.get("notes", "")]
    for k in ("ret_bytes", "stack_cleanup", "stack_cleanup_bytes"):
        value = row.get(k)
        if isinstance(value, str) and value.strip().lower().startswith("ret"):
            match = re.fullmatch(r"retn?(?:\s+(\S+))?", value.strip(), re.I)
            if match and (operand := immediate(match[1] or 0)) is not None:
                values.add(operand)
        elif (operand := immediate(value)) is not None:
            values.add(operand)
    evidence = row.get("evidence", {})
    static = evidence.get("static", []) if isinstance(evidence, dict) else evidence
    if isinstance(static, str):
        lines.append(static)
    elif isinstance(static, list):
        lines.extend(static)
    for line in lines:
        if not isinstance(line, str):
            continue
        for sentence in re.split(r"\n|(?<=\.)\s+", line):
            if re.search(r"\b(?:caller|callee)\s*:", sentence, re.I):
                continue
            address = re.search(r"(?:Driver\.exe(?:\s+\.text)?\s*@?\s*|^@?\s*)(0x[\da-f]{6,8})\b", sentence, re.I)
            if address and row.get("va") is not None and int(address[1], 16) != number(row["va"]):
                continue
            for statement in sentence.split(";"):
                if re.search(r"\b(?:never|without|expected|hypothetical|unconfirmed|uncertain)\b", statement, re.I):
                    continue
                for match in RET.finditer(statement):
                    if re.search(r"\bnot\b", statement[:match.start()], re.I):
                        continue
                    if (operand := immediate(match[1] or 0)) is not None:
                        values.add(operand)
    return values


def equivalent(t):
    # C database names use dsf_ prefixes. Struct names remain case sensitive.
    t = re.sub(r"\b\w+(?:\s*::\s*\w+)*", lambda m: m[0] if "::" in m[0] else m[0].removeprefix("dsf_"), t)
    return re.sub(r"\b(?:vec4f|mat44f)\b", lambda m: m[0].capitalize(), t)


def compare_symbol(audit, f, site, row):
    sites = [f.site, site]
    name = f"0x{number(row['va']):08X} {f.name}"
    proto = signature(row)
    conventions = {cc for cc in (row.get("calling_conv"), proto[1] if proto else None) if cc}
    if conventions and conventions != {f.cc}:
        audit.add("uncertain", "symbol-convention", name,
                  f"{f.cc} vs " + "/".join(sorted(conventions)), sites)
    confirmed = row.get("status") in {"confirmed-static", "confirmed-runtime"}
    if not proto or not conventions or not confirmed:
        audit.add("uncertain", "symbol-incomplete", name, row.get("signature") or "missing signature", sites)
    if proto:
        result, _, args = proto
        diffs = []
        if equivalent(f.result) != equivalent(result):
            diffs.append(("result", f.result, result))
        if len(args) != len(f.args):
            diffs.append(("arity", str(len(f.args)), str(len(args))))
        else:
            for i, (a, b) in enumerate(zip(f.args, args), 1):
                if equivalent(a) != equivalent(b):
                    diffs.append((f"arg{i}", a, b))
        if diffs:
            code = "symbol-placeholder" if any(placeholder((x, y)) for _, x, y in diffs) else "symbol-signature"
            audit.add("uncertain", code, name,
                      ", ".join(f"{where} {x} vs {y}" for where, x, y in diffs), sites)


def compare_records(audit, f, items):
    # Conflicting observations at one address are no more decisive when
    # split across records. Keep weaker claims separate from confirmed ones.
    evidence = defaultdict(list)
    for site, row in items:
        compare_symbol(audit, f, site, row)
        returns = ret_values(row)
        if returns:
            confirmed = row.get("status") in {"confirmed-static", "confirmed-runtime"}
            evidence[confirmed].append((site, row, returns))
    for confirmed, observations in evidence.items():
        site, row, _ = observations[0]
        name = f"0x{number(row['va']):08X} {f.name}"
        sites = [f.site, *(s for s, _, _ in observations)]
        returns = set.union(*(values for _, _, values in observations))
        audit.counts["ret_evidence"] += 1
        check = dict(name=name, source=f.site, symbol=site, signature=f.signature,
                     join="va" if f.va is not None else "name", status=row.get("status"),
                     predicted=f.cleanup, documented=sorted(returns))
        if len(observations) > 1:
            check["records"] = [dict(site=s, status=r.get("status"), documented=sorted(values))
                                for s, r, values in observations]
        audit.stack_checks.append(check)
        if f.cleanup is None or len(returns) != 1:
            audit.add("uncertain", "cleanup-unknown", name, f"documented ret {sorted(returns)}", sites)
        else:
            audit.counts["ret_checked"] += 1
            if f.cleanup not in returns:
                level = "confirmed" if confirmed and f.va is not None else "uncertain"
                audit.add(level, "stack-cleanup", name,
                          f"{f.signature} predicts ret {f.cleanup}, documented ret {next(iter(returns))}", sites)


def audit_repository(root=ROOT):
    root = Path(root).resolve()
    digest = input_digest(root)
    audit = Audit()
    for site, row in rows(root, "fields"):
        audit.counts["field_rows"] += 1
        try:
            owner, member = row["struct_name"], row["name"]
            if any(not isinstance(n, str) or not n.strip() for n in (owner, member)):
                raise ValueError("invalid field owner or name")
            offset = number(row["offset"])
            size = 0 if row.get("size") is None else number(row["size"])
        except (KeyError, ValueError) as exc:
            audit.add("uncertain", "parse", site, str(exc), [site])
            continue
        audit.fields[field_key(owner, member)][owner].append((member, site, offset, size))
        confirmed = row.get("status") in {"confirmed-static", "confirmed-runtime"}
        field_type = row.get("type")
        audit.field_ranges[owner].append(FieldRange(offset, size, member, site, confirmed,
                                                   field_type.strip() if isinstance(field_type, str) else ""))
    audit.scan(root)
    by_name, by_va = compare_sources(audit)
    symbols = defaultdict(list)
    for site, row in rows(root, "functions"):
        audit.counts["function_rows"] += 1
        try:
            va = number(row["va"]) if row.get("va") is not None else None
            if row.get("rva") is not None:
                derived = 0x400000 + number(row["rva"])
                if va is not None and va != derived:
                    raise ValueError("inconsistent VA and RVA")
                va = derived
            if va is None:
                continue
            if not 0x400000 <= va <= 0xffffffff:
                raise ValueError("address outside x86 image range")
        except ValueError as exc:
            audit.add("uncertain", "parse", site, str(exc), [site])
            continue
        row["va"] = va
        symbols[va].append((site, row))
    by_symbol = defaultdict(set)
    for va, items in symbols.items():
        for _, row in items:
            for key in [row["name"], *(row.get("aliases") or ())]:
                if isinstance(key, str):
                    by_symbol[key].add(va)
    for va, funcs in by_va.items():
        for f in funcs:
            if va not in symbols:
                audit.add("uncertain", "missing-symbol", f"0x{va:08X} {f.name}",
                          "No database record for this VA", [f.site])
            else:
                audit.counts["marked_joins"] += 1
                compare_records(audit, f, symbols[va])
    for name, funcs in by_name.items():
        candidates = by_symbol.get(name, set())
        if len(candidates) == 1:
            va = next(iter(candidates))
            for batch in group(funcs, lambda f: (f.signature, f.receiver, f.template, f.cleanup)).values():
                if any(f.va is not None for f in batch):
                    continue
                f = min(batch, key=lambda f: f.site)
                audit.counts["name_joins"] += 1
                compare_records(audit, f, symbols[va])
    blocked = {re.sub(r"^0x[\dA-F]+ ", "", i["name"]) for i in audit.issues}
    for name, funcs in by_name.items():
        if name in blocked:
            continue
        sites = [f.site for f in funcs if f.external_decl and not f.va]
        f = funcs[0]
        if (len({s.split(":")[0] for s in sites}) > 1 and len({g.signature for g in funcs}) == 1
                and all(scalar(t) for t in (f.result, *f.args)) and "::" not in name):
            audit.add("safe", "function", name, f.signature, sites)

    issues = sorted(audit.issues, key=lambda i: (i["level"], i["code"], i["name"], i["sites"], i["detail"]))

    def event_order(event):
        path, line = event["site"].rsplit(":", 1)
        return path, int(line), event["kind"]

    events = sorted(audit.events, key=event_order)
    audit.counts.update(e["kind"] for e in events)
    audit.counts["wide_padding"] = sum(bool(e.get("padding")) for e in events)
    report = dict(input_digest=digest, counts=dict(audit.counts),
                  levels=dict(Counter(i["level"] for i in issues)),
                  codes=dict(Counter(i["code"] for i in issues)), findings=issues, alignment=events,
                  stack_checks=sorted(audit.stack_checks, key=lambda x: (x["name"], x["source"], x["symbol"])))
    if input_digest(root, observed_includes=audit.includes) != digest:
        raise ValueError("ABI inputs changed during audit, rerun the audit")
    return report


def counts(report, level):
    return Counter(i["code"] for i in report["findings"] if i["level"] == level)


def summary(report):
    c, levels = Counter(report["counts"]), Counter(report["levels"])
    return (f"{c['translation_units']} TUs, {c['headers'] + c['portable_headers']} headers, "
            f"{c['marked_joins']}/{c['markers']} markers joined by VA, "
            f"{c['ret_checked']} stack checks. "
            f"{levels['confirmed']} confirmed conflicts, {levels['uncertain']} uncertain findings, "
            f"{levels['safe']} safe consolidation candidates.")


def markdown(report):
    c = Counter(report["counts"])
    issues = report["findings"]
    confirmed = counts(report, "confirmed")
    uncertain = counts(report, "uncertain")
    lines = [
        "# Cross-TU ABI audit for Driver PC 1.04", "", summary(report), "",
        "Counts refer to findings. A symbol may have several independent disagreements. "
        "A confirmed source conflict means two declarations disagree under the x86 model. "
        "It does not prove a defect in the shipped game.", "",
        "## Reproduce offline", "",
        "Use Python 3.10+ with the `libclang==18.1.1` wheel. From the repository root run", "",
        "```powershell", "python tests/test_audit_abi_signatures.py",
        "python tools/audit_abi_signatures.py",
        "python tools/audit_abi_signatures.py --check",
        "python tools/audit_abi_signatures.py --json",
        "python tools/audit_abi_signatures.py --markdown docs/ABI_SIGNATURE_AUDIT.md",
        "```", "",
        "`--check` exits 1 for confirmed findings or missing parse coverage. Both output formats "
        "accept an optional destination and otherwise write to stdout. JSON contains every finding "
        "and alignment observation with one-based source locations. The `stack_checks` list includes "
        "the join method, symbol status, signature, predicted and documented byte counts and locations.", "",
        "## Coverage and evidence", "",
        f"- {c['headers']} C++ headers, {c['portable_headers']} portable headers, "
        f"{c['functions']:,} function declarations and definitions, {c['globals']} extern globals and "
        f"{c['records']:,} named record layouts. {uncertain['parse']} parse issues.",
        f"- Read {c['function_rows']:,} function records and {c['field_rows']:,} field records. "
        f"Compared {c['name_joins']} additional signatures by unique symbol name or alias and "
        f"{c['field_joins']:,} field pairs after normalizing `dsf_`, `m_` and member spelling.",
        f"- {c['field_offset_mismatches']} field comparisons disagree on offset and "
        f"{c['field_size_mismatches']} disagree on width. A pair can disagree on both. "
        "Literal names take precedence over normalized matches. Each x86 reference occupies four bytes.",
        f"- In {c['field_parts']} width findings, adjacent ledger rows match the nested members "
        "in offset and size. JSON includes these rows under `field_parts`. These findings remain "
        "uncertain because the boundaries alone cannot establish type or ownership.",
        f"- {c['ret_evidence']} comparisons have documented return evidence. "
        f"{confirmed['stack-cleanup']} confirmed stack mismatches. The tool uses static evidence, "
        "notes and explicit cleanup fields. Name-only joins remain uncertain. It never opens an executable or treats byte prefixes as epilogues.",
        f"- {c['pack']} pack directives, {confirmed['pack-push'] + confirmed['pack-pop']} unmatched "
        f"pushes or pops, {c['align']} explicit alignment requests and {c['wide']} "
        f"wide-field observations. {c['wide_padding']} have a known gap immediately before the field. "
        f"{uncertain['alignment']} repeated record names have different alignments. "
        "A partial class with no data members can measure one byte. Its size says little about live storage.",
        "", "The parser uses the i686 Microsoft ABI with C++98 and MS extensions. "
        "SDK and STL stand-ins allow offline declaration parsing. Verify layouts involving STL, "
        "implicit return buffers, custom register conventions or template instantiations with VC9 "
        "before changing a declaration. Compare portable and landed field offsets only when names join.",
        "", "A VA or C linkage establishes identity. The audit compares C symbols across namespaces. "
        "For C++ it checks which overloads were visible together in each translation unit, "
        "including declarations from separate headers. "
        "The audit separates unresolved overloads and weak pointer types from definitive source conflicts. "
        "It accounts for thiscall receivers, four-byte stack slots, fastcall registers and member record "
        "returns. Database prototypes can expose hidden output parameters or use different wrapper types. "
        "A convention written in a reconstructed prototype alone cannot settle who pops the stack.",
        "", "### Calling conventions", "",
        f"The sources disagree on {confirmed['calling-convention']} calling conventions. "
        f"Another {uncertain['symbol-convention']} comparisons disagree with database conventions. "
        "The first column gives the source convention.", "",
        "| Source | Database | Unverified disagreements |", "| --- | --- | ---: |",
    ]
    disagreements = Counter(i["detail"] for i in issues if i["code"] == "symbol-convention")
    for detail, n in sorted(disagreements.items()):
        source, db = detail.split(" vs ", 1)
        lines.append(f"| `{source}` | `{db}` | {n} |")
    lines += ["", "## Integrator priorities", ""]
    focus = [
        ("MenuRegistry_GetControllerById", "return",
         "Review signed and unsigned parameter lists separately. Check the concrete return types even when another header uses void*."),
        ("CutsceneKeyframeStream::GetKeyTime", "return",
         "Inspect callers for x87 value vs EAX address use. Keep the two inline helpers separate until the return contract is verified."),
        ("Game_Snprintf", "linkage",
         "Check the C and C++ decorations against the provider before sharing the prototype."),
        ("Str_CopySafe", "return",
         "Check which callers consume EAX and verify the linkage of each declaration."),
        ("Engine::GetCityLockManager", "calling-convention",
         "Check ECX use for each Engine accessor. Separate static wrappers from instance methods before merging Engine declarations."),
        ("g_ResourceObjectPoolOwner", "global-size",
         "Keep the method-only view out of allocation and array calculations. Verify the complete owner size before defining storage."),
        ("ParticleSystemDesc", "alignment",
         "Equal sizes can hide different alignment. Verify the containing record and array base alignment before sharing the definition."),
        ("ReplayGameStateClient", "alignment",
         "Check the embedded replay client against the next field before expanding the shorter view."),
    ]
    for name, code, action in focus:
        for i in issues:
            if i["name"] == name and i["code"] == code:
                lines.append(f"- [ ] `{name}` — `{i['detail']}`. {action} " + citations(i))
    lines += ["", "## Confirmed conflicts", "",
              "Preserve separate declarations until callers, providers and storage agree. "
              "Agreement on stack cleanup alone cannot establish identity or return type.", ""]
    for code in sorted(confirmed, key=lambda k: (k not in {"stack-cleanup", "calling-convention"}, k)):
        lines += [f"### {code} ({confirmed[code]})", ""]
        for i in issues:
            if i["level"] == "confirmed" and i["code"] == code:
                lines.append(f"- `{i['name']}` — `{i['detail']}`. " + citations(i))
        lines.append("")
    lines += ["## Safe consolidation checklist", "",
              "Each item has identical primitive or pointer declarations in separate files and no "
              "detected disagreement. Confirm that the declaration is used and its scope can be shared. "
              "Keep language linkage, intrinsic pragmas and typedefs intact. "
              "Recheck every consuming TU through the coordinator's remote matching workflow.", ""]
    for i in issues:
        if i["level"] == "safe":
            lines.append(f"- [ ] `{i['detail']}` — " + citations(i))
    lines += ["", "## Uncertain and unverified", "",
              "Review these before changing types. The table gives the full count and up to two examples "
              "per category. Filter JSON `findings` by `level` and `code` for all locations.", "",
              "| Category | Findings | Examples |", "| --- | ---: | --- |"]
    for code in sorted(uncertain):
        subset = [i for i in issues if i["level"] == "uncertain" and i["code"] == code]
        examples = [f"`{i['name']}` — `{i['detail']}`. " + citations(i) for i in subset[:2]]
        lines.append(f"| {code} | {len(subset)} | " + "<br>".join(examples).replace("|", "\\|") + " |")
    arrays = [i for i in issues if "field_array" in i]
    if arrays:
        lines += ["", "### Array storage and trailing counts", "",
                  "These width findings remain uncertain. JSON `field_array` expresses physical storage "
                  "in slots of the ledger element size. This comparison cannot establish ownership or "
                  "a usable limit.", ""]
        for issue in arrays:
            a = issue["field_array"]
            source, ledger = a["source_count_offset"], a["ledger_count_offset"]
            boundary = (f"The count starts at `+{source:#x}` in the header and `+{ledger:#x}` in the ledger."
                        if source != ledger else f"Both counts start at `+{source:#x}`.")
            lines.append(f"- `{issue['name']}` has space for {a['source_slots']} slots of {a['stride']} bytes "
                         f"in the header. The ledger lists {a['ledger_slots']} slots. {boundary} "
                         f"{citations(issue)}, `{a['count_site']}`")
    lines += ["", "### Alignment and packing sites", "",
              "This list includes pack and align directives and wide fields with known positive padding. "
              "JSON contains all wide-field observations.", ""]
    for e in report["alignment"]:
        if e["kind"] != "wide":
            lines.append(f"- `{e['kind']}({e['value']})` at `{e['site']}`")
        elif e.get("padding"):
            lines.append(f"- `{e['name']}` has {e['padding']} B of padding at `{e['site']}`")
    return "\n".join(lines).rstrip() + "\n"


def citations(issue):
    return ", ".join(f"`{s}`" for s in issue["sites"])


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--root", type=Path, default=ROOT, help="repository or offline fixture root")
    ap.add_argument("--check", action="store_true", help="fail on confirmed issues or parse errors")
    fmt = ap.add_mutually_exclusive_group()
    fmt.add_argument("--json", nargs="?", const="-", metavar="FILE", help="all findings (default stdout)")
    fmt.add_argument("--markdown", nargs="?", const="-", metavar="FILE", help="audit report (default stdout)")
    args = ap.parse_args(argv)
    report = audit_repository(args.root)
    if args.json:
        output = json.dumps(report, indent=2, sort_keys=True) + "\n"
    elif args.markdown:
        output = markdown(report)
    else:
        output = summary(report) + "\n"
        output += "\n".join(f"  {code} {n}" for code, n in sorted(counts(report, "confirmed").items())) + "\n"
    path = args.json or args.markdown
    if path and path != "-":
        Path(path).write_text(output, encoding="utf-8", newline="\n")
    else:
        sys.stdout.write(output)
    return int(args.check and bool(report["levels"].get("confirmed") or report["codes"].get("parse")))


if __name__ == "__main__":
    sys.exit(main())
