"""Recompute an ABI report's input digest without importing libclang."""
from collections import defaultdict
from functools import cache
import hashlib
import os
from pathlib import Path
import re
import stat


SOURCES = (("decomp/src", ".cpp", "translation_units"),
           ("decomp/include", ".h", "headers"),
           ("types/include", ".h", "portable_headers"))
INCLUDE_DIRS = ("decomp/include", "types/include", ".")
PRELUDE = Path(__file__).with_name("type_registry_prelude.h")
SYSTEM = """algorithm bitset float.h fstream functional intrin.h iterator malloc.h math.h
memory new stdarg.h stddef.h stdint.h stdio.h stdlib.h string.h string utility
vector wchar.h windows.h""".split()
_IGNORED = {".git", "build", "work", "out", "orig", "__pycache__"}
_HEADERS = (".h", ".hpp", ".inc", ".inl")


def _check_path(root, path):
    if (not path.is_relative_to(root)
            or any(part.lower() in _IGNORED for part in path.relative_to(root).parts[:-1])):
        raise ValueError(f"Unsupported ABI input path: {path}")
    resolved = path.resolve()
    if resolved != path:
        raise ValueError(f"Linked ABI input path: {path}")
    return resolved


def citation_path(root: Path, name: str) -> Path:
    """Resolve only canonical report paths that the ABI scan can cite."""
    root = Path(root).resolve()
    if (not isinstance(name, str) or any(c in name for c in "\\:\0")
            or name != Path(name).as_posix() or ".." in Path(name).parts
            or not any(name.startswith(folder + "/") and name.lower().endswith(suffix)
                       for folder, suffix, _ in SOURCES)):
        raise ValueError(f"Invalid ABI citation path: {name!r}")
    path = root / name
    if _check_path(root, path).relative_to(root).as_posix() != name or not path.is_file():
        raise ValueError(f"Invalid ABI citation file: {name}")
    return path


def source_files(root, folder, suffixes):
    """Walk only ABI source trees. Match '*.h' even for a file named '.h'."""
    def visit(directory):
        _check_path(root, directory)
        for path in directory.iterdir():
            if path.name.lower() in _IGNORED:
                continue
            mode = path.stat().st_mode
            if stat.S_ISDIR(mode):
                yield from visit(path)
            elif stat.S_ISREG(mode) and path.name.lower().endswith(suffixes):
                _check_path(root, path)
                yield path

    directory = root / folder
    try:
        directory.stat()
    except FileNotFoundError:
        return  # Standalone fixtures may omit an entire source tree.
    yield from visit(directory)


# A block comment is one space, even across physical lines. Keep quoted
# filenames intact and splice before looking for preprocessor directives.
_TOKENS = re.compile(r"""//[^\n]*|/\*.*?(?:\*/|\Z)|"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'""", re.S)
_INCLUDE = re.compile(r'(?m)^[ \t\f\v]*(?:#|%:|\?\?=)[ \t\f\v]*(?:include|import|include_next)\b'
                      r'|\b__has_include(?:_next)?[ \t]*\(')
_HEADER = re.compile(r'[ \t\f\v]*(?:"([^"\n]+)"|<([^>\n]+)>)')


def _references(data, name):
    source = data.decode("utf-8-sig")
    source = re.sub(r"\r\n|\n\r|\r", "\n", source)
    source = re.sub(r"(?:\\|\?\?/)[ \t\f\v]*\n", "", source)
    source = _TOKENS.sub(lambda m: " " if m[0].startswith("/") else m[0], source)
    for directive in _INCLUDE.finditer(source):
        header = _HEADER.match(source, directive.end())
        if not header:
            raise ValueError(f"Cannot fingerprint nonliteral ABI include in {name}")
        yield (header[1] or header[2]).replace("\\", "/"), bool(header[1]), "_next" in directive[0]


def _dependencies(root, sources, stubs, bind):
    # This cache lives for one fingerprint only. A newly created file can
    # shadow an unchanged dependency on the very next pass.
    @cache
    def lookup(directory, target):
        if target.startswith("/") or ":" in target:
            raise ValueError(f"Nonportable ABI include: {target}")
        candidate = Path(os.path.normpath(directory / target))
        if candidate in stubs:
            return candidate
        candidate = _check_path(root, candidate)
        try:
            mode = candidate.stat().st_mode
        except (FileNotFoundError, NotADirectoryError):
            return None
        return candidate if stat.S_ISREG(mode) else None

    def resolve(path, parents, references):
        for target, quoted, include_next in references:
            if quoted:
                if local := lookup(path.parent, target):
                    yield local
                    if not include_next:
                        continue
                # MS compatibility also searches directories of earlier
                # includers. Cover every context of a shared header.
                for parent in parents - {path.parent}:
                    if candidate := lookup(parent, target):
                        yield candidate
            for folder in INCLUDE_DIRS:
                if candidate := lookup(root / folder, target):
                    yield candidate
                    if not include_next:
                        break

    # Propagate directory sets instead of enumerating every include stack.
    # A cycle stops once it brings no new lookup directories.
    pending = {path: {path.parent} for path in sources}
    searched = defaultdict(set)
    references = {}
    while pending:
        batch, pending = pending, defaultdict(set)
        for path, parents in batch.items():
            if parents <= searched[path]:
                continue
            searched[path].update(parents)
            if path not in references:
                name = path.relative_to(root).as_posix()
                references[path] = list(_references(bind(name, path), name))
            for child in resolve(path, searched[path], references[path]):
                if child not in stubs:
                    pending[child].add(child.parent)
                    pending[child].update(searched[path])
    return set(references)


def input_digest(root: Path, *, observed_includes=()) -> str:
    """Hash the project inventory and its include closure, without a saved manifest."""
    root = Path(root).resolve()
    stubs = {root / name for name in SYSTEM}
    sources, headers = set(), set()
    for folder, suffix, _ in SOURCES:
        for path in source_files(root, folder, _HEADERS + (suffix,)):
            if path.name.lower().endswith(suffix):
                sources.add(path)
            else:
                headers.add(path)

    hashes = {}

    def bind(name, path):
        # Clang can consume LF-CR as one newline after a backslash. Only
        # collapse ordinary CRLF checkouts, never a remaining bare CR.
        data = path.read_bytes()
        hashes[name] = hashlib.sha256(data.replace(b"\r\n", b"\n")).digest()
        return data

    seen = _dependencies(root, sources, stubs, bind)
    # Retain the original inventory of uncited headers as well.
    for path in headers - seen:
        bind(path.relative_to(root).as_posix(), path)

    # Clang uses this tool's prelude even for a separate --root.
    bind("./tools/type_registry_prelude.h", PRELUDE)
    for name in ("symbols/fields.jsonl", "symbols/functions.jsonl", "progress/matches.json"):
        path = root / name
        _check_path(root, path)
        try:
            bind(name, path)
        except FileNotFoundError:
            if name != "progress/matches.json":
                raise

    # Guard the Python-only reader against unmodelled Clang lookup rules.
    known = seen | stubs | {PRELUDE}
    for included in observed_includes:
        if Path(os.path.normpath(included)) not in known:
            raise ValueError(f"Untracked ABI include: {included}")

    digest = hashlib.sha256(b"ABI inputs v2\0")
    for name, content in sorted(hashes.items()):
        digest.update(name.encode("utf-8") + b"\0" + content)
    return digest.hexdigest()
