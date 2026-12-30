"""Read-only PC 1.04 audit. Requires the libclang and pefile Python packages.

Use libclang for diagnostics and x86 layout, never for code generation. The
binary checks operate on raw PE bytes, without loading or disassembling code.
"""
from __future__ import annotations

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from dataclasses import asdict, dataclass
import hashlib
import json
import os
from pathlib import Path
import re
import sys

from clang import cindex as cx
import pefile

if __package__:
    from . import audit_decomp_quality as quality
else:
    import audit_decomp_quality as quality

ROOT = Path(__file__).resolve().parents[1]
EXE = ROOT / "orig" / "Driver.exe"
AOT = ROOT / "work" / "aot" / "index.json"
LEVELS = ("CRITICAL", "HIGH", "MEDIUM", "LOW")
MARKER = re.compile(r"^\s*//\s*FUNCTION:\s*DRIVER\s+(0x[\da-f]+)\b"
                    r"(?:\s+SIZE\s+(0x[\da-f]+|\d+)\b)?", re.I)
K, T = cx.CursorKind, cx.TypeKind


def address(value):
    return f"0x{value:08X}" if value is not None else None


@dataclass(frozen=True)
class Marker:
    file: str
    line: int
    va: int
    size: int | None = None


@dataclass(frozen=True)
class Finding:
    severity: str
    rule: str
    file: str
    line: int
    va: str | None
    evidence: str


def markers(file, source):
    result = []
    for line, text in enumerate(source.splitlines(), 1):
        m = MARKER.match(text)
        if m:
            result.append(Marker(file, line, int(m[1], 16), int(m[2], 0) if m[2] else None))
    return result


class Image:
    """Accept only the manifest-pinned executable and file-backed .text ranges."""

    def __init__(self, path, expected):
        data = path.read_bytes()
        self.sha256 = hashlib.sha256(data).hexdigest()
        if self.sha256.lower() != expected.lower():
            raise ValueError(f"unexpected Driver.exe SHA-256 {self.sha256}")
        pe = pefile.PE(data=data, fast_load=True)
        section = next(s for s in pe.sections if s.Name.rstrip(b"\0") == b".text")
        self.base = pe.OPTIONAL_HEADER.ImageBase + section.VirtualAddress
        self.code = section.get_data()[:section.Misc_VirtualSize]

    def read(self, va, size):
        off = va - self.base
        if off < 0 or size < 0 or off + size > len(self.code):
            raise ValueError(f"outside file-backed .text at {address(va)} + {size}")
        return self.code[off:off + size]


def jump_table(va, body, aot_size):
    # Require an indexed absolute reference AND consecutive in-function targets.
    for ref in re.finditer(rb"\xff\x24[\x85\x8d\x95\x9d\xa5\xad\xb5\xbd](....)", body, re.S):
        start = int.from_bytes(ref[1], "little") - va
        if not ref.end() <= start <= len(body) - 8:
            continue
        end = start
        while end + 4 <= len(body):
            target = int.from_bytes(body[end:end + 4], "little")
            if not va <= target < va + start:
                break
            end += 4
        if end - start < 8:
            continue
        # A compact byte map can precede the target lookup. Do not count an
        # arbitrary low-valued suffix without a matching absolute reference.
        count = (end - start) // 4
        index = body[end:]
        has_map = ((va + end).to_bytes(4, "little") in body[:ref.start()]
                   and max(index, default=0) < count)
        padding = 0
        if aot_size and 0 <= start - aot_size <= 3:
            gap = body[aot_size:start]
            if not gap.strip(b"\x90\xcc") or gap in (b"\x8b\xff", b"\x8d\x49\x00"):
                padding = start - aot_size
        return dict(offset=start, targets=count, alignment=padding,
                    map_bytes=len(index) if has_map else 0,
                    unknown=len(index) if not has_map else 0)
    return None


def check_bytes(mark, size, aot_size, next_va, read, emit):
    """Check even when SIZE is larger than AOT. Keep evidence for every override."""
    va = mark.va
    if size is None or size <= 0:
        emit("CRITICAL", "invalid-size", f"unusable size {size}")
        return None
    end = va + size
    delta = next_va - va if next_va else None
    try:
        body = read(va, size)
        gap = read(end, max(0, delta - size) if delta is not None else 8)
        if len(body) != size or len(gap) != (max(0, delta - size) if next_va else 8):
            raise ValueError("short PE read")
    except ValueError as exc:
        emit("CRITICAL", "unreadable", str(exc))
        return None
    table = jump_table(va, body, aot_size)
    pad = len(gap) - len(gap.lstrip(b"\xcc\x90"))
    shorter = aot_size is not None and size < aot_size
    evidence = (f"SIZE {size}, AOT {aot_size}, next +{delta}, "
                f"{body[-6:].hex(' ')} / {gap[:6].hex(' ')}")
    if size <= 3:
        emit("LOW", "tiny", body.hex(" "))
    if table:
        emit("LOW", "jump-table", f"+{table['offset']:#x}, {table['targets']} targets, "
             f"{table['map_bytes']} index bytes, {table['alignment']} alignment bytes")
        if table["unknown"]:
            emit("MEDIUM", "table-tail", evidence)
    if delta is not None and size > delta:
        emit("CRITICAL", "overlap", evidence)
    elif shorter and not pad:
        emit("CRITICAL", "size-shrink", evidence)
    elif mark.size is not None:
        terminal = (body.endswith(b"\xc3") or body[-3:-2] == b"\xc2"
                    or body[-5:-4] == b"\xe9" or (table and not table["unknown"]))
        if shorter:
            if terminal:
                emit("LOW", "padded-shrink", evidence)
            else:
                emit("HIGH", "unproven-shrink", evidence)
        # AOT is sparse. A terminal signature or complete table at an aligned
        # boundary with no pad is weaker evidence than an indexed successor.
        if gap and not pad:
            emit("MEDIUM" if terminal and end % 16 == 0 else "HIGH", "no-pad", evidence)
        if not next_va:
            emit("MEDIUM", "missing-next", evidence)
    if mark.size is not None:
        return dict(file=mark.file, line=mark.line, va=address(va), size=size, aot=aot_size,
                    next=address(next_va), delta=delta, end=address(end), padding=pad,
                    tail=body[-6:].hex(" "), after=gap[:6].hex(" "), table=table)
    return None


@dataclass(frozen=True)
class Definition:
    line: int
    end: int
    name: str
    symbol: str


def check_symbol(mark, definition, record, emit):
    """Compare against the saved /FAsc selection, independently of marker distance."""
    if not record or not record.get("symbol"):
        emit("HIGH", "missing-coff", "no recorded symbol")
        return "missing"
    if record["file"].replace("\\", "/") != mark.file:
        emit("HIGH", "wrong-file", record["file"])
    if definition is None:
        emit("HIGH", "orphan-marker", "no following definition before next marker")
        return "missing"
    actual, expected = record["symbol"], definition.symbol
    if expected == actual:
        return "full"
    # Clang spells the complete destructor ??_D whereas VC9 records ??1.
    # Template specializations can also differ in their calling convention.
    def identity(s):
        s = s.replace("??_D", "??1", 1)
        return s.split("@@", 1)[0] if s.startswith("?") else s.lstrip("_").split("@")[0]

    detail = f"line {definition.line} {definition.name}: {actual} vs {expected}"
    if not expected or identity(actual) != identity(expected):
        emit("CRITICAL", "coff-drift", detail)
        return "different"
    if not (expected.startswith("??_D") and actual.startswith("??1")):
        emit("MEDIUM", "coff-signature", detail)
    return "qualified"


# Clang handles control flow (including one-armed branches), promoted integer
# widths, unevaluated expressions and array extents. A diagnosed UB path is
# distinct from a range or aliasing precondition that still needs review.
DIAGNOSTICS = {
    "-Wuninitialized": "uninitialized",
    "-Wsometimes-uninitialized": "uninitialized",
    "-Wconditional-uninitialized": "uninitialized",
    "-Wreturn-type": "missing-return",
    "-Warray-bounds": "bounds",
    "-Warray-bounds-pointer-arithmetic": "bounds",
    "-Winteger-overflow": "signed-overflow",
    "-Wshift-count-negative": "shift",
    "-Wshift-count-overflow": "shift",
    "-Wshift-negative-value": "shift",
    "-Wshift-overflow": "shift",
    "-Wnull-dereference": "null-deref",
    "-Wcast-align": "alignment",
    "-Waddress-of-packed-member": "alignment",
    "-Waddress-of-temporary": "temporary-address",
    "-Wtautological-undefined-compare": "null-contract",
    "-Wtautological-pointer-compare": "null-contract",
}
FLAGS = ["-x", "c++", "-std=c++14", "--target=i686-pc-windows-msvc",
         "-fms-compatibility-version=15.00", "-fno-delayed-template-parsing", "-ferror-limit=0",
         "-Wno-error=address-of-temporary", "-Wno-vla-extension-static-assert",
         "-Wno-gnu-folding-constant", *DIAGNOSTICS]
RECORDS = {K.STRUCT_DECL, K.CLASS_DECL, K.CLASS_TEMPLATE, K.UNION_DECL}
FUNCTIONS = {K.FUNCTION_DECL, K.CXX_METHOD, K.CONSTRUCTOR, K.DESTRUCTOR, K.FUNCTION_TEMPLATE}

