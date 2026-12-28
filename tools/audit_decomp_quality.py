#!/usr/bin/env python3
"""Audit decomp/ against progress, the REMATCH registry and independent PC 1.04 extents."""
from __future__ import annotations

import argparse
import base64
from bisect import bisect_right
from collections import Counter, defaultdict
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
INDEX = Path(__file__).resolve().parents[1] / "work" / "aot" / "index.json"
PROOF = Path("builds/size-boundaries.json")
REMOTE = Path("tools/audit_size_boundaries.py")
PROBE_WINDOW = 4096  # audit_size_boundaries.WINDOW, separately for each destination
# The revised walker reproduced all 160 pc-1.04 rows on dsf-build. Bind that
# verification to BOTH files until the next --refresh-sizes writes the new
# probe hash. No other evidence from the previous walker is interchangeable.
REVALIDATED_SNAPSHOT = (
    "cc926f831395b5069d63631a60f1334f4c44c14582c7e1c78cdc5e173e3167d1",
    "71196372e868fb94d41909822b0cfa957afc53a61265974f4ace17587b9ee895",
)
LOG = "docs/REMATCH.md"
ANNOTATION = re.compile(r"//\s*FUNCTION:\s*DRIVER\s+(0x[\da-f]{8})(?:\s+SIZE\s+(0x[\da-f]+|\d+))?\s*$",
                        re.I | re.ASCII)
# Keep physical positions so comments, examples and quoted strings cannot create
# sites. Retain standalone // comments separately for the annotation grammar.
SPLICE = re.compile(r"\\\r?\n")
LITERALS = re.compile(
    r'(?P<comment>//[^\r\n]*)|/\*.*?(?:\*/|\Z)'
    r'|\b(?:u8|[uUL])?R"(?P<delim>[^\s()\\]{0,16})\(.*?\)(?P=delim)"'
    r"|(?P<digits>\b(?:0[xX][\da-fA-F]+|\d+)(?:'[\da-fA-F]+)+)"
    r'|(?:\b(?:u8|[uUL]))?(?:"(?:\\.|[^"\\\r\n])*"|\'(?:\\.|[^\'\\\r\n])*\')', re.S)
CONDITIONAL = re.compile(r"(?m)^[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b(.*)")
DECL_END = re.compile(r"[;{}]")
TOKEN = re.compile(r"0[xX][\da-fA-F]+[uUlL]*|\d+[uUlL]*|\w+|::|->|\+\+|--|[+-]=|\S")
NUMBER = re.compile(r"(?:0[xX][\da-fA-F]+|\d+)[uUlL]*$")
STEERING = {
    "volatile": r"\bvolatile\b",
    "helper": r"\b\w*Volatile\w*\b(?=\s*(?:<[^;{}]*?>\s*)?\()",
    "rw": r"\b_ReadWriteBarrier\s*\(",
    "write": r"\b_WriteBarrier\s*\(",
    "read": r"\b_ReadBarrier\s*\(",
    "noinline": r"\b__declspec\s*\(\s*noinline\s*\)",
    "forceinline": r"\b__forceinline\b",
    "assume": r"\b__assume\b",
    "intrinsic": r"^[ \t]*#\s*pragma\s+intrinsic\b",
    "optimize": r"^[ \t]*#\s*pragma\s+optimize\b",
    "float_control": r"^[ \t]*#\s*pragma\s+float_control\b",
    "stl": r"^[ \t]*#\s*define\s+_HAS_EXCEPTIONS\s+0\b",
    "dtor": r"\b\w*ScalarDeletingDtor\w*\b",
    "ipa": r"\b\w+(?:_Ext|Extern|Anchor)\b",
    "dead": r"\bif\s*\(\s*\(*\s*(?:false|0+[uUlL]*)\s*\)*\s*\)",
    "trap": r"\b__debugbreak\b",
    "union": r"\bunion\b(?=\s*(?:\w+\s*)?\{)",
}
STEERING = {key: re.compile(pattern, re.M) for key, pattern in STEERING.items()}
NOTE_MARKERS = {
    "__forceinline": "forceinline", "noinline": "noinline", "__assume": "assume",
    "_ReadWriteBarrier": "rw", "_WriteBarrier": "write", "_ReadBarrier": "read",
    "volatile": "volatile", "ScalarDeletingDtor": "dtor", "SIZE": "size",
    "#pragma intrinsic": "intrinsic", "#pragma optimize": "optimize",
    "union": "union", "variadic": "variadic_ctor", "_HAS_EXCEPTIONS": "stl",
}


def address(n):
    return f"0x{n:08X}"


def number(token):
    token = token.rstrip("uUlL")
    return int(token, 16 if token.lower().startswith("0x") else 10)


def _condition(expr):
    """Only decide literal conditions. A macro may take either branch."""
    expr = expr.strip()
    while expr.startswith("(") and expr.endswith(")"):
        expr = expr[1:-1].strip()
    if expr in ("true", "false"):
        return expr == "true"
    if NUMBER.fullmatch(expr):
        return number(expr) != 0
    return None


def _inactive_ranges(code):
    stack = []
    active = True
    start = None
    for directive in CONDITIONAL.finditer(code):
        kind, expr = directive.groups()
        if kind in ("if", "ifdef", "ifndef"):
            # Parent activity and whether a later arm can still be reached.
            stack.append((active, active))
        if not stack:
            continue
        if kind == "endif":
            active, _ = stack.pop()
        else:
            parent, available = stack[-1]
            condition = _condition(expr) if kind in ("if", "elif") else None
            if kind == "else":
                condition = True
            active = available and condition is not False
            stack[-1] = parent, available and condition is not True
        if not active and start is None:
            start = directive.start()
        elif active and start is not None:
            yield start, directive.start()
            start = None
    if start is not None:
        yield start, len(code)


def _mask_logical(source, *, directives_only=False):
    comments = []
    block_lines = []

    def replace(match):
        if match["digits"]:
            return match[0]  # An apostrophe between digits is not a character literal.
        if match["comment"]:
            comments.append((match.start(), match[0]))
        elif match[0].startswith("/*") and "\n" in match[0]:
            block_lines.extend(match.start() + m.start() for m in re.finditer("\n", match[0]))
        return re.sub(r"[^\r\n]", " ", match[0])

    code = LITERALS.sub(replace, source)
    cuts = []
    parts = []
    previous = 0
    directives = code
    if block_lines:
        # A block comment is one space during preprocessing. Keep the
        # original line breaks in the returned mask for source locations.
        logical = list(code)
        for pos in block_lines:
            logical[pos] = " "
        directives = "".join(logical)
    if directives_only:
        return directives
    for start, end in _inactive_ranges(directives):
        cuts.extend((start, end))
        parts.extend((code[previous:start], re.sub(r"[^\r\n]", " ", code[start:end])))
        previous = end
    if cuts:
        parts.append(code[previous:])
        code = "".join(parts)
        comments = [(pos, text) for pos, text in comments if bisect_right(cuts, pos) % 2 == 0]
    return code, comments


