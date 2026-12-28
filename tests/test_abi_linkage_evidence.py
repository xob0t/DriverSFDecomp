"""Offline fixtures for python -B tests/test_abi_linkage_evidence.py."""
from contextlib import redirect_stderr, redirect_stdout
import hashlib
import io
import json
import sys
import tempfile
from pathlib import Path
import unittest
from unittest.mock import patch

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from abi_linkage_evidence import cpp_spelling, evidence, main, read_citations


def finding(code, name, detail="", sites=()):
    return dict(code=code, name=name, detail=detail, sites=list(sites), level="uncertain")


def call(symbol, base="0x00401000", status="verified", delta=4, **kwargs):
    obs = dict(kind="call", symbol=symbol, base=base, target=base, addend=0, status=status,
               relocation=20, file="p.cpp", function="0x00400000", va=f"0x{0x400000 + delta:08X}",
               source=".text", binding_scope="", owner_file="p.cpp", owner="_caller",
               owner_va="0x00400000", owner_scope="", owner_section=3, owner_offset=32)
    obs.update(kwargs)
    return obs


def reference(delta=4, target="0x00401000"):
    site = dict(section=3, section_offset=32 + delta, type=20)
    if target is not None:
        site.update(caller="0x00400000", offset=delta, target=target)
    return site