# Virtual headers only. VC9's checked iterators, private STL members and object
# sizes differ from the host SDK. Keep the bodies under audit, including calls
# through the derived adapters in ProfileExt.h. No code is generated from these.
PARSER_HEADERS = {
    "stddef.h": """
        typedef unsigned size_t;
        typedef unsigned uintptr_t;
        typedef int ptrdiff_t;
        #define offsetof(T, m) __builtin_offsetof(T, m)
        #define NULL 0
    """,
    "stdint.h": """
        typedef signed char int8_t;
        typedef unsigned char uint8_t;
        typedef short int16_t;
        typedef unsigned short uint16_t;
        typedef int int32_t;
        typedef unsigned uint32_t;
        typedef __int64 int64_t;
        typedef unsigned __int64 uint64_t;
        typedef unsigned uintptr_t;
    """,
    "stdarg.h": """
        typedef __builtin_va_list va_list;
        #define va_start(ap, last) __builtin_va_start(ap, last)
        #define va_end(ap) __builtin_va_end(ap)
    """,
    "new": """
        void *operator new(size_t, void *) noexcept;
        namespace std { class bad_alloc {}; }
        #define _THROW_NCEE(type, arg) throw type()
    """,
    "intrin.h": 'extern "C" void _ReadBarrier(), _WriteBarrier(), _ReadWriteBarrier();',
    "float.h": """
        #define FLT_MAX __FLT_MAX__
        #define FLT_EPSILON __FLT_EPSILON__
    """,
    "math.h": """extern "C" {
        double sqrt(double), fabs(double), fmod(double, double), exp(double);
        float sqrtf(float), fabsf(float), fmodf(float, float), acosf(float), sinf(float), cosf(float), floorf(float);
    }""",
    "string.h": """extern "C" {
        void *memset(void *, int, size_t);
        void *memcpy(void *, const void *, size_t);
        int memcpy_s(void *, size_t, const void *, size_t);
        int memmove_s(void *, size_t, const void *, size_t);
        int strcmp(const char *, const char *), _stricmp(const char *, const char *);
        int _strnicmp(const char *, const char *, size_t);
        size_t strlen(const char *);
        char *strcpy(char *, const char *);
        int strcpy_s(char *, size_t, const char *);
        const char *strstr(const char *, const char *);
    }""",
    "wchar.h": 'extern "C" size_t wcslen(const wchar_t *);',
    "stdio.h": """
        #define SEEK_SET 0
        #define SEEK_END 2
        typedef struct _iobuf FILE;
        extern "C" {
            FILE *fopen(const char *, const char *);
            int fseek(FILE *, long, int), fclose(FILE *);
            long ftell(FILE *);
            size_t fread(void *, size_t, size_t, FILE *), fwrite(const void *, size_t, size_t, FILE *);
            int sscanf(const char *, const char *, ...), sprintf(char *, const char *, ...);
        }
    """,
    "stdlib.h": """extern "C" {
        void *malloc(size_t);
        void free(void *);
        int atexit(void (*)());
    }""",
    "malloc.h": """
        #include <stdlib.h>
        extern "C" void *_aligned_malloc(size_t, size_t);
        extern "C" void _aligned_free(void *);
    """,
    "windows.h": """
        #include <stdint.h>
        #include <string.h>
        #define MAX_PATH 260
        #define CP_ACP 0
        #define MB_ICONEXCLAMATION 0x30
        union LARGE_INTEGER { __int64 QuadPart; struct { unsigned LowPart; long HighPart; }; };
        union ULARGE_INTEGER { unsigned __int64 QuadPart; struct { unsigned long LowPart, HighPart; }; };
        extern "C" {
            int __stdcall QueryPerformanceFrequency(LARGE_INTEGER *);
            int __stdcall QueryPerformanceCounter(LARGE_INTEGER *);
            unsigned long __stdcall GetCurrentDirectoryA(unsigned long, char *);
            int __stdcall SetCurrentDirectoryA(const char *);
            int __stdcall CreateDirectoryA(const char *, void *);
            int __stdcall MultiByteToWideChar(unsigned, unsigned long, const char *, int, wchar_t *, int);
            int __stdcall MessageBoxA(void *, const char *, const char *, unsigned);
        }
    """,
    "iterator": """
        namespace stdext {
            template<class I> class checked_array_iterator {
            public:
                I base() const;
                checked_array_iterator operator+(ptrdiff_t) const;
            };
            template<class I> checked_array_iterator<I> make_checked_array_iterator(I, size_t);
        }
        namespace std {
            struct forward_iterator_tag {};
            struct bidirectional_iterator_tag : forward_iterator_tag {};
            struct random_access_iterator_tag : bidirectional_iterator_tag {};
            struct _Nonscalar_ptr_iterator_tag {};
            struct _Range_checked_iterator_tag {};
            template<class I> I _Checked_base(stdext::checked_array_iterator<I>);
            template<class T> T *_Checked_base(T *);
            template<class I, class J> random_access_iterator_tag _Iter_random(I, J);
            template<class I> _Nonscalar_ptr_iterator_tag _Move_cat(I);
            template<class I, class D> void _Distance(I, I, D &);
            template<class I, class D> void advance(I &, D);
        }
        #define _CHECKED_BASE(x) std::_Checked_base(x)
    """,
    "utility": """namespace std {
        template<class T> void swap(T &, T &);
        template<class T, class U> struct pair {
            T first;
            U second;
            pair();
            pair(const T &, const U &);
        };
    }""",
    "functional": """namespace std {
        template<class R, class T> class const_mem_fun_ref_t { public: R operator()(const T &) const; };
        template<class R, class T, class A> class const_mem_fun1_ref_t {};
        template<class R, class T> const_mem_fun_ref_t<R,T> mem_fun_ref(R (T::*)() const);
        template<class R, class T, class A> const_mem_fun1_ref_t<R,T,A> mem_fun_ref(R (T::*)(A) const);
        template<class F> class binder2nd;
        template<class R, class T, class A> class binder2nd<const_mem_fun1_ref_t<R,T,A>> {
        public:
            R operator()(const T &) const;
        };
        template<class F, class A> binder2nd<F> bind2nd(F, const A &);
    }""",
    "algorithm": """
        #include <iterator>
        #include <utility>
        namespace std {
            template<class I, class J> void iter_swap(I, J);
            template<class I, class P> void pop_heap(I, I, P);
            template<class I, class T> I find(I, I, const T &);
            template<class I, class P> I find_if(I, I, P);
            template<class I, class T> void fill(I, I, const T &);
            template<class I, class N, class T> I fill_n(I, N, const T &);
            template<class I, class O> O copy(I, I, O);
            template<class I, class O, class... Tags> O _Copy_opt(I, I, O, Tags...);
            template<class I, class O, class... Tags> O _Copy_backward_opt(I, I, O, Tags...);
            template<class I, class O, class... Tags> O _Move_backward_opt(I, I, O, Tags...);
        }
        namespace stdext {
            template<class I, class O> O unchecked_copy(I, I, O);
        }
    """,
    "bitset": """namespace std {
        template<unsigned N> struct bitset {
            unsigned words[N == 0 ? 1 : (N + 31) / 32];
            bitset(unsigned long = 0);
            bitset &reset();
            bool operator[](size_t) const;
        };
    }""",
    "memory": """
        #include <new>
        namespace std {
            template<class T> class allocator {
            public:
                T *allocate(size_t);
                void construct(T *, const T &);
            };
        }
        namespace stdext {
            template<class T> void unchecked_uninitialized_fill_n(T *, size_t, const T &, std::allocator<T> &);
            template<class T> T *_Unchecked_uninitialized_move(T *, T *, T *, std::allocator<T> &);
        }
    """,
    "vector": """
        #include <memory>
        #include <iterator>
        #define _VEC_ITER_BASE(x) ((x).base())
        namespace std {
            template<class T, class A> class _Vector_const_iterator {
            public:
                ptrdiff_t operator-(const _Vector_const_iterator &) const;
                bool operator!=(const _Vector_const_iterator &) const;
            };
            template<class T, class A> class _Vector_iterator : public _Vector_const_iterator<T,A> {
            public:
                _Vector_iterator operator+(ptrdiff_t) const;
                T *base() const;
            };
            template<class T, class A = allocator<T>> class vector {
            public:
                typedef unsigned size_type;
                typedef T *pointer;
                typedef _Vector_iterator<T,A> iterator;
                typedef _Vector_const_iterator<T,A> const_iterator;
                A _Alval;
                unsigned reserved[2];
                T *_Myfirst, *_Mylast, *_Myend;
                iterator _Make_iter(const_iterator);
                void _Destroy(pointer, pointer);
                void _Insert_n(const_iterator, size_type, const T &);
                pointer _Ufill(pointer, size_type, const T &);
                size_type size() const;
                size_type capacity() const;
                iterator begin(), end(), insert(const_iterator, const T &);
                T &operator[](size_type);
                const T &operator[](size_type) const;
            };
        }
    """,
    "string": """
        #include <memory>
        #include <iterator>
        namespace std {
            struct _String_base { static void _Xlen(); };
            struct _Traits_helper {
                template<class Traits, class C> static void copy_s(C *, size_t, const C *, size_t);
            };
            template<class C> struct char_traits {
                static void assign(C &, C);
                static C *assign(C *, size_t, C);
            };
            template<class C, class Traits, class A> class _String_const_iterator {};
            template<class C, class Traits, class A> class _String_iterator
                : public _String_const_iterator<C,Traits,A> {
            public:
                _String_iterator(C *, const void *);
            };
            template<class C, class Traits = char_traits<C>, class A = allocator<C>> class basic_string {
            public:
                typedef unsigned size_type;
                typedef basic_string _Mybase;
                typedef Traits traits_type;
                typedef _String_const_iterator<C,Traits,A> const_iterator;
                typedef _String_iterator<C,Traits,A> iterator;
                enum { _BUF_SIZE = 16 / sizeof(C), _ALLOC_MASK = _BUF_SIZE - 1 };
                static const size_type npos = -1;
                A _Alval;
                union { C *_Ptr; C _Buf[_BUF_SIZE]; } _Bx;
                size_type _Mysize, _Myres;
                basic_string();
                basic_string(const C *, const C *);
                const C *c_str() const;
                C *_Myptr();
                size_type max_size() const;
                size_type _Pdif(const_iterator, const_iterator);
                void _Tidy(bool, size_type = 0);
                void _Eos(size_type);
            protected:
                void _Copy(size_type, size_type);
                bool _Grow(size_type, bool = false);
                void _Chassign(size_type, size_type, C);
            public:
                iterator begin(), end(), erase(const_iterator, const_iterator);
                basic_string &erase(size_type, size_type);
                basic_string &append(size_type, C);
                template<class It> void _Construct(It, It, forward_iterator_tag);
                void reserve(size_type);
            };
            typedef basic_string<char> string;
            typedef basic_string<wchar_t> wstring;
        }
    """,
    "fstream": """namespace std {
        struct ios_base { enum { failbit = 2 }; void setstate(int); };
        struct filebuf { filebuf *close(); };
        struct ifstream : ios_base {
            typedef ios_base _Myios;
            unsigned data[35];
            filebuf *rdbuf();
        };
    }""",
}

# VC9 accepts these explicit specializations after a use of the primary.
# Supply declarations at the end of the associated in-memory header.
FORWARD_DECLS = {
    "ai/AIVehiclePathfinder.h": "template<> void AIFixedPoolList<uint16_t,10>::PushFront(const uint16_t &);",
    "audio/AudioManager.h": """
        template<> void AudioPoolList<AudioEmitter *,90>::PushBack(AudioEmitter *const &);
        template<> void AudioPoolList<AudioEmitter,90>::PushBack(const AudioEmitter &);
    """,
    "cockpit/CockpitOccupant.h": """
        template<> void CockpitPoolList<CharacterHeldAccessory,256,8>::PushFront(const CharacterHeldAccessory &);
    """,
    "core/VehicleShadowEngineSlots.h": "template<> void FixedArray<VehicleShadowTarget,2>::Clear();",
    "minimap/MinimapMspace.h": """
        template<> FixedVector<GameVehicle *,64>::Iterator FixedVector<GameVehicle *,64>::Erase(Iterator);
    """,
    "network/NetworkEventSNO.h": """
        template<> void FixedPoolListTU20<LoopbackMsgEntry,10>::PushBack(const LoopbackMsgEntry &);
    """,
    "network/SnoSnvManagers.h": "template<> void FixedPoolListTU20<SNO,100>::PushBack(const SNO &);",
    "render/GraphicsResourceMgr.h": """
        template<> UidHashIter UidHashMap<257,256>::Erase(UidHashIter);
        template<> UidHashIter UidHashMap<1031,1024>::Erase(UidHashIter);
    """,
    "ui/SingleplayerHudOnline.h": """
        template<> CreditHashMapBase::Iterator CreditHashMapBase::Erase(CreditHashMapBase::Iterator);
        template<> void HudUnlockProgressList::PushBack(const HudUnlockProgressItem &);
    """,
    "vehicle/PlayerAnalysisFelony.h": "template<> float &FixedKeyedMap<int32_t,float,3>::operator[](const int32_t &);",
    "world/OrphanageAssist.h": "template<> void PoolList<OrphanEntry,5>::PushBack(const OrphanEntry &);",
    "zap/ZapListsSettings.h": "template<> void FixedPoolList<GameVehicle *,15>::PushBack(GameVehicle *const &);",
}


def normalized(name):
    return re.sub(r"^(?:dsf_|m_)", "", name).replace("_", "").lower()


def record_name(node):
    names = [node.spelling]
    parent = node.semantic_parent
    while parent and (parent.kind == K.NAMESPACE or parent.kind in RECORDS):
        names.append(parent.spelling or "(anonymous namespace)")
        parent = parent.semantic_parent
    return "::".join(reversed(names))


def record_key(name):
    scope, _, leaf = name.removeprefix("::").rpartition("::")
    return scope, normalized(leaf)


@dataclass(frozen=True)
class Field:
    name: str
    offset: int
    size: int
    source: str