def mask(source):
    """Return position-preserving code and (source offset, line comment) pairs."""
    # C++ splices lines before tokenizing, even inside a comment delimiter.
    joins = list(SPLICE.finditer(source))
    if not joins:
        return _mask_logical(source)
    code, comments = _mask_logical(SPLICE.sub("", source))
    cuts, shifts, parts = [], [0], []
    previous = 0
    for join in joins:
        cut = join.start() - shifts[-1]
        cuts.append(cut)
        shifts.append(shifts[-1] + len(join[0]))
        parts.extend((code[previous:cut], " " + join[0][1:]))
        previous = cut
    parts.append(code[previous:])

    def physical(pos):
        return pos + shifts[bisect_right(cuts, pos)]

    # Keep the actual comment spelling for strict single-line marker checks.
    return "".join(parts), [(physical(p), source[physical(p):physical(p + len(t))]) for p, t in comments]


def paired(tokens):
    pairs = {}
    stacks = defaultdict(list)
    for i, token in enumerate(tokens):
        if token in "([{":
            stacks[token].append(i)
        elif token in ")]}":
            stack = stacks[dict(zip(")]}", "([{"))[token]]
            if stack:
                start = stack.pop()
                pairs[start] = i
                pairs[i] = start
    return pairs


def pointer_sites(code):
    """Walk balanced cast operands and postfixes, including nested C/C++ casts.

    Report once per operation (the +, subscript or VA), even when both
    inner and outer casts match. This is a lexical check, not type inference.
    """
    lex = list(TOKEN.finditer(code))
    t = [m[0] for m in lex]
    pairs = paired(t)
    n = len(t)
    hits = {}

    def literal(i):
        while i < n and t[i] in ("(", "+", "-"):
            i += 1
        return i < n and NUMBER.fullmatch(t[i])

    def offset(i):
        if i < n and t[i] in ("+", "-", "[") and literal(i + 1):
            hits[i] = "offset"

    def cast(start, end, target, reinterpret):
        pointer = "*" in target
        if not (pointer or {"uintptr_t", "intptr_t", "DWORD_PTR", "ULONG_PTR"} & set(target)
                or (reinterpret and "uint32_t" in target)):
            return
        j = start
        while j < end and t[j] == "(" and pairs.get(j) == end - 1:
            j += 1
            end -= 1
        if j == end:
            return
        if pointer and NUMBER.fullmatch(t[j]) and number(t[j]) >= 0x10000:
            hits[j] = "address"
        # In (T*)(p + n) look inside grouping parentheses but skip subscripts
        # and calls such as &slots[i + 1] or Allocate(sizeof(X) + 4).
        for k in range(j, end):
            if t[k] not in ("+", "-"):
                continue
            if any(a < k < pairs[a] and (t[a] == "[" or
                   (a > j and t[a - 1].isidentifier() and t[a - 1] != "sizeof"))
                   for a in range(j, k) if t[a] in ("(", "[") and a in pairs):
                continue
            offset(k)
            if k > j and NUMBER.fullmatch(t[k - 1]) and k + 1 < end and t[k + 1].isidentifier():
                hits[k] = "offset"

    def postfix(i, start, target):
        # Unwrap parentheses that enclose this cast, not enclosing calls.
        while i < n and t[i] == ")" and pairs.get(i) == start - 1:
            if start >= 2 and t[start - 2].isidentifier() and t[start - 2] != "return":
                break
            start -= 1
            i += 1
        if start and t[start - 1] == "*":  # *cast<float*>(&x) - 1.0f
            if i < n and t[i] == "[":
                offset(i)
            return
        offset(i)
        if i < n:
            if "void" in target and target.count("*") == 1 and t[i] in ("+", "-", "[", "++", "--", "+=", "-="):
                hits[i] = "offset"
            raw = {"uint8_t", "int8_t", "char", "BYTE", "uintptr_t", "intptr_t"}
            if raw.intersection(target) and t[i] == "+" and t[i + 1:i + 2] != ["sizeof"]:
                hits[i] = "offset"
        if start > 1 and t[start - 1] == "+" and NUMBER.fullmatch(t[start - 2]):
            hits[start - 1] = "offset"

    # Remember explicit void* declarations only within their enclosing body.
    voids, aliases = {}, {}
    scopes = []

    def remember(i, target):
        # e.g. uint32_t *p = reinterpret_cast<uint32_t *>(self); p[1]
        if i >= 2 and t[i - 1] == "=" and t[i - 2].isidentifier() and scopes:
            if "*" in target or "uintptr_t" in target:
                aliases[t[i - 2]] = scopes[-1]

    for i, word in enumerate(t):
        if word == "{" and i in pairs:
            scopes.append(pairs[i])
        while scopes and scopes[-1] <= i:
            scopes.pop()
        if word == "void" and t[i + 1:i + 2] == ["*"]:
            k = i + 2
            while k < n and t[k] in ("volatile", "const"):
                k += 1
            if k < n and t[k].isidentifier() and t[k + 1:k + 2] not in (["("], ["["]):
                end = scopes[-1] if scopes else n
                for z in range(k + 1, end):
                    if t[z] in (";", "{", "}"):
                        if t[z] == "{" and z in pairs:
                            end = pairs[z]
                        elif not scopes and ")" in t[k:z]:
                            end = z
                        break
                voids[t[k]] = end
        if i < voids.get(word, 0):
            if i + 1 < n and t[i + 1] in ("+", "-", "++", "--", "+=", "-=", "["):
                hits[i + 1] = "offset"
            if i and t[i - 1] in ("++", "--", "+"):
                hits[i - 1] = "offset"
        if i < aliases.get(word, 0):
            offset(i + 1)
        if (word == "-" and i > 2 and t[i - 2] == "(" and
                t[i - 3].lower().endswith("free")):
            offset(i)

        if word in ("reinterpret_cast", "static_cast", "const_cast") and t[i + 1:i + 2] == ["<"]:
            depth = 1
            k = i + 2
            while k < n and depth and t[k] not in (";", "{"):
                depth += (t[k] == "<") - (t[k] == ">")
                k += 1
            if k not in pairs or t[k] != "(":
                continue
            target = t[i + 2:k - 1]
            cast(k + 1, pairs[k], target, word == "reinterpret_cast")
            remember(i, target)
            if "*" in target or "uintptr_t" in target or "intptr_t" in target or word == "reinterpret_cast":
                postfix(pairs[k] + 1, i, target)
        elif word == "(" and i in pairs:
            k = pairs[i]
            target = t[i + 1:k]
            if not target or k + 1 >= n or not target[0].isidentifier():
                continue
            if not (target[-1] in ("*", "uintptr_t", "intptr_t", "DWORD_PTR", "ULONG_PTR")
                    or (target[-1] in ("uint32_t", "DWORD", "int") and t[k + 1] == "this")
                    or ("*" in target and target[-1] in ("const", "volatile", ")"))):
                continue
            j = k + 1
            while j < n and t[j] in ("&", "*"):
                j += 1
            if j == n:
                continue
            end = pairs.get(j, j) + 1 if t[j] == "(" else j + 1
            while end + 1 < n and t[end] in ("->", ".", "::"):
                end += 2
            cast(k + 1, end, target, False)
            remember(i, target)
            if end >= n or t[end] != "[":  # (void*)p[0] converts an element
                postfix(end, i, target)
    for i, kind in sorted(hits.items()):
        yield lex[i].start(), kind


