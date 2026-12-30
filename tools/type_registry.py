#!/usr/bin/env python3
"""Inventory DSF x86 layouts and compare independent TU views with both data sources."""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import ctypes
import json
from pathlib import Path
import re
import subprocess
import sys

if __package__:
    from .registry_fields import engine_view, is_padding, key, portable_headers
else:
    from registry_fields import engine_view, is_padding, key, portable_headers

try:
    from clang import cindex as ci
except ImportError:
    raise SystemExit("Install the parser once with python -m pip install libclang==18.1.1")

ROOT = Path(__file__).resolve().parents[1]
SYMBOLS = "symbols/fields.jsonl"
TARGET = "i686-pc-windows-msvc"
ENGINE_STORAGE = 0x00FE7234
K = ci.CursorKind
RECORDS = {K.STRUCT_DECL: "struct", K.CLASS_DECL: "class", K.UNION_DECL: "union",
           K.CLASS_TEMPLATE: "template", K.CLASS_TEMPLATE_PARTIAL_SPECIALIZATION: "template"}
KINDS = {**RECORDS, K.ENUM_DECL: "enum", K.TYPEDEF_DECL: "typedef", K.TYPE_ALIAS_DECL: "typedef"}
STD_HEADERS = """stddef.h string.h new intrin.h math.h algorithm stdio.h stdlib.h float.h
iterator windows.h functional stdarg.h vector string malloc.h fstream wchar.h bitset
memory utility""".split()
STDINT = """typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef int int32_t;
typedef unsigned int uint32_t;
typedef __int64 int64_t;
typedef unsigned __int64 uint64_t;"""
INTEGER_WORD = r"(?:signed|unsigned|short|long|int|char|__int64)\b"
INTEGER_TYPE = re.compile(rf"\b{INTEGER_WORD}(?:\s+{INTEGER_WORD})*")
FIXED_INTEGER = re.compile(r"u?int(?:8|16|32|64)_t")
INTEGER_KINDS = {
    "int8_t": ci.TypeKind.SCHAR, "uint8_t": ci.TypeKind.UCHAR,
    "int16_t": ci.TypeKind.SHORT, "uint16_t": ci.TypeKind.USHORT,
    "int32_t": ci.TypeKind.INT, "uint32_t": ci.TypeKind.UINT,
    "int64_t": ci.TypeKind.LONGLONG, "uint64_t": ci.TypeKind.ULONGLONG,
}
ARRAY_KINDS = (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.INCOMPLETEARRAY,
               ci.TypeKind.VARIABLEARRAY, ci.TypeKind.DEPENDENTSIZEDARRAY)
HEX_BOUND = re.compile(r"\[\s*0[xX]([0-9a-fA-F]{1,16})\s*\]")
_EVAL_CURSOR = ci.conf.lib.clang_Cursor_Evaluate
_EVAL_CURSOR.argtypes = [ci.Cursor]
_EVAL_CURSOR.restype = ctypes.c_void_p
_EVAL_KIND = ci.conf.lib.clang_EvalResult_getKind
_EVAL_KIND.argtypes = [ctypes.c_void_p]
_EVAL_KIND.restype = ctypes.c_int
_EVAL_LL = ci.conf.lib.clang_EvalResult_getAsLongLong
_EVAL_LL.argtypes = [ctypes.c_void_p]
_EVAL_LL.restype = ctypes.c_longlong
_EVAL_DISPOSE = ci.conf.lib.clang_EvalResult_dispose
_EVAL_DISPOSE.argtypes = [ctypes.c_void_p]
_EVAL_DISPOSE.restype = None


def field_key(name):
    return name.removeprefix("m_").replace("_", "").lower()


def integer_key(match):
    # Consume the whole specifier sequence so optional 'int' and 'signed'
    # don't change the width. Plain char and long remain distinct types.
    words = match[0].split()
    if words == ["char"] or "long" in words:
        return match[0]
    width = next((n for w, n in (("char", 8), ("short", 16), ("__int64", 64)) if w in words), 32)
    return ("u" if "unsigned" in words else "") + f"int{width}_t"


def portable_type_names(name):
    return re.sub(r"(?<!::)\bdsf_\w+\b(?!::|\s*<)", lambda m: key(m[0]), name)


def type_key(name):
    # Keep pointer depth, signedness, array extents and the pointee identity.
    name = re.sub(r"\b(?:struct|class|enum|const|volatile)\b", "", name)
    name = re.sub(r"\s*::\s*", "::", name)
    name = portable_type_names(name)
    name = INTEGER_TYPE.sub(integer_key, name)
    return re.sub(r"\s+", "", name)


def number(value):
    value = int(value, 0) if isinstance(value, str) else value
    if type(value) is not int or value < 0:
        raise ValueError("expected a nonnegative integer")
    return value


def hx(value):
    return "?" if value is None else f"0x{value:X}"


def known(value):
    # libclang uses negative error codes for dependent or incomplete types.
    return value if value >= 0 else None


def _normalize_template_name(name):
    if "<" not in name:
        return name
    name = re.sub(r"\s*,\s*", ", ", re.sub(r"\s+", " ", name.strip()))
    name = re.sub(r"\s*<\s*", "<", name)
    name = re.sub(r"\s*>\s*", ">", name)
    return re.sub(r"\s*::\s*", "::", name)


def _scan_type_name(text, pos):
    m = re.match(r"\s*(?:(?:struct|class|union)\s+)?([\w:]+)", text[pos:])
    if not m:
        return None, pos
    end = pos + m.end()
    name = m[1]
    cur = end
    while cur < len(text) and text[cur].isspace():
        cur += 1
    if cur < len(text) and text[cur] == "<":
        depth = 0
        start = cur
        while cur < len(text):
            ch = text[cur]
            if ch == "<":
                depth += 1
            elif ch == ">":
                depth -= 1
                if depth == 0:
                    name += text[start:cur + 1]
                    end = cur + 1
                    break
            elif ch in ";{}":
                break
            cur += 1
    return name, end


def _scan_call_end(text, pos):
    """Return index right after the matching ')' for a call opened before pos."""
    depth = 1
    while pos < len(text):
        ch = text[pos]
        if ch in "\"'":
            quote = ch
            pos += 1
            while pos < len(text):
                if text[pos] == "\\":
                    pos += 2
                    continue
                if text[pos] == quote:
                    break
                pos += 1
        elif ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
            if depth == 0:
                return pos + 1
        elif ch in ";{}":
            return None
        pos += 1
    return None