def fields(node, path):
    for f in node.get_children():
        if f.kind == K.FIELD_DECL:
            bits = f.get_field_offsetof()
            if bits >= 0 and bits % 8 == 0 and not f.is_bitfield():
                yield Field(f.spelling, bits // 8, f.type.get_size(), f"{path}:{f.location.line}")


def references(root, parse):
    refs = defaultdict(list)
    db = root / "symbols/fields.jsonl"
    if db.exists():
        for line, raw in enumerate(db.read_text(encoding="utf-8").splitlines(), 1):
            if not raw.strip():
                continue
            r = json.loads(raw)
            if r.get("build", "pc-1.04") != "pc-1.04":
                continue
            refs[record_key(r["struct_name"])].append(
                Field(r["name"], int(str(r["offset"]), 0), int(r.get("size") or 0),
                      f"symbols/fields.jsonl:{line}"))

    def collect(parent, path):
        for node in parent.get_children():
            if not node.location.file or Path(node.location.file.name) != path:
                continue
            if node.kind in RECORDS and node.is_definition():
                refs[record_key(record_name(node))].extend(fields(node, path.relative_to(root).as_posix()))
            elif node.kind not in (K.NAMESPACE, K.LINKAGE_SPEC, K.UNEXPOSED_DECL):
                continue
            collect(node, path)

    for p in sorted((root / "types/include").glob("*.h")):
        collect(parse(p).cursor, p)
    return refs


def filler(name):
    return re.match(r"^(?:m_)?_*(?:pad|padding|gap|unk|reserved|filler|dummy)", name, re.I)


def checked_layouts(nodes, source):
    """Resolve the type operand in each assertion, including qualified names and typedefs."""
    assertion = re.compile(rb"\b(?:\w*static_assert|C_ASSERT|DSF_ASSERT|DSF_LAYOUT_ASSERT)\s*\(", re.I)
    checked = set()

    def collect(n):
        start, end = n.extent.start.offset, n.extent.end.offset
        if n.kind != K.STATIC_ASSERT and not assertion.match(source, start):
            if assertion.search(source, start, end):
                for child in n.get_children():
                    collect(child)
            return
        for expr in n.walk_preorder():
            if expr.kind not in (K.CXX_UNARY_EXPR, K.UNEXPOSED_EXPR):
                continue
            parts = list(expr.get_children())
            refs = [c for c in parts if c.kind == K.TYPE_REF]
            # sizeof(Wrapper<T>) says nothing about the layout of T.
            if not refs or any(c.kind == K.TEMPLATE_REF for c in parts):
                continue
            # A macro argument can have a zero-width extent. Its own tokens
            # still distinguish sizeof(A) from a sibling __alignof(B).
            tokens = [t.spelling for t in expr.get_tokens()]
            if expr.kind == K.CXX_UNARY_EXPR:
                if not tokens or tokens[0] != "sizeof" or "*" in tokens:
                    continue
            elif not re.match(r"(?:__builtin_)?offsetof\s*\(", expression(expr, source) or " ".join(tokens)):
                continue
            decl = refs[-1].type.get_canonical().get_declaration()
            if decl.kind in RECORDS:
                checked.add(decl.canonical.hash)

    for node in nodes:
        collect(node)
    return checked


def _has_bases_or_virtuals(rec):
    if rec is None or rec.kind == K.NO_DECL_FOUND:
        return False
    for c in rec.get_children():
        if c.kind == K.CXX_BASE_SPECIFIER:
            return True
        if c.kind in (K.CXX_METHOD, K.DESTRUCTOR) and c.is_virtual_method():
            return True
    return False


def _covers_nested_parts(decl, f, same, known):
    """True when a flat, non-polymorphic record member exactly partitions into known contiguous fields."""
    if decl is None or f.size <= 0:
        return False
    t = decl.type.get_canonical()
    if t.kind != T.RECORD:
        return False
    rec = t.get_declaration()
    if rec.kind == K.UNION_DECL or _has_bases_or_virtuals(rec):
        return False
    tmpl = getattr(rec, "specialized_template", None)
    if tmpl and _has_bases_or_virtuals(tmpl):
        return False
    subfields = []
    pos = 0
    for sub in t.get_fields():
        if sub.is_bitfield() or not sub.spelling or filler(sub.spelling):
            return False
        sub_type = sub.type.get_canonical()
        if sub_type.kind in (T.LVALUEREFERENCE, T.RVALUEREFERENCE):
            return False
        bits = sub.get_field_offsetof()
        size = sub_type.get_size()
        if bits != pos * 8 or size <= 0:
            return False
        subfields.append((pos, size))
        pos += size
    if len(subfields) < 2 or pos != f.size:
        return False
    by_source = defaultdict(list)
    for r in known:
        if not filler(r.name) and r.size > 0:
            by_source[r.source.rsplit(":", 1)[0]].append(r)
    for r0 in same:
        if r0.offset != f.offset or r0.size != subfields[0][1] or filler(r0.name):
            continue
        rows = by_source[r0.source.rsplit(":", 1)[0]]
        if all(any(r.offset == f.offset + off and r.size == sz for r in rows)
               for off, sz in subfields[1:]):
            return True
    return False


def check_layout(node, path, source, known, checked, emit):
    if not node.spelling or node.is_anonymous() or node.kind == K.UNION_DECL:
        return
    name = record_name(node)
    parts = list(node.get_children())
    members = [f for f in parts if f.kind == K.FIELD_DECL]
    text = source[node.extent.start.offset:node.extent.end.offset].decode("utf-8", "replace")
    # A dependent template has no concrete record size. Only infer the known
    # x86 pointer member size, and exclude bases and virtual dispatch.
    if len(members) <= 1 and not any(
            c.kind == K.CXX_BASE_SPECIFIER or (c.kind in (K.CXX_METHOD, K.DESTRUCTOR) and c.is_virtual_method())
            for c in parts):
        width = node.type.get_size()
        if node.kind == K.CLASS_TEMPLATE and members and members[0].type.kind == T.POINTER:
            width = 4
        hints = re.search(r"dummy|zeroinit|nontrivial|volatile|pod|slot|anchor|uninit|noinit|shim|^abi|spill",
                          node.spelling, re.I)
        if width in (0, 1, 4) and not known and (hints or re.search(r"\{\s*}", text) and not members or
                (members and "volatile" in members[0].type.spelling)):
            emit("MEDIUM" if hints else "LOW", "wrapper", node.location.line,
                 f"{name}, {width} B, fields {len(members)}")
    if node.kind == K.CLASS_TEMPLATE or not members:
        return
    actual = list(fields(node, path))
    decls = {(m.spelling, m.get_field_offsetof() // 8): m
             for m in members if m.spelling and not m.is_bitfield() and m.get_field_offsetof() >= 0}
    if node.canonical.hash not in checked and any(
            f.offset >= 0x10 or (filler(f.name) and f.size > 1) for f in actual):
        emit("LOW", "unchecked-layout", node.location.line,
             f"{name}, last known member +{max(f.offset for f in actual):#x}")
    std_fields = [f.get_field_offsetof() // 8 for f in members if "std::" in f.type.spelling]
    for f in actual:
        if not f.name:
            continue
        line = int(f.source.rsplit(":", 1)[1])
        # Parser-only STL declarations are not independent layout evidence.
        if std_fields and f.offset >= min(std_fields):
            if f.offset == min(std_fields) and known:
                emit("LOW", "stl-layout", line, f"{name} from +{f.offset:#x}, verify with VC9")
            continue
        if filler(f.name):
            for r in known:
                if not filler(r.name) and r.offset < f.offset + f.size and f.offset < r.offset + r.size:
                    if (f.offset > r.offset or f.offset + f.size < r.offset + r.size) and r.size <= 8:
                        emit("MEDIUM", "split-field", line,
                             f"{name}.{f.name} +{f.offset:#x}/{f.size} B cuts {r.name} +{r.offset:#x}/{r.size} B at {r.source}")
                        break
            continue
        same = [r for r in known if normalized(f.name) == normalized(r.name)]
        if (same and not any(f.offset == r.offset and (r.size <= 0 or f.size == r.size) for r in same)
                and not _covers_nested_parts(decls.get((f.name, f.offset)), f, same, known)):
            r = same[0]
            emit("MEDIUM", "field-conflict", line,
                 f"{name}.{f.name} +{f.offset:#x}/{f.size} B vs {r.name} +{r.offset:#x}/{r.size} B at {r.source}")
        for r in known:
            if (r.size in (2, 4, 8) and r.offset < f.offset < r.offset + r.size
                    and not filler(r.name) and not same):
                emit("MEDIUM", "split-field", line,
                     f"{name}.{f.name} +{f.offset:#x} inside {r.name} +{r.offset:#x}/{r.size} B at {r.source}")
                break


def expression(node, source):
    return source[node.extent.start.offset:node.extent.end.offset].decode("utf-8", "replace").strip()


def bare(t, *, display_root=None):
    name = t.get_canonical().spelling
    if display_root is not None and " at " in name:
        # Clang embeds declaration locations in anonymous type names. Only
        # shorten them for reporting, after comparing the original types.
        def relative_location(match):
            path = Path(match[2])
            if not path.is_relative_to(display_root) or ".." in path.parts:
                return match[0]
            return match[1] + path.relative_to(display_root).as_posix() + match[3]

        name = re.sub(r"(\((?:unnamed|anonymous) (?:struct|class|union|enum) at )(.+?)(:\d+:\d+\))",
                      relative_location, name)
    name = re.sub(r"\b(?:const|volatile|__restrict)\b", "", name)
    return " ".join(name.split())


def unwrap(value):
    while value.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        child = next(value.get_children(), None)
        if child is None:
            break
        value = child
    return value


POINTER_CASTS = (K.CXX_REINTERPRET_CAST_EXPR, K.CSTYLE_CAST_EXPR, K.CXX_CONST_CAST_EXPR,
                 K.CXX_STATIC_CAST_EXPR)


@dataclass(frozen=True)
class PointerUse:
    line: int
    subscript: str | None = None
    positive: bool = False
    receiver: bool = False


def check_cast(n, parent, text, emit, use, root):
    children = [c for c in n.get_children() if c.kind.is_expression()]
    if not children:
        return
    operand = children[-1]
    src, dst = operand.type.get_canonical(), n.type.get_canonical()
    pointer = dst.kind == T.POINTER
    if not pointer and not re.search(r"<[^<>]*&\s*>|\([^()]*&\s*\)", text):
        return
    if pointer:
        if n.kind == K.CXX_STATIC_CAST_EXPR and (src.kind != T.POINTER or src.get_pointee().kind != T.VOID):
            return
        # Pointer conversions in a chain do not themselves access storage.
        # Compare the original pointee with the final one, even through void*.
        inner = unwrap(operand)
        while inner.kind in POINTER_CASTS and inner.type.get_canonical().kind == T.POINTER:
            child = next((c for c in inner.get_children() if c.kind.is_expression()), None)
            if child is None:
                break
            inner = unwrap(child)
            src = inner.type.get_canonical()
        dst = dst.get_pointee()
        if src.kind == T.POINTER:
            src = src.get_pointee()
        elif src.kind == T.CONSTANTARRAY:
            src = src.element_type
        else:
            return
    if dst.kind in (T.VOID, T.CHAR_S, T.CHAR_U, T.UCHAR) or src.kind == T.VOID:
        return
    line = n.location.line
    bias = re.search(r"\+\s*(0x[\da-fA-F]+|\d+)\s*\)*$", text)
    if bias and src.get_size() == 1 and dst.get_align() > 1:
        if int(bias[1], 0) % dst.get_align():
            emit("MEDIUM", "alignment", line, text)
    a, b = bare(src), bare(dst)
    if a == b or {a, b} in ({"int", "unsigned int"}, {"short", "unsigned short"},
                              {"long", "unsigned long"}, {"long long", "unsigned long long"}):
        return
    direct = not pointer or use is not None
    if use and (use.line != line or use.receiver):
        action = "used as receiver" if use.receiver else "indexed" if use.subscript is not None else "dereferenced"
        text += f" {action} at line {use.line}"
    if src.kind in (T.FUNCTIONPROTO, T.FUNCTIONNOPROTO) or dst.kind in (T.FUNCTIONPROTO, T.FUNCTIONNOPROTO):
        return
    if not direct and re.search(r"sentinel|\bsent\b", text, re.I):
        return
    if not direct and "&" not in text and parent.kind != K.VAR_DECL:
        return
    scalar = (T.FLOAT, T.DOUBLE, T.INT, T.UINT, T.LONG, T.ULONG, T.SHORT, T.USHORT,
              T.LONGLONG, T.ULONGLONG, T.BOOL)
    # A cast alone does not access storage. Reserve HIGH for direct incompatible
    # native scalar lvalues, not overlay views or same-type volatile reloads.
    high = direct and src.kind in (*scalar, T.POINTER) and dst.kind in scalar
    if direct and src.kind == T.RECORD and dst.kind in scalar:
        first = next(src.get_fields(), None)
        if first and first.type.get_canonical().kind in scalar:
            high = dst.get_size() > first.type.get_size()
            if use and use.positive:
                high = True
    emit("HIGH" if high else "MEDIUM", "alias" if direct else "cast-view", line,
         f"{bare(src, display_root=root)} -> {bare(dst, display_root=root)} in {text}")


def check_body(fn, source, emit, root):
    """Supplement compiler diagnostics with target-specific expression checks."""
    active = {}
    packed = set()
    # Pointer origins and active union members are both per object, per path.
    views = {}  # object key -> {(origin hash, exact address or None)}
    conditional_origins = {}
    uses = {}
    casts = []
    member_views = {}
    unused_addresses = set()
    referenced_locals = None

    def note_unused_address(decl):
        """Only a direct, unused automatic pointer initializer is non-escaping."""
        nonlocal referenced_locals
        if (decl.type.get_canonical().kind != T.POINTER
                or decl.storage_class != cx.StorageClass.NONE):
            return
        initial = next((c for c in decl.get_children() if c.kind.is_expression()), None)
        if initial is None:
            return
        initial = unwrap(initial)
        if initial.kind != K.UNARY_OPERATOR or not expression(initial, source).startswith("&"):
            return
        member = unwrap(next(initial.get_children()))
        if member.kind != K.MEMBER_REF_EXPR or not member.referenced or (
                member.referenced.semantic_parent.kind != K.UNION_DECL):
            return
        if referenced_locals is None:
            referenced_locals = {c.referenced.hash for c in fn.walk_preorder()
                                 if c.kind == K.DECL_REF_EXPR and c.referenced}
        if decl.hash not in referenced_locals:
            unused_addresses.add(member.hash)

    def member_base(n):
        base = next((c for c in n.get_children() if c.kind.is_expression()), None)
        if base is None:
            return ("this", "*")
        key = object_key(base)
        if key and base.type.get_canonical().kind == T.POINTER:
            return (*key, "*")
        return key

    def object_key(n):
        # A field declaration alone identifies neither the instance nor a
        # shadowed local. Use the path from its root declaration instead.
        n = unwrap(n)
        if n.kind == K.CXX_THIS_EXPR:
            return ("this",)
        if n.kind == K.DECL_REF_EXPR and n.referenced:
            return (n.referenced.hash,)
        if n.kind == K.MEMBER_REF_EXPR and n.referenced:
            base = member_base(n)
            return base and (*base, n.referenced.hash)
        if n.kind == K.UNARY_OPERATOR and expression(n, source).startswith("*"):
            base = object_key(next(n.get_children()))
            return base and (*base, "*")
        if n.kind == K.ARRAY_SUBSCRIPT_EXPR:
            base, index = list(n.get_children())[:2]
            key = object_key(base)
            sub = unwrap(index)
            if sub.kind == K.INTEGER_LITERAL:
                return key and (*key, ("index", expression(sub, source)))
            if sub.kind == K.DECL_REF_EXPR and sub.referenced:
                return key and (*key, ("index", sub.referenced.hash))
        return None

    def update_target(n):
        if n.kind == K.COMPOUND_ASSIGNMENT_OPERATOR:
            return next(n.get_children())
        if n.kind == K.UNARY_OPERATOR:
            operand = next(n.get_children(), None)
            if operand:
                # Match the operator on this node, not a nested ++ in *p++.
                prefix = source[n.extent.start.offset:operand.extent.start.offset].strip()
                suffix = source[operand.extent.end.offset:n.extent.end.offset].strip()
                if prefix in (b"++", b"--") or suffix in (b"++", b"--"):
                    return operand
        return None

    def origins(value):
        """Follow only expressions that supply the pointer being accessed."""
        value = unwrap(value)
        kind = value.kind
        key = object_key(value)
        if key:
            return {origin for origin, _ in views.get(key, ())}
        if kind in POINTER_CASTS:
            operand = next((c for c in value.get_children() if c.kind.is_expression()), None)
            if operand and bare(operand.type) == bare(value.type):
                return origins(operand)
            return {value.hash}
        if kind == K.CONDITIONAL_OPERATOR:
            return conditional_origins.get(value.hash, set())
        if kind == K.BINARY_OPERATOR:
            left, right = list(value.get_children())[:2]
            op = source[left.extent.end.offset:right.extent.start.offset].strip()
            if op in (b"+", b"-"):
                return origins(left if left.type.get_canonical().kind == T.POINTER else right)
            if op in (b",", b"="):
                return origins(right)
        if target := update_target(value):
            return origins(target)
        if kind == K.UNARY_OPERATOR and expression(value, source).startswith("&"):
            target = unwrap(next(value.get_children()))
            if target.kind == K.ARRAY_SUBSCRIPT_EXPR or (
                    target.kind == K.UNARY_OPERATOR and expression(target, source).startswith("*")):
                return origins(next(target.get_children()))
            if target.kind == K.MEMBER_REF_EXPR and target.type.get_canonical().kind != T.CONSTANTARRAY:
                member_views[value.hash] = value
                return {value.hash}
        return set()

    def access(value, use):
        for origin in origins(value):
            if use.positive or origin not in uses:
                uses[origin] = use

    def stable_key(value):
        # A declaration and its direct fields have fixed addresses. A pointer
        # base (except this) or an index can change between the two casts.
        key = object_key(value)
        if key:
            path = key[2:] if key[:2] == ("this", "*") else key
            if all(isinstance(part, int) for part in path):
                return key

    def cast_address(pointer, value):
        cast = unwrap(value)
        if (cast.kind not in (K.CXX_REINTERPRET_CAST_EXPR, K.CSTYLE_CAST_EXPR)
                or cast.type.get_canonical() != pointer.type.get_canonical()):
            return None
        operand = next((c for c in cast.get_children() if c.kind.is_expression()), None)
        if operand is None:
            return None
        operand = unwrap(operand)
        if operand.kind == K.UNARY_OPERATOR and expression(operand, source).startswith("&"):
            key = stable_key(next(operand.get_children()))
            if key:
                return cast.kind, key

    def stored_origins(pointer, value):
        # Only a direct store proves equality. A derived value (including ++p)
        # keeps its origin but loses that proof on the path where it changed.
        address = cast_address(pointer, value)
        return {(origin, address) for origin in origins(value)}

    def narrow_inequality(condition, branch):
        """In the true arm of p != cast(&obj), exclude only that exact value."""
        condition = unwrap(condition)
        if condition.kind != K.BINARY_OPERATOR:
            return
        left, right = list(condition.get_children())[:2]
        if source[left.extent.end.offset:right.extent.start.offset].strip() != b"!=":
            return
        for pointer, cast in ((left, right), (right, left)):
            key = stable_key(pointer)
            if key in views and (address := cast_address(unwrap(pointer), cast)):
                # A jump into the arm can bypass the comparison.
                if any(n.kind in (K.LABEL_STMT, K.CASE_STMT, K.DEFAULT_STMT)
                       for n in branch.walk_preorder()):
                    return
                views[key] = {entry for entry in views[key] if entry[1] != address}

    def assign(target, value):
        key = object_key(target)
        if not key:
            return
        supplied = stored_origins(target, value) if target.type.get_canonical().kind == T.POINTER else set()

        def depends_on_target(path):
            # A change to k also changes the object denoted by a[k].field.
            return path[:len(key)] == key or (len(key) == 1 and ("index", key[0]) in path)

        for path in list(views):
            if depends_on_target(path):
                del views[path]
        for obj, owner in list(active):
            if depends_on_target(obj):
                del active[obj, owner]
        if supplied:
            views[key] = supplied

    def branch_parts(stmt):
        # libclang emits both VAR_DECL and the boolean conversion for
        # "if (int flag = expr)". Both run before either branch.
        children = list(stmt.get_children())
        split = 0
        while split < len(children) and children[split].kind in (K.VAR_DECL, K.DECL_STMT):
            split += 1
        return children[:split + 1], children[split + 1:]

    def definitely_exits(stmt):
        if stmt.kind in (K.RETURN_STMT, K.BREAK_STMT, K.CONTINUE_STMT, K.GOTO_STMT):
            return True
        if stmt.kind == K.COMPOUND_STMT:
            children = list(stmt.get_children())
            return bool(children) and definitely_exits(children[-1])
        if stmt.kind == K.IF_STMT:
            _, branches = branch_parts(stmt)
            return len(branches) == 2 and all(definitely_exits(branch) for branch in branches)
        return False

    def merge(left, right, missing):
        return {key: left.get(key, missing) | right.get(key, missing)
                for key in left.keys() | right.keys()}

    range_info = None

    def type_range(t):
        t = t.get_canonical()
        if t.kind == T.BOOL:
            return (0, 1)
        bits = 8 * t.get_size()
        if bits <= 0:
            return None
        if t.kind in (T.UCHAR, T.CHAR_U, T.USHORT, T.UINT, T.ULONG, T.ULONGLONG):
            return (0, (1 << bits) - 1)
        if t.kind in (T.SCHAR, T.CHAR_S, T.SHORT, T.INT, T.LONG, T.LONGLONG):
            return (-(1 << (bits - 1)), (1 << (bits - 1)) - 1)
        return None

    def literal_int(node):
        node = unwrap(node)
        if node.kind == K.INTEGER_LITERAL:
            text = expression(node, source)
            if re.fullmatch(r"(?:0[xX][\da-fA-F]+|0[0-7]*|[1-9]\d*)[uUlL]*", text):
                return int(text.rstrip("uUlL"), 0)
        if node.kind == K.UNARY_OPERATOR:
            child = next(node.get_children(), None)
            if child is not None:
                prefix = source[node.extent.start.offset:child.extent.start.offset].strip()
                val = literal_int(child)
                if val is not None:
                    if prefix == b"-":
                        return -val
                    if prefix == b"+":
                        return val
        return None

    def build_range_info():
        """Collect immutable local initializers, canonical for-loop bounds and label offsets."""
        decls = {}
        tainted = set()
        for_loops = []  # (decl_hash, body_start, body_end, lo, hi, inc_start, inc_end)
        labels = []

        def taint_lvalue(expr, skip_span=None):
            expr = unwrap(expr)
            if skip_span and skip_span[0] <= expr.extent.start.offset and expr.extent.end.offset <= skip_span[1]:
                return
            if expr.kind == K.DECL_REF_EXPR and expr.referenced:
                tainted.add(expr.referenced.hash)
            elif expr.kind == K.CONDITIONAL_OPERATOR:
                parts = list(expr.get_children())
                for arm in parts[1:]:
                    taint_lvalue(arm, skip_span)
            elif expr.kind == K.BINARY_OPERATOR:
                parts = list(expr.get_children())
                if len(parts) >= 2:
                    op = source[parts[0].extent.end.offset:parts[1].extent.start.offset].strip()
                    if op == b",":
                        taint_lvalue(parts[1], skip_span)

        # First pass: collect canonical for-loop spans so their own increment is recognized.
        loop_incs = {}  # decl_hash -> (inc_start, inc_end)
        for node in fn.walk_preorder():
            if node.kind in (K.LABEL_STMT, K.CASE_STMT, K.DEFAULT_STMT):
                labels.append(node.extent.start.offset)
            elif node.kind == K.VAR_DECL:
                if (node.storage_class == cx.StorageClass.NONE
                        and not node.type.is_volatile_qualified()
                        and type_range(node.type) is not None):
                    init = next((c for c in node.get_children() if c.kind.is_expression()), None)
                    if init is not None:
                        decls[node.hash] = (node, init)
                if node.type.get_canonical().kind in (T.LVALUEREFERENCE, T.RVALUEREFERENCE):
                    init = next((c for c in node.get_children() if c.kind.is_expression()), None)
                    if init is not None:
                        taint_lvalue(init)
            elif node.kind == K.FOR_STMT:
                parts = list(node.get_children())
                if len(parts) != 4 or parts[0].kind != K.DECL_STMT or parts[1].kind != K.BINARY_OPERATOR:
                    continue
                init_decls = [c for c in parts[0].get_children() if c.kind == K.VAR_DECL]
                if len(init_decls) != 1:
                    continue
                var = init_decls[0]
                vr = type_range(var.type)
                if vr is None or var.type.is_volatile_qualified() or var.storage_class != cx.StorageClass.NONE:
                    continue
                init_expr = next((c for c in var.get_children() if c.kind.is_expression()), None)
                lo = literal_int(init_expr) if init_expr is not None else None
                if lo is None or not (vr[0] <= lo <= vr[1]):
                    continue
                cleft, cright = list(parts[1].get_children())[:2]
                cop = source[cleft.extent.end.offset:cright.extent.start.offset].strip()
                if cop in (b">", b">="):
                    cleft, cright = cright, cleft
                    cop = b"<" if cop == b">" else b"<="
                cleft_u = unwrap(cleft)
                bound = literal_int(cright)
                if (cop not in (b"<", b"<=") or cleft_u.kind != K.DECL_REF_EXPR
                        or not cleft_u.referenced or cleft_u.referenced.hash != var.hash or bound is None):
                    continue
                hi = bound - 1 if cop == b"<" else bound
                # Require at least one iteration and no overflow on the final ++i.
                if hi < lo or not (vr[0] <= hi and hi + 1 <= vr[1]):
                    continue
                inc = unwrap(parts[2])
                step_ok = False
                if inc.kind == K.UNARY_OPERATOR:
                    opnd = unwrap(next(inc.get_children(), None))
                    if opnd and opnd.kind == K.DECL_REF_EXPR and opnd.referenced and opnd.referenced.hash == var.hash:
                        pre = source[inc.extent.start.offset:opnd.extent.start.offset].strip()
                        suf = source[opnd.extent.end.offset:inc.extent.end.offset].strip()
                        step_ok = (pre == b"++" or suf == b"++")
                elif inc.kind == K.COMPOUND_ASSIGNMENT_OPERATOR:
                    ileft, iright = list(inc.get_children())[:2]
                    iop = source[ileft.extent.end.offset:iright.extent.start.offset].strip()
                    ileft_u = unwrap(ileft)
                    if (iop == b"+=" and ileft_u.kind == K.DECL_REF_EXPR and ileft_u.referenced
                            and ileft_u.referenced.hash == var.hash and literal_int(iright) == 1):
                        step_ok = True
                if not step_ok:
                    continue
                body = parts[3]
                inc_span = (inc.extent.start.offset, inc.extent.end.offset)
                loop_incs[var.hash] = inc_span
                for_loops.append((var.hash, body.extent.start.offset, body.extent.end.offset, lo, hi))

        # Second pass: taint any local mutated, address-taken, or passed by reference.
        for node in fn.walk_preorder():
            if node.kind == K.UNARY_OPERATOR:
                child = next(node.get_children(), None)
                if child is not None:
                    pre = source[node.extent.start.offset:child.extent.start.offset].strip()
                    suf = source[child.extent.end.offset:node.extent.end.offset].strip()
                    if pre == b"&":
                        taint_lvalue(child)
                    elif pre in (b"++", b"--") or suf in (b"++", b"--"):
                        u = unwrap(child)
                        skip = loop_incs.get(u.referenced.hash) if u.kind == K.DECL_REF_EXPR and u.referenced else None
                        taint_lvalue(child, skip)
            elif node.kind == K.COMPOUND_ASSIGNMENT_OPERATOR:
                lhs = next(node.get_children(), None)
                if lhs is not None:
                    u = unwrap(lhs)
                    skip = loop_incs.get(u.referenced.hash) if u.kind == K.DECL_REF_EXPR and u.referenced else None
                    taint_lvalue(lhs, skip)
            elif node.kind == K.BINARY_OPERATOR:
                parts = list(node.get_children())
                if len(parts) >= 2:
                    op = source[parts[0].extent.end.offset:parts[1].extent.start.offset].strip()
                    if op == b"=":
                        taint_lvalue(parts[0])
            elif node.kind in (K.CALL_EXPR, K.CXX_NEW_EXPR):
                args = list(node.get_arguments())
                ref = node.referenced
                params = list(ref.get_arguments()) if ref else []
                if (ref and ref.kind == K.CXX_METHOD and not ref.is_static_method()
                        and node.spelling.startswith("operator") and len(args) == len(params) + 1):
                    if not ref.is_const_method():
                        taint_lvalue(args[0])
                    args = args[1:]
                for idx, arg in enumerate(args):
                    if idx >= len(params) or params[idx].type.get_canonical().kind in (T.LVALUEREFERENCE, T.RVALUEREFERENCE):
                        taint_lvalue(arg)

        # Keep only for-loops whose induction variable is untouched outside its increment
        # and whose body contains no jump targets.
        safe_loops = []
        for var_hash, bstart, bend, lo, hi in for_loops:
            if var_hash in tainted:
                continue
            if any(bstart <= pos < bend for pos in labels):
                continue
            safe_loops.append((var_hash, bstart, bend, lo, hi))
        # A canonical for-loop induction var is mutated by its own increment, so
        # never treat it as a constant single-assignment local outside the loop.
        for var_hash in loop_incs:
            tainted.add(var_hash)
        return decls, tainted, safe_loops, labels

    def expr_range(node, use_offset, seen=()):
        nonlocal range_info
        if range_info is None:
            range_info = build_range_info()
        decls, tainted, safe_loops, labels = range_info
        tr = type_range(node.type)
        if node.kind == K.PAREN_EXPR:
            child = next(node.get_children(), None)
            return expr_range(child, use_offset, seen) if child is not None else tr
        if node.kind == K.UNEXPOSED_EXPR:
            child = next((c for c in node.get_children() if c.kind.is_expression()), None)
            if child is not None:
                cr = expr_range(child, use_offset, seen)
                if cr is not None and tr is not None and tr[0] <= cr[0] and cr[1] <= tr[1]:
                    return cr
            return tr
        if node.kind in (K.CSTYLE_CAST_EXPR, K.CXX_STATIC_CAST_EXPR, K.CXX_FUNCTIONAL_CAST_EXPR):
            child = next((c for c in node.get_children() if c.kind.is_expression()), None)
            if child is not None:
                cr = expr_range(child, use_offset, seen)
                if cr is not None and tr is not None and tr[0] <= cr[0] and cr[1] <= tr[1]:
                    return cr
            return tr
        lit = literal_int(node)
        if lit is not None:
            return (lit, lit)
        if node.kind == K.UNARY_OPERATOR:
            child = next(node.get_children(), None)
            if child is not None:
                pre = source[node.extent.start.offset:child.extent.start.offset].strip()
                cr = expr_range(child, use_offset, seen)
                if cr is not None and tr is not None:
                    if pre == b"+":
                        return cr if tr[0] <= cr[0] and cr[1] <= tr[1] else tr
                    if pre == b"-":
                        res = (-cr[1], -cr[0])
                        return res if tr[0] <= res[0] and res[1] <= tr[1] else tr
            return tr
        if node.kind == K.DECL_REF_EXPR and node.referenced:
            h = node.referenced.hash
            for var_hash, bstart, bend, lo, hi in safe_loops:
                if var_hash == h and bstart <= use_offset < bend:
                    if tr is not None and tr[0] <= lo and hi <= tr[1]:
                        return (lo, hi)
            if h in decls and h not in tainted and h not in seen:
                decl_node, init_expr = decls[h]
                dstart, dend = decl_node.extent.start.offset, decl_node.extent.end.offset
                if dend <= use_offset and not any(dstart <= pos < use_offset for pos in labels):
                    ir = expr_range(init_expr, dend, seen + (h,))
                    if ir is not None and tr is not None and tr[0] <= ir[0] and ir[1] <= tr[1]:
                        return ir
            return tr
        if node.kind == K.BINARY_OPERATOR and tr is not None:
            parts = list(node.get_children())
            if len(parts) < 2:
                return tr
            left, right = parts[0], parts[1]
            op = source[left.extent.end.offset:right.extent.start.offset].strip()
            lr = expr_range(left, use_offset, seen)
            rr = expr_range(right, use_offset, seen)
            if lr is None or rr is None:
                return tr
            a, b = lr
            c, d = rr
            if op == b"&":
                hi_and = None
                if c >= 0 and d >= 0:
                    hi_and = d
                if a >= 0 and b >= 0:
                    hi_and = b if hi_and is None else min(hi_and, b)
                if hi_and is not None and tr[0] <= 0 and hi_and <= tr[1]:
                    return (0, hi_and)
                return tr
            if op == b"+":
                res = (a + c, b + d)
                return res if tr[0] <= res[0] and res[1] <= tr[1] else tr
            if op == b"-":
                res = (a - d, b - c)
                return res if tr[0] <= res[0] and res[1] <= tr[1] else tr
            if op == b"*":
                prods = (a * c, a * d, b * c, b * d)
                res = (min(prods), max(prods))
                return res if tr[0] <= res[0] and res[1] <= tr[1] else tr
            if op == b"/" and c == d and c > 0:
                lo_div = a // c
                hi_div = b // c if b >= 0 else -((-b) // c)
                if tr[0] <= lo_div and hi_div <= tr[1]:
                    return (lo_div, hi_div)
                return tr
            if op == b"%" and c == d and c > 0:
                res = (0, min(b, c - 1)) if a >= 0 else (-(c - 1), c - 1)
                return res if tr[0] <= res[0] and res[1] <= tr[1] else tr
            if op == b">>" and a >= 0 and c >= 0:
                width = 8 * node.type.get_canonical().get_size()
                if width > 0 and d < width:
                    return (a >> d, b >> c)
            return tr
        return tr

    def bounds_guard(index, extent):
        """Require each bound on the path to this access, after the last write."""
        key = object_key(index)
        if not key:
            return False
        use = index.extent.start.offset
        unsigned = (T.UCHAR, T.CHAR_U, T.USHORT, T.UINT, T.ULONG, T.ULONGLONG)
        signed = (T.SCHAR, T.CHAR_S, T.SHORT, T.INT, T.LONG, T.LONGLONG)
        index_type = index.type.get_canonical()
        lower = use if index_type.kind in (*unsigned, T.BOOL) else 0
        upper = 0

        def unsigned_guard(cast, limit):
            # Inspect the cast itself, before integer promotions, and skip
            # typedef references among its children (e.g. uint32_t).
            dst = cast.type.get_canonical()
            operand = next((unwrap(c) for c in cast.get_children() if c.kind.is_expression()), None)
            if dst.kind not in unsigned or not operand or object_key(operand) != key:
                return False
            src = operand.type.get_canonical()
            if (src.kind not in signed + unsigned or src.kind != index_type.kind
                    or src.is_volatile_qualified() or index_type.is_volatile_qualified()):
                return False
            src_bits, dst_bits = 8 * src.get_size(), 8 * dst.get_size()
            if not 0 < src_bits <= dst_bits:
                return False
            # Nonnegative values survive unchanged. The smallest converted
            # negative is the signed minimum reduced modulo 2**dst_bits.
            return src.kind in unsigned or limit <= (1 << dst_bits) - (1 << (src_bits - 1))

        def test(cond, negated, pos=None):
            nonlocal lower, upper
            cond = unwrap(cond)
            if cond.kind != K.BINARY_OPERATOR:
                return
            left, right = list(cond.get_children())[:2]
            op = source[left.extent.end.offset:right.extent.start.offset].strip()
            # Every conjunct must hold on entry. After an early return every
            # disjunct of the rejected condition must be false.
            if op == (b"||" if negated else b"&&"):
                test(left, negated, pos)
                test(right, negated, pos)
                return
            if op in (b">", b"<="):
                left, right = right, left
                op = b"<" if op == b">" else b">="
            left, right = unwrap(left), unwrap(right)
            if right.kind != K.INTEGER_LITERAL:
                return
            value = expression(right, source)
            end = cond.extent.end.offset if pos is None else pos
            upper_test = op == (b">=" if negated else b"<")
            if left.kind == K.CXX_STATIC_CAST_EXPR:
                if not upper_test or not re.fullmatch(r"[1-9][0-9]*[uUlL]*", value):
                    return
                limit = int(value.rstrip("uUlL"))
                if limit <= extent and unsigned_guard(left, limit):
                    lower = max(lower, end)
                    upper = max(upper, end)
                return
            if not value.isdigit() or object_key(left) != key:
                return
            if op == (b"<" if negated else b">=") and int(value) == 0:
                lower = max(lower, end)
            if upper_test and int(value) <= extent:
                upper = max(upper, end)

        def writes_key(node):
            if node.kind == K.UNARY_OPERATOR:
                text = expression(node, source)
                if not text.startswith(("++", "--")) and not text.endswith(("++", "--")):
                    return False
            elif node.kind == K.BINARY_OPERATOR:
                parts = list(node.get_children())[:2]
                if len(parts) < 2 or source[parts[0].extent.end.offset:parts[1].extent.start.offset].strip() != b"=":
                    return False
            elif node.kind != K.COMPOUND_ASSIGNMENT_OPERATOR and not (
                    node.kind == K.CALL_EXPR and node.spelling == "operator="):
                return False
            target = object_key(next(node.get_children()))
            return bool(target and (key[:len(target)] == target
                                    or (len(target) == 1 and ("index", target[0]) in key)))

        def init_in_bounds(stmt):
            stmt = unwrap(stmt)
            if stmt.kind == K.BINARY_OPERATOR:
                parts = list(stmt.get_children())
                if len(parts) >= 2 and source[parts[0].extent.end.offset:parts[1].extent.start.offset].strip() == b"=":
                    lhs, rhs = parts[0], unwrap(parts[1])
                    if object_key(lhs) == key and rhs.kind == K.INTEGER_LITERAL:
                        val = expression(rhs, source)
                        return (re.fullmatch(r"(?:0|[1-9][0-9]*)[uUlL]*", val) is not None
                                and int(val.rstrip("uUlL")) < extent)
            elif stmt.kind == K.DECL_STMT:
                decls = [c for c in stmt.get_children() if c.kind == K.VAR_DECL]
                if len(decls) == 1 and (decls[0].hash,) == key:
                    init = next((c for c in decls[0].get_children() if c.kind.is_expression()), None)
                    if init is not None:
                        rhs = unwrap(init)
                        if rhs.kind == K.INTEGER_LITERAL:
                            val = expression(rhs, source)
                            return (re.fullmatch(r"(?:0|[1-9][0-9]*)[uUlL]*", val) is not None
                                    and int(val.rstrip("uUlL")) < extent)
            return False

        def first_stmt_pure_for_index(body):
            first = next(body.get_children(), None) if body.kind == K.COMPOUND_STMT else body
            if first is None or not (first.extent.start.offset <= use < first.extent.end.offset):
                return False
            for n in first.walk_preorder():
                if n.kind in (K.LABEL_STMT, K.CASE_STMT, K.DEFAULT_STMT) or writes_key(n):
                    return False
                if n.kind == K.CALL_EXPR:
                    # Only a zero-argument call enclosing the index (e.g. arr[count].Clear())
                    # evaluates the index before any callee side effect can run.
                    if not (n.extent.start.offset <= use < n.extent.end.offset):
                        return False
                    args = [c for c in n.get_children() if c.kind.is_expression()][1:]
                    if args:
                        return False
            return True

        def guards(parent):
            prev = None
            for child in parent.get_children():
                if child.extent.start.offset > use:
                    break
                if child.kind == K.IF_STMT:
                    condition, branches = branch_parts(child)
                    for i, branch in enumerate(branches):
                        if branch.extent.start.offset <= use < branch.extent.end.offset:
                            test(condition[-1], i == 1)
                    # Only a preceding sibling can exclude a path here. An if
                    # inside an optional earlier statement may never have run.
                    if (parent.kind == K.COMPOUND_STMT and child.extent.end.offset <= use
                            and len(branches) == 1 and definitely_exits(branches[0])):
                        test(condition[-1], True)
                elif (child.kind == K.DO_STMT and parent.kind == K.COMPOUND_STMT
                        and prev is not None and not index_type.is_volatile_qualified()):
                    parts = list(child.get_children())
                    if len(parts) == 2:
                        body, cond = parts
                        if (body.extent.start.offset <= use < body.extent.end.offset
                                and init_in_bounds(prev)
                                and first_stmt_pure_for_index(body)):
                            test(cond, False, pos=body.extent.start.offset)
                if child.extent.end.offset > use:
                    guards(child)
                prev = child

        guards(fn)
        start = min(lower, upper)
        if not start:
            return False
        # Include the rest of the condition itself, e.g. count < 4 && ++count.
        # Replacing an enclosing object, its pointer or the index selecting
        # it (e.g. k in bags[k].count) invalidates the bound too.
        for n in fn.walk_preorder():
            if not start <= n.extent.start.offset < use:
                continue
            if n.kind in (K.LABEL_STMT, K.CASE_STMT, K.DEFAULT_STMT):
                # Control may jump to this point without passing the guard.
                return False
            if n.kind == K.UNARY_OPERATOR:
                text = expression(n, source)
                if not text.startswith(("++", "--")) and not text.endswith(("++", "--")):
                    continue
            elif n.kind == K.BINARY_OPERATOR:
                left, right = list(n.get_children())[:2]
                if source[left.extent.end.offset:right.extent.start.offset].strip() != b"=":
                    continue
            elif n.kind != K.COMPOUND_ASSIGNMENT_OPERATOR and not (
                    n.kind == K.CALL_EXPR and n.spelling == "operator="):
                continue
            target = object_key(next(n.get_children()))
            if target and (key[:len(target)] == target
                           or (len(target) == 1 and ("index", target[0]) in key)):
                return False
        return True

    def visit(n, parent, address=False, store=False):
        nonlocal views, active
        kind = n.kind
        if kind == K.CXX_UNARY_EXPR and expression(n, source).startswith(("sizeof", "alignof")):
            return
        if kind == K.LAMBDA_EXPR or (kind in FUNCTIONS and n != fn):
            # Defining a callable does not run its body in the enclosing scope.
            outer = views, active
            views, active = views.copy(), active.copy()
            for child in n.get_children():
                visit(child, n)
            views, active = outer
            return
        if kind in (K.IF_STMT, K.CONDITIONAL_OPERATOR):
            condition, branches = branch_parts(n)
            for child in condition:
                visit(child, n)
            # Both arms start from the state after evaluating the condition.
            before, previous = views, active
            joined = (before, previous) if len(branches) < 2 else None
            for i, branch in enumerate(branches):
                views, active = before.copy(), previous.copy()
                if i == 0 and condition and views:
                    narrow_inequality(condition[-1], branch)
                visit(branch, n, address, store)
                if definitely_exits(branch):
                    continue
                if kind == K.CONDITIONAL_OPERATOR and n.type.get_canonical().kind == T.POINTER:
                    # An arm can both change a pointer and yield a different
                    # pointer. Capture its result before joining the states.
                    conditional_origins.setdefault(n.hash, set()).update(origins(branch))
                if joined is None:
                    joined = views, active
                else:
                    # A union with no known write on one path is uncertain.
                    joined = merge(joined[0], views, set()), merge(joined[1], active, {None})
            views, active = joined or ({}, {})
            return
        pointer_use = None
        if kind == K.VAR_DECL:
            note_unused_address(n)
        if kind in (K.CXX_REINTERPRET_CAST_EXPR, K.CSTYLE_CAST_EXPR) or (
                kind == K.CXX_STATIC_CAST_EXPR and n.type.get_canonical().kind == T.POINTER):
            casts.append((n, parent))
        elif kind == K.CALL_EXPR and n.spelling == "operator=":
            # Clang models even an implicit record copy as an operator call.
            parts = list(n.get_children())
            if len(parts) == 3 and parts[1].spelling == "operator=":
                visit(parts[2], n)
                assign(parts[0], parts[2])
                visit(parts[0], n, store=True)
                return
        elif kind == K.UNARY_OPERATOR and not address and expression(n, source).startswith("*"):
            pointer_use = next(n.get_children()), PointerUse(n.location.line)
        elif target := update_target(n):
            # Read the operands before updating the index or base. Pointer
            # arithmetic preserves the cast but changes the pointee.
            for child in n.get_children():
                visit(child, n)
            assign(target, target)
            return
        elif kind == K.MEMBER_REF_EXPR:
            ref = n.referenced
            if ref and (ref.kind == K.FIELD_DECL or
                        (ref.kind == K.CXX_METHOD and not ref.is_static_method())):
                base = next((c for c in n.get_children() if c.kind.is_expression()), None)
                if base and base.type.get_canonical().kind == T.POINTER:
                    pointer_use = base, PointerUse(n.location.line, receiver=ref.kind == K.CXX_METHOD)
            if ref and ref.kind == K.FIELD_DECL:
                owner = ref.semantic_parent
                if owner.kind == K.UNION_DECL:
                    obj = member_base(n)
                    key = (obj, owner.hash)
                    # A store to u.pair.key can begin the lifetime of pair.
                    if obj and store:
                        active[key] = {(n.spelling, n.extent.end.offset, n.location.line)}
                    elif address:
                        # An escaped pointer could be an output argument. Taking
                        # an unused address alone cannot change the active member.
                        if n.hash not in unused_addresses:
                            active.pop(key, None)
                    elif other := [w for w in active.get(key, ()) if w and w[0] != n.spelling]:
                        old, pos, line = max(other, key=lambda w: w[1])
                        straight = len(active[key]) == 1 and not re.search(
                            rb"[{}]|\b(if|else|case|goto)\b", source[pos:n.extent.start.offset])
                        # Aggregate members can have a common initial sequence.
                        high = straight and ref.type.get_canonical().kind != T.RECORD
                        emit("HIGH" if high else "MEDIUM", "union", n.location.line,
                             f"{expression(n, source)} after write to {old} at line {line}")
                elif owner.kind in (K.STRUCT_DECL, K.CLASS_DECL) and ref.hash not in packed:
                    packed.add(ref.hash)
                    align = ref.type.get_align()
                    offset = ref.get_field_offsetof()
                    if align > 1 and offset > 0 and offset % (8 * align) and not ref.is_bitfield():
                        emit("MEDIUM", "alignment", n.location.line,
                             f"{owner.spelling}.{n.spelling} +{offset // 8:#x}, natural alignment {align}")
        elif kind == K.BINARY_OPERATOR:
            left, right = list(n.get_children())[:2]
            op = source[left.extent.end.offset:right.extent.start.offset].strip()
            if op == b"=":
                # The RHS can read the old active member or the old pointer.
                visit(right, n)
                assign(left, right)
                visit(left, n, store=True)
                return
            signed = n.type.get_canonical().kind in (T.INT, T.LONG, T.LONGLONG)
            if op in (b"<<", b">>"):
                width = 8 * n.type.get_canonical().get_size()
                rr = expr_range(right, n.extent.start.offset)
                count_safe = width > 0 and rr is not None and 0 <= rr[0] and rr[1] < width
                if not count_safe:
                    emit("LOW", "shift-range", n.location.line, expression(n, source))
                elif signed and op == b"<<":
                    tr = type_range(n.type)
                    lr = expr_range(left, n.extent.start.offset)
                    if not (tr is not None and lr is not None and lr[0] >= 0 and (lr[1] << rr[1]) <= tr[1]):
                        emit("LOW", "signed-range", n.location.line, expression(n, source))
            elif signed and op == b"*" and (left.kind == K.INTEGER_LITERAL or right.kind == K.INTEGER_LITERAL):
                tr = type_range(n.type)
                lr = expr_range(left, n.extent.start.offset)
                rr = expr_range(right, n.extent.start.offset)
                mul_safe = False
                if tr is not None and lr is not None and rr is not None:
                    prods = (lr[0] * rr[0], lr[0] * rr[1], lr[1] * rr[0], lr[1] * rr[1])
                    mul_safe = tr[0] <= min(prods) and max(prods) <= tr[1]
                if not mul_safe:
                    emit("LOW", "signed-range", n.location.line, expression(n, source))
        elif kind == K.ARRAY_SUBSCRIPT_EXPR:
            base, index = list(n.get_children())[:2]
            text = expression(n, source)
            sub = expression(index, source)
            if not address:
                positive = sub.isdigit() and int(sub) > 0
                pointer_use = base, PointerUse(n.location.line, text, positive)
            extent = next((b.type.get_canonical().get_array_size() for b in (base, *base.get_children())
                           if b.type.get_canonical().kind == T.CONSTANTARRAY), -1)
            if extent > 0:
                # Clang treats some trailing array members as flexible arrays.
                if re.fullmatch(r"-?(?:0x[\da-fA-F]+|0|[1-9]\d*)[ulUL]*", sub):
                    value = int(sub.rstrip("uUlL"), 0)
                    one_past = value == extent and address
                    if not one_past and not 0 <= value < extent:
                        emit("HIGH", "bounds", n.location.line, f"{text}, capacity {extent}")
                else:
                    count = unwrap(index)
                    if (count.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR)
                            and count.spelling.endswith(("Count", "count", "Size", "size"))
                            and not bounds_guard(count, extent)):
                        emit("MEDIUM", "count-index", n.location.line, f"{text}, capacity {extent}")
        # Taking &p[i] or &*p computes an address without accessing the pointee.
        address = (address and kind in (K.UNEXPOSED_EXPR, K.PAREN_EXPR)) or (
            kind == K.UNARY_OPERATOR and expression(n, source).startswith("&"))
        for c in n.get_children():
            # Writing u.value.x or u.array[i] starts the subobject lifetime.
            # Writing u.ptr->x or u.ptr[i] reads the pointer instead.
            subobject = store and (
                kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR)
                or (kind == K.MEMBER_REF_EXPR and c.type.get_canonical().kind == T.RECORD)
                or (kind == K.ARRAY_SUBSCRIPT_EXPR and c == base
                    and unwrap(c).type.get_canonical().kind == T.CONSTANTARRAY))
            visit(c, n, address, subobject)
            # Evaluate any pointer-producing subexpression before consuming
            # its value, including the selected arm of a conditional.
            if pointer_use and c == pointer_use[0]:
                access(*pointer_use)
        if kind == K.VAR_DECL and n.type.get_canonical().kind == T.POINTER:
            initial = next((c for c in n.get_children() if c.kind.is_expression()), None)
            if initial:
                views[(n.hash,)] = stored_origins(n, initial)

    if fn.kind != K.FUNCTION_TEMPLATE:
        visit(fn, fn)
    else:
        # Inspect template bodies separately from their parameter declarations.
        for child in fn.get_children():
            if child.kind == K.COMPOUND_STMT:
                visit(child, fn)
    for cast, parent in casts:
        check_cast(cast, parent, expression(cast, source), emit, uses.get(cast.hash), root)
    for view, initial in member_views.items():
        if view in uses and uses[view].positive:
            emit("HIGH", "member-index", uses[view].line,
                 f"{uses[view].subscript} from {expression(initial, source)} at line {initial.location.line}")


def parser_overlays(root):
    """Keep the original lines and give the AST checks the same bytes Clang saw."""
    overlays = {}
    for name, decl in FORWARD_DECLS.items():
        path = root / "decomp/include" / name
        if not path.exists():
            continue
        source = path.read_bytes()
        if name == "network/NetworkEventSNO.h":
            # The inline copy constructor in this header already needs the specialization.
            anchor = b"class NetReplicatedObject :"
            source = source.replace(anchor, (
                b"template<> FixedPoolListTU20<NetComponent *,2>::FixedPoolListTU20("
                b"const FixedPoolListTU20 &); " + anchor), 1)
        overlays[path] = source + b"\n" + decl.encode()
    return overlays


# VC9 accepts a copy constructor initializing five alternatives of one anonymous
# union. Declarations alone cannot express that in Clang. Retain every access
# as an assignment in the same order and on the same line, using the original
# union layout. Surface the nonportable initializer list as a separate finding.
MOOD_COPY = re.compile(
    rb"MoodEntryMeta::MoodEntryMeta\(const MoodEntryMeta &rhs\)\s*"
    rb": m_paramsA\(rhs\.m_paramsA\)" +
    b"".join(rb"\s*, " + field + rb"\(rhs\." + field + rb"\)" for field in
             b"m_paramsB m_paramsC m_paramsD m_paramsE mood_type weight is_fading_out is_finished name".split())
    + rb" \{\}")
MOOD_UNION = re.compile(rb"struct\s+MoodEntryMeta\s*\{\s*union\s*\{[^}]*\bm_paramsE\s*;")


def mood_assignments(match):
    head, initializers = match[0].split(b": ", 1)
    body = re.sub(rb"(\w+)\(rhs\.(\w+)\)", rb"\1=rhs.\2;", initializers)
    return head + b"{ " + body.replace(b", ", b"  ").replace(b"{}", b" }")


class Audit:
    def __init__(self, root, image, sizes, records):
        self.root = root.resolve()
        self.image, self.sizes, self.records = image, sizes, records
        self.starts = sorted(set(sizes) | set(records))
        self.findings = set()
        self.boundaries = []
        self.symbols = Counter()
        self.errors = Counter()
        self.seen = set()
        self.total = Counter()
        self.index = cx.Index.create()
        stub = self.root / "build/ub-audit-includes"
        self.args = FLAGS + ["-nostdinc", "-I" + str(stub), "-include", "stddef.h"]
        self.args.extend("-I" + str(self.root / p) for p in ("decomp/include", "types/include"))
        self.overlays = parser_overlays(self.root)
        self.headers = [(str(stub / name), "#pragma once\n" + body)
                        for name, body in PARSER_HEADERS.items()]
        self.stubs = {Path(name) for name, _ in self.headers}
        self.inputs = {}
        self.headers.extend((str(p), data) for p, data in self.overlays.items())
        self.union_initializers = {}
        fields = self.root / "symbols/fields.jsonl"
        if fields.exists():
            self.track_input(fields)
        self.refs = references(self.root, self.parse)

    def track_input(self, path):
        path = Path(os.path.normpath(path))
        if path in self.stubs or path in self.inputs:
            return
        if not path.is_relative_to(self.root) or path.resolve() != path:
            raise ValueError(f"unsupported audit dependency: {path}")
        self.inputs[path] = hashlib.sha256(path.read_bytes()).digest()

    def input_digest(self):
        """Bind raw source files and effective ledger inputs independently of checker rules."""
        digest = hashlib.sha256(b"UB inputs v1\0")
        for path in sorted(self.inputs, key=lambda p: p.relative_to(self.root).as_posix()):
            name = path.relative_to(self.root).as_posix()
            if hashlib.sha256(path.read_bytes()).digest() != self.inputs[path]:
                raise ValueError(f"audit input changed during scan: {name}")
            digest.update(name.encode("utf-8") + b"\0" + self.inputs[path])
        # Ignore the location of the private index. Only its address/size
        # pairs are consumed. Detector overlays are intentionally excluded.
        evidence = json.dumps([self.sizes, self.records], sort_keys=True, separators=(",", ":"))
        digest.update(b"\0ledgers\0" + evidence.encode("utf-8"))
        return digest.hexdigest()

    def parse(self, path):
        self.track_input(path)
        files = self.headers
        if path == self.root / "decomp/src/network/mood_loading_online_error.cpp":
            original = path.read_bytes()
            header = self.root / "decomp/include/network/MoodLoadingOnlineError.h"
            match = MOOD_COPY.search(original)
            if match and header.exists() and MOOD_UNION.search(header.read_bytes()):
                self.union_initializers[path] = original.count(b"\n", 0, match.start()) + 1
                source = MOOD_COPY.sub(mood_assignments, original, count=1)
                self.overlays[path] = source
                files = files + [(str(path), source)]
        tu = self.index.parse(str(path), self.args, unsaved_files=files)
        for include in tu.get_includes():
            self.track_input(Path(include.include.name))
        # Count every error, even in a previously scanned header, the prelude,
        # or a TU with no nodes in that file. Do not hide errors behind UB rules.
        for d in tu.diagnostics:
            if d.severity >= cx.Diagnostic.Fatal:
                raise ValueError(f"incomplete translation unit: {d}")
            if d.severity >= cx.Diagnostic.Error:
                location = Path(d.location.file.name) if d.location.file else path
                if location.is_relative_to(self.root):
                    location = location.relative_to(self.root)
                self.errors[location.as_posix()] += 1
        return tu

    def match(self, mark, fn):
        def emit(severity, rule, evidence):
            self.findings.add(Finding(severity, rule, mark.file, mark.line, address(mark.va), evidence))

        if mark.va in self.seen:
            emit("CRITICAL", "duplicate", "multiple source annotations")
        self.seen.add(mark.va)
        record = self.records.get(mark.va)
        self.symbols[check_symbol(mark, fn, record, emit)] += 1
        expected = self.sizes.get(mark.va)
        size = mark.size if mark.size is not None else expected
        if record:
            if size is None:
                emit("HIGH", "missing-size", "neither AOT nor override present")
                size = record["orig_size"]
            if (record["orig_size"] != size or record["compiled_size"] != size
                    or not record["exact"] or record["byte_diffs"]):
                emit("HIGH", "ledger", f"expected {size}, recorded {record['orig_size']}"
                     f"/{record['compiled_size']}, diffs {record['byte_diffs']}")
        idx = bisect_right(self.starts, mark.va)
        nxt = self.starts[idx] if idx < len(self.starts) else None
        row = check_bytes(mark, size, expected, nxt, self.image.read, emit)
        if row:
            self.boundaries.append(row)

    def scan_file(self, path, nodes, diagnostics):
        rel = path.relative_to(self.root).as_posix()
        source = self.overlays[path] if path in self.overlays else path.read_bytes()
        text = source.decode("utf-8", "replace")
        annotations = markers(rel, text)
        self.total[path.suffix] += 1
        self.total["annotations"] += len(annotations)
        self.total["overrides"] += sum(m.size is not None for m in annotations)
        functions = []
        layouts = []

        def collect(n):
            if n.kind in RECORDS and n.is_definition():
                layouts.append(n)
            elif n.kind in FUNCTIONS and n.is_definition():
                functions.append(n)
                return
            elif n.kind not in (K.NAMESPACE, K.LINKAGE_SPEC, K.UNEXPOSED_DECL):
                return
            for sub in n.get_children():
                collect(sub)

        for n in nodes:
            collect(n)
        functions.sort(key=lambda f: f.location.line)
        lines = [f.location.line for f in functions]
        ranges = []
        for i, mark in enumerate(annotations):
            pos = bisect_right(lines, mark.line)
            fn = None
            if pos < len(lines) and (i + 1 == len(annotations) or lines[pos] < annotations[i + 1].line):
                f = functions[pos]
                fn = Definition(lines[pos], f.extent.end.line, f.spelling,
                                f.mangled_name if f.kind != K.FUNCTION_TEMPLATE else "")
                ranges.append((mark.line, fn.end, mark.va))
            self.match(mark, fn)

        diagnosed_bounds = set()

        def emit(severity, rule, line, evidence):
            if rule == "bounds" and line in diagnosed_bounds:
                return
            va = next((v for start, end, v in ranges if start <= line <= end), None)
            if (rule == "count-index" and va == 0x00824A70
                    and evidence == "m_hiddenVehicles[m_hiddenVehicleCount], capacity 32"
                    and self.image.read(va + 0x3c, 13) == bytes.fromhex("8b8de40100003984cdec010000")):
                rule = "original-index"
                evidence += ", count load and scaled access at 0x00824AAC"
            self.findings.add(Finding(severity, rule, rel, line, address(va), " ".join(evidence.split())))

        if path in self.union_initializers:
            emit("MEDIUM", "union-init", self.union_initializers[path],
                 "MoodEntryMeta initializes five alternatives of one union")
        for d in diagnostics:
            rule = DIAGNOSTICS.get(d.option)
            if "arithmetic on a pointer to void" in d.spelling:
                rule = "void-arithmetic"
            if rule:
                level = "MEDIUM" if rule in ("alignment", "null-contract", "temporary-address") else "HIGH"
                emit(level, rule, d.location.line, d.spelling)
                if rule == "bounds":
                    diagnosed_bounds.add(d.location.line)
        checked = checked_layouts(nodes, source) if layouts else set()
        for n in layouts:
            check_layout(n, rel, source, self.refs[record_key(record_name(n))], checked, emit)
        # Clang offsets are byte offsets. Preserve them and physical line numbers
        # while excluding comments and example strings from guards and operators.
        masked = re.sub(rb"""//(?:\\\r?\n|[^\r\n])*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""",
                        lambda m: re.sub(rb"[^\r\n]", b" ", m[0]), source, flags=re.S)
        for f in functions:
            check_body(f, masked, emit, self.root)
        for line, s in enumerate(masked.decode("utf-8", "replace").splitlines(), 1):
            if not s.strip().startswith("#") and re.search(r"\b(?:__assume|DSF_ASSERT)\s*\(", s):
                emit("MEDIUM", "assume", line, s)

    def run(self):
        paths = sorted((self.root / "decomp/src").rglob("*.cpp"))
        headers = sorted((self.root / "decomp/include").rglob("*.h"))
        pending = set(paths + headers)
        for path in pending:
            self.track_input(path)
        # Inspect included header definitions in their real translation unit.
        # Parse a standalone header only if no source includes it.
        for path in paths + headers:
            if path not in pending:
                continue
            tu = self.parse(path)
            groups = defaultdict(list)
            groups[path] = []
            diagnostics = defaultdict(list)

            def group(n):
                if n.location.file and not n.location.is_in_system_header:
                    p = Path(n.location.file.name)
                    # A previously scanned wrapper can include a new header
                    # under different preprocessor conditions in this TU.
                    if n.kind in (K.NAMESPACE, K.LINKAGE_SPEC, K.UNEXPOSED_DECL):
                        if p in pending:
                            groups.setdefault(p, [])
                        for child in n.get_children():
                            group(child)
                    elif p in pending:
                        groups[p].append(n)

            for n in tu.cursor.get_children():
                group(n)
            for d in tu.diagnostics:
                if d.location.file:
                    diagnostics[Path(d.location.file.name)].append(d)
            for p, nodes in groups.items():
                self.scan_file(p, nodes, diagnostics[p])
                pending.remove(p)
        for va in self.records.keys() - self.seen:
            self.findings.add(Finding("HIGH", "missing-marker", "progress/matches.json", 1,
                                      address(va), self.records[va]["symbol"] or "no recorded symbol"))
        return self.result()

    def result(self):
        ordered = sorted(self.findings, key=lambda f: (LEVELS.index(f.severity), f.rule, f.file, f.line, f.evidence))
        counts = Counter(f.severity for f in ordered)
        return dict(sha256=self.image.sha256, input_digest=self.input_digest(),
                    coverage=dict(self.total), symbols=dict(self.symbols),
                    parse_errors=dict(self.errors), severity={s: counts[s] for s in LEVELS},
                    findings=[asdict(f) for f in ordered],
                    boundaries=sorted(self.boundaries, key=lambda row: row["va"]))



def inventory(result):
    for level in LEVELS:
        counts = Counter(f["rule"] for f in result["findings"] if f["severity"] == level)
        detail = ", ".join(f"{k} {v}" for k, v in sorted(counts.items()))
        yield f"{level} {result['severity'][level]}  {detail}".rstrip()


def markdown(result):
    """Generate the reproducible evidence appendix, including every SIZE row."""
    cov = result["coverage"]
    rows = result["boundaries"]
    tables = [r["table"] for r in rows if r["table"]]
    targets = sum(4 * t["targets"] for t in tables)
    maps = sum(t["map_bytes"] for t in tables)
    align = sum(t["alignment"] for t in tables)
    lines = ["## Offline audit evidence", "",
             f"Executable SHA-256 `{result['sha256']}`", "",
             f"Examined {cov.get('.cpp', 0)} sources, {cov.get('.h', 0)} headers and "
             f"{cov.get('annotations', 0)} markers. Read {len(rows)} of {cov.get('overrides', 0)} overrides. "
             f"Clang reported {sum(result['parse_errors'].values())} errors in {len(result['parse_errors'])} files.", "",
             "```text", *inventory(result), "```", "",
             "### Findings by severity", "",
             "Locations below are relative to `decomp/` unless stated otherwise. "
             "The layout index groups unchecked records by file. JSON includes individual record names and offsets.", ""]
    for severity in LEVELS:
        findings = [f for f in result["findings"] if f["severity"] == severity
                    and f["rule"] not in ("unchecked-layout", "jump-table")]
        if not findings:
            continue
        lines.extend([f"#### {severity}", "", "| Rule | Location | VA | Evidence |",
                      "| --- | --- | --- | --- |"])
        for f in findings:
            location = f["file"].removeprefix("decomp/")
            evidence = f["evidence"].replace("|", r"\|").replace("`", "'")
            lines.append(f"| {f['rule']} | `{location}:{f['line']}` | {f['va'] or '-'} | `{evidence}` |")
        lines.append("")
    unchecked = defaultdict(list)
    for f in result["findings"]:
        if f["rule"] == "unchecked-layout":
            unchecked[f["file"]].append(str(f["line"]))
    if unchecked:
        lines.extend(["### Unchecked layouts (LOW)", "",
                      "These types have a field at offset 16 or beyond, or a multi-byte filler, "
                      "and no recognized size or offset assertion in the same file.", "",
                      "| File | Definition lines |", "| --- | --- |"])
        for path, numbers in sorted(unchecked.items()):
            lines.append(f"| `{path.removeprefix('decomp/')}` | {', '.join(numbers)} |")
        lines.append("")
    lines.extend(["### Override boundaries", "",
                  f"{len(tables)} referenced tables contain {targets} bytes of targets, "
                  f"{maps} bytes of index maps and {align} bytes of observed alignment. "
                  "The table column gives offset, target count, map bytes and alignment in that order. "
                  "The gap is the distance from the end of SIZE to the next indexed start. "
                  "Pad counts consecutive CC or 90 bytes at the beginning of that gap. "
                  "Byte windows stop at the next indexed start. Lengths are decimal.", "",
                  "| VA | Source | SIZE | AOT | Next | Gap | Pad | Last bytes / following bytes | Table |",
                  "| --- | --- | ---: | ---: | --- | ---: | ---: | --- | --- |"])
    for row in rows:
        t = row["table"]
        tab = f"+{t['offset']}, {t['targets']}, {t['map_bytes']}, {t['alignment']}" if t else "-"
        gap = row["delta"] - row["size"] if row["delta"] is not None else "-"
        lines.append(f"| {row['va']} | `{row['file'].removeprefix('decomp/src/')}:{row['line']}` "
                     f"| {row['size']} | {row['aot'] or '-'} | {row['next'] or '-'} | {gap} | {row['padding']} "
                     f"| `{row['tail']} / {row['after'] or '-'}` | {tab} |")
    if result["parse_errors"]:
        lines.extend(["", "### Partial Clang parses", "",
                      "Recoverable errors can suppress diagnostics. Counts by file follow.", ""])
        lines.extend(f"- `{p}` ({count})" for p, count in sorted(result["parse_errors"].items()))
    return "\n".join(lines)


def _read_address(value, where):
    try:
        return int(quality._evidence_va(value), 16)
    except ValueError as exc:
        raise ValueError(f"{where}: invalid address {value!r}") from exc


def _check_addresses(row, base, where, va=None):
    if "va" in row:
        declared = _read_address(row["va"], f"{where} VA")
        if va is not None and declared != va:
            raise ValueError(f"{where}: inconsistent VA")
        va = declared
    if va is not None and va < base:
        raise ValueError(f"{where}: VA below image base")
    if "rva" in row:
        absolute = base + _read_address(row["rva"], f"{where} RVA")
        if absolute >= 1 << 32 or (va is not None and absolute != va):
            raise ValueError(f"{where}: inconsistent RVA")


def _function_rows(path, label, base):
    rows = quality._function_map(quality.read_json(path), label)
    if not rows:
        raise ValueError(f"empty {label} function map")
    for key, row in rows.items():
        if not isinstance(row, dict):
            raise ValueError(f"invalid {label} entry {key}")
        va = int(key, 16)
        _check_addresses(row, base, f"{label} {key}", va)
        yield va, row


def _function_size(row, field, va):
    size = row.get(field)
    if type(size) is not int or size <= 0 or va + size > 1 << 32:
        raise ValueError(f"{address(va)}: invalid {field}")
    return size


def _check_progress(va, row):
    original = _function_size(row, "orig_size", va)
    if (not isinstance(row.get("file"), str) or not row["file"].strip()
            or type(row.get("exact")) is not bool or "symbol" not in row or "byte_diffs" not in row):
        raise ValueError(f"invalid progress record {address(va)}")
    # landing_gate --allow-partial can record a missing COFF procedure.
    # Keep the original evidence intact for the missing-coff/ledger findings.
    if (not row["exact"] and row["symbol"] is None and row["byte_diffs"] is None
            and quality._matches_int(row.get("compiled_size"), 0)):
        return
    compiled = _function_size(row, "compiled_size", va)
    diffs = row["byte_diffs"]
    if (not isinstance(row["symbol"], str) or not row["symbol"].strip()
            or type(diffs) is not int or not 0 <= diffs <= max(original, compiled)):
        raise ValueError(f"invalid progress symbol or byte_diffs {address(va)}")


def _check_layout_inputs(root, base):
    db = root / "symbols/fields.jsonl"
    headers = (root / "types/include").glob("*.h")
    if not db.is_file() or not any(quality.mask(p.read_text(encoding="utf-8-sig", errors="replace"))[0].strip()
                                   for p in headers if p.is_file()):
        raise ValueError("missing layout evidence")
    found = False
    with db.open(encoding="utf-8") as stream:
        for line, raw in enumerate(stream, 1):
            if not raw.strip():
                continue
            where = f"symbols/fields.jsonl:{line}"
            try:
                row = json.loads(raw, object_pairs_hook=quality._unique_fields)
            except ValueError as exc:
                raise ValueError(f"{where}: {exc}") from exc
            if not isinstance(row, dict):
                raise ValueError(f"{where}: expected a field record")
            if row.get("build", "pc-1.04") != "pc-1.04":
                continue
            # Composite fields can have null anchors. Many fields share one VA.
            if row.get("va") is not None or row.get("rva") is not None:
                _check_addresses(row, base, where)
            offset = row.get("offset")
            if isinstance(offset, str):
                if not re.fullmatch(r"0[xX][0-9a-fA-F]{1,8}|0|[1-9][0-9]{0,9}", offset):
                    raise ValueError(f"{where}: invalid field offset {offset!r}")
                offset = int(offset, 0)
            size = row.get("size", 0)
            if (any(not isinstance(row.get(k), str) or not row[k].strip() for k in ("struct_name", "name"))
                    or type(offset) is not int or not 0 <= offset < 1 << 32
                    or type(size) is not int or size < 0 or offset + size > 1 << 32):
                raise ValueError(f"{where}: invalid field record")
            found = True
    if not found:
        raise ValueError("no pc-1.04 field evidence")


def run(root, exe, aot):
    manifest = quality.read_json(root / "builds/pc-1.04.json")
    if (not isinstance(manifest, dict) or not isinstance(manifest.get("sha256"), str)
            or not re.fullmatch(r"[0-9a-fA-F]{64}", manifest["sha256"])):
        raise ValueError("invalid pc-1.04 SHA-256")
    pe = manifest.get("pe", {})
    if not isinstance(pe, dict):
        raise ValueError("invalid pc-1.04 PE metadata")
    base = _read_address(pe.get("image_base", "0x00400000"), "pc-1.04 image base")
    sizes = {va: _function_size(row, "size", va) for va, row in _function_rows(aot, "AOT", base)}
    records = dict(_function_rows(root / "progress/matches.json", "progress", base))
    for va, row in records.items():
        _check_progress(va, row)
    _check_layout_inputs(root, base)
    image = Image(exe, manifest["sha256"])
    audit = Audit(root, image, sizes, records)
    result = audit.run()
    if not result["coverage"].get(".cpp") or not result["coverage"].get(".h"):
        raise ValueError("expected both source and header files")
    if not result["coverage"].get("annotations"):
        raise ValueError("no function annotations")
    return result


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--exe", type=Path, default=EXE)
    parser.add_argument("--aot", type=Path, default=AOT)
    parser.add_argument("--check", action="store_true", help="return 1 for CRITICAL/HIGH findings or parse errors")
    output = parser.add_mutually_exclusive_group()
    output.add_argument("--json", action="store_true", help="print full structured results")
    output.add_argument("--markdown", action="store_true", help="print Markdown evidence appendix")
    args = parser.parse_args(argv)
    try:
        result = run(ROOT, args.exe, args.aot)
    except (OSError, ValueError, KeyError, pefile.PEFormatError, cx.TranslationUnitLoadError) as exc:
        parser.error(str(exc))
    severe = result["severity"]["CRITICAL"] + result["severity"]["HIGH"]
    if args.json:
        print(json.dumps(result, indent=2))
    elif args.markdown:
        print(markdown(result))
    else:
        print("Coverage", result["coverage"], "COFF", result["symbols"])
        print("Verified PE ranges for", len(result["boundaries"]), "overrides")
        print("Clang parse errors", sum(result["parse_errors"].values()), "in", len(result["parse_errors"]), "files")
        print(*inventory(result), sep="\n")
        for f in result["findings"][:severe]:
            print(f"{f['severity']} {f['rule']} {f['file']}:{f['line']} {f['va'] or '-'} {f['evidence']}")
    return int(args.check and (severe > 0 or bool(result["parse_errors"])))


if __name__ == "__main__":
    sys.exit(main())