def _definition_follows(code, start):
    """Require the signature to start here, allowing multiline parameters and initializers."""
    newline = code.find("\n", start)
    first = code[start:newline if newline != -1 else len(code)].strip()
    if not first or first.startswith("#") or re.match(r"(?:if|for|while|switch|catch|return)\b", first):
        return False
    end = DECL_END.search(code, start)
    if not end or end[0] != "{":
        return False
    # Attribute parentheses and lambda initializers are not function declarators.
    head = re.sub(r"\b__declspec\s*\((?:[^()]|\([^()]*\))*\)", "", code[start:end.start()])
    if re.search(r"=\s*\[|\]\s*=\s*$", head):
        return False
    return 0 <= head.find("(") < head.rfind(")")


def _header_guard(source):
    # Inspect nesting before inactive branches are masked, including #if 0.
    code = _mask_logical(SPLICE.sub("", source.lstrip("\ufeff")), directives_only=True)
    if re.match(r"\s*#\s*pragma\s+once\b", code):
        return None
    guard = re.match(r"\s*#\s*ifndef\s+(\w+)\s+#\s*define\s+\1\b", code)
    if guard:
        depth = 0
        for directive in CONDITIONAL.finditer(code):
            kind = directive[1]
            if kind == "endif":
                depth -= 1
                if not depth:
                    if not directive[2].strip() and not code[directive.end():].strip():
                        return guard[1]
                    break
            elif kind in ("else", "elif"):
                if depth == 1:
                    break
            else:
                depth += 1
    return ""


def scan(path, source):
    code, comments = mask(source)
    lines = source.split("\n")
    if not lines[-1]:
        lines.pop()
    starts = [0] + [m.end() for m in re.finditer("\n", source)]
    events, annotations, includes, todos, dtors = [], [], [], [], []
    owners = {}
    physical_markers = []

    def emit(pos, kind, group="steering", message=""):
        line = bisect_right(starts, pos)
        snippet = lines[line - 1].strip() if line <= len(lines) else ""
        events.append(dict(file=path, line=line, column=pos - starts[line - 1] + 1,
                           kind=kind, group=group, text=snippet, message=message))

    for pos, comment in comments:
        for va in re.findall(r"\bTODO\(match\)\s*:\s*(?:DRIVER\s+)?(0[xX][0-9a-fA-F]{8})\b", comment):
            todos.append((bisect_right(starts, pos), address(int(va, 16))))
        if not re.match(r"//\s*FUNCTION\b", comment, re.I):
            continue
        line = bisect_right(starts, pos)
        match = ANNOTATION.fullmatch(comment)
        beginning = starts[line - 1]
        if (not match or source[beginning:pos].strip()
                or source.endswith(("\\\n", "\\\r\n"), 0, beginning)):
            emit(pos, "annotation", "error", "Expected standalone DRIVER VA and optional SIZE")
            continue
        if line >= len(starts) or not _definition_follows(code, starts[line]):
            emit(pos, "annotation", "error", "Expected definition on next line")
            continue
        va = address(int(match[1], 16))
        size = number(match[2]) if match[2] else None
        marker = dict(file=path, line=line, va=va, size=size)
        physical_markers.append(marker)
        if size is not None:
            emit(pos, "size")
        if va in owners:
            emit(pos, "duplicate", "error", f"{va} already in {path}:{owners[va]}")
            continue
        owners[va] = line
        annotations.append(marker)

    for kind, pattern in STEERING.items():
        for m in pattern.finditer(code):
            emit(m.start(), kind)
    # Declarations and out-of-line definitions. Do not count variadic printf-style functions.
    names = set(re.findall(r"\b(?:class|struct)\s+(\w+)", code) +
                re.findall(r"\b(\w+)\s*::\s*\1\s*\(", code))
    if "..." in code:
        for m in re.finditer(r"\b(\w+)\s*\((?:[^;{}()]|\([^()]*\))*?\.\.\.\s*\)", code):
            if m[1] not in names:
                continue
            emit(m.start(), "variadic_ctor")
    # A preceding annotation belongs to a pointer only inside that body.
    # Unannotated helpers can follow annotated functions in the same TU.
    contexts, source_digest = {}, None
    for pos, kind in pointer_sites(code):
        emit(pos, kind, "pointer")
        site = events[-1]
        if source_digest is None:
            source_digest = digest(source)
        site["source_digest"] = source_digest
        owner = next((a for a in reversed(annotations) if a["line"] < site["line"]), None)
        if owner:
            line = owner["line"]
            if line not in contexts:
                start = code.index("{", starts[line])
                depth = 1
                end = start
                for brace in re.compile(r"[{}]").finditer(code, start + 1):
                    depth += 1 if brace[0] == "{" else -1
                    if not depth:
                        end = brace.start()
                        break
                contexts[line] = start, end
            start, end = contexts[line]
            if start < pos < end:
                site["va"] = owner["va"]
    for m in re.finditer(r"(?im)^[ \t]*#\s*pragma\s+warning\s*\([^)]*\bdisable\s*:", code):
        emit(m.start(), "warning_disable", "error")
    for m in re.finditer(r"(?m)[^\x00-\x7f]+|[ \t]+(?=\r?$)|\t", source):
        emit(m.start(), "non_ascii" if not m[0].isascii() else "whitespace", "format")
    if source and not source.endswith("\n"):
        emit(len(source) - 1, "final_newline", "format")
    for m in re.finditer(r"(?m)^[ \t]*#\s*include\b", code):
        quoted = re.match(r'[ \t]*"([^"]+)"', source[m.end():])
        if quoted:
            includes.append((bisect_right(starts, m.start()), quoted[1]))
    guard = None
    if path.endswith((".h", ".hh", ".hpp", ".hxx")):
        guard = _header_guard(source)
        if guard == "":
            guard = None
            emit(0, "guard", "error", "Missing or inconsistent include guard")
    if path.endswith((".cpp", ".cc", ".cxx")):
        for m in re.finditer(r"(?m)^[ \t]*(\w+)\s*::\s*~\1\s*\(\s*\)\s*\{", code):
            dtors.append((bisect_right(starts, m.start()), m[1]))
        if not includes:
            emit(0, "header", "error", "Missing project header")
        if not annotations and not any(e["kind"] == "annotation" for e in events):
            emit(0, "annotation", "error", "No DRIVER annotations")
    return dict(events=sorted(events, key=lambda e: (e["line"], e["column"])),
                annotations=annotations, includes=includes, guard=guard, lines=len(lines),
                todos=todos, dtors=dtors, physical_markers=physical_markers)