def layout_checks(text):
    """Attribute compile-time checks to their subject, excluding runtime sizeof uses."""
    text = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
    text = re.sub(r"^[ \t]*#.*(?:\\\r?\n.*)*", "", text, flags=re.M)
    checks = defaultdict(list)

    def record(name, attr):
        checks[name.split("<")[0]].append(attr)
        if "<" in name:
            checks[_normalize_template_name(name)].append(attr)

    for m in re.finditer(r"\b(?:\w*STATIC_ASSERT|static_assert|_Static_assert|DSF_LAYOUT_ASSERT)"
                         r"\s*\(|\btypedef\s+char\s+\w+\s*\[(.*?)\]\s*;", text, re.S):
        if m[1] is not None:
            # Require a compile-time predicate rather than a plain buffer length like char buf[sizeof(T)].
            if not re.search(r"\?|==|!=|<=|>=", m[1]):
                continue
            expr = m[1]
        else:
            call_end = _scan_call_end(text, m.end())
            if call_end is None or not re.match(r"\s*;", text[call_end:]):
                continue
            expr = text[m.end():call_end - 1]
        for sm in re.finditer(r"\bsizeof\s*\(", expr):
            name, end = _scan_type_name(expr, sm.end())
            if name and re.match(r"\s*\)", expr[end:]):
                record(name, "sizeof")
        for om in re.finditer(r"\boffsetof\s*\(", expr):
            name, end = _scan_type_name(expr, om.end())
            fm = re.match(r"\s*,\s*(\w+)", expr[end:]) if name else None
            if fm:
                record(name, fm[1])
    for m in re.finditer(r"\bDSF_CHECK_SIZE\s*\(", text):
        call_end = _scan_call_end(text, m.end())
        if call_end is None or not re.match(r"\s*;", text[call_end:]):
            continue
        args_text = text[m.end():call_end - 1]
        name, end = _scan_type_name(args_text, 0)
        if name and re.match(r"\s*,\s*\S", args_text[end:]):
            record(name, "sizeof")
    for m in re.finditer(r"\b(?:DSF_CHECK_OFF|DSF_ENGINE_SLOT_ASSERT)\s*\(", text):
        call_end = _scan_call_end(text, m.end())
        if call_end is None or not re.match(r"\s*;", text[call_end:]):
            continue
        args_text = text[m.end():call_end - 1]
        name, end = _scan_type_name(args_text, 0)
        fm = re.match(r"\s*,\s*(\w+)\s*,\s*\S", args_text[end:]) if name else None
        if fm:
            record(name, fm[1])
    return checks


def _unwrap_paren(cursor):
    while cursor.kind == K.PAREN_EXPR:
        children = list(cursor.get_children())
        if len(children) != 1:
            break
        cursor = children[0]
    return cursor


def _evaluates_negative(cursor):
    result = _EVAL_CURSOR(cursor)
    if not result:
        return False
    try:
        return _EVAL_KIND(result) == 1 and _EVAL_LL(result) < 0
    finally:
        _EVAL_DISPOSE(result)


def _is_assertion_typedef(cursor):
    """Identify VC9 negative-array-size compile-time assertions via libclang AST."""
    underlying = cursor.underlying_typedef_type
    if underlying.kind == ci.TypeKind.CONSTANTARRAY:
        if underlying.element_type.kind not in (ci.TypeKind.CHAR_S, ci.TypeKind.CHAR_U) or underlying.get_array_size() != 1:
            return False
    elif underlying.kind == ci.TypeKind.DEPENDENTSIZEDARRAY:
        if underlying.element_type.kind not in (ci.TypeKind.CHAR_S, ci.TypeKind.CHAR_U):
            return False
    else:
        return False
    for child in cursor.get_children():
        node = _unwrap_paren(child)
        if node.kind == K.CONDITIONAL_OPERATOR:
            operands = list(node.get_children())
            if len(operands) == 3 and (_evaluates_negative(operands[1]) or _evaluates_negative(operands[2])):
                return True
    return False


def typedef_check_targets(cursor, path, checks):
    """Map same-header record definitions to layout checks written on their typedef aliases."""
    targets = defaultdict(list)

    def walk(cur, current_scope):
        for c in cur.get_children():
            if not c.location.file or Path(c.location.file.name) != path:
                continue
            if c.kind in (K.NAMESPACE, K.LINKAGE_SPEC):
                ns = c.spelling or f"<internal@{path.parent.name}/{path.name}>"
                prefix = ns + "::" if c.kind == K.NAMESPACE else ""
                walk(c, current_scope + prefix)
            elif c.kind in RECORDS and c.is_definition():
                explicit_spec = (c.kind in (K.STRUCT_DECL, K.CLASS_DECL, K.UNION_DECL)
                                 and c.displayname != c.spelling and "<" in c.displayname)
                rname = c.displayname if (c.kind == K.CLASS_TEMPLATE_PARTIAL_SPECIALIZATION or explicit_spec) else c.spelling
                walk(c, current_scope + rname + "::")
            elif c.kind in (K.TYPEDEF_DECL, K.TYPE_ALIAS_DECL):
                canonical = c.underlying_typedef_type.get_canonical()
                if canonical.kind != ci.TypeKind.RECORD:
                    continue
                decl = canonical.get_declaration()
                defn = decl.get_definition() or decl
                spec = ci.conf.lib.clang_getSpecializedCursorTemplate(defn)
                if spec and spec.kind == K.CLASS_TEMPLATE_PARTIAL_SPECIALIZATION:
                    defn = spec.get_definition() or spec
                if not defn.location.file or Path(defn.location.file.name) != path:
                    continue
                full = current_scope + c.spelling
                found = checks.get(full, []) + (checks.get(c.spelling, []) if not current_scope else [])
                if found:
                    targets[(defn.location.line, defn.location.column)].extend(found)

    walk(cursor, "")
    return targets