class EvidenceTests(unittest.TestCase):
    def test_citations_match_scanned_inventory_and_physical_lines(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            header = root / "types/include/f.h"
            header.parent.mkdir(parents=True)
            header.write_text("int x;\v\f\u2028\nvoid f();\n", encoding="utf-8")
            issue = finding("linkage", "f", sites=["types/include/f.h:2"])
            abi = dict(findings=[issue])
            self.assertEqual(read_citations(abi, root)["types/include/f.h"][1], "void f();")
            header.with_suffix(".def").write_text("void f();\n")
            issue["sites"] = ["types/include/f.def:1"]
            with self.assertRaisesRegex(ValueError, "citation"):
                read_citations(abi, root)

    def setUp(self):
        self.files = {"a.h": ['extern "C" {', "void f(int a);", "}", "extern void __cdecl f(int x);"]}
        self.f = finding("linkage", "f", sites=["a.h:2", "a.h:4"])
        owner = dict(name="_caller", binding="external", function=True, section=3, value=32)
        self.coff = dict(definitions=[owner], undefined={})
        self.link = dict(input_digest="cd" * 32, verifier_version=4)
        self.ci = dict(binary_sha256="AB" * 32, input_sha256="ef" * 32, relocation_evidence=self.link,
                       units=[dict(path="p.cpp", coff=self.coff)])
        self.audit = dict(summary=dict(sha256="ab" * 32), sites=[], **self.link)

    def pair(self):
        data = json.dumps(self.audit, indent=2).encode()
        self.link["report_sha256"] = hashlib.sha256(data).hexdigest()
        return data

    def report(self, *findings):
        return evidence(dict(findings=list(findings)), self.ci, self.pair(), self.files)

    def define(self, name, binding="external", path="p.cpp"):
        definition = dict(name=name, binding=binding, function=True, section=1, value=0)
        if path == "p.cpp":
            self.coff["definitions"].append(definition)
        else:
            self.ci["units"].append(dict(path=path, coff=dict(definitions=[definition], undefined={})))

    def add_transfer(self, symbol, base="0x00401000", status="verified"):
        delta = 4 + len(self.audit["sites"]) * 8
        self.coff["undefined"].setdefault(symbol, []).append(reference(delta, base))
        self.audit["sites"].append(call(symbol, base, status, delta))

    def test_full_spellings_exclude_overloads_and_other_scopes(self):
        self.add_transfer("_f")
        self.add_transfer("?f@@YAXM@Z")
        self.add_transfer("?f@C@@QAEXH@Z")
        self.coff["undefined"]["_f"].append(reference(28, None))
        self.define("?f@@YAXH@Z")
        self.audit["sites"].extend([call("_f", binding_scope="local"), dict(kind="global", symbol="_f")])
        self.ci["unresolved"] = {"_f": dict(evidence="unique_name_candidate", targets=[dict(landed_symbol="?f@@YAXH@Z")])}
        result = self.report(self.f)
        row = result["evidence"][0]
        self.assertEqual(row["exact"], ["_f"])
        self.assertEqual(row["definition_only"], ["?f@@YAXH@Z"])
        self.assertEqual(row["heuristic"], ["?f@@YAXM@Z"])
        self.assertNotIn("landed_targets", result["symbols"]["_f"])
        summary = result["summary"]["linkage"]
        self.assertEqual((summary["both"], summary["transfers_both"]), (1, 0))
        self.assertEqual(summary["C"]["undefined_sites"], 2)
        self.assertEqual(summary["C"]["joined_transfers"], 1)
        self.assertEqual(summary["C"]["unobserved_sites"], 1)
        self.assertEqual(summary["C++"]["definitions"], 1)
        self.assertEqual(summary["C++"]["joined_transfers"], 0)

    def test_str_catsafe_needs_the_independent_ci_site_even_with_a_cached_join(self):
        name = "Str_CatSafe"
        c, cpp = "_" + name, "?" + name + "@@YAXPADIPBD@Z"
        declaration = "void Str_CatSafe(char* dst, size_t n, const char* src);"
        self.files["a.h"] = ['extern "C" ' + declaration, declaration]
        f = finding("linkage", name, sites=["a.h:1", "a.h:2"])
        self.add_transfer(c)
        self.add_transfer(cpp)
        self.link["unresolved"] = {c: dict(joined_sites=1, sites=[
            dict(reference(), owner_file="p.cpp", comparison="agree", observations=[self.audit["sites"][0]])])}
        original = self.report(f)
        self.assertEqual(original["summary"]["linkage"]["transfers_both_one_base_all_verified"], 1)
        self.assertEqual(original["evidence"][0]["exact"], [cpp, c])
        other = {}
        self.ci["units"].append(dict(path="other.cpp", coff=dict(undefined=other)))
        for field, value in (("unit", "other.cpp"), ("section", 4), ("section_offset", 40), ("offset", 5),
                             ("caller", "0x00400010"), ("target", "0x00402000"), ("type", 6),
                             ("decoration", "_Other"), ("type", 20.0), ("section", 3.0)):
            with self.subTest(field=field):
                other.clear()
                refs = self.coff["undefined"] = {cpp: [reference(12)]}
                if field == "unit":
                    other[c] = [reference()]
                elif field == "decoration":
                    refs[value] = [reference()]
                    refs[c] = [reference(20)]
                else:
                    refs[c] = [dict(reference(), **{field: value})]
                result = self.report(f)
                entry, summary = result["evidence"][0], result["summary"]["linkage"]
                self.assertEqual(entry["coverage"], "C++_only")
                self.assertEqual(entry["exact"], [cpp])
                self.assertEqual(entry["unjoined"], [c])
                self.assertEqual(entry["transfer_sides"], ["C++"])
                self.assertEqual(summary["transfers_both_one_base_all_verified"], 0)
                self.assertEqual(summary["C"]["spellings"], 0)
                self.assertEqual(summary["C"]["unjoined_spellings"], 1)
                self.assertEqual(summary["C"]["joined_sites"], 0)
                self.assertEqual(summary["C"]["unjoined_observations"], 1)
                self.assertEqual(result["symbols"][c]["unjoined"][0]["base"], "0x00401000")

    def test_one_valid_site_does_not_promote_other_observations_of_the_same_spelling(self):
        self.add_transfer("_f")
        self.add_transfer("?f@@YAXH@Z")
        self.audit["sites"].append(call("_f", "0x00402000", delta=20))
        self.coff["undefined"]["_f"].append(reference(20))
        result = self.report(self.f)
        summary = result["summary"]["linkage"]
        self.assertEqual(summary["transfers_both"], 1)
        self.assertEqual(summary["transfers_both_one_base_all_verified"], 0)
        self.assertEqual(summary["symbols"]["joined_transfers"], 2)
        self.assertEqual(summary["symbols"]["unjoined_observations"], 1)
        self.assertEqual(result["evidence"][0]["bases"], ["0x00401000"])
        unjoined, = result["symbols"]["_f"]["unjoined"]
        self.assertEqual((unjoined["reason"], unjoined["base"]), ("target_mismatch", "0x00402000"))

    def test_empty_ambiguous_partial_and_dir32_records_cannot_support_a_variant(self):
        for refs in ([], [{}], [dict(reference(), type=6)], [dict(reference(28), type=6)],
                     [reference(), reference()], [dict(reference(target=None), caller="0x00400000")]):
            with self.subTest(refs=refs):
                self.coff["undefined"] = {"_f": refs}
                for observations in ([], [call("_f")]):
                    self.audit["sites"] = observations
                    result = self.report(self.f)
                    self.assertEqual(result["evidence"][0]["exact"], [])
                    self.assertEqual(result["evidence"][0]["coverage"], "neither")
                    self.assertEqual(result["summary"]["linkage"]["C"]["joined_sites"], 0)
                    if observations:
                        self.assertEqual(len(result["symbols"]["_f"]["unjoined"]), 1)

    def test_verifier_identity_and_rel32_are_required_even_without_ci_recovery(self):
        self.coff["undefined"] = {"_f": [reference(target=None)]}
        for changes in (dict(owner_file="other.cpp"), dict(file="other.cpp"), dict(owner="_wrong"),
                        dict(owner_section=4), dict(owner_offset=0), dict(owner_scope="p.cpp"),
                        dict(function="0x00400001"), dict(va="0x00400003"), dict(va="0x003FFFFF"),
                        dict(owner_va=None), dict(source="table"), dict(relocation=6),
                        dict(target="0x00401001"), dict(binding_scope=None)):
            with self.subTest(changes=changes):
                self.audit["sites"] = [call("_f", **changes)]
                result = self.report(self.f)
                self.assertEqual(result["evidence"][0]["bases"], [])
                self.assertEqual(result["symbols"]["_f"]["transfers"], [])
                self.assertTrue(result["symbols"]["_f"]["unjoined"][0]["reason"])
                self.assertEqual(result["summary"]["linkage"]["C"]["unobserved_sites"], 1)

    def test_distinct_sites_and_repeated_observations_use_the_adjusted_base(self):
        self.coff["undefined"] = {"_f": [reference(), reference(12, None), reference(20, None)]}
        adjusted = call("_f", addend=4, target="0x00401004", status="failed")
        self.audit["sites"] = [adjusted, adjusted, call("_f", delta=12)]
        result = self.report(self.f)
        counts = result["summary"]["linkage"]["C"]
        self.assertEqual(counts["joined_transfers"], 3)
        self.assertEqual(counts["joined_sites"], 2)
        self.assertEqual(counts["unobserved_sites"], 1)
        self.assertEqual(counts["joined_status"], {"verified": 1, "failed": 2})
        self.assertEqual([r["observations"] for r in result["symbols"]["_f"]["references"]], [2, 1, 0])
        self.assertEqual(result["evidence"][0]["bases"], ["0x00401000"])
        self.assertIn("REL32", result["transfer_kind"])
        self.assertNotIn("calls_both", result["summary"]["linkage"])

    def test_same_unit_enqueue_request_is_definition_only(self):
        name = "OnlineAccessManager::EnqueueRequest"
        sym = "?EnqueueRequest@OnlineAccessManager@@QAEXHP6AXHH@ZH@Z"
        detail = (f"void __thiscall {name}(int, void (*)(int, int), int)"
                  f" vs void __thiscall {name}(unsigned int, void*, unsigned int)")
        source = finding("parameter-type", name, detail)
        database = finding("symbol-placeholder", "0x00401000 " + name, "arg2 void (*)(int, int) vs void*")
        self.audit["sites"] = [call(sym, delta=d, evidence="same TU") for d in (4, 20)]
        self.define(sym, path="other.cpp")
        result = self.report(source, database)
        self.assertEqual(len(result["symbols"][sym]["unjoined"]), 2)
        self.assertEqual(result["symbols"][sym]["same_unit_transfers"], [])
        self.define(sym)
        result = self.report(source, database)
        counts = result["summary"]["source_pointer"]["symbols"]
        self.assertEqual(counts["verifier_observations"], 2)
        self.assertEqual(counts["same_unit_transfers"], 2)
        self.assertEqual(counts["joined_transfers"], 0)
        self.assertEqual(counts["unjoined_observations"], 0)
        self.assertEqual(counts["undefined_sites"], 0)
        self.assertEqual(result["evidence"][0]["definition_only"], [sym])
        self.assertEqual(result["evidence"][0]["exact"], [])
        self.assertEqual(result["evidence"][1]["transfers_to_cited_va"], [])
        self.assertEqual(result["symbols"][sym]["same_unit_transfers"], self.audit["sites"])
        self.coff["undefined"] = {sym: [reference()]}
        row = self.report(source)["symbols"][sym]
        self.assertEqual(row["transfers"], [])
        self.assertEqual(len(row["same_unit_transfers"]), 1)
        self.assertEqual(row["unjoined"][0]["reason"], "same_unit_mismatch")

    def test_no_invented_evidence_for_missing_or_unsupported_sites(self):
        self.files["a.h"].append("extern void f(Mystery x);")
        self.f["sites"].extend(["a.h:5", "a.h:999", "missing:1"])
        self.define("_f", "static")
        original = [self.f, finding("alignment", "Other"), self.f]
        result = self.report(*original)
        self.assertEqual(result["findings"], original)
        self.assertEqual(list(result["evidence"]), [0, 2])
        counts = result["summary"]["linkage"]
        self.assertEqual((counts["unknown"], counts["unobserved"], counts["neither"]), (6, 4, 2))

    def test_nested_citations_cannot_borrow_global_spellings(self):
        cpp = "?f@@YAXH@Z"
        self.add_transfer("_f")
        self.add_transfer(cpp)
        for opening in ("namespace N {", "namespace {", "namespace N { // }", "namespace A { namespace B {",
                        'namespace N { extern "C" {', "struct C {", "void g() {"):
            with self.subTest(opening=opening):
                self.files["a.h"] = ['extern "C" void f(int);', opening, 'const char *s = "}";', "void f(int);"]
                row = self.report(finding("linkage", "f", sites=["a.h:1", "a.h:4"]))["evidence"][0]
                self.assertEqual(row["coverage"], "C_only")
                self.assertEqual(row["sides"][1]["spelling"], "unknown")
                self.assertEqual(row["heuristic"], [cpp])
                self.assertEqual(row["transfer_sides"], ["C"])

    def test_mixed_render_state_overloads_stay_heuristic_even_at_one_verified_base(self):
        name = "RenderStateStack_PushLayerB"
        c, byte, integer = "_" + name, f"?{name}@@YAXE@Z", f"?{name}@@YAXH@Z"
        for symbol in (c, byte, integer):
            self.add_transfer(symbol)
        self.define(byte, path="provider.cpp")
        f = finding("linkage", name, sites=["a.h:1", "a.h:2", "a.h:3"])
        lines = [f'extern "C" void {name}(uint8_t layer);', f"extern void __cdecl {name}(unsigned char layer);",
                 f"void {name}(uint8_t val) {{"]
        self.files["a.h"] = lines
        result = self.report(f)
        row = result["evidence"][0]
        self.assertEqual(row["coverage"], "both")
        self.assertEqual(row["exact"], [byte, c])
        self.assertEqual(row["heuristic"], [integer])
        self.assertEqual(result["summary"]["linkage"]["C++"]["joined_transfers"], 1)
        for i in range(len(lines)):
            with self.subTest(changed_site=i):
                mutated = lines.copy()
                mutated[i] = mutated[i].replace("uint8_t", "int").replace("unsigned char", "int32_t")
                self.files["a.h"] = mutated
                result = self.report(f)
                row = result["evidence"][0]
                self.assertEqual(row["coverage"], "neither")
                self.assertEqual(row["exact"], [])
                self.assertEqual(row["heuristic"], sorted((c, byte, integer)))
                self.assertEqual(row["transfer_sides"], [])
                self.assertEqual(row["definition_sides"], [])
                self.assertEqual(row["bases"], [])
                self.assertEqual(row["sides"][i]["parameter_shape"], ["H"])
                self.assertEqual(result["summary"]["linkage"]["unknown"], 3)
                self.assertEqual(result["summary"]["linkage"]["transfers_both_one_base_all_verified"], 0)
                self.assertEqual(len(result["symbols"][integer]["transfers"]), 1)

    def test_c_decoration_does_not_make_other_parameter_lists_compatible(self):
        self.add_transfer("_f")
        self.add_transfer("?f@@YAXH@Z")
        for parameters in ("void", "int, int", "int, ...", "float", "int unsigned", "Mystery x", "int,", "..., int"):
            with self.subTest(parameters=parameters):
                self.files["a.h"][1] = f"void f({parameters});"
                row = self.report(self.f)["evidence"][0]
                self.assertNotIn("_f", row["exact"])
                self.assertEqual(row["sides"][0]["spelling"], "unknown")
                self.assertNotEqual(row["coverage"], "both")

    def test_pointer_constness_and_parameter_order_survive_normalization(self):
        self.add_transfer("_f")
        self.add_transfer("?f@@YAXPBDI@Z")
        self.files["a.h"][3] = "extern void f(const char* name, size_t len);"
        for parameters, coverage in (("const char *src, uint32_t n", "both"),
                                     ("char *src, uint32_t n", "neither"),
                                     ("uint32_t n, const char *src", "neither")):
            with self.subTest(parameters=parameters):
                self.files["a.h"][1] = f"void f({parameters});"
                self.assertEqual(self.report(self.f)["evidence"][0]["coverage"], coverage)

    def test_conflicting_failed_and_unproven_observations_survive(self):
        cpp = "?f@@YAXH@Z"
        self.add_transfer("_f", status="failed")
        self.add_transfer("_f", "0x00402000", "failed")
        self.add_transfer(cpp, status="unproven")
        result = self.report(self.f)
        self.assertEqual(result["evidence"][0]["bases"], ["0x00401000", "0x00402000"])
        counts = result["summary"]["linkage"]
        self.assertEqual(counts["multiple_bases"], 1)
        self.assertEqual(counts["C"]["joined_status"], {"failed": 2})
        self.assertEqual(counts["C++"]["joined_status"], {"unproven": 1})

    def test_c_decoration_erases_return_and_preserves_leading_underscore(self):
        self.files["a.h"] = ['extern "C" void _f(int);', 'extern "C" int _f(int);']
        self.add_transfer("__f")
        result = self.report(finding("linkage", "_f", sites=["a.h:1", "a.h:2"]))
        self.assertEqual(result["summary"]["linkage"]["exact"], 2)
        self.assertEqual(result["summary"]["linkage"]["C"]["undefined_sites"], 1)
        self.assertEqual(cpp_spelling("f", "int", "char*, size_t, const char*, ..."), "?f@@YAHPADIPBDZZ")

    def test_callback_spelling_and_alias_are_separate(self):
        typed = "?PostEvent@AudioEmitter@@QAEIIP6AXHPAX0@Z0I@Z"
        alias = "??$PostEvent@T@@"
        self.define(typed)
        self.add_transfer(alias)
        self.ci["resolved"] = {alias: dict(aliases=[dict(alias=alias, target=typed)])}
        detail = ("unsigned int __thiscall AudioEmitter::PostEvent(unsigned int, void (*)(int, void*, void*), void*, unsigned int)"
                  " vs unsigned int __thiscall AudioEmitter::PostEvent(unsigned int, void*, void*, unsigned int)")
        result = self.report(finding("placeholder", "AudioEmitter::PostEvent", detail))
        self.assertEqual(result["evidence"][0]["exact"], [])
        self.assertEqual(result["evidence"][0]["definition_only"], [typed])
        self.assertEqual(result["summary"]["source_pointer"]["unobserved"], 1)
        self.assertEqual(result["symbols"][typed]["transfers"], [])
        self.assertEqual(result["symbols"][alias]["transfers"], [dict(call(alias), section_offset=36)])
        args = ("unsigned int, CallbackTrackerList*, OnlineAccessManager*, "
                "void (OnlineAccessManager::*)(int) __attribute__((thiscall)), const char*, const char*, unsigned char")
        self.assertEqual(cpp_spelling("ErrorMessageManager::OpenConnectingAscii", "unsigned int", args, True),
                         "?OpenConnectingAscii@ErrorMessageManager@@QAEIIPAVCallbackTrackerList@@PAVOnlineAccessManager@@P83@AEXH@ZPBD3E@Z")

    def test_partial_database_differences_and_callback_names_are_hints(self):
        symbol = "?f@@YAXP6AXH@Z@Z"
        self.add_transfer(symbol)
        self.define(symbol, path="provider.cpp")
        result = self.report(finding("symbol-placeholder", "0x00401000 f", "arg1 void (*)(int) vs void*", ["provider.cpp:4"]),
                             finding("placeholder", "MyCallback", "int vs void*"))
        row = result["evidence"][0]
        self.assertEqual(row["exact"], [])
        for key in ("heuristic", "transfers_to_cited_va", "definitions_in_cited_files", "pointer_encoding_hint"):
            self.assertEqual(row[key], [symbol])
        self.assertEqual(result["evidence"][1]["group"], "source_callback_name")

    def test_identical_binary_and_inputs_do_not_allow_a_different_audit(self):
        original = self.pair()
        self.audit["sites"].append(call("_f"))
        for data in (original + b"\n", json.dumps(self.audit).encode()):
            with self.assertRaisesRegex(ValueError, "report_sha256"):
                evidence(dict(findings=[self.f]), self.ci, data, self.files)
        with self.assertRaisesRegex(ValueError, "audit bytes"):
            evidence(dict(findings=[self.f]), self.ci, self.audit, self.files)

    def test_integrated_ci_metadata_is_required(self):
        data = self.pair()
        for link, message in ((None, "relocation_evidence"), ({}, "report_sha256"),
                              (dict(self.link, report_sha256=""), "report_sha256"),
                              (dict(self.link, input_digest=None), "input_digest")):
            with self.subTest(link=link), self.assertRaisesRegex(ValueError, message):
                evidence(dict(findings=[]), dict(self.ci, relocation_evidence=link), data, self.files)

    def test_matching_audit_hash_cannot_override_digest_version_or_binary(self):
        self.link["input_digest"] = self.ci["input_sha256"]
        with self.assertRaisesRegex(ValueError, "input_digest"):
            self.report(self.f)
        self.link["input_digest"] = self.audit["input_digest"]
        self.link["verifier_version"] = 3
        with self.assertRaisesRegex(ValueError, "verifier_version"):
            self.report(self.f)
        self.link["verifier_version"] = 4
        self.audit["summary"]["sha256"] = "12" * 32
        with self.assertRaisesRegex(ValueError, "different binaries"):
            self.report(self.f)

    def test_missing_or_equal_invalid_input_digests_are_not_evidence(self):
        del self.audit["input_digest"]
        del self.link["input_digest"]
        with self.assertRaisesRegex(ValueError, "input_digest"):
            self.report(self.f)
        for bad in ("", "xy" * 32, "0", 42):
            self.audit["input_digest"] = self.link["input_digest"] = bad
            with self.subTest(bad=bad), self.assertRaisesRegex(ValueError, "input_digest"):
                self.report(self.f)

    def test_cli_requires_explicit_paths_and_rejects_changed_bytes_without_output(self):
        self.add_transfer("_f")
        self.add_transfer("?f@@YAXH@Z")
        self.f["sites"] = ["decomp/include/a.h:2", "decomp/include/a.h:5"]
        source = 'namespace N { } /* { */\nextern "C" void f(int);\n// }\n/* next */\nvoid f(int32_t);'
        files = {Path("abi.json"): json.dumps(dict(input_digest="a"*64, findings=[self.f])).encode(),
                 Path("reloc.json"): self.pair(), Path("ci.json"): json.dumps(self.ci).encode()}
        args = ["--abi", "abi.json", "--ci", "ci.json", "--audit", "reloc.json"]
        with patch("abi_linkage_evidence.input_digest", return_value="a"*64) as fingerprint, \
                patch.object(Path, "read_bytes", autospec=True, side_effect=files.__getitem__), \
                patch.object(Path, "is_file", return_value=True), patch.object(Path, "read_text", return_value=source):
            with redirect_stdout(io.StringIO()) as out:
                main(args + ["--json"])
            report = json.loads(out.getvalue())
            self.assertEqual(report["evidence"]["0"]["coverage"], "both")
            self.assertEqual(report["abi_input_digest"], "a"*64)
            self.assertEqual(report["report_sha256"], {
                name: hashlib.sha256(files[Path(path)]).hexdigest()
                for name, path in (("abi", "abi.json"), ("ci", "ci.json"), ("audit", "reloc.json"))})
            for digests, message in ((["b"*64], "stale"), (["a"*64, "b"*64], "changed")):
                fingerprint.side_effect = digests
                with redirect_stdout(io.StringIO()) as out, redirect_stderr(io.StringIO()) as err, \
                        self.assertRaises(SystemExit) as error:
                    main(args)
                self.assertEqual(error.exception.code, 2)
                self.assertEqual(out.getvalue(), "")
                self.assertIn(message, err.getvalue())
            fingerprint.side_effect = None
            files[Path("reloc.json")] += b"\r\n"
            for argv, message in ((args, "report_sha256"), (args[:-2], "--audit")):
                with redirect_stdout(io.StringIO()) as out, redirect_stderr(io.StringIO()) as err, \
                        self.assertRaises(SystemExit) as error:
                    main(argv)
                self.assertEqual(error.exception.code, 2)
                self.assertEqual(out.getvalue(), "")
                self.assertIn(message, err.getvalue())


if __name__ == "__main__":
    unittest.main()