def _unique_fields(pairs):
    fields = {}
    for key, value in pairs:
        if key in fields:
            raise ValueError(f"duplicate JSON key {key!r}")
        fields[key] = value
    return fields


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8-sig"), object_pairs_hook=_unique_fields)


def digest(text):
    return hashlib.sha256(text.encode()).hexdigest()


def _evidence_va(key):
    if not isinstance(key, str) or not re.fullmatch(r"0[xX][0-9a-fA-F]{1,8}", key):
        raise ValueError(f"Invalid evidence VA {key!r}")
    return address(int(key, 16))


def _function_map(document, label):
    """Normalize before comparing inventories, without folding two records into one."""
    if not isinstance(document, dict) or not isinstance(document.get("functions"), dict):
        raise ValueError(f"Missing or invalid {label} function map")
    functions = {}
    for key, row in document["functions"].items():
        va = _evidence_va(key)
        if va in functions:
            raise ValueError(f"duplicate {label} VA {va}")
        functions[va] = row
    return functions


def aot_sizes(index):
    sizes = {}
    for va, row in _function_map(read_json(index), "AOT").items():
        if (not isinstance(row, dict) or _evidence_va(row.get("va", va)) != va
                or type(row.get("size")) is not int or row["size"] <= 0):
            raise ValueError(f"Invalid AOT entry {va}")
        sizes[va] = row["size"]
    return sizes


def measure(root, addresses, index):
    """Like match.py, keep the remote script and the input on separate channels."""
    script = (root / REMOTE).read_text(encoding="utf-8")
    encoded = base64.b64encode(script.encode()).decode()
    proc = subprocess.run(
        ["ssh", "-o", "BatchMode=yes", "-o", "ConnectTimeout=10", os.environ.get("DSF_BUILD_HOST", "dsf-build"),
         f"""/opt/dsf-re/venv/bin/python -c "import base64; exec(base64.b64decode('{encoded}'))" """],
        input=json.dumps(sorted(addresses)), capture_output=True, text=True, timeout=90)
    if proc.returncode:
        raise ValueError(f"dsf-build probe failed: {proc.stderr.strip().splitlines()[-1:]}")
    proof = json.loads(proc.stdout, object_pairs_hook=_unique_fields)
    proof["functions"] = _function_map(proof, "probe")
    proof["probe"] = digest(script)
    proof["index"] = digest(json.dumps(index, sort_keys=True))
    for va, row in proof["functions"].items():
        if not isinstance(row, dict) or "aot" in row:
            raise ValueError(f"Invalid probe row {va}")
        row["aot"] = index.get(va)
    return proof


def boundary_error(size, row, start=0):
    """Reconcile the contiguous SIZE and the AOT count of reachable code separately."""
    if (not isinstance(row, dict) or type(row.get("code")) is not int
            or row["code"] <= 0 or "aot" not in row):
        return "Missing disassembly or AOT evidence"
    if row.keys() - {"code", "aot", "gap", "table", "pad", "tail", "target_bytes"}:
        return "Unexpected boundary evidence fields"
    code, table, gap, aot = row["code"], row.get("table", 0), row.get("gap", 0), row["aot"]
    if (type(size) is not int or size <= 0 or start + size > (1 << 32)
            or ("table" in row and (type(table) is not int or table < 4))
            or type(gap) is not int or not 0 <= gap < code
            or (aot is not None and (type(aot) is not int or aot <= 0))):
        return "Invalid boundary lengths"
    # Internal gaps, alignment and tables occupy the local span but cannot
    # explain indexed instructions. A separate tail contributes only to AOT.
    reachable = code - gap
    if "tail" in row or "target_bytes" in row:
        target_bytes = row.get("target_bytes")
        if (table or type(target_bytes) is not int or not 0 < target_bytes <= PROBE_WINDOW
                or not isinstance(row.get("tail"), str) or not re.fullmatch(r"0x[0-9a-fA-F]{8}", row["tail"])
                or aot != reachable + target_bytes):
            return "Invalid external tail evidence"
        target = int(row["tail"], 16)
        if (not target or target % 16 or target + target_bytes > (1 << 32)
                or (target < start + size and start < target + target_bytes)):
            return "Invalid external tail address"
    elif aot is not None and aot > reachable:
        return "Unexplained AOT shrinkage"
    expected = ((code + 3) & ~3) + table if table else code
    if size != expected:
        return f"SIZE {size} differs from measured extent {expected}"
    if type(row.get("pad")) is not int or row["pad"] != (-(start + size)) % 16:
        return "Inconsistent 16-byte alignment padding"
    if size + row["pad"] > PROBE_WINDOW:
        return "Extent and padding exceed probe window"
    return ""


def boundary_errors(measured, lengths):
    """Check each span, then reconcile independent observations of the same tail."""
    errors, callers = {}, defaultdict(list)
    for va, size in lengths.items():
        row = measured.get(va)
        problem = boundary_error(size, row, int(va, 16))
        if problem:
            errors[va] = problem
        elif "tail" in row:
            callers[address(int(row["tail"], 16))].append(va)
    for target, sources in callers.items():
        if target in lengths:
            # The probe walks this destination with further tails disabled.
            row = measured.get(target)
            simple = target not in errors and "table" not in row and "tail" not in row
            for va in sources:
                if not simple or measured[va]["target_bytes"] != row["code"] - row.get("gap", 0):
                    errors[va] = f"Tail contradicts measured target {target}"
        elif len({measured[va]["target_bytes"] for va in sources}) > 1:
            for va in sources:
                errors[va] = f"Conflicting tail lengths for {target}"
    return errors