def partial_spec_check_targets(cursor, path, raw_bytes, index, args, unsaved):
    """Map same-header partial specializations to active layout assertions on their instantiations."""
    spec_names = set()
    assertions = []

    def walk(cur, ns_stack):
        for c in cur.get_children():
            if not c.location.file or Path(c.location.file.name) != path:
                continue
            if c.kind == K.NAMESPACE:
                if c.spelling:
                    walk(c, ns_stack + (c.spelling,))
            elif c.kind == K.LINKAGE_SPEC:
                walk(c, ns_stack)
            elif c.kind == K.CLASS_TEMPLATE_PARTIAL_SPECIALIZATION and c.is_definition():
                spec_names.add(c.spelling)
            elif c.kind == K.STATIC_ASSERT or (c.kind == K.TYPEDEF_DECL and _is_assertion_typedef(c)):
                if (c.extent.start.file and Path(c.extent.start.file.name) == path
                        and c.extent.end.file and Path(c.extent.end.file.name) == path):
                    snippet = raw_bytes[c.extent.start.offset:c.extent.end.offset].decode("utf-8", errors="replace")
                    assertions.append((ns_stack, snippet + ";"))
            elif c.kind in RECORDS and c.is_definition():
                walk(c, ns_stack)

    walk(cursor, ())
    if not spec_names or not assertions:
        return {}

    probes = []
    for ns_stack, snippet in assertions:
        for expr, attrs in layout_checks(snippet).items():
            if "<" not in expr:
                continue
            short = expr.split("<", 1)[0].rsplit("::", 1)[-1]
            if short in spec_names:
                probes.append((ns_stack, expr, attrs))
    if not probes:
        return {}

    # Bare typedefs never force instantiation: Clang resolves a probe to a
    # partial specialization only when an active header assertion instantiated
    # it via C++ template partial ordering.
    lines = [f'#include "{path.name}"']
    by_probe = {}
    for i, (ns_stack, expr, attrs) in enumerate(probes):
        alias = f"__dsf_ps_probe_{i}"
        by_probe[alias] = attrs
        open_ns = "".join(f"namespace {n} {{ " for n in ns_stack)
        close_ns = "}" * len(ns_stack)
        lines.append(f"{open_ns}typedef {expr} {alias};{close_ns}")

    probe_path = path.with_name("__dsf_ps_probe__.cpp")
    probe_tu = index.parse(
        str(probe_path), args=args,
        unsaved_files=unsaved + [(str(probe_path), "\n".join(lines) + "\n")],
        options=ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES,
    )
    targets = defaultdict(list)

    def collect(cur):
        for c in cur.get_children():
            if not c.location.file or Path(c.location.file.name) != probe_path:
                continue
            if c.kind == K.NAMESPACE:
                collect(c)
            elif c.kind == K.TYPEDEF_DECL and c.spelling in by_probe:
                canonical = c.underlying_typedef_type.get_canonical()
                if canonical.kind != ci.TypeKind.RECORD:
                    continue
                decl = canonical.get_declaration()
                defn = decl.get_definition() or decl
                spec = ci.conf.lib.clang_getSpecializedCursorTemplate(defn)
                if not spec or spec.kind != K.CLASS_TEMPLATE_PARTIAL_SPECIALIZATION:
                    continue
                target = spec.get_definition() or spec
                if not target.location.file or Path(target.location.file.name) != path:
                    continue
                targets[(target.location.line, target.location.column)].extend(by_probe[c.spelling])

    collect(probe_tu.cursor)
    return targets


def fixed_integer(spelling):
    # A portable record prefix or an elaborated type is not integer evidence.
    name = re.sub(r"\b(?:const|volatile)\b", "", spelling).strip()
    if match := INTEGER_TYPE.fullmatch(name):
        name = integer_key(match)
    return name if FIXED_INTEGER.fullmatch(name) else None


def integer_typedef(t):
    """Return the integer spelling only for a direct typedef visible at this use."""
    element = t
    while element.kind == ci.TypeKind.CONSTANTARRAY:
        element = element.element_type
    if element.kind not in (ci.TypeKind.ELABORATED, ci.TypeKind.TYPEDEF):
        return None
    decl = element.get_declaration()
    if (decl.kind not in (K.TYPEDEF_DECL, K.TYPE_ALIAS_DECL)
            or key(decl.spelling) == "ptr32_t" or FIXED_INTEGER.fullmatch(decl.spelling)):
        return None
    # Do not follow another domain alias (including an alias of ptr32_t).
    target = decl.underlying_typedef_type
    direct = fixed_integer(target.spelling)
    if direct and target.get_canonical().kind == INTEGER_KINDS[direct]:
        return t.get_canonical().spelling  # retains qualifiers and every array dimension
    return None


def canonical_layers(t):
    """Return the outermost-first shape and the terminal type for prototype inspection."""
    layers = []
    while True:
        kind = t.kind
        if kind in ARRAY_KINDS:
            layers.append(f"[{t.get_array_size()}]" if kind == ci.TypeKind.CONSTANTARRAY else kind.name)
            t = t.element_type
        elif (kind in (ci.TypeKind.POINTER, ci.TypeKind.LVALUEREFERENCE, ci.TypeKind.RVALUEREFERENCE)
              or (kind == ci.TypeKind.MEMBERPOINTER and t.get_pointee().kind == ci.TypeKind.FUNCTIONPROTO)):
            layers.append(kind.name)
            t = t.get_pointee()
        else:
            return layers + [kind.name], t


def canonical_shape(t):
    return canonical_layers(t)[0]


def field_spelling(t):
    return re.sub(r"\(unnamed (\w+) at .*?\)", r"(unnamed \1)", t.spelling)


def ledger_shape(spelling):
    """Infer only explicit kinds, pointer layers and literal bounds from the ledger."""
    # type_key strips tags and portable prefixes, so use the original spelling here.
    base = re.split(r"[*\[]", spelling, maxsplit=1)[0]
    if integer := fixed_integer(base):
        kind = INTEGER_KINDS[integer]
    elif re.match(r"\s*(?:struct|class)\s+", base):
        kind = ci.TypeKind.RECORD
    elif re.match(r"\s*enum\s+", base):
        kind = ci.TypeKind.ENUM
    else:
        return None
    suffix = re.sub(r"\b(?:const|volatile)\b|\s+", "", spelling[len(base):])
    match = re.fullmatch(r"(\**)((?:\[\d+\])*)", suffix)
    if not match:
        return None
    return re.findall(r"\[\d+\]", match[2]) + ["POINTER"] * len(match[1]) + [kind.name]


