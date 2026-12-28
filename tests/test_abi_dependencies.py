"""Offline ABI include discovery and citation boundaries."""
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_abi_signatures as abi
from abi_inputs import citation_path, input_digest


class ABIDependencyTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        self.write("symbols/functions.jsonl")
        self.write("symbols/fields.jsonl")

    def write(self, name, contents=b""):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(contents)
        return path

    def test_transitive_root_headers_and_arbitrary_include_names(self):
        self.write("decomp/src/a.cpp", b'#include "config.h"\nRESULT f();\n')
        self.write("decomp/src/b.cpp", b"int f();\n")
        headers = [
            self.write("config.h", b'#pragma once\n#include <project/nested/detail.hh>\n'),
            self.write("project/nested/detail.hh", b'#include "../types.def"\n'),
            self.write("project/types.def", b'#include "config.h"\n#include "result"\n'),
            self.write("project/result", b"#define RESULT double\n"),
        ]
        report = abi.audit_repository(self.root)
        self.assertEqual(report["codes"], {"return": 1})
        digest = report["input_digest"]
        for path in headers:
            with self.subTest(path=path):
                data = path.read_bytes()
                path.write_bytes(data + b"// changed\n")
                self.assertNotEqual(input_digest(self.root), digest)
                path.write_bytes(data)
        headers[-1].write_bytes(b"#define RESULT int\n")
        self.assertEqual(abi.audit_repository(self.root)["codes"], {})

    def test_new_higher_priority_include_and_removal(self):
        self.write("decomp/src/sub/unit.cpp", b'#include "api.def"\n')
        digest = input_digest(self.root)
        for name in ("api.def", "types/include/api.def", "decomp/include/api.def", "decomp/src/sub/api.def"):
            with self.subTest(name=name):
                path = self.write(name, b"void f();\n")
                added = input_digest(self.root)
                self.assertNotEqual(added, digest)
                path.unlink()
                self.assertEqual(input_digest(self.root), digest)
                path.touch()
                digest = input_digest(self.root)

    def test_nested_quote_can_be_shadowed_beside_an_earlier_includer(self):
        self.write("decomp/src/sub/unit.cpp", b'#include <api/wrapper.hh>\nRESULT f();\n')
        self.write("decomp/src/other.cpp", b"int f();\n")
        self.write("decomp/include/api/wrapper.hh", b'#include "detail/inner"\n')
        self.write("decomp/include/api/detail/inner", b'#include "result.def"\n')
        self.write("result.def", b"#define RESULT int\n")
        original = abi.audit_repository(self.root)
        self.assertEqual(original["codes"], {})
        self.write("decomp/src/sub/result.def", b"#define RESULT double\n")
        self.assertNotEqual(input_digest(self.root), original["input_digest"])
        self.assertEqual(abi.audit_repository(self.root)["codes"], {"return": 1})

    def test_dot_filenames_and_header_named_directories(self):
        for directory in ("decomp/src/not.cpp", "decomp/include/not.h", "types/include/sub.hpp"):
            (self.root / directory).mkdir(parents=True)
        paths = [self.write(name, b"void f();\n") for name in
                 ("decomp/src/.cpp", "decomp/include/.h", "types/include/.h")]
        report = abi.audit_repository(self.root)
        for key in ("translation_units", "headers", "portable_headers"):
            self.assertEqual(report["counts"][key], 1)
        for path in paths:
            self.assertEqual(citation_path(self.root, path.relative_to(self.root).as_posix()), path)
            path.write_bytes(b"void g();\n")
            self.assertNotEqual(input_digest(self.root), report["input_digest"])
            path.write_bytes(b"void f();\n")

    def test_citations_must_be_canonical_audited_files(self):
        self.write("decomp/include/a.h")
        self.write("decomp/include/a.def")
        self.write("decomp/src/a.h")
        (self.root / "types/include/dir.h").mkdir(parents=True)
        for name in ("decomp/include/../include/a.h", "decomp/include//a.h", "decomp/include/./a.h",
                     "decomp/include/a.h:stream.h", r"decomp/include\a.h", "decomp/include/a.def",
                     "decomp/src/a.h", "types/include/dir.h", "decomp/include/absent.h", "symbols/fields.jsonl"):
            with self.subTest(name=name), self.assertRaises(ValueError):
                citation_path(self.root, name)

    def test_ignored_directories_and_unrelated_projects_are_not_walked(self):
        self.write("decomp/src/unit.cpp", b'#include <external/api.hh>\n')
        self.write("external/api.hh")
        digest = input_digest(self.root)
        for prefix in ("work", "build", "decomp/src/work", "decomp/include/build", "other", "external/other"):
            self.write(f"{prefix}/unrelated.h", b"void ignored();\n")
        iterdir = Path.iterdir

        def checked(path):
            self.assertIn(path.relative_to(self.root).as_posix(), {"decomp/src", "decomp/include"})
            return iterdir(path)

        with patch.object(Path, "iterdir", checked):
            self.assertEqual(input_digest(self.root), digest)

    def test_include_splicing_probes_and_relative_lookup(self):
        self.write("decomp/src/unit.cpp", b'\xef\xbb\xbf#inc\\\nlude /* header */ "../../config"\n'
                                          b'#if __has_include(<optional>)\n#endif\n')
        self.write("config", b"#define ENABLE 1\n")
        digest = input_digest(self.root)
        self.write("config", b"#define ENABLE 0\n")
        changed = input_digest(self.root)
        self.assertNotEqual(changed, digest)
        self.write("optional")
        self.assertNotEqual(input_digest(self.root), changed)

    def test_unsupported_include_lookup_fails_closed(self):
        for directive in (b"#include GENERATED_NAME\n", b'#include "work/generated.h"\n',
                          b'#include "/outside/config.h"\n', b'#include "../../../outside.h"\n'):
            self.write("decomp/src/unit.cpp", directive)
            with self.subTest(directive=directive), self.assertRaises(ValueError):
                input_digest(self.root)

    def test_portable_names_and_newlines_preserve_lf_cr_splices(self):
        contents = b"// comment\\\n\nvoid f();\n"
        self.write("decomp/src/unit.cpp", b'#include "sub/fragment"\n')
        path = self.write("sub/fragment", contents)
        digest = input_digest(self.root)
        other = self.root / "other"
        for name in ("symbols/functions.jsonl", "symbols/fields.jsonl", "decomp/src/unit.cpp", "sub/fragment"):
            self.write("other/" + name, (self.root / name).read_bytes().replace(b"\n", b"\r\n"))
        self.assertEqual(input_digest(other), digest)
        path.write_bytes(contents.replace(b"\\\n\n", b"\\\n\r"))
        self.assertNotEqual(input_digest(self.root), digest)

    def test_untracked_clang_input_and_changes_block_publication(self):
        self.write("decomp/src/unit.cpp", b'#include "config.h"\n')
        config = self.write("config.h", b"void f();\n")
        extra = self.write("extra.def")
        with self.assertRaisesRegex(ValueError, "Untracked ABI include"):
            input_digest(self.root, observed_includes=[extra])
        scan = abi.Audit.scan

        def mutate(audit, root):
            scan(audit, root)
            config.write_bytes(b"void changed();\n")

        output = self.root / "report.json"
        with patch.object(abi.Audit, "scan", mutate), self.assertRaisesRegex(ValueError, "ABI inputs changed"):
            abi.main(["--root", str(self.root), "--json", str(output)])
        self.assertFalse(output.exists())


if __name__ == "__main__":
    unittest.main()