def _size_markers(files):
    # The annotation inventory has one owner per VA. Inspect the physical
    # markers as well so a later unsized declaration cannot hide an override.
    overrides, problems, seen = {}, {}, {}
    for entry in files.values():
        for marker in entry["physical_markers"]:
            va, size = marker["va"], marker["size"]
            if va not in seen:
                seen[va] = size
            elif seen[va] != size:
                problems[va] = "Conflicting SIZE markers"
            else:
                problems.setdefault(va, "Duplicate markers")
            if size is not None:
                overrides.setdefault(va, marker)
    return overrides, problems


def _span_error(va, size, entries, index):
    """A half-open matched span may end exactly at the next known entry."""
    end = int(va, 16) + size
    if end > (1 << 32):
        return "Span exceeds 32-bit address space"
    i = bisect_right(entries, va)
    if i < len(entries) and end > int(entries[i], 16):
        kind = "AOT" if index is not None and entries[i] in index else "tracked or annotated"
        return f"Overlaps {kind} entry {entries[i]}"
    return ""


def boundary_totals(rows):
    """Aggregate only accepted measurements. Keep external bytes out of local spans."""
    valid = [r for r in rows if r["verified"]]
    return dict(
        files=len({r["file"] for r in valid}),
        indexed=sum(r["aot"] is not None for r in valid),
        indexed_bytes=sum(r["aot"] or 0 for r in valid),
        unindexed_bytes=sum(r["size"] for r in valid if r["aot"] is None),
        span_bytes=sum(r["size"] for r in valid),
        reachable_bytes=sum(r["code"] - r.get("gap", 0) for r in valid),
        gap_bytes=sum(r.get("gap", 0) for r in valid),
        alignment_bytes=sum((-r["code"]) % 4 for r in valid if "table" in r),
        table_bytes=sum(r.get("table", 0) for r in valid),
        pad_bytes=sum(r["pad"] for r in valid),
        target_bytes=sum(r.get("target_bytes", 0) for r in valid))


def check_sizes(root, overrides, index_path, index, refresh, issue, *, entries=None, problems=None):
    if not overrides and not (root / PROOF).is_file():
        return [], "unused"
    path = root / PROOF
    snapshot = None
    measured = {}
    stale_index = False
    if refresh:
        if not index:
            raise ValueError("--refresh-sizes needs the full AOT index")
        proof = measure(root, overrides, index)
        mode = "dsf-build"
    elif path.is_file():
        contents = path.read_text(encoding="utf-8-sig")
        snapshot = digest(contents)
        proof = json.loads(contents, object_pairs_hook=_unique_fields)
        mode = "snapshot + AOT" if index is not None else "snapshot"
    else:
        mode = "missing"
    if refresh or snapshot is not None:
        measured = _function_map(proof, "boundary")
        manifest = read_json(root / "builds/pc-1.04.json")
        if (not isinstance(manifest, dict) or not isinstance(manifest.get("sha256"), str)
                or not manifest["sha256"] or proof.get("sha256") != manifest["sha256"]):
            raise ValueError("Driver.exe fingerprint differs from pc-1.04")
        probe = digest((root / REMOTE).read_text(encoding="utf-8"))
        if proof.get("probe") != probe and (probe, snapshot) != REVALIDATED_SNAPSHOT:
            raise ValueError("Probe changed. Re-run --refresh-sizes on dsf-build")
        if index is not None and proof.get("index") != digest(json.dumps(index, sort_keys=True)):
            stale_index = True
            issue("aot", str(index_path), 1, "AOT size map changed. Refresh boundary evidence")
    rows = []
    if entries is None:
        entries = sorted(overrides.keys() | (index or {}).keys())
    invalid = boundary_errors(measured, {va: a["size"] for va, a in overrides.items()})
    problems = problems or {}
    for va, a in sorted(overrides.items()):
        row = measured.get(va, {})
        problem = (problems.get(va) or invalid.get(va)
                   or _span_error(va, a["size"], entries, index))
        if not problem and index is not None and row["aot"] != index.get(va):
            problem = "AOT evidence drift"
        if problem:
            issue("boundary", a["file"], a["line"], f"{va} {problem}")
        evidence = row if isinstance(row, dict) else {}
        rows.append({**evidence, **a, "verified": not problem and not stale_index})
    stale = measured.keys() - overrides.keys()
    for va in sorted(stale):
        issue("boundary", PROOF.as_posix(), 1, f"Stale boundary {va}")
    if refresh and not stale and not stale_index and all(r["verified"] for r in rows):
        path.write_text(json.dumps(proof, indent=2) + "\n", encoding="utf-8", newline="\n")
    return rows, mode


def table_rows(text, section):
    active = False
    for line, row in enumerate(text.splitlines(), 1):
        if row.startswith("## "):
            active = row == "## " + section
        elif active and row.strip().startswith("|"):
            cells = [x.strip().strip("`") for x in row.strip().strip("|").split("|")]
            if (cells in (["Translation unit", "Markers", "SIZE by VA", "Site digest"],
                          ["VA", "Function", "File", "Workaround / Reason"],
                          ["File", "Lines", "Decision", "Review digest", "Reason"])
                    or all(re.fullmatch(r":?-{3,}:?", c) for c in cells)):
                continue
            yield line, cells


def markers(counts):
    return " ".join(f"{k}={v}" for k, v in sorted(counts.items()) if k != "size") or "-"


def registry_row(unit):
    sizes = " ".join(f"{va}=0x{size:X}" for va, size in unit["sizes"].items()) or "-"
    return [unit["file"], markers(unit["counts"]), sizes, unit["signature"]]


def site_id(sites):
    # Stable across line shifts and whitespace-only edits. Include enclosing
    # annotation so moving a workaround between functions also causes drift.
    return digest("\n".join(
        f"{s['file']} {s.get('va', '')} {s['kind']} {' '.join(s['text'].split())}"
        for s in sites))[:12]


def pointer_review_id(sites, verdict, reason):
    """Bind the decision to the complete physical source and ordered locations."""
    records = [(s["file"], s["source_digest"], s["line"], s["column"], s.get("va"), s["kind"])
               for s in sites]
    return digest(json.dumps([records, verdict, reason], separators=(",", ":")))[:16]