def members(record, parent=None, *, integer_types=None):
    """Promote members of anonymous unions/structs, retaining their enclosing offsets."""
    children = list(record.get_children())
    # An unnamed struct *with* a declarator is a single named field.
    named = {c.type.get_declaration().hash for c in children
             if c.kind == K.FIELD_DECL and c.type.kind in (ci.TypeKind.RECORD, ci.TypeKind.ELABORATED)}
    for c in children:
        if c.kind in RECORDS and c.is_anonymous():
            if c.hash not in named:
                yield from members(c, parent or record, integer_types=integer_types)
        elif c.kind == K.FIELD_DECL:
            bits = known(parent.type.get_offset(c.spelling) if parent else c.get_field_offsetof())
            spelling = field_spelling(c.type)
            # A reference occupies a pointer slot even for an incomplete referent.
            canonical = c.type.get_canonical()
            kind = canonical.kind
            reference = kind in (ci.TypeKind.LVALUEREFERENCE, ci.TypeKind.RVALUEREFERENCE)
            shape, terminal = canonical_layers(canonical)
            field = dict(name=c.spelling, type=spelling, type_shape=shape, line=c.location.line,
                         size=4 if reference else known(c.type.get_size()), offset=None if bits is None else bits // 8)
            if terminal.kind == ci.TypeKind.FUNCTIONPROTO:
                # Resolve aliases at the use site. The full declarator retains x86
                # calling convention, result, parameters and outer indirection.
                field["callback_type"] = field_spelling(canonical)
                # A record and enum can have the same canonical spelling.
                field["callback_shape"] = dict(prototype=field_spelling(terminal),
                                               result=canonical_shape(terminal.get_result()),
                                               parameters=[canonical_shape(a) for a in terminal.argument_types()])
            if integer_types is not None and c.spelling:
                underlying = integer_typedef(c.type)
                if underlying:
                    integer_types[c.spelling] = underlying
            if kind in ARRAY_KINDS:
                field["array"] = True
            if kind == ci.TypeKind.POINTER and not spelling.endswith("*"):
                target = canonical
                depth = 0
                while target.kind == ci.TypeKind.POINTER:
                    depth += 1
                    target = target.get_pointee()
                field["pointer_depth"] = depth
            if "(unnamed " in spelling:
                field["members"] = list(members(c.type.get_declaration()))
            if c.is_bitfield():
                field.update(bit_offset=bits, width=c.get_bitfield_width())
            yield field


def method_signature(method):
    # The function type omits purity and static membership. Clang also
    # recognizes virtual overrides (including destructors) without the keyword.
    signature = f"{method.spelling} {method.type.spelling}"
    if method.is_virtual_method():
        suffix = " = 0" if method.is_pure_virtual_method() else ""
        return f"virtual {signature}{suffix}"
    return "static " + signature if method.is_static_method() else signature


def declarations(cursor, path, checks, scope="", alias_checks=None):
    for c in cursor.get_children():
        if not c.location.file or Path(c.location.file.name) != path:
            continue
        if c.kind in (K.NAMESPACE, K.LINKAGE_SPEC):
            ns = c.spelling or f"<internal@{path.parent.name}/{path.name}>"
            prefix = ns + "::" if c.kind == K.NAMESPACE else ""
            yield from declarations(c, path, checks, scope + prefix, alias_checks)
            continue
        if c.kind not in KINDS:
            continue
        explicit_spec = (c.kind in (K.STRUCT_DECL, K.CLASS_DECL, K.UNION_DECL)
                         and c.displayname != c.spelling and "<" in c.displayname)
        name = c.displayname if (c.kind == K.CLASS_TEMPLATE_PARTIAL_SPECIALIZATION or explicit_spec) else c.spelling
        if c.is_anonymous():
            name = f"<anonymous@{path.name}:{c.location.line}:{c.location.column}>"
        item = dict(name=scope + name, kind=KINDS[c.kind], line=c.location.line)
        if not c.is_definition() and item["kind"] != "typedef":
            yield {**item, "forward": True}
            continue
        item.update(size=known(c.type.get_size()), align=known(c.type.get_align()))
        if item["kind"] == "typedef":
            item["target"] = c.underlying_typedef_type.spelling
            canonical = c.underlying_typedef_type.get_canonical()
            if canonical.kind == ci.TypeKind.RECORD and canonical.spelling != item["target"]:
                item["record_target"] = canonical.spelling
            # VC9 assertions expand to typedef char[(cond) ? 1 : -1]. Keep them out of ODR groups.
            if _is_assertion_typedef(c):
                item["assertion"] = True
        elif item["kind"] == "enum":
            item["underlying"] = c.enum_type.spelling
            item["values"] = {k.spelling: k.enum_value for k in c.get_children()
                              if k.kind == K.ENUM_CONSTANT_DECL}
        else:
            integer_types = {}
            extra_checks = (alias_checks or {}).get((c.location.line, c.location.column), [])
            item.update(bases=[], methods=[], fields=list(members(c, integer_types=integer_types)),
                        checks=sorted(set(checks.get(name, []) + checks.get(item["name"], [])
                                          + checks.get(_normalize_template_name(name), [])
                                          + checks.get(_normalize_template_name(item["name"]), [])
                                          + extra_checks)))
            if integer_types:
                # Comparison evidence belongs to this definition, outside ODR field signatures.
                item["integer_typedefs"] = integer_types
            for k in c.get_children():
                if k.kind == K.CXX_BASE_SPECIFIER:
                    virtual = "virtual " if ci.conf.lib.clang_isVirtualBase(k) else ""
                    item["bases"].append(f"{k.access_specifier.name.lower()} {virtual}{k.type.spelling}")
                if k.kind in (K.CXX_METHOD, K.CONSTRUCTOR, K.DESTRUCTOR, K.CONVERSION_FUNCTION):
                    item["methods"].append(method_signature(k))
            if item["bases"] and item["size"] is not None:
                item["_layout_name"] = c.type.spelling
            yield from declarations(c, path, checks, item["name"] + "::", alias_checks)
        yield item


def dump_base_layouts():
    """libclang 18 exposes field offsets, but base offsets only in its AST dump."""
    args, unsaved, targets = json.load(sys.stdin)
    index = ci.Index.create()
    marker = str(Path(unsaved[0][0]).with_name("layout_unit.h"))
    args += ["-Xclang", "-fdump-record-layouts", "-include", marker]
    for i, (path, names) in enumerate(targets.items()):
        # Delimit TUs in Clang's own output stream, including repeated class names.
        tag = f"__DsfLayoutUnit{i}"
        header = f"struct {tag} {{}}; enum {{ __dsf_unit_size = sizeof({tag}) }};"
        tu = index.parse(path, args=args, unsaved_files=unsaved + [(marker, header)],
                         options=ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES)
        # Several classes can originate from the same macro expansion.
        for c in tu.cursor.walk_preorder():
            if c.kind in RECORDS and c.is_definition() and c.type.spelling in names:
                c.type.get_size()


def base_layout(block):
    """Read direct and virtual base offsets and inherited Microsoft vbptrs."""
    offsets, vbptrs = {}, []
    # Only descend through base subobjects. An embedded data member's vbptr
    # belongs to that member, even at offset zero.
    base_indent = 3
    for row in block.splitlines():
        m = re.match(r" *(\d+) \|( {3,})(\S.*)", row)
        if not m or len(m[2]) > base_indent:
            continue
        base_indent = len(m[2])
        base = re.match(r"(?:struct|class) (.+?) \((virtual |primary )?base\)", m[3])
        if base:
            if base_indent == 3:
                name = ("virtual " if base[2] == "virtual " else "") + base[1]
                offsets[name] = int(m[1])
            base_indent += 2
        elif m[3].endswith(" vbtable pointer)"):
            vbptrs.append(int(m[1]))
    return dict(offsets=offsets, vbptrs=vbptrs)


def add_base_layouts(derived, args, unsaved, report):
    # Keep native stdout isolated from JSON and Markdown. One process handles
    # all concrete derived records and uses the same unsaved VC9 declarations.
    targets = {path: list(items) for path, items in derived.items()}
    result = subprocess.run([sys.executable, "-B", "-c", "import type_registry; type_registry.dump_base_layouts()"],
                            cwd=Path(__file__).parent, input=json.dumps([args, unsaved, targets]),
                            stdout=subprocess.PIPE, encoding="utf-8", errors="replace", check=True)
    units = list(derived.values())
    current = {}
    for block in result.stdout.split("*** Dumping AST Record Layout"):
        head = re.search(r"^ *0 \| (?:struct|class) (.+?)(?: \(empty\))?$", block, re.M)
        if not head:
            continue
        tag = re.fullmatch(r"__DsfLayoutUnit(\d+)", head[1])
        if tag:
            current = units[int(tag[1])]
        elif head[1] in current:
            current[head[1]]["base_layout"] = base_layout(block)
    for records in units:
        for d in records.values():
            if len(d.get("base_layout", {}).get("offsets", {})) < len(d["bases"]):
                report("parse", d["name"], where(d), "Clang did not report base offsets")


def parse_headers(root, headers, report):
    # Use an isolated AST per TU header. No host SDK, executable or code generation.
    index = ci.Index.create()
    stub = root / "build/registry-includes"
    prelude = Path(__file__).with_name("type_registry_prelude.h")
    unsaved = [(str(stub / n), " ") for n in STD_HEADERS] + [(str(stub / "stdint.h"), STDINT)]
    args = ["-x", "c++", "-std=c++11", "-target", TARGET, "-fms-extensions",
            "-fms-compatibility-version=15.00", "-nostdinc", "-ferror-limit=0", "-w",
            "-I" + str(stub), "-I" + str(root / "decomp/include"), "-I" + str(root / "types/include"),
            "-include", str(prelude)]
    derived = defaultdict(dict)
    items = []
    for path in headers:
        rel = path.relative_to(root).as_posix()
        tu = index.parse(str(path), args=args, unsaved_files=unsaved,
                         options=ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES)
        for d in tu.diagnostics:
            if d.severity >= ci.Diagnostic.Error:
                report("parse", "", f"{rel}:{d.location.line}", d.spelling)
        raw_bytes = path.read_bytes()
        checks = layout_checks(raw_bytes.decode("utf-8-sig"))
        alias_checks = typedef_check_targets(tu.cursor, path, checks)
        for loc, attrs in partial_spec_check_targets(tu.cursor, path, raw_bytes, index, args, unsaved).items():
            alias_checks[loc].extend(attrs)
        for item in declarations(tu.cursor, path, checks, alias_checks=alias_checks):
            item["path"] = rel
            if "_layout_name" in item:
                derived[str(path)][item.pop("_layout_name")] = item
            items.append(item)
    if derived:
        add_base_layouts(derived, args, unsaved, report)
    yield from items


def read_symbols(path):
    with path.open(encoding="utf-8-sig") as stream:
        for line, text in enumerate(stream, 1):
            if not text.strip():
                continue
            try:
                row = json.loads(text)
                if not isinstance(row, dict):
                    raise ValueError("expected a field record")
                if row.get("build", "pc-1.04") != "pc-1.04":
                    continue
                if any(not isinstance(row[k], str) or not row[k].strip() for k in ("name", "type", "struct_name")):
                    raise ValueError("invalid field owner, name or type")
                aliases = row.get("aliases", [])
                if not isinstance(aliases, list) or any(not isinstance(n, str) or not n.strip() for n in aliases):
                    raise ValueError("invalid field aliases")
                field = dict(name=row["name"], type=row["type"], size=number(row["size"]))
                field.update(line=line, offset=number(row["offset"]), owner=row["struct_name"])
                for k in ("status", "aliases", "slot_index", "engine_global_va"):
                    if k in row:
                        field[k] = row[k]
                for k in ("bit_offset", "width"):
                    if k in row:
                        field[k] = number(row[k])
                yield field
            except (KeyError, ValueError, TypeError) as e:
                raise ValueError(f"{path}:{line}: {e}") from e


def where(d):
    return f"{d['path']}:{d['line']}"


def data_fields(d, engine=False):
    for f in d.get("fields", []):
        if is_padding(f):
            continue
        if engine and f.get("array") and f["name"] in ("m_serviceSlots", "m_services"):
            continue  # raw backing array overlaid by the typed view
        yield f


def field_signature(field):
    # Keep callback evidence alongside the raw name, without comparing unrelated typedef shapes.
    result = {k: v for k, v in field.items() if k not in ("line", "members", "type_shape")}
    if "members" in field:
        result["members"] = [field_signature(f) for f in field["members"]]
    return result


def check_odr(name, definitions, report):
    groups = defaultdict(list)
    for d in definitions:
        # "typedef struct X { ... } X" contributes two AST nodes per header.
        if d["kind"] == "typedef" and re.sub(r"^(?:struct|class|union|enum) ", "", d["target"]) == d["name"]:
            continue
        if d["path"].startswith("decomp/"):
            groups[d["name"]].append(d)
    for spelling, group in groups.items():
        if len({d["path"] for d in group}) < 2:
            continue
        variants = []
        for d in group:
            attrs = ("kind", "size", "align", "bases", "values", "underlying", "target", "methods")
            variant = {k: d.get(k) for k in attrs}
            variant["bases"] = (d.get("bases"), d.get("base_layout"))
            variant["fields"] = [field_signature(f) for f in d.get("fields", [])]
            variants.append(variant)
        changes = [k for k in variants[0] if any(s[k] != variants[0][k] for s in variants[1:])]
        if not changes:
            continue
        # A missing measurement is not a competing value. Compare all known
        # values so an unmeasured first definition cannot hide a later conflict.
        incomplete = []
        for k in ("size", "align"):
            if k in changes and len({v[k] for v in variants if v[k] is not None}) == 1:
                changes.remove(k)
                incomplete.append(k)
        sites = [where(d) for d in group]
        if not changes:
            report("odr.incomplete", name, sites[0],
                   f"{spelling} layout unverified across {len(group)} definitions "
                   f"due to incomplete measurements for {', '.join(incomplete)}",
                   "warning", sites=sites, differences=incomplete)
            continue
        code = "odr.interface" if set(changes) <= {"methods", "kind"} else "odr.layout"
        if all(d["kind"] == "enum" for d in group):
            code = "odr.enum"
        if all(d["kind"] == "typedef" for d in group):
            code = "odr.typedef"
        report(code, name, sites[0], f"{spelling} differs in {', '.join(changes)} "
               f"across {len(group)} definitions", sites=sites, differences=changes)


def decimal_bounds(name):
    return HEX_BOUND.sub(lambda m: f"[{int(m[1], 16)}]", name)


def type_difference(actual, expected, actual_depth=None, expected_depth=None, *, same_member=True,
                    shapes=(None, None)):
    if same_member:
        actual, expected = decimal_bounds(actual), decimal_bounds(expected)
    a, b = type_key(actual), type_key(expected)
    if a == b:
        # Identical tokens can name incompatible types in independent headers.
        # Use the ledger's explicit declaration when only one AST is available.
        left, right = shapes
        if left or right:
            left = left or ledger_shape(actual)
            right = right or ledger_shape(expected)
            if left and right and left != right:
                return "type"
        if actual_depth is not None and expected_depth is not None and actual_depth != expected_depth:
            return "type"
        qualifier = r"\b(?:const|volatile)\b|\*"
        if re.findall(qualifier, actual) != re.findall(qualifier, expected):
            return "qualifier"
        return None
    # Portable C stores x86 pointers as ptr32_t. A raw pointer and a scalar
    # uint32_t are deliberately different (notably Engine+0x744).
    for raw, other, depth, raw_shape, other_shape in (
            (a, b, expected_depth, shapes[0], shapes[1]),
            (b, a, actual_depth, shapes[1], shapes[0])):
        if raw.startswith("ptr32_t") and other.endswith("*" + raw[7:]):
            return None
        # A callback can be spelled through a typedef or a C declarator.
        if depth is None:
            depth = len(other) - len(other.rstrip("*"))
            if not depth and re.fullmatch(r"[^()]+\((?:__\w+)?\*\)\(.*\)", other):
                depth = 1
        if raw == "ptr32_t" and depth:
            return None
        if raw == "void*" and depth == 1:
            return "refinement"
        if match := re.fullmatch(r"void\*((?:\[\d+\])+)", raw):
            dims = match[1]
            if (len(other) > len(dims) + 1
                    and other.endswith("*" + dims) and not other.endswith("**" + dims)):
                dim_list = re.findall(r"\[\d+\]", dims)
                raw_ok = (raw_shape is None or raw_shape == dim_list + ["POINTER", "VOID"])
                other_ok = (other_shape is None or (
                    len(other_shape) > len(dim_list) + 1
                    and other_shape[:len(dim_list)] == dim_list
                    and other_shape[len(dim_list)] == "POINTER"
                    and other_shape[len(dim_list) + 1] != "POINTER"))
                if raw_ok and other_ok:
                    return "refinement"
    return "type"


def compare_fields(d, refs, source, canonical, report, *, complete=False, ref_typedefs=None):
    """Match both identity and storage so a moved field cannot hide its replacement."""
    offsets = defaultdict(list)
    names = defaultdict(list)
    for r in refs:
        offsets[r["offset"]].append(r)
        for n in {field_key(n) for n in [r["name"], *r.get("aliases", [])]}:
            names[n].append(r)
    claimed = set()
    engine = canonical == "Engine"
    for f in data_fields(d, engine):
        pos, name = f["offset"], f["name"]
        if pos is None:
            continue
        site = f"{d['path']}:{f['line']}"

        def issue(code, message, r=None, severity="error"):
            ref = f"{source}:{r['line']}" if r else source
            report(("engine." if engine else "field.") + code, d["name"], site,
                   f"{name} at {hx(pos)} {message}", severity, reference=ref,
                   field=name, offset=pos, canonical=canonical)

        normalized = field_key(name)
        identities = names[normalized] if name else []
        occupants = offsets[pos]
        # Several independent bitfields can start in the same byte. Compare
        # the named field even if it moved within or out of that byte.
        if "width" in f or any("width" in r for r in occupants):
            occupants = [r for r in occupants if r in identities] if identities else [
                r for r in occupants if r.get("bit_offset", pos * 8) == f.get("bit_offset", pos * 8)]
        if not occupants and not identities:
            issue("unmapped", "has no corresponding field", severity="error" if engine else "warning")
        pairs = list(occupants)
        here = [r for r in identities if r["offset"] == pos]
        primary_here = {r["name"] for r in here if field_key(r["name"]) == normalized}
        for r in identities:
            if r["offset"] == pos:
                continue
            if field_key(r["name"]) == normalized:
                # Storage can distinguish different spellings that normalize alike.
                # An alias or duplicate row cannot override a displaced primary.
                if not primary_here or r["name"] == name or r["name"] in primary_here:
                    pairs.append(r)
            elif not here:
                # Historical names can point at a different service.
                issue("alias", f"also names {r['name']} at {hx(r['offset'])}", r, "warning")
        for r in pairs:
            if r["offset"] != pos:
                issue("offset", f"expected {r['name']} at {hx(r['offset'])}", r)
            else:
                claimed.add(id(r))
                if r not in identities:
                    issue("name", f"overlays {r['name']}", r, "error" if complete else "warning")
            for attr in ("bit_offset", "width"):
                if source == SYMBOLS and attr not in r:
                    continue  # A byte-only database entry makes no claim about individual bits.
                if f.get(attr) != r.get(attr):
                    issue(attr, f"{attr} {f.get(attr)} vs {r['name']} {attr} {r.get(attr)}", r)
            if f["size"] is not None and f["size"] != r["size"]:
                issue("size", f"size {hx(f['size'])} vs {r['name']} size {hx(r['size'])}", r)
            same_member = bool(normalized) and normalized == field_key(r["name"])
            shapes = f.get("type_shape"), r.get("type_shape")
            diff = type_difference(f["type"], r["type"], f.get("pointer_depth"), r.get("pointer_depth"),
                                   same_member=same_member, shapes=shapes)
            if (diff == "type" and same_member and pos == r["offset"]
                    and f["size"] is not None and f["size"] == r["size"]):
                # Compare one declared alias to its primitive counterpart. Two
                # distinct named aliases can have the same integer representation.
                actual = d.get("integer_typedefs", {}).get(name)
                expected = (ref_typedefs or {}).get(r["name"])
                if actual and fixed_integer(r["type"].partition("[")[0]):
                    diff = type_difference(actual, r["type"], shapes=shapes)
                elif expected and fixed_integer(f["type"].partition("[")[0]):
                    diff = type_difference(f["type"], expected, shapes=shapes)
            if diff:
                issue(diff, f"type {f['type']} vs {r['name']} type {r['type']}", r,
                      "error" if diff == "type" else "warning")
            if diff in (None, "qualifier") and "callback_type" in f and "callback_type" in r:
                # Clang already canonicalized both prototypes. Keep qualifiers
                # on their respective parameters when comparing portable names.
                # const Hook can hide a different calling convention. Compare
                # terminal function types independently of pointer qualifiers.
                left, right = f["callback_type"], r["callback_type"]
                a, b = f["callback_shape"], r["callback_shape"]
                ca, cb = (a["prototype"], b["prototype"]) if diff else (left, right)
                if portable_type_names(ca) != portable_type_names(cb):
                    issue("type", f"type {f['type']} ({left}) vs {r['name']} type {r['type']} ({right})", r)
                elif a["result"] != b["result"] or a["parameters"] != b["parameters"]:
                    issue("type", f"type {f['type']} vs {r['name']} type {r['type']} "
                          "differs in callback result or parameter kinds", r)
    if complete:
        # Only the canonical Engine promises one field per known slot.
        for r in refs:
            if id(r) not in claimed:
                report("engine.missing", d["name"], where(d),
                       f"missing {r['name']} at {hx(r['offset'])}", reference=f"{source}:{r['line']}",
                       field=r["name"], offset=r["offset"], canonical=canonical)
    d.setdefault("coverage", {})[source] = dict(claimed=len(claimed), total=len(refs))


def audit_engine(types, report):
    engine = types.get("Engine", {})
    slots = engine.get("symbols", [])
    by_name = {s["name"]: s["offset"] for s in slots}
    seen = set()
    for s in slots:
        offset = s["offset"]
        failures = []
        if offset in seen:
            failures.append("duplicate offset")
        seen.add(offset)
        if offset < 0 or offset % 4 or s["size"] != 4:
            failures.append("expected aligned DWORD")
        if "slot_index" in s and number(s["slot_index"]) * 4 != offset:
            failures.append(f"slot index {s['slot_index']} vs {offset // 4}")
        if "engine_global_va" in s and number(s["engine_global_va"]) != ENGINE_STORAGE + offset:
            failures.append(f"storage address {s['engine_global_va']} vs {hx(ENGINE_STORAGE + offset)}")
        for message in failures:
            report("engine.slot", "Engine", f"{SYMBOLS}:{s['line']}",
                   f"{s['name']} at {hx(offset)} {message}", field=s["name"], offset=offset)
    for d in types.get("dsf::engine::Offset", {}).get("definitions", []):
        for name, offset in d["values"].items():
            if by_name.get(name) != offset:
                report("engine.constant", d["name"], where(d),
                       f"{name} at {hx(offset)} vs {hx(by_name.get(name))}", field=name, offset=offset)
    views = [d for name, entry in types.items() if engine_view(name, entry)
             for d in entry["definitions"] if "fields" in d and d["path"].startswith("decomp/")]
    claims = [f for d in views for f in data_fields(d, engine=True)]
    return dict(slots=len(slots), views=len(views), claims=len(claims),
                distinct_offsets=len({f["offset"] for f in claims}),
                storage=ENGINE_STORAGE, global_pointer=0x00FE7228)


def check_symbol_claims(owner, symbols, report):
    """An exact primary name can contradict itself even without a header."""
    primaries = defaultdict(list)
    for row in symbols:
        primaries[row["name"]].append(row)
    for name, rows in primaries.items():
        if len(rows) < 2:
            continue
        changes = [attr for attr in ("offset", "size", "bit_offset", "width")
                   if len({r[attr] for r in rows if attr in r}) > 1]
        if any(type_difference(a["type"], b["type"]) == "type"
               for i, a in enumerate(rows) for b in rows[:i]):
            changes.append("type")
        if changes:
            sites = [f"{SYMBOLS}:{r['line']}" for r in rows]
            report("symbol.conflict", owner, sites[0], f"{name} differs in {', '.join(changes)}",
                   field=name, sites=sites, differences=changes)


def audit(types, report):
    for name, entry in types.items():
        check_odr(name, entry["definitions"], report)
        check_symbol_claims(name, entry["symbols"], report)
        canonical = "Engine" if engine_view(name, entry) else name
        ref = types.get(canonical, {})
        symbols = ref.get("symbols", [])
        headers = portable_headers(types, canonical)
        for d in entry["definitions"]:
            if "fields" not in d:
                continue
            local = d["path"].startswith("decomp/")
            if d["fields"] and "<anonymous@" not in d["name"] and not d["checks"]:
                report("assert.missing", d["name"], where(d),
                       "no layout assertion in this header", "warning")
            # Losing the last slot row must not suppress engine.unmapped.
            complete = not local and canonical == "Engine"
            if symbols or complete:
                compare_fields(d, symbols, SYMBOLS, canonical, report, complete=complete)
            if not local or not (d["fields"] or d["bases"]):
                continue
            for h in headers:
                compare_fields(d, list(data_fields(h, canonical == "Engine")), h["path"], canonical, report,
                               ref_typedefs=h.get("integer_typedefs"))
                for attr in ("size", "align"):
                    actual, expected = d[attr], h[attr]
                    if actual is None or actual == expected:
                        continue
                    partial = attr == "size" and actual < expected
                    report("layout.prefix" if partial else "layout." + attr,
                           d["name"], where(d), f"{attr} {hx(actual)} vs {hx(expected)}",
                           "warning" if partial else "error", reference=where(h), canonical=canonical)


def alias_groups(types):
    families = {
        "dsf::Vec4f": ["Vec4f", "Vec4fVal", "Vec4fWords", "AIVec4", "Vec4fInit", "Vec4fOps",
                       "Vec4fCtor", "Vec4fUnion", "Vec4fEx", "Vec4", "LuaVec4f"],
        "dsf::Mat44f": ["Mat44f", "Mat44fWords", "AIMat44", "Mat44fOps", "Mat44fEx", "Mat44",
                        "LuaMat44f"],
        "dsf::ServiceSlotRef / dsf::ServiceProxy": ["ServiceSlotRef", "ServiceProxy", "ServiceHandle"],
        "dsf::ObjectHandle": ["PtrHandle", "PtrHandleArg", "ObjectHandle", "ObjPtrHandle", "PodHandle"],
        "FixedPoolList": ["FixedPoolList", "AIFixedPoolList", "FixedPoolListEx", "FixedPoolList20",
                          "FixedPoolListTU20", "ZapFixedPoolList", "CutsceneFixedPoolList"],
        "dsf::engine::Offset": sorted(n for n, entry in types.items() if engine_view(n, entry)),
    }
    result = []
    for target, names in families.items():
        sites = {n: [where(d) for d in types[n]["definitions"] if d["path"].startswith("decomp/")]
                 for n in names if n in types}
        sites = {n: v for n, v in sites.items() if v}
        if sum(map(len, sites.values())) > 1:
            result.append(dict(target=target, candidates=sites))
    return result


def build_registry(root=ROOT):
    root = Path(root).resolve()
    headers = sorted((root / "decomp/include").rglob("*.h")) + sorted((root / "types/include").rglob("*.h"))
    if not headers:
        raise ValueError(f"No input headers under {root}")
    types = defaultdict(lambda: dict(definitions=[], declarations=[], symbols=[]))
    issues = []
    assertion_typedefs = []

    def report(code, name, location, message, severity="error", **details):
        issues.append(dict(code=code, severity=severity, type=name, location=location,
                           message=message, **details))

    for d in parse_headers(root, headers, report):
        if d.get("assertion"):
            assertion_typedefs.append(d)
            continue
        collection = "declarations" if d.get("forward") else "definitions"
        types[key(d["name"])][collection].append(d)
    for field in read_symbols(root / SYMBOLS):
        types[key(field["owner"])]["symbols"].append(field)
    engine = audit_engine(types, report)
    audit(types, report)
    aliases = alias_groups(types)
    paths = [p.relative_to(root).as_posix() for p in headers]
    records = [d for t in types.values() for d in t["definitions"] if d.get("fields")]
    unchecked = {d["path"] for d in records} - {d["path"] for d in records if d["checks"]}
    summary = dict(headers=len(paths), decomp_headers=sum(p.startswith("decomp/") for p in paths),
                   headers_without_checks=sorted(unchecked),
                   types=len(types), definitions=sum(len(t["definitions"]) for t in types.values()),
                   symbols=sum(len(t["symbols"]) for t in types.values()), aliases=len(aliases),
                   errors=sum(i["severity"] == "error" for i in issues),
                   warnings=sum(i["severity"] == "warning" for i in issues),
                   counts=dict(sorted(Counter(i["code"] for i in issues).items())))
    return dict(version=1, target=TARGET, headers=paths, summary=summary, engine=engine,
                assertion_typedefs=assertion_typedefs,
                types=dict(sorted(types.items())), aliases=aliases, issues=issues)


def summary_lines(data):
    s, e = data["summary"], data["engine"]
    yield (f"{s['types']} names, {s['definitions']} definitions, {s['headers']} headers "
           f"({s['decomp_headers']} decomp), {s['symbols']} symbol fields")
    yield (f"Engine: {e['slots']} slots, {e['claims']} claims at {e['distinct_offsets']} offsets "
           f"in {e['views']} views")
    yield f"{s['errors']} errors, {s['warnings']} warnings, {s['aliases']} alias groups"


def format_issue(i):
    ref = f" vs {i['reference']}" if "reference" in i else ""
    if "sites" in i:
        ref += " " + ", ".join(i["sites"][1:])
    return f"{i['location']} {i['code']} {i['type']} {i['message']}{ref}"


def markdown(data):
    yield "# DSF type registry\n"
    for line in summary_lines(data):
        yield "- " + line
    yield "\n## Findings by category\n"
    for code, count in data["summary"]["counts"].items():
        yield f"- {code} ({count})"
    yield "\n## Consolidation candidates\n"
    for group in data["aliases"]:
        names = ", ".join(f"{n} ({len(s)})" for n, s in group["candidates"].items())
        yield f"- Review {names} against {group['target']}"
    yield "\n## Headers without layout checks\n"
    for path in data["summary"]["headers_without_checks"]:
        yield "- " + path
    yield "\n## Inventory\n"
    yield "| Name | Definitions (size / alignment) | Symbol fields |"
    yield "|---|---|---:|"
    for name, entry in data["types"].items():
        defs = [f"{where(d)} ({hx(d['size'])} / {hx(d['align'])})" for d in entry["definitions"]]
        yield f"| {name} | {', '.join(defs)} | {len(entry['symbols'])} |"
    yield "\n## Findings\n"
    for issue in data["issues"]:
        yield f"- {issue['severity']} " + format_issue(issue)


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--root", type=Path, default=ROOT, help="repository or fixture root")
    p.add_argument("--check", action="store_true", help="exit 1 for conflicts or parser errors")
    fmt = p.add_mutually_exclusive_group()
    fmt.add_argument("--json", action="store_true", help="emit the full registry")
    fmt.add_argument("--markdown", action="store_true", help="emit a human-readable inventory and audit")
    p.add_argument("--out", type=Path, help="write the selected format to this path")
    args = p.parse_args(argv)
    try:
        data = build_registry(args.root)
        if args.json:
            output = json.dumps(data, indent=2, ensure_ascii=False)
        elif args.markdown:
            output = "\n".join(markdown(data))
        else:
            lines = list(summary_lines(data))
            lines.extend(f"  {k}: {v}" for k, v in data["summary"]["counts"].items())
            if args.check:
                lines.extend(format_issue(i) for i in data["issues"] if i["severity"] == "error")
            output = "\n".join(lines)
        if args.out:
            args.out.parent.mkdir(parents=True, exist_ok=True)
            args.out.write_text(output + "\n", encoding="utf-8", newline="\n")
        else:
            print(output)
        return int(args.check and data["summary"]["errors"] > 0)
    except (OSError, ValueError, ci.TranslationUnitLoadError) as e:
        p.error(str(e))


if __name__ == "__main__":
    sys.exit(main())
