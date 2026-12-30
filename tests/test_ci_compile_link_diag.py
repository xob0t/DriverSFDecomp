"""Offline fixtures only. No MSVC installation, remote access or game files needed."""
from contextlib import redirect_stderr, redirect_stdout
from copy import deepcopy
import io
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import _ci_msvc as worker
import ci_compile_link_diag as ci


DEFINED = "?CompileFixture@@YAXXZ"
UNDEFINED = "?Read@Engine@@QAEHXZ"


def coff(selection=1, opcode=0xE8, kind=20, addend=0, defined=DEFINED, undefined=UNDEFINED,
         directive=b"", weak_ref=False):
    """Two COMDATs, one relocation, a weak alias and optional linker directives."""
    strings = bytearray(b"\0" * 4)

    def symbol(name, section, storage=2, typ=0, aux=0):
        offset = len(strings)
        strings.extend(name.encode() + b"\0")
        return struct.pack("<IIIhHBB", 0, offset, 0, section, typ, storage, aux)

    def section(name, size, ptr, rp, nrel):
        return struct.pack("<8sIIIIIIHHI", name, 0, 0, size, ptr, rp, 0, nrel, 0, 0x1000)

    start = 140 if directive else 100
    raw = struct.pack("<HHIIIHH", 0x14C, 3 if directive else 2, 0, start + 15 + len(directive), 9, 0, 0)
    raw += section(b".text", 5, start, start + 5, 1) + section(b".debug$F", 0, 0, 0, 0)
    if directive:
        raw += struct.pack("<8s8xIII4xH2xI", b".drectve", len(directive), start + 15, 0, 0, 0xA00)
    raw += struct.pack("<BIIIH", opcode, addend, 1, 7 if weak_ref else 3, kind) + directive
    raw += symbol(".text", 1, 3, aux=1) + struct.pack("<IHHIHB3x", 5, 1, 0, 42, 0, selection)
    raw += symbol(defined, 1, typ=0x20) + symbol(undefined, 0, typ=0x20)
    raw += symbol(".debug$F", 2, 3, aux=1) + struct.pack("<IHHIHB3x", 0, 0, 0, 0, 1, 5)
    raw += symbol("_local", 1, 3, 0x20)
    raw += symbol("_weak", 0, 105, aux=1) + struct.pack("<II10x", 2, 3)
    struct.pack_into("<I", strings, 0, len(strings))
    return raw + strings


class Image:
    class OPTIONAL_HEADER:
        ImageBase = 0x400000

    def __init__(self, operand):
        self.operand = operand

    def get_data(self, rva, size):
        if (rva, size) != (0x1000, 5):
            raise AssertionError("incorrect reference slice")
        return struct.pack("<BI", 0xE8, self.operand)


class ObjectTests(unittest.TestCase):
    def test_inventory(self):
        obj = worker.read_coff(coff())
        self.assertEqual([DEFINED, "_local"], [d["name"] for d in obj["definitions"]])
        self.assertEqual({UNDEFINED: [dict(section=1, section_offset=1, type=20)]}, obj["undefined"])
        self.assertEqual({"_weak": DEFINED}, obj["weak"])
        text, debug = obj["sections"]
        self.assertEqual(("NODUPLICATES", DEFINED, 5, 1),
                         (text["selection"], text["key"], text["size"], text["relocations"]))
        self.assertEqual(("ASSOCIATIVE", 1), (debug["selection"], debug["parent"]))

    def test_invalid_coff(self):
        with self.assertRaises(ValueError):
            worker.read_coff(coff()[:-10])

    def test_weak_external_relocation_and_alias_resolution(self):
        obj = worker.read_coff(coff(weak_ref=True))
        self.assertEqual(obj["undefined"]["_weak"], [dict(section=1, section_offset=1, type=20)])
        units = [dict(path="weak.cpp", coff=obj)]
        aliases = ci.alias_index(units)
        providers, _ = ci.symbol_index(units)
        target, chain = ci.resolve_alias("_weak", providers, aliases)
        self.assertEqual(target, providers[DEFINED])
        self.assertEqual(chain, [dict(alias="_weak", target=DEFINED, path="weak.cpp", kind="weak")])

    def test_alternate_chain_direct_definition_precedence_and_cycle(self):
        obj = worker.read_coff(coff(directive=b' /ALTERNATENAME:"_a"="_b" "-alternatename:_b=_a"\0'))
        aliases = ci.alias_index([dict(path="test.cpp", coff=obj)])
        self.assertIsNone(ci.resolve_alias("_a", {}, aliases)[0])
        providers = {"_a": [1], "_b": [2]}
        self.assertEqual(ci.resolve_alias("_a", providers, aliases), ([1], []))
        self.assertEqual(ci.resolve_alias("_a", {"_b": [2]}, aliases)[0], [2])

    def test_reference_targets_and_stale_bytes(self):
        matches = {DEFINED: dict(va="0x00401000", orig_size=5)}
        for kind, operand in [(20, 0x1003), (6, 0x00402008)]:
            obj = worker.read_coff(coff(kind=kind, addend=8), matches, Image(operand))
            self.assertEqual(obj["undefined"][UNDEFINED][0]["target"], "0x00402000")
        stale = worker.read_coff(coff(opcode=0x90), matches, Image(0x1003))
        self.assertNotIn("target", stale["undefined"][UNDEFINED][0])

    def test_comdat_selection_and_local_symbols(self):
        for first, second, collision in [(1, 1, True), (1, 2, True), (2, 2, False),
                                         (3, 3, False), (4, 4, True), (6, 6, False)]:
            units = [dict(path="a", coff=worker.read_coff(coff(first))),
                     dict(path="b", coff=worker.read_coff(coff(second, opcode=0x90)))]
            providers, _ = ci.symbol_index(units)
            self.assertEqual(list(providers), [DEFINED])
            self.assertEqual(ci.collision(providers[DEFINED]), collision)
        self.assertTrue(ci.collision([dict(binding="external")] * 2))
        self.assertFalse(ci.collision([dict(binding="common"), dict(binding="external")]))
        self.assertTrue(ci.collision([dict(binding="external", selection="SAME_SIZE", size=i)
                                      for i in (4, 8)]))

    def test_link_reconciles_names_and_fails_on_other_errors(self):
        log = ('a.obj : error LNK2005: "void f()" (?f@@YAXXZ) already defined in b.obj\n'
               'a.obj : error LNK2019: unresolved external symbol _foo referenced in function _main\n'
               'probe.dll : fatal error LNK1120: 1 unresolved externals')
        link = dict(exit=96, log=log)
        self.assertEqual([], ci.check_link(link, {"?f@@YAXXZ"}, {"_foo"}))
        self.assertTrue(ci.check_link(link, {"?f@@YAXXZ"}, {"_bar"}))
        self.assertTrue(ci.check_link(dict(exit=1, log="LINK : fatal error LNK1104: file"), {}, {}))