def check_reviews(log, pointers, issue):
    by_location = defaultdict(list)
    for site in pointers:
        for field in ("verdict", "reason", "review_line"):
            site.pop(field, None)
        by_location[site["file"], site["line"]].append(site)
    rows, claims = [], Counter()
    for line, cells in table_rows(log, "Pointer review"):
        numbers = cells[1].split() if len(cells) >= 2 else []
        keys = [(cells[0], int(n)) for n in numbers if re.fullmatch(r"[1-9][0-9]{0,8}", n)]
        claims.update(keys)
        if (len(cells) != 5 or cells[2] not in ("debt", "layout") or not cells[4]
                or not keys or len(keys) != len(numbers)):
            issue("review", LOG, line, "Malformed pointer review")
            continue
        rows.append((line, cells, keys))

    # Check all claims before assigning any credit. A partially overlapping
    # row also invalidates the decision covering the rest of its group.
    for line, (path, _, verdict, signature, note), keys in rows:
        found = [s for k in keys for s in by_location.get(k, [])]
        if any(claims[k] != 1 for k in keys):
            issue("review", LOG, line, f"Duplicate pointer review for {path}")
        elif (any(k not in by_location for k in keys) or any(s["kind"] == "address" for s in found)
              or pointer_review_id(found, verdict, note) != signature):
            issue("review", LOG, line, f"Stale or ineligible pointer review for {path}")
        else:
            for site in found:
                site.update(verdict=verdict, reason=note, review_line=line)
    for site in pointers:
        if "verdict" not in site:
            issue(site["kind"], site["file"], site["line"], "Unreviewed pointer access")


def check_log(log, units, pointers, annotations, issue):
    current = {u["file"]: u for u in units if u["sites"]}
    for unit in current.values():
        unit["documented"] = False
    registry_rows = list(table_rows(log, "Steering registry"))
    counts = Counter(cells[0] for _, cells in registry_rows)
    for line, cells in registry_rows:
        path = cells[0]
        if counts[path] != 1 or path not in current or cells != registry_row(current[path]):
            issue("registry", LOG, line, f"Duplicate, stale or inaccurate row for {path}")
        else:
            current[path]["documented"] = True
    for path in sorted(current.keys() - counts.keys()):
        issue("undocumented", path, 1, "Missing steering registry row")

    check_reviews(log, pointers, issue)
    by_name = defaultdict(set)
    explained = set()
    for u in units:
        by_name[Path(u["file"]).name].add(u["file"])
    va_token = r"0[xX][0-9a-fA-F]{8}"
    for line, cells in table_rows(log, "Matching notes"):
        if (len(cells) != 4 or not all(cells)
                or not re.fullmatch(va_token + r"(?:(?:\s*(?:,|\.\.)\s*|\s+)" + va_token + r")*",
                                    cells[0].replace("`", ""))):
            issue("history", LOG, line, "Malformed matching note")
            continue
        names = [name.strip() for name in cells[2].replace("`", "").split(",")]
        files, errors = set(), []
        for name in names:
            if not re.fullmatch(r"[\w./-]+\.cpp", name):
                errors.append(f"Invalid TU in matching note {name}")
                continue
            paths = by_name.get(Path(name).name, set())
            if "/" in name:
                paths = paths & {name}
            if len(paths) != 1:
                errors.append(f"Stale or ambiguous path {name}")
            else:
                files.update(paths)
        present = {kind for u in units if u["file"] in files for kind in u["counts"]}
        for spelling, kind in NOTE_MARKERS.items():
            if spelling in cells[1] + cells[3] and kind not in present:
                errors.append(f"Note names {spelling} but marker is absent in {names}")
        owners = set()
        for field in (0, 3):
            for token in re.findall(va_token + r"\b", cells[field]):
                va = address(int(token, 16))
                if field == 3 and not 0x400000 <= int(va, 16) < 0x1000000:
                    continue  # e.g. a division multiplier
                owner = annotations.get(va, {}).get("file")
                if owner not in files:
                    errors.append(f"{va} is not annotated in {names}")
                else:
                    owners.add(owner)
        for path in sorted(files - owners):
            errors.append(f"No affected VA in {path}")
        sizes = {a["size"] for a in annotations.values() if a["file"] in files and a["size"]}
        for size in re.findall(r"\bSIZE\s+(0x[0-9a-fA-F]+)", cells[1] + cells[3]):
            if int(size, 16) not in sizes:
                errors.append(f"Unknown SIZE {size} in {names}")
        for size, va in re.findall(r"\bSIZE\s+(0x[0-9a-fA-F]+)`?\s+(?:on |\()?`?(0x[0-9a-fA-F]{8})",
                                   cells[1] + " " + cells[3]):
            if annotations.get(address(int(va, 16)), {}).get("size") != int(size, 16):
                errors.append(f"SIZE {size} does not apply to {va}")
        for error in errors:
            issue("history", LOG, line, error)
        if not errors:
            explained.update(owners)
    for u in units:
        if u["documented"] and u["file"] not in explained:
            issue("undocumented", u["file"], 1, "Registry present but matching note missing")
            u["documented"] = False


VERDICT_BASELINE = Path("research/pointer-verdicts.json")
VERDICT_DIGEST = "a3b306d8dc8d1975edd4708c1f021dc6d4c140595052092600c02c44bd170a40"


def check_verdicts(root, pointers, issue):
    """A new REMATCH digest attests to review, not to independent evidence.

    No independent transition is approved for this capture. Match operations
    across line shifts and row regrouping. Do not infer removal from absence.
    """
    data = (root / VERDICT_BASELINE).read_text(encoding="utf-8")
    if digest(data) != VERDICT_DIGEST:
        raise ValueError("Pointer verdict baseline differs from the reviewed capture")
    baseline = json.loads(data, object_pairs_hook=_unique_fields)["operations"]

    def key(site):
        return site["file"], site.get("va"), site["kind"], " ".join(site["text"].split())

    current = defaultdict(list)
    for site in pointers:
        current[key(site)].append(site)
    for old in baseline:
        matches = current.pop(key(old), [])
        if not matches:
            issue("provenance", old["file"], old["line"], "Prior operation missing. Review its disposition")
            continue
        for site in matches:
            if len(matches) == 1 and site.get("verdict") in (None, old["verdict"]):
                continue
            issue("provenance", site["file"], site["line"],
                  f"Ambiguous or changed {old['verdict']} decision requires independent evidence. "
                  + old.get("missing", old["review"]))
            for field in ("verdict", "reason", "review_line"):
                site.pop(field, None)
    # Newly introduced operations still go through check_reviews. They cannot
    # cancel the absence of a prior operation with a different identity.


def _matches_int(value, expected):
    # Python equality alone accepts JSON false as 0 and 1.0 as 1.
    return type(value) is int and value == expected