class PipelineTests(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        self.out = self.root / "reports"
        self.capture = self.root / "fixture.json"
        self.header = "decomp/include/sub/Test.h"
        self.tu = "decomp/src/sub/test.cpp"
        record = dict(file=self.tu, symbol=DEFINED, exact=True,
                      compiled_size=5, byte_diffs=0, fuzzy_pct=100, orig_size=5)
        for path, text in {
            self.header: "class Example { Missing *p; };\nASSERT_SIZE(Example, 4);\n",
            self.tu: '#include "sub/Test.h"\n',
            ci.CONFIG: json.dumps(dict(compiler={}, flags=[], sha256="ab")), ci.WORKER: "",
            "progress/matches.json": json.dumps(dict(functions={"0x00402000": record})),
            "symbols/functions.jsonl": json.dumps(dict(va="0x00403000", name="Engine_Read", kind="function")),
            "symbols/globals.jsonl": "", "symbols/vtables.jsonl": "",
            "builds/tu-atlas.jsonl": json.dumps(dict(start_va="0x00404000", end_va="0x00405000",
                                                      band_id="TU-01", category="middleware")),
        }.items():
            (self.root / path).parent.mkdir(parents=True, exist_ok=True)
            (self.root / path).write_text(text, encoding="utf8")
        self.batch = dict(input_sha256=ci.inputs(self.root)[2], analysis_sha256=ci.analysis_hashes(self.root), units=[
            dict(path=self.header, w3=dict(exit=0, log="", ms=3)),
            dict(path=self.tu, object="unit0001.obj", compile=dict(exit=0, log="", ms=4), w3=dict(exit=0, log="", ms=5),
                 coff=worker.read_coff(coff())),
        ], compiler={}, flags=[], binary_sha256="ab", link_flags=worker.LINK_FLAGS.copy(),
            link=dict(exit=96, ms=1, log=f"unit0001.obj : error LNK2001: unresolved external symbol {UNDEFINED}\n"
                                         "probe.dll : fatal error LNK1120: 1 unresolved externals"))

    def invoke(self, *args):
        self.capture.write_text(json.dumps(self.batch), encoding="utf8")
        with (patch.object(ci, "ROOT", self.root),
              patch.object(ci.subprocess, "run", side_effect=AssertionError("offline used SSH")),
              redirect_stdout(io.StringIO()), redirect_stderr(io.StringIO())):
            return ci.main(["--out", str(self.out), "--offline", str(self.capture), "--check", *args])

    def test_contradictory_results_do_not_supply_landed_symbols(self):
        path = self.root / "progress/matches.json"
        record = json.loads(path.read_bytes())["functions"]["0x00402000"]
        for change in (dict(exact="false"), dict(byte_diffs=1), dict(status="MISMATCH"), dict(symbol=" ")):
            with self.subTest(change=change):
                path.write_text(json.dumps(dict(functions={"0x00402000": dict(record, **change)})))
                self.assertFalse(ci.Knowledge(self.root).matched)

    def test_unresolved_classification(self):
        kb = ci.Knowledge(self.root)

        def refs(va):
            return {"other.cpp": [dict(target=va)]}

        for name, sites, category in [
            (UNDEFINED, refs("0x00402000"), "matched_va_mismatch"),
            (UNDEFINED, {}, "unmatched_native"),
            ("_external", refs("0x00404000"), "import"),
            ("__imp__Sleep@4", {}, "import"),
            ("?AnchorThing@@YAXXZ", {}, "synthetic"),
            ("?VSlot10@Menu@@UAEXXZ", {}, "synthetic"),
        ]:
            self.assertEqual(kb.unresolved(name, sites, {})["category"], category)
        self.assertEqual(kb.unresolved(UNDEFINED, {}, {})["targets"][0]["va"], "0x00403000")

    def test_import_ownership_needs_specific_evidence(self):
        for va in ("0x01224910", "0x00C28780"):
            self.assertEqual(ci.estimate_ownership("_label", "import", "unique_name_candidate",
                                                   [dict(va=va, band="TU-37")])[0], "unknown")
        kb = ci.Knowledge(self.root)
        kb.bands.append(dict(start_va="0x00C20000", end_va="0x00C30000",
                             band_id="TU-37", category="runtime-crt"))
        crt, middleware = "0x00C21000", "0x00404000"
        for name, target, owner in [
            ("__fltused", None, "external"),
            ("__imp__Sleep@4", None, "external"),
            ("_luaL_ref", None, "external"),
            ("?Play@AK@@YAXXZ", middleware, "external"),
            ("_memcpy", crt, "external"),
            ("?Other@std@@YAXXZ", crt, "external"),
            ("_GameAllocator_Free", crt, "unknown"),
            ("?Update@ZapComponentBase@@UAEXXZ", middleware, "unknown"),
            ("_memcpy", None, "unknown"),
        ]:
            with self.subTest(name=name, target=target):
                refs = {self.tu: [dict(target=target)] if target else []}
                record = kb.unresolved(name, refs, {})
                self.assertEqual(record["category"], "import")
                self.assertEqual(record["estimated_owner"], owner)

    def test_ownership_checks_all_targets_and_single_address_exceptions(self):
        kb = ci.Knowledge(self.root)
        engine, shared, handler = "0x00403000", "0x00598590", "0x01224910"
        data, table, unknown = "0x00F10000", "0x00F20000", "0x00F30000"
        kb.bands.append(dict(start_va=engine, end_va="0x00600000",
                             band_id="TU-09", category="reflections-engine"))
        kb.by_va.update({shared: dict(kind="function"), data: dict(kind="global"),
                         table: dict(kind="vtable")})
        for targets, owner, reason in [
            ([engine, data, table], "internal", "registered_engine_or_data"),
            ([engine, unknown], "unknown", "unregistered_target_outside_atlas"),
            (["0x00403100"], "unknown", "unregistered_target_in_atlas"),
            ([handler, handler], "external", "msvc_raise_handler"),
            ([handler, engine], "unknown", "unregistered_target_outside_atlas"),
            ([shared], "unknown", "shared_empty_return"),
            ([shared, engine], "internal", "registered_engine_or_data"),
            ([], "unknown", "unique_name_candidate"),
        ]:
            with self.subTest(targets=targets):
                record = kb.unresolved(UNDEFINED, {self.tu: [dict(target=t) for t in targets]}, {})
                self.assertEqual(record["category"], "unmatched_native")
                self.assertEqual((record["estimated_owner"], record["ownership_reason"]), (owner, reason))

    def test_landed_coverage_counts_sites_separately_from_names_and_pairs(self):
        landed, other = "0x00402000", "0x00403000"
        candidate = "?CompileFixture@@YAXH@Z"
        kb = ci.Knowledge(self.root)
        kb.by_va[landed] = dict(kind="function")
        kb.bands.append(dict(start_va=landed, end_va="0x00404000",
                             band_id="TU-01", category="reflections-engine"))
        first = self.batch["units"][1]
        first["coff"]["undefined"] = {
            "_same": [dict(target=landed), dict(target=landed)],
            "_partial": [dict(target=landed)],
            "_mixed": [dict(target=other), {}, dict(target=landed)],
            candidate: [{}], "__fltused": [],
        }
        second = dict(definitions=[], sections=[], undefined={
            "_same": [dict(target=landed)], "_partial": [{}], "__fltused": []})
        self.batch["units"].append(dict(first, path="b.cpp", object="b.obj", coff=second))
        lines = [f"{u['object']} : error LNK2001: unresolved external symbol {name}"
                 for u in self.batch["units"][1:] for name in u["coff"]["undefined"]]
        lines.append("probe.dll : fatal error LNK1120: 5 unresolved externals")
        self.batch["link"]["log"] = "\n".join(lines)
        with patch.object(ci, "Knowledge", return_value=kb):
            report = ci.analyze(self.root, self.batch)
        self.assertEqual(report["failures"], [])
        names, summary = report["unresolved"], report["summary"]
        self.assertEqual(summary["categories"], {"matched_va_mismatch": 4, "import": 1})
        self.assertEqual(summary["matched_evidence"], {"relocation": 3, "unique_name_candidate": 1})
        self.assertEqual(summary["estimated_ownership"], {
            "internal": dict(names=3, pairs=5, sites=8),
            "external": dict(names=1, pairs=2, sites=0),
            "unknown": dict(names=1, pairs=1, sites=1),
        })
        self.assertEqual(summary["unknown_reasons"], {"unique_name_candidate": 1})
        self.assertEqual(names[candidate]["targets"][0]["va"], landed)
        self.assertEqual(names[candidate]["coverage"], dict(status="name_only", sites=1,
                                                           sites_with_target=0, by_target={}))
        self.assertEqual(names["_same"]["coverage"]["by_target"], {landed: 3})
        self.assertEqual(names["_mixed"]["coverage"]["by_target"], {landed: 1, other: 1})
        self.assertEqual(summary["matched_coverage"], dict(names=4, sites=9, sites_with_target=6, by_status={
            "complete_single_target": dict(names=1, sites=3, sites_with_target=3),
            "partial": dict(names=1, sites=2, sites_with_target=1),
            "mixed": dict(names=1, sites=3, sites_with_target=2),
            "name_only": dict(names=1, sites=1, sites_with_target=0),
        }))
        md = ci.markdown(report)
        self.assertIn("| Internal | 3 | 5 | 8 |", md)
        self.assertIn("| Total | 5 | 8 | 9 |", md)
        self.assertIn("| Unique name candidate | 1 |", md)
        self.assertIn("| Total | 4 | 9 | 6 |", md)
        self.assertIn("1/2 sites with targets, estimated owner internal", md)
        self.assertIn("no recorded sites", md)

    def test_real_cross_tu_symbol_resolves(self):
        self.batch["units"].append(dict(path="b.cpp", object="b.obj", compile=dict(exit=0, log=""),
                                        w3=dict(exit=0, log=""), coff=dict(
                                            sections=[], undefined={}, definitions=[
                                                dict(binding="external", name=UNDEFINED, section=-1)])))
        self.batch["link"] = dict(exit=0, log="")
        report = ci.analyze(self.root, self.batch)
        self.assertIn(UNDEFINED, report["resolved"])
        self.assertEqual({}, report["unresolved"])
        self.assertEqual([], report["failures"])

    def test_template_alternatename_resolves_across_tus(self):
        alias = ("??$OpenConnectingAscii@VOnlineAccessManager@@@ErrorMessageManager@@"
                 "QAEIIPAVCallbackTrackerList@@PAVOnlineAccessManager@@P82@AEXH@ZPBD3E@Z")
        target = ("?OpenConnectingAscii@ErrorMessageManager@@"
                  "QAEIIPAVCallbackTrackerList@@PAVOnlineAccessManager@@P83@AEXH@ZPBD3E@Z")
        directive = f' /DEFAULTLIB:"libcpmt" /alternatename:{alias}={target} /DEFAULTLIB:"LIBCMT" '
        use = self.batch["units"][1]
        use["coff"] = worker.read_coff(coff(undefined=alias, directive=directive.encode()))
        self.batch["link"]["log"] = self.batch["link"]["log"].replace(UNDEFINED, alias)
        missing = ci.analyze(self.root, self.batch)
        self.assertEqual(list(missing["unresolved"]), [alias])
        self.assertEqual(missing["failures"], [])
        provider = worker.read_coff(coff(defined=target, undefined=DEFINED))
        self.batch["units"].append(dict(use, path="provider.cpp", object="provider.obj", coff=provider))
        self.batch["link"] = dict(exit=0, log="")
        result = ci.analyze(self.root, self.batch)
        self.assertEqual(result["failures"], [])
        self.assertEqual(result["unresolved"], {})
        resolved = result["resolved"][alias]
        self.assertEqual(resolved["referrers"], [self.tu])
        self.assertEqual(resolved["providers"][0]["path"], "provider.cpp")
        self.assertEqual(resolved["aliases"], [
            dict(alias=alias, target=target, path=self.tu, kind="alternatename")])

    def test_native_va_takes_precedence_over_std_and_mixed_targets(self):
        kb = ci.Knowledge(self.root)
        kb.bands.append(dict(start_va="0x00580000", end_va="0x005AA000",
                             band_id="TU-09", category="reflections-engine"))
        for targets in [["0x00598590"], ["0x00404000", "0x00598590"]]:
            refs = {self.tu: [dict(target=t) for t in targets]}
            result = kb.unresolved("?_Throw@std@@YAXABVexception@stdext@@@Z", refs, {})
            self.assertEqual(result["category"], "unmatched_native")
            self.assertEqual(result["evidence"], "relocation")
            self.assertEqual([t["va"] for t in result["targets"]], targets)
            self.assertEqual(result["targets"][-1]["band"], "TU-09")

    def test_missing_header_dependency_diagnosis(self):
        self.batch["units"][0]["w3"].update(exit=2, log="\n".join([
            self.header + "(1) : fatal error C1083: Cannot open include file: 'other.h'",
            self.header + "(1) : error C2143: syntax error : missing ';' before '*'",
            self.header + "(2) : error C4430: missing type specifier",
            self.header + "(1) : error C2079: 'Test::field' uses undefined class 'Other'",
        ]))
        self.assertEqual(1, self.invoke())
        report = json.loads((self.out / "report.json").read_bytes())
        self.assertEqual(1, report["summary"]["headers_failed"])
        self.assertEqual([m["dependency"] for m in report["units"][0]["w3"]["diagnostics"]],
                         ["missing_include", "forward_declaration", "macro_dependency", "incomplete_type"])
        self.assertIn("other.h", (self.out / "report.md").read_text(encoding="utf8"))

    def test_compile_failure_even_with_successful_warning_pass(self):
        tu = self.batch["units"][1]
        tu.pop("coff")
        tu["compile"].update(exit=2, log="bad.cpp(1) : error C3861: 'bad': identifier not found")
        self.batch["link"] = None
        self.assertEqual(1, self.invoke())
        self.assertIn("failed compile", (self.out / "report.md").read_text(encoding="utf8"))

    def test_link_checks_referrer_even_when_names_and_counts_match(self):
        link = self.batch["link"]
        line = link["log"].splitlines()[0]
        link["log"] += "\n" + line.replace("2001", "2019").replace("unit0001.obj", r"out\UNIT0001.OBJ")
        link["log"] += f" referenced in function {DEFINED}"
        self.assertEqual(self.invoke(), 0)
        report = json.loads((self.out / "report.json").read_bytes())
        self.assertEqual(report["link"]["unresolved_pairs"], 1)
        link["log"] = link["log"].replace("unit0001.obj", "b.obj").replace("UNIT0001.OBJ", "B.OBJ")
        self.assertEqual(self.invoke(), 1)
        report = json.loads((self.out / "report.json").read_bytes())
        self.assertIn("LINK missing unresolved pairs", report["failures"][0])
        self.assertIn("unknown object b.obj", report["failures"][1])

    def test_swapped_referrers_and_duplicate_object_labels(self):
        units = [dict(path=p + ".cpp", object=p + ".obj", coff={}) for p in "ab"]
        symbols = {"_a": dict(referrers=["a.cpp"]), "_b": dict(referrers=["b.cpp"])}
        link = dict(exit=1, log="a.obj : error LNK2001: unresolved external symbol _b\n"
                                "b.obj : error LNK2001: unresolved external symbol _a\n"
                                "probe.dll : fatal error LNK1120: 2 unresolved externals")
        findings = ci.check_link(link, {}, symbols, units)
        self.assertEqual(len(findings), 2)
        self.assertIn("missing unresolved pairs (2)", findings[0])
        units[1]["object"] = "A.obj"
        with self.assertRaisesRegex(ValueError, "duplicate link object"):
            ci.check_link(link, {}, symbols, units)

    def test_link_checks_both_ends_of_each_duplicate_even_with_unchanged_names(self):
        units = [dict(path=p + ".cpp", object=p + ".obj", coff={}) for p in "abcd"]
        entries = [dict(path=u["path"], binding="external") for u in units]
        duplicates = {"_f": entries[:3], "_g": entries[1:]}
        log = (r'out\B.OBJ : error LNK2005: "void f()" (_f) already defined in out\A.obj' "\n"
               "c.obj : error LNK2005: _f already defined in a.obj\n"
               "c.obj : error LNK2005: _g already defined in b.obj\n"
               "d.obj : error LNK2005: _g already defined in b.obj\n"
               "LINK : fatal error LNK1169: one or more multiply defined symbols found")

        def check(text):
            return ci.check_link(dict(exit=1, log=text), duplicates, {}, units)

        self.assertEqual(check(log), [])
        for before, after in (("c.obj : error LNK2005: _f", "d.obj : error LNK2005: _f"),
                              ("in a.obj", "in missing.obj"), ("in a.obj", "in c.obj"),
                              ("c.obj : error LNK2005: _f", "b.obj : error LNK2005: _f"),
                              ("in a.obj", "in d.obj"), ("error LNK2005: _f", "warning LNK2005: _f")):
            with self.subTest(after=after):
                self.assertIn("_f", "\n".join(check(log.replace(before, after))))
        for malformed in (log.replace("fatal error", "warning"), log + "\n" + log.splitlines()[-1]):
            with self.subTest(fatal=malformed.splitlines()[-1]):
                self.assertIn("LNK1169", "\n".join(check(malformed)))

    def test_link_strong_duplicates_must_agree_on_one_owner(self):
        units = [dict(path=p + ".cpp", object=p + ".obj", coff={}) for p in "abcd"]
        entries = [dict(path=u["path"], binding="external") for u in units]

        def check(edges):
            lines = [f"{a}.obj : error LNK2005: _f already defined in {b}.obj" for a, b in edges]
            lines.append("LINK : fatal error LNK1169: one or more multiply defined symbols found")
            return ci.check_link(dict(exit=1, log="\n".join(lines)), {"_f": entries}, {}, units)

        for selection in (None, "NODUPLICATES"):
            if selection:
                for entry in entries:
                    entry["selection"] = selection
            self.assertEqual(check(["ba", "ca", "da"]), [])
            for edges in (["ba", "dc"], ["ba", "cb", "da"], ["ba", "ca", "da", "ab"]):
                with self.subTest(selection=selection, edges=edges):
                    self.assertIn("LNK2005 _f inconsistent", "\n".join(check(edges)))

    def test_link_rejects_missing_or_malformed_2019_callers(self):
        line, fatal = self.batch["link"]["log"].splitlines()
        prefix = line.replace("2001", "2019")
        for suffix in ("", " referenced in function", f" referenced in function{DEFINED}",
                       f" referenced in function broken ({DEFINED})",
                       f' referenced in function "void f()" ({DEFINED}',
                       f' referenced in function "void f()" ({DEFINED}))',
                       f" referenced in function {DEFINED} referenced in function {DEFINED}"):
            with self.subTest(suffix=suffix):
                link = dict(exit=1, log=prefix + suffix + "\n" + fatal)
                findings = ci.check_link(link, {}, {UNDEFINED})
                self.assertEqual(len(findings), 1)
                self.assertIn("LNK2019 missing or malformed caller", findings[0])
        for bad in (line.replace("unresolved external symbol ", ""), line + f" referenced in function {DEFINED}"):
            with self.subTest(line=bad):
                self.assertTrue(ci.check_link(dict(exit=1, log=bad + "\n" + fatal), {}, {UNDEFINED}))

    def test_link_2019_rejects_caller_from_another_object(self):
        line, fatal = self.batch["link"]["log"].splitlines()
        line = line.replace("2001", "2019") + f' referenced in function "void f()" ({DEFINED})'
        self.batch["link"]["log"] = line + "\n" + fatal
        self.assertEqual(self.invoke(), 0)
        self.batch["link"]["log"] = line.replace(DEFINED, "_wrong") + "\n" + fatal
        self.assertEqual(self.invoke(), 1)
        self.assertIn("_wrong", (self.out / "report.md").read_text(encoding="utf8"))

    def test_link_2019_rejects_unrelated_function_in_same_object(self):
        line, fatal = self.batch["link"]["log"].splitlines()
        line = line.replace("2001", "2019") + f' referenced in function "void f()" ({DEFINED})'
        self.batch["link"]["log"] = line + "\n" + fatal
        site = self.batch["units"][1]["coff"]["undefined"][UNDEFINED][0]
        site.update(caller="0x00402000", offset=1, target="0x00403000")
        self.assertEqual(self.invoke(), 0)
        # The fixture's static _local even shares the function's section and offset.
        self.batch["link"]["log"] = line.replace(DEFINED, "_local") + "\n" + fatal
        self.assertEqual(self.invoke(), 1)
        errors = "\n".join(json.loads((self.out / "report.json").read_bytes())["failures"])
        for detail in ("LNK2019", UNDEFINED, self.tu, "_local", DEFINED):
            self.assertIn(detail, errors)

    def test_link_2019_limits_caller_check_to_fully_recovered_single_referrer(self):
        definitions = [dict(name=name, function=True, section=1, value=start)
                       for name, start in (("_first", 0), ("_second", 8), ("_other", 16))]
        sites = [dict(section=1, section_offset=1, offset=1, caller="0x00402000"),
                 dict(section=1, section_offset=10, offset=2, caller="0x00403000")]
        unit = dict(path="a.cpp", object="a.obj", coff=dict(definitions=definitions, undefined={"_f": sites}))
        units = [unit]

        def check(caller):
            lines = [f"a.obj : error LNK2019: unresolved external symbol _f referenced in function {caller}"]
            if len(units) > 1:
                lines.append("b.obj : error LNK2001: unresolved external symbol _f")
            lines.append("probe.dll : fatal error LNK1120: 1 unresolved externals")
            refs = {"_f": dict(referrers=[u["path"] for u in units])}
            return ci.check_link(dict(exit=1, log="\n".join(lines)), {}, refs, units)

        self.assertEqual(check("_first"), [])
        self.assertEqual(check("_second"), [])
        self.assertIn("_other", "\n".join(check("_other")))
        sites.append(dict(section=1, section_offset=17))
        self.assertEqual(check("_other"), [])
        sites.pop()
        units.append(dict(path="b.cpp", object="b.obj", coff=dict(undefined={"_f": []})))
        self.assertEqual(check("_other"), [])
        self.assertIn("unknown caller", "\n".join(check("_missing")))

    def test_snapshot_binds_object_to_worker_input_even_when_link_also_swapped(self):
        other = "decomp/src/sub/z.cpp"
        (self.root / other).write_text("")
        self.batch["input_sha256"] = ci.inputs(self.root)[2]
        first = self.batch["units"][1]
        second = dict(deepcopy(first), path=other, object="unit0002.obj",
                      coff=worker.read_coff(coff(defined="_other")))
        self.batch["units"].append(second)
        self.batch["link"]["log"] += f"\nunit0002.obj : error LNK2001: unresolved external symbol {UNDEFINED}"
        self.assertEqual(self.invoke(), 0)
        first["object"], second["object"] = second["object"], first["object"]
        self.assertEqual(self.invoke(), 2)
        first["object"], second["object"] = second["object"], first["object"]
        first["coff"], second["coff"] = second["coff"], first["coff"]
        self.assertEqual(self.invoke(), 1)
        report = json.loads((self.out / "report.json").read_bytes())
        reason = "\n".join(report["failures"])
        for identity in (self.tu, other, DEFINED):
            self.assertIn(identity, reason)

    def test_missing_landed_tu_survives_recaptured_hashes_without_a_baseline(self):
        missing = "decomp/src/sub/gone.cpp"
        path = self.root / "progress/matches.json"
        progress = json.loads(path.read_bytes())
        progress["functions"]["0x00402000"]["file"] = missing
        path.write_text(json.dumps(progress))
        self.batch.update(input_sha256=ci.inputs(self.root)[2], analysis_sha256=ci.analysis_hashes(self.root))
        self.assertEqual(self.invoke(), 1)
        self.assertIn(missing, (self.out / "report.md").read_text(encoding="utf8"))

    def test_removed_provider_does_not_erase_the_referring_tu(self):
        provider = "decomp/src/sub/z.cpp"
        before = deepcopy(self.batch)
        before["units"].append(dict(deepcopy(before["units"][1]), path=provider, object="unit0002.obj",
                                    coff=worker.read_coff(coff(defined=UNDEFINED, undefined=DEFINED))))
        before["link"].update(exit=0, log="")
        baseline = ci.analyze(self.root, before)
        self.assertEqual(baseline["failures"], [])
        report = ci.analyze(self.root, self.batch, baseline)
        self.assertCountEqual(report["failures"], [f"missing input {provider}",
                                                   f"{self.tu} new unresolved external {UNDEFINED}"])

    def test_stale_capture_metadata_and_invalid_worker_results(self):
        original = self.batch
        for field, value in (("compiler", {"version": "old"}), ("binary_sha256", "old"),
                             ("flags", ["/Od"]), ("link_flags", ["/FORCE"])):
            with self.subTest(field=field):
                self.batch = dict(original, **{field: value})
                self.assertEqual(self.invoke(), 2)
        for stage, field, value in (("w3", "exit", False), ("compile", "exit", None),
                                    ("compile", "ms", -1), ("link", "exit", "0"),
                                    ("w3", "log", "other.cpp\n"), ("compile", "log", "other.cpp\n")):
            with self.subTest(stage=stage, field=field):
                self.batch = deepcopy(original)
                run = self.batch["link"] if stage == "link" else self.batch["units"][1][stage]
                run[field] = value
                self.assertEqual(self.invoke(), 2)
        self.batch = deepcopy(original)
        self.batch["units"][0].update(object="unit0000.obj", coff=dict(
            sections=[], definitions=[dict(name=UNDEFINED, binding="external", section=-1)], undefined={}))
        self.batch["link"].update(exit=0, log="")
        self.assertEqual(self.invoke(), 2)

    def test_inconsistent_section_and_definition_metadata_cannot_supply_sites(self):
        obj = self.batch["units"][1]["coff"]
        section, debug = obj["sections"]
        symbol = obj["definitions"][0]
        for row, field, bad in ((section, "relocations", 0), (section, "key", "_unrelated"),
                                (debug, "parent", 0), (section, "index", True), (symbol, "value", -1),
                                (symbol, "binding", "typo"), (symbol, "section", True)):
            with self.subTest(field=field):
                saved = row[field]
                row[field] = bad
                self.assertEqual(self.invoke(), 2)
                row[field] = saved

    def test_inputs_changed_while_analyzing_without_a_relocation_audit(self):
        analyze = ci.analyze
        for path in (self.root / self.tu, self.root / "symbols/functions.jsonl"):
            with self.subTest(path=path):
                original = path.read_bytes()

                def change_input(*args):
                    report = analyze(*args)
                    path.write_bytes(original + b"\n")
                    return report

                try:
                    with patch.object(ci, "analyze", side_effect=change_input):
                        self.assertEqual(self.invoke(), 2)
                        self.assertFalse((self.out / "report.json").exists())
                finally:
                    path.write_bytes(original)

    def test_malformed_or_detached_recovered_site_fails_without_a_join(self):
        site = self.batch["units"][1]["coff"]["undefined"][UNDEFINED][0]
        site.update(caller="0x00402000", offset=1, target="0x00403000")
        self.assertEqual(self.invoke(), 0)
        for field, value in (("section", 0), ("section_offset", 5), ("type", True),
                             ("offset", 0), ("caller", "0x00402001"), ("target", "unknown")):
            with self.subTest(field=field):
                old = site[field]
                site[field] = value
                self.assertEqual(self.invoke(), 2)
                site[field] = old
        site.pop("caller")
        self.assertEqual(self.invoke(), 2)

    def test_malformed_duplicate_or_wrong_fatal_total(self):
        line, fatal = self.batch["link"]["log"].splitlines()
        for text in ("", fatal.replace(": 1", ": 2"), fatal.replace(": 1", ": ?"), fatal + "\n" + fatal,
                     fatal.replace(": 1", ": 1,000"), fatal.replace(": 1", ": 1.9"),
                     fatal.replace("fatal error", "warning"), fatal.split(" unresolved")[0]):
            with self.subTest(text=text):
                self.batch["link"]["log"] = line + "\n" + text
                self.assertEqual(self.invoke(), 1)
                self.assertIn("LNK1120 totals", (self.out / "report.md").read_text())

    def test_null_object_name_is_invalid_input(self):
        self.batch["units"][1]["object"] = None
        self.assertEqual(self.invoke(), 2)

    def test_contradictory_fatal_duplicate_error(self):
        self.batch["link"]["log"] += "\nLINK : fatal error LNK1169: one or more multiply defined symbols found"
        self.assertEqual(self.invoke(), 1)

    def test_invalid_saved_objects(self):
        for data in (b"null", b"[]", b'{"site":{"target":1,"target":2}}', b'{"exit":NaN}'):
            with self.subTest(data=data), self.assertRaises(ValueError):
                ci.saved_report(data)

    def test_saved_verifier_join_rejects_stale_inputs_and_disagreement(self):
        import verify_relocs as vr
        path = self.root / "builds/pc-1.04.json"
        path.write_text(json.dumps(dict(sha256="ab")))
        site = self.batch["units"][1]["coff"]["undefined"][UNDEFINED][0]
        site.update(caller="0x00402000", offset=1, target="0x00403000")
        raw = dict(verifier_version=vr.VERIFIER_VERSION, input_digest=vr.input_digest(self.root, [self.tu], "ab"),
                   functions={"0x00402000": dict(file=self.tu, code_sites=1, vtable_deps=[], verified=0,
                                                 unproven=1, failed=0, status="unproven")},
                   summary=dict(sha256="ab", units=1, functions=1, sites=1, counts=dict(call=dict(unproven=1))),
                   sites=[vr.Site(self.tu, 0x402000, 0x402001, UNDEFINED, 20, 0, 0x403000, ".text",
                                  kind="call", owner=DEFINED, owner_file=self.tu, owner_va=0x402000,
                                  owner_section=1, binding_scope="").as_dict()])
        saved = self.root / "audit.json"
        saved.write_text(json.dumps(raw))
        self.assertEqual(self.invoke("--reloc-audit", str(saved)), 0)
        self.assertIn("1 agree", (self.out / "evidence.md").read_text())
        joined = json.loads((self.out / "report.json").read_bytes())
        self.batch["relocation_evidence"] = joined["relocation_evidence"]
        site.update(target="0x00404000")
        self.assertEqual(self.invoke(), 0)
        self.assertNotIn("relocation_evidence", json.loads((self.out / "report.json").read_bytes()).keys())
        self.assertNotIn("Saved relocation evidence", (self.out / "report.md").read_text(encoding="utf8"))
        self.assertNotIn("1 agree", (self.out / "evidence.md").read_text())
        self.batch.pop("relocation_evidence")
        self.assertEqual(self.invoke("--reloc-audit", str(saved)), 1)
        self.assertIn("disagree at 1", (self.out / "report.md").read_text())
        self.batch["units"][1]["coff"]["undefined"][UNDEFINED] = []
        self.assertEqual(self.invoke("--reloc-audit", str(saved)), 1)
        self.assertIn("Unjoined verifier observations (1)", (self.out / "report.md").read_text())
        saved.write_text(json.dumps(dict(raw, input_digest="stale")))
        self.assertEqual(self.invoke("--reloc-audit", str(saved)), 2)

    def test_reusing_output_directory_preserves_unrelated_evidence_notes(self):
        self.out.mkdir()
        notes = self.out / "evidence.md"
        original = b"# Offline link evidence\n\nManual investigation.\n"
        notes.write_bytes(original)
        self.assertEqual(self.invoke(), 0)
        self.assertEqual(notes.read_bytes(), original)

    def test_duplicate_gate_and_baseline(self):
        self.batch["units"].append(dict(self.batch["units"][1], path="b.cpp", object="b.obj"))
        self.batch["link"]["log"] += f"\nb.obj : error LNK2001: unresolved external symbol {UNDEFINED}"
        self.batch["link"]["log"] += f"\nb.obj : error LNK2005: {DEFINED} already defined in unit0001.obj"
        report = ci.analyze(self.root, self.batch)
        self.assertEqual([f"LNK2005 {DEFINED}"], report["failures"])
        self.assertFalse(ci.regressions(report, report))
        # A dropped inventory is invalid even if its headline count is also changed.
        for key in ("unresolved", "duplicates"):
            with self.subTest(key=key), self.assertRaisesRegex(ValueError, key):
                ci.regressions(report, dict(report, **{key: {}, "summary": dict(report["summary"], **{key: 0})}))
        dropped = deepcopy(report)
        dropped["duplicates"][DEFINED][0]["section"] += 1
        with self.assertRaisesRegex(ValueError, "providers"):
            ci.validate_baseline(dropped)

    def test_offline_replay_warning_regression_and_stale_inputs(self):
        self.assertEqual(0, self.invoke())
        previous = self.out / "report.json"
        self.batch["units"][1]["w3"]["log"] = "test.cpp(1) : warning C4099: 'X' struct/class"
        self.assertEqual(1, self.invoke("--baseline", str(previous)))
        self.assertIn("increased /W3 C4099", previous.read_text(encoding="utf8"))
        (self.root / self.tu).write_text("changed", encoding="utf8")
        self.assertEqual(2, self.invoke())

    def test_replacement_warning_is_not_hidden_by_equal_or_lower_code_totals(self):
        run = self.batch["units"][1]["w3"]
        line = "test.cpp(1) : warning C4099: 'X' struct/class"
        run["log"] = line + "\n" + line.replace("'X'", "'Y'")
        baseline = ci.analyze(self.root, deepcopy(self.batch))
        for log in (line + "\n" + line, line.replace("'X'", "'Z'"), line.replace("test.cpp", "other.h")):
            with self.subTest(log=log):
                run["log"] = log
                report = ci.analyze(self.root, deepcopy(self.batch), baseline)
                self.assertIn("C4099", "\n".join(report["failures"]))
        run["log"] = line.replace("(1)", "(5)")
        self.assertEqual(ci.analyze(self.root, self.batch, baseline)["failures"], [])

    def test_inconsistent_baseline_cannot_grandfather_regressions(self):
        report = ci.analyze(self.root, self.batch)
        for mutation in ("duplicate", "warning", "referrer", "provider", "removed"):
            with self.subTest(mutation=mutation):
                baseline = deepcopy(report)
                if mutation == "duplicate":
                    baseline["units"].append(deepcopy(baseline["units"][-1]))
                elif mutation == "warning":
                    baseline["units"][1]["w3"]["warnings"] = {"C4099": 5}
                elif mutation == "referrer":
                    baseline["unresolved"][UNDEFINED]["referrers"].append("absent.cpp")
                elif mutation == "provider":
                    baseline["duplicates"][DEFINED] = [dict(path=self.tu), dict(path="absent.cpp")]
                else:
                    baseline["units"].pop(0)
                with self.assertRaises(ValueError):
                    ci.validate_baseline(baseline)

    def test_provider_selection_change_and_stronger_collision(self):
        self.batch["units"].append(dict(self.batch["units"][1], path="other.cpp", object="other.obj",
                                        coff=worker.read_coff(coff(selection=2))))
        baseline = ci.analyze(self.root, self.batch)
        self.assertEqual(ci.regressions(baseline, baseline), [])
        for selection, expected in [(1, "strong collision"), (3, "COMDAT selection")]:
            data = deepcopy(self.batch)
            data["units"][-1]["coff"] = worker.read_coff(coff(selection=selection))
            failures = ci.regressions(ci.analyze(self.root, data), baseline)
            self.assertEqual(len(failures), 1)
            self.assertIn(expected, failures[0])

    def test_new_conflicting_pair_despite_same_duplicate_name_and_provider_selections(self):
        first = self.batch["units"][1]
        for name in ("b", "c"):
            self.batch["units"].append(dict(deepcopy(first), path=name + ".cpp", object=name + ".obj"))
        for selection in (3, 4):  # SAME_SIZE and EXACT_MATCH
            with self.subTest(selection=selection):
                def inventory(different):
                    batch = deepcopy(self.batch)
                    for index, unit in enumerate(batch["units"][1:]):
                        obj = worker.read_coff(coff(selection, opcode=0x90 if index == different else 0xE8))
                        if selection == 3 and index == different:
                            obj["sections"][0]["size"] += 1
                        unit["coff"] = obj
                    return ci.analyze(self.root, batch)

                old, changed = inventory(2), inventory(0)
                self.assertEqual(ci.regressions(old, old), [])
                findings = ci.regressions(changed, old)
                self.assertEqual(len(findings), 1)
                for label in (DEFINED, self.tu, "b.cpp"):
                    self.assertIn(label, findings[0])

    def test_changed_comdat_owner_at_identical_unresolved_section_offset(self):
        baseline = ci.analyze(self.root, deepcopy(self.batch))
        self.batch["units"][1]["coff"] = worker.read_coff(coff(defined="_replacement"))
        report = ci.analyze(self.root, self.batch)
        findings = ci.regressions(report, baseline)
        self.assertEqual(len(findings), 1)
        for label in ("new unresolved site", UNDEFINED, "_replacement"):
            self.assertIn(label, findings[0])

    def test_new_unresolved_site_in_existing_tu(self):
        baseline = ci.analyze(self.root, self.batch)
        changed = deepcopy(baseline)
        sites = changed["units"][1]["coff"]["undefined"][UNDEFINED]
        sites.append(dict(sites[0], section_offset=9))
        self.assertIn("new unresolved site", ci.regressions(changed, baseline)[0])
        sites.pop(0)  # A replacement with unchanged count is still a new reference.
        self.assertIn("+0x9", ci.regressions(changed, baseline)[0])
        # Give the historical caller a real site and regenerate its target inventory.
        sites[0].update(section_offset=1, caller="0x00402000", offset=1, target="0x00403000")
        baseline = ci.analyze(self.root, deepcopy(changed))
        sites[0].update(section=42)
        self.assertEqual(ci.regressions(changed, baseline), [])
        sites[0].update(offset=13)
        self.assertIn("0x00402000+0xd", ci.regressions(changed, baseline)[0])
        sites[0].update(offset=1, target="0x00404000")
        self.assertIn("target 0x00404000", ci.regressions(changed, baseline)[0])

    def test_analysis_tables_fingerprinted_on_capture_and_replay(self):
        (self.root / ci.CONFIG).write_text(json.dumps(dict(compiler={}, flags=[], sha256="test")))
        with patch.object(ci, "remote", return_value=deepcopy(self.batch)):
            snapshot = ci.snapshot(self.root, 1)
        self.assertEqual(snapshot["analysis_sha256"], self.batch["analysis_sha256"])
        self.capture.write_text(json.dumps(snapshot))
        self.assertEqual(ci.snapshot(self.root, 1, self.capture), snapshot)
        for name in ci.ANALYSIS_FILES:
            with self.subTest(name=name):
                path = self.root / name
                original = path.read_bytes()
                path.write_bytes(original + b"\n")
                with self.assertRaisesRegex(ValueError, name):
                    ci.snapshot(self.root, 1, self.capture)
                path.write_bytes(original)
        snapshot.pop("analysis_sha256")
        for invalid in (snapshot, dict(snapshot, analysis_sha256=None), dict(snapshot, analysis_sha256="bad")):
            self.capture.write_text(json.dumps(invalid))
            with self.assertRaisesRegex(ValueError, "stale snapshot"):
                ci.snapshot(self.root, 1, self.capture)

    def test_proven_crt_operators_and_confirmed_middleware_targets(self):
        kb = ci.Knowledge(self.root)
        kb.bands.extend([
            dict(start_va="0x00C24000", end_va="0x00C54000", band_id="TU-37", category="runtime-crt"),
            dict(start_va="0x00AA4000", end_va="0x00B60000", band_id="TU-32", category="middleware"),
            dict(start_va="0x00BC8800", end_va="0x00C24000", band_id="TU-36", category="middleware"),
        ])
        for va in ("0x00C28780", "0x00C2875A", "0x00C27A03", "0x00C296F2"):
            with self.subTest(crt_va=va):
                rec = kb.unresolved("_GameAllocator_Free", {self.tu: [dict(target=va)]}, {})
                self.assertEqual((rec["estimated_owner"], rec["ownership_reason"]), ("external", "crt_symbol"))
        # Mixed proven + unproven TU-37 target stays unknown.
        mixed = kb.unresolved("?GameAllocator_Free@@YAXPAX@Z",
                              {self.tu: [dict(target="0x00C2875A"), dict(target="0x00C21000")]}, {})
        self.assertEqual((mixed["estimated_owner"], mixed["ownership_reason"]), ("unknown", "unconfirmed_import"))
        # Name-only / unique_name_candidate evidence never triggers proven CRT operator ownership.
        self.assertEqual(
            ci.estimate_ownership("_GameAllocator_Free", "import", "unique_name_candidate",
                                  [dict(va="0x00C2875A", band="TU-37")]),
            ("unknown", "unique_name_candidate"),
        )
        # Confirmed middleware DB name, subsystem, or alias upgrades import -> external; unconfirmed stays unknown.
        kb.by_va["0x00ADA7F0"] = dict(kind="function", name="MmDk_CResSprite_GetTextureSlot")
        kb.by_va_meta["0x00ADA7F0"] = dict(subsystem="ui", aliases=())
        kb.by_va["0x00ABEBF0"] = dict(kind="function", name="MenuPage_SetElementVisible")
        kb.by_va_meta["0x00ABEBF0"] = dict(subsystem="TU-32:MmDk", aliases=())
        kb.by_va["0x00BC8850"] = dict(kind="function", name="AsyncTaskGroup_Destroy")
        kb.by_va_meta["0x00BC8850"] = dict(subsystem="TU-36:AsyncTaskSystem", aliases=())
        for name, va, expected in [
            ("?GetTextureSlot@SpriteRes@@QAEPAXXZ", "0x00ADA7F0", ("external", "middleware_symbol")),
            ("?SetElementVisible@MenuPage@@QAEXPBDH@Z", "0x00ABEBF0", ("external", "middleware_symbol")),
            ("?Destroy@AsyncTaskGroup@@QAEXXZ", "0x00BC8850", ("unknown", "unconfirmed_import")),
        ]:
            with self.subTest(name=name, va=va):
                rec = kb.unresolved(name, {self.tu: [dict(target=va)]}, {})
                self.assertEqual((rec["estimated_owner"], rec["ownership_reason"]), expected)

    def test_paired_reloc_ownership_refinement_positive_and_negative(self):
        import verify_relocs as vr
        from ci_reloc_evidence import join_reloc_evidence
        (self.root / "builds/pc-1.04.json").write_text(json.dumps(dict(sha256="ab")))
        # Extend symbols & atlas: native function, confirmed UbisoftGear middleware, unconfirmed middleware.
        (self.root / "symbols/functions.jsonl").write_text("\n".join([
            json.dumps(dict(va="0x00403000", name="Engine_Read", kind="function", subsystem="TU-01:Engine")),
            json.dumps(dict(va="0x00404100", name="GearPool20_GetBank", kind="function", subsystem="TU-39:UbisoftGear")),
            json.dumps(dict(va="0x00404200", name="ZapComponentBase_Init", kind="function", subsystem="TU-29:Zap")),
            json.dumps(dict(va="0x00598590", name="Shared_EmptyReturn", kind="function", subsystem="TU-09:Shared")),
        ]) + "\n", encoding="utf8")
        (self.root / "builds/tu-atlas.jsonl").write_text("\n".join([
            json.dumps(dict(start_va="0x00403000", end_va="0x00404000", band_id="TU-01", category="reflections-engine")),
            json.dumps(dict(start_va="0x00404000", end_va="0x00405000", band_id="TU-29", category="middleware")),
            json.dumps(dict(start_va="0x00590000", end_va="0x005A0000", band_id="TU-09", category="reflections-engine")),
        ]) + "\n", encoding="utf8")
        # Build COFF with a vtable section holding 6 slots (no COFF-recovered targets).
        vtable = "??_7Sample@@6B@"
        syms = [
            UNDEFINED,                           # 0x00: corroborated unique_name_candidate -> internal
            "?GetBank@?$GearPool@$0BE@@@UAEPAXH@Z",  # 0x04: corroborated name_only UbisoftGear -> external
            "?Init@ZapComponentBase@@UAEXXZ",    # 0x08: corroborated unconfirmed middleware -> stays unknown
            "?Empty@Sample@@UAEXXZ",             # 0x0C: corroborated shared_empty_return -> stays unknown
            "?AddrOnly@Sample@@UAEXXZ",          # 0x10: address_only (ICF/unverified) -> stays unknown
            "?Contradicted@Sample@@UAEXXZ",      # 0x14: contradicted candidate -> stays unknown
        ]
        # Add unique candidate row for Contradicted pointing to 0x00403000 while reloc observes 0x00403100.
        with (self.root / "symbols/functions.jsonl").open("a", encoding="utf8") as stream:
            stream.write(json.dumps(dict(va="0x00403080", name="Sample_Contradicted", kind="function")) + "\n")
        self.batch["analysis_sha256"] = ci.analysis_hashes(self.root)
        tu = self.batch["units"][1]
        tu["coff"] = dict(
            sections=[
                dict(index=1, name=".text", size=5, flags=0x1000, relocations=0, selection="NODUPLICATES",
                     checksum=1, key=DEFINED),
                dict(index=2, name=".rdata", size=24, flags=0x1000, relocations=6, selection="ANY",
                     checksum=2, key=vtable),
            ],
            definitions=[
                dict(name=DEFINED, section=1, value=0, binding="external", function=True),
                dict(name=vtable, section=2, value=0, binding="external", function=False),
            ],
            undefined={s: [dict(section=2, section_offset=i * 4, type=6)] for i, s in enumerate(syms)},
            alternatename={}, weak={},
        )
        lines = [f"unit0001.obj : error LNK2001: unresolved external symbol {s}" for s in syms]
        lines.append(f"probe.dll : fatal error LNK1120: {len(syms)} unresolved externals")
        self.batch["link"]["log"] = "\n".join(lines)
        slot_vas = [0x00403000, 0x00404100, 0x00404200, 0x00598590, 0x00403000, 0x00403100]
        pe_bytes = b"".join(struct.pack("<I", v) for v in slot_vas).hex()
        vtable_ref = vr.Site(
            self.tu, 0x402000, 0x402001, vtable, 6, 0, 0x00E00000, ".rdata",
            kind="vtable", owner=DEFINED, owner_file=self.tu, owner_va=0x402000,
            owner_section=1, owner_offset=0, owner_scope="", binding_scope="",
            evidence="vtable DB",
        ).as_dict()
        vtable_ref["providers"] = [dict(
            file=self.tu, section=2, offset=0, symbol=vtable, scope="", size=24,
            base="0x00E00000", slots=[f"0x{0x00E00000 + i * 4:08X}" for i in range(len(syms))],
            status="unproven", error="", payload=dict(obj="00" * 24, pe=pe_bytes),
        )]
        vtable_ref["payload"] = vtable_ref["providers"][0]["payload"]
        def slot_obs(idx, target_va, *, evidence="function DB"):
            return vr.Site(
                self.tu, 0x402000, 0x00E00000 + idx * 4, syms[idx], 6, 0, target_va, ".text",
                source="vtable", kind="function_pointer", owner=vtable, owner_file=self.tu,
                owner_va=0x00E00000, owner_section=2, owner_offset=0, owner_scope="",
                binding_scope="", evidence=evidence,
            ).as_dict()
        raw = dict(
            verifier_version=vr.VERIFIER_VERSION,
            input_digest=vr.input_digest(self.root, [self.tu], "ab"),
            functions={"0x00402000": dict(file=self.tu, code_sites=1, vtable_deps=["0x00E00000"],
                                          verified=1, unproven=0, failed=0, status="unproven")},
            summary=dict(sha256="ab", units=1, functions=1, sites=7,
                         counts=dict(vtable=dict(verified=1), vtable_slot=dict(verified=4, unproven=2))),
            sites=[
                vtable_ref,
                slot_obs(0, 0x00403000),
                slot_obs(1, 0x00404100),
                slot_obs(2, 0x00404200),
                slot_obs(3, 0x00598590),
                slot_obs(4, 0x00403000, evidence=""),
                slot_obs(5, 0x00403100, evidence=""),
            ],
        )
        saved = self.root / "audit.json"
        saved.write_text(json.dumps(raw), encoding="utf8")
        self.assertEqual(self.invoke("--reloc-audit", str(saved)), 0)
        paired = json.loads((self.out / "report.json").read_bytes())
        # Positive upgrades:
        self.assertEqual((paired["unresolved"][syms[0]]["estimated_owner"], paired["unresolved"][syms[0]]["ownership_reason"]),
                         ("internal", "registered_engine_or_data"))
        self.assertEqual((paired["unresolved"][syms[1]]["estimated_owner"], paired["unresolved"][syms[1]]["ownership_reason"]),
                         ("external", "middleware_symbol"))
        # COFF evidence/targets/coverage remain untouched so validate_baseline passes:
        self.assertEqual(paired["unresolved"][syms[0]]["evidence"], "unique_name_candidate")
        self.assertEqual(paired["unresolved"][syms[1]]["evidence"], "name_only")
        self.assertEqual(paired["unresolved"][syms[1]]["targets"], [])
        ci.validate_baseline(paired)
        # Negative holds stay unknown:
        for idx in (2, 3, 4, 5):
            with self.subTest(held=syms[idx]):
                self.assertEqual(paired["unresolved"][syms[idx]]["estimated_owner"], "unknown")
        self.assertEqual(paired["summary"]["estimated_ownership"]["internal"]["names"], 1)
        self.assertEqual(paired["summary"]["estimated_ownership"]["external"]["names"], 1)
        self.assertEqual(paired["summary"]["estimated_ownership"]["unknown"]["names"], 4)
        # Re-joining produces identical relocation_evidence totals (dashboard parity):
        rejoined = join_reloc_evidence(paired, raw)
        self.assertEqual(rejoined["summary"], paired["relocation_evidence"]["summary"])
        # Replaying without --reloc-audit reverts to pure COFF-only unknown:
        self.assertEqual(self.invoke(), 0)
        plain = json.loads((self.out / "report.json").read_bytes())
        self.assertEqual(plain["unresolved"][syms[0]]["estimated_owner"], "unknown")
        self.assertEqual(plain["unresolved"][syms[1]]["estimated_owner"], "unknown")
        # Unjoined verifier observations block all ownership refinement:
        bad_raw = deepcopy(raw)
        bad_raw["sites"].append(slot_obs(0, 0x00403000))
        bad_raw["sites"][-1]["va"] = "0x00E00018"
        bad_raw["sites"][0]["providers"][0]["slots"].append("0x00E00018")
        bad_raw["sites"][0]["providers"][0]["size"] = 28
        bad_raw["sites"][0]["providers"][0]["payload"] = dict(
            obj="00" * 28, pe=pe_bytes + struct.pack("<I", 0x00403000).hex())
        bad_raw["sites"][0]["payload"] = bad_raw["sites"][0]["providers"][0]["payload"]
        bad_raw["summary"]["sites"] = 8
        bad_raw["summary"]["counts"]["vtable_slot"]["verified"] = 5
        saved.write_text(json.dumps(bad_raw), encoding="utf8")
        self.assertEqual(self.invoke("--reloc-audit", str(saved)), 1)
        blocked = json.loads((self.out / "report.json").read_bytes())
        self.assertEqual(blocked["unresolved"][syms[0]]["estimated_owner"], "unknown")
        self.assertEqual(blocked["unresolved"][syms[1]]["estimated_owner"], "unknown")
    def test_compact_dashboard_baseline_is_actionable_before_ssh(self):
        compact = dict(collisions={}, unresolved={}, tus={}, headers={})
        with self.assertRaisesRegex(ValueError, "full CI report.json"):
            ci.regressions(ci.analyze(self.root, self.batch), compact)
        path = self.root / "ci-baseline.json"
        path.write_text(json.dumps(compact))
        with patch.object(ci, "snapshot") as snapshot, redirect_stderr(io.StringIO()) as err:
            self.assertEqual(ci.main(["--baseline", str(path)]), 2)
            snapshot.assert_not_called()
        self.assertIn("--baseline requires a full CI report.json", err.getvalue())


if __name__ == "__main__":
    unittest.main()