def audit(root=ROOT, index=INDEX, refresh=False):
    issues, pointers, steering, units = [], [], [], []
    files, guards, annotations = {}, {}, {}

    def issue(kind, path, line, message):
        issues.append(dict(kind=kind, file=path, line=line, message=message))

    for path in sorted((root / "decomp").rglob("*")):
        if not path.is_file():
            continue
        name = path.relative_to(root).as_posix()
        entry = files[name] = scan(name, path.read_text(encoding="utf-8", errors="replace"))
        guard = entry["guard"]
        if guard and guard in guards:
            entry["events"].append(dict(file=name, line=1, kind="shared_guard", group="format",
                                        message=f"Guard {guard} also used by {guards[guard]}"))
        if guard:
            guards[guard] = name
        for a in entry["annotations"]:
            va = a["va"]
            if va in annotations:
                first = annotations[va]
                issue("duplicate", name, a["line"], f"{va} already in {first['file']}:{first['line']}")
                continue
            annotations[va] = a
        for site in entry["events"]:
            if site["group"] == "error":
                issue(site["kind"], name, site["line"], site["message"])
            else:
                if site["group"] == "steering" and name.endswith(".cpp"):
                    preceding = [a for a in entry["annotations"] if a["line"] <= site["line"]]
                    if preceding:
                        site["va"] = preceding[-1]["va"]
                if site["group"] == "pointer":
                    pointers.append(site)
                elif site["group"] == "steering":
                    steering.append(site)

    edges = defaultdict(set)
    destructors = {}
    hygiene = []
    for name, entry in files.items():
        for line, va in entry["todos"]:
            if va in annotations:
                owner = annotations[va]["file"]
                hygiene.append(dict(file=name, line=line, kind="stale_todo",
                                    message=f"{va} already annotated in {owner}"))
        for line, cls in entry["dtors"]:
            if cls in destructors:
                hygiene.append(dict(file=name, line=line, kind="repeated_destructor",
                                    message=f"~{cls} also defined at {destructors[cls]}"))
            destructors[cls] = f"{name}:{line}"
        for line, inc in entry["includes"]:
            for candidate in (Path(name).parent / inc, Path("decomp/include") / inc, Path("types/include") / inc):
                path = (root / candidate).resolve()
                if path.is_file() and path.is_relative_to(root):
                    edges[name].add(path.relative_to(root).as_posix())
                    break
            else:
                issue("include", name, line, f"Unresolved header {inc}")
    covered = set()
    for name, entry in files.items():
        if not name.endswith((".cpp", ".cc", ".cxx")):
            continue
        closure, todo = set(), [name]
        while todo:
            path = todo.pop()
            if path in files and path not in closure:
                closure.add(path)
                todo.extend(edges[path])
        covered.update(closure)
        events = [e for f in sorted(closure) for e in files[f]["events"]]
        sites = [e for e in events if e["group"] == "steering"]
        functions = entry["annotations"]
        counts = Counter(e["kind"] for e in sites)
        units.append(dict(file=name, headers=sorted(closure - {name}), functions=len(functions),
                          per_100=round(100 * len(sites) / max(1, len(functions)), 1),
                          counts=counts, sites=len(sites), signature=site_id(sites),
                          sizes={a["va"]: a["size"] for a in functions if a["size"] is not None},
                          documented=None if not sites else False,
                          pointers=sum(e["group"] == "pointer" for e in events)))
    for name in sorted(files.keys() - covered):
        # Shared layout headers are opt-in. Once included, their markers
        # contribute to the consuming TU's registry entry as usual.
        if re.fullmatch(r"decomp/include/common/[^/]+\.h", name):
            continue
        if any(e["group"] == "steering" for e in files[name]["events"]):
            issue("orphan", name, 1, "Steering in an unreferenced file")

    progress = read_json(root / "progress/matches.json")
    tracked = _function_map(progress, "progress")
    sizes = aot_sizes(index) if index.is_file() else None
    overrides, boundary_problems = _size_markers(files)
    entries = sorted(annotations.keys() | tracked.keys() | (sizes or {}).keys())
    exact_sizes = []
    for va, a in annotations.items():
        row = tracked.get(va)
        if (not isinstance(row, dict) or row.get("file") != a["file"] or row.get("va") != va
                or row.get("exact") is not True
                or type(row.get("orig_size")) is not int or row["orig_size"] <= 0
                or not _matches_int(row.get("byte_diffs"), 0)
                or not _matches_int(row.get("compiled_size"), row["orig_size"])
                or (a["size"] is not None and row["orig_size"] != a["size"])):
            issue("progress", a["file"], a["line"], f"{va} missing or inconsistent match record")
            boundary_problems.setdefault(va, "Missing or inconsistent match record")
            continue
        exact_sizes.append(row["orig_size"])
        if va not in overrides:
            problem = _span_error(va, row["orig_size"], entries, sizes)
            if problem:
                issue("boundary", a["file"], a["line"], f"{va} {problem}")
        if a["size"] is None and sizes is not None and va in sizes and row["orig_size"] != sizes[va]:
            issue("aot", a["file"], a["line"],
                  f"{va} recorded {row['orig_size']} bytes vs AOT {sizes[va]} without a SIZE override")
    for va in sorted(tracked.keys() - annotations.keys()):
        issue("progress", "progress/matches.json", 1, f"{va} has no annotation")
    if any(key in progress and not _matches_int(progress[key], len(tracked))
           for key in ("tracked_funcs", "exact_match_funcs")):
        issue("progress", "progress/matches.json", 1, "Inconsistent function totals")
    # Avoid reporting a stale total from a partial set of valid records.
    if len(exact_sizes) == len(tracked) and "exact_match_bytes" in progress:
        expected = sum(exact_sizes)
        if not _matches_int(progress["exact_match_bytes"], expected):
            issue("progress", "progress/matches.json", 1, f"Expected exact_match_bytes = {expected}")
    boundaries, mode = check_sizes(root, overrides, index, sizes, refresh, issue,
                                   entries=entries, problems=boundary_problems)
    log = (root / LOG).read_text(encoding="utf-8") if (root / LOG).is_file() else ""
    check_log(log, units, pointers, annotations, issue)
    if root.resolve() == ROOT or (root / VERDICT_BASELINE).is_file():
        check_verdicts(root, pointers, issue)
    hygiene.extend(s for f in files.values() for s in f["events"] if s["group"] == "format")
    totals = dict(files=len(files), tus=len(units), lines=sum(f["lines"] for f in files.values()),
                  annotations=len(annotations), tracked=len(tracked), overrides=len(overrides),
                  verified=sum(r["verified"] for r in boundaries), pointers=len(pointers),
                  debt=sum(s.get("verdict") == "debt" for s in pointers),
                  layout=sum(s.get("verdict") == "layout" for s in pointers),
                  reviewed_rows=len({s["review_line"] for s in pointers if "review_line" in s}),
                  unreviewed=sum("verdict" not in s for s in pointers),
                  addresses=sum(s["kind"] == "address" for s in pointers),
                  steering=len(steering), tu_markers=sum(u["sites"] for u in units),
                  required=sum(bool(u["sites"]) for u in units),
                  documented=sum(bool(u["documented"]) for u in units),
                  hygiene=len(hygiene), errors=len(issues))
    counts = Counter(dict.fromkeys(STEERING, 0))
    counts.update(s["kind"] for s in steering)
    return dict(totals=totals, counts=counts, evidence=mode, boundary_totals=boundary_totals(boundaries),
                issues=issues, units=units, boundaries=boundaries, pointers=pointers,
                hygiene=hygiene, steering=steering)


def registry(report):
    yield "## Steering registry"
    yield ""
    yield "| Translation unit | Markers | SIZE by VA | Site digest |"
    yield "|---|---|---|---|"
    for u in report["units"]:
        if u["sites"]:
            yield "| " + " | ".join(f"`{cell}`" for cell in registry_row(u)) + " |"


def summary(report):
    s = report["totals"]
    yield (f"{s['tus']} TUs, {s['files']} files, {s['lines']:,} lines, "
           f"{s['annotations']:,} annotations, {s['tracked']:,} progress records.")
    yield (f"{s['verified']}/{s['overrides']} SIZE boundaries verified ({report['evidence']}). "
           f"{s['documented']}/{s['required']} marked TUs documented, {s['steering']:,} physical markers "
           f"({s['tu_markers']:,} counted across TUs).")
    yield (f"{s['pointers']} pointer candidates, {s['reviewed_rows']} review rows, "
           f"{s['layout']} layout, {s['debt']} debt, {s['unreviewed']} unreviewed, "
           f"{s['addresses']} hardcoded addresses, {s['hygiene']} hygiene warnings, {s['errors']} errors.")


def diagnostics(report):
    for item in report["issues"] + report["hygiene"]:
        yield f"{item['file']}:{item['line']} [{item['kind']}] {item['message'] or item['text']}"


def markdown(report):
    yield "## Audit results"
    yield ""
    yield from summary(report)
    yield ""
    if report["issues"] or report["hygiene"]:
        for diagnostic in diagnostics(report):
            yield f"- {diagnostic}"
        yield ""
    yield "### Physical occurrences"
    yield ""
    yield "| Marker | Count |"
    yield "|---|---:|"
    for key, count in sorted(report["counts"].items()):
        yield f"| {key} | {count} |"
    yield ""
    yield "### Translation units"
    yield ""
    yield ("Counts include reachable project headers once per TU. Shared headers appear in multiple rows. "
           "Density counts all markers including SIZE per 100 annotated functions. "
           "Pointer counts include reviewed layout operations. A dash means no registry row is required.")
    yield ""
    yield "| TU under `decomp/src` | Functions | Pointers | SIZE | Markers | Per 100 | REMATCH |"
    yield "|---|---:|---:|---:|---:|---:|---|"
    for u in report["units"]:
        state = {None: "-", True: "yes", False: "missing"}[u["documented"]]
        yield (f"| `{u['file'].removeprefix('decomp/src/')}` | {u['functions']} | {u['pointers']} | "
               f"{len(u['sizes'])} | {u['sites']} | {u['per_100']:.1f} | {state} |")
    yield ""
    yield "### Pointer review"
    yield ""
    yield "| File and line | Classification | Reason |"
    yield "|---|---|---|"
    for s in report["pointers"]:
        yield (f"| `{s['file']}:{s['line']}` | {s.get('verdict', 'unreviewed')} | "
               f"{s.get('reason', s['kind'])} |")
    yield ""
    yield "### Boundary evidence"
    yield ""
    b = report["boundary_totals"]
    yield (f"Verified spans across {b['files']} files total {b['span_bytes']:,} bytes. "
           f"They contain {b['reachable_bytes']:,} reachable bytes, {b['gap_bytes']:,} gap bytes, "
           f"{b['alignment_bytes']:,} switch alignment bytes and {b['table_bytes']:,} switch data bytes. "
           f"Trailing padding ({b['pad_bytes']:,}) and external target bytes ({b['target_bytes']:,}) "
           f"are excluded. The {b['indexed']} indexed entries contribute {b['indexed_bytes']:,} AOT bytes. "
           f"Unindexed spans contribute {b['unindexed_bytes']:,} bytes.")
    yield ""
    yield ("All lengths are bytes. Code runs through the last reachable instruction, including internal gaps. "
           "Switch data excludes the gap to its four-byte alignment. Pad counts trailing `CC` bytes "
           "up to the next 16-byte boundary. A dash in AOT means the VA is absent.")
    yield ""
    yield "| VA | AOT | SIZE | Code | Gap | Switch data | Pad | Result |"
    yield "|---|---:|---:|---:|---:|---:|---:|---|"
    for r in report["boundaries"]:
        result = "pass" if r["verified"] else "FAIL"
        if "tail" in r:
            result += f" (tail `{r['tail']}`)"
        yield (f"| `{r['va']}` | {r.get('aot') or '-'} | {r['size']} | {r.get('code', '-')} | "
               f"{r.get('gap', 0)} | {r.get('table', 0)} | {r.get('pad', '-')} | {result} |")


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--check", action="store_true", help="Return 1 on errors or unreviewed findings")
    ap.add_argument("--strict", action="store_true", help="Also fail on reviewed debt and hygiene warnings")
    ap.add_argument("--index", type=Path, default=INDEX, help="AOT index.json (snapshot if default absent)")
    ap.add_argument("--refresh-sizes", action="store_true", help="Probe Driver.exe on dsf-build and update evidence")
    out = ap.add_mutually_exclusive_group()
    out.add_argument("--json", action="store_true", help="All sites, locations and results")
    out.add_argument("--markdown", action="store_true", help="Scorecard and boundary tables")
    out.add_argument("--registry", action="store_true", help="Proposed REMATCH registry for review")
    args = ap.parse_args(argv)
    try:
        if args.index != INDEX and not args.index.is_file():
            raise ValueError(f"Missing index {args.index}")
        report = audit(index=args.index, refresh=args.refresh_sizes)
    except (OSError, KeyError, TypeError, ValueError, subprocess.TimeoutExpired) as exc:
        ap.error(str(exc))
    if args.json:
        print(json.dumps(report, indent=2))
    elif args.markdown:
        print("\n".join(markdown(report)))
    elif args.registry:
        print("\n".join(registry(report)))
    else:
        print("\n".join(summary(report)))
        print("\n".join(diagnostics(report)))
    totals = report["totals"]
    return int(bool(((args.check or args.strict or args.refresh_sizes) and totals["errors"])
                    or (args.strict and (totals["debt"] or totals["hygiene"]))))


if __name__ == "__main__":
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8")
    raise SystemExit(main())
