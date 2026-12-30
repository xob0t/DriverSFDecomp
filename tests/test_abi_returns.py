"""Offline tests use symbolic instructions only. No image or build host needed."""
from pathlib import Path
import sys
from types import SimpleNamespace
import unittest

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import check_abi_returns as returns


class ReturnTests(unittest.TestCase):
    def test_conditional_paths_and_loop(self):
        instructions = {10: (2, "branch", 15), 12: (3, "return", 8),
                        15: (2, "branch", 10), 17: (3, "return", 8)}
        self.assertEqual(returns.walk(10, 10, instructions.get),
                         {"exits": [(12, 8), (17, 8)], "issues": []})

    def test_jump_skips_unreachable_return(self):
        instructions = {10: (2, "jump", 15), 12: (3, "return", 4), 15: (1, "return", 0)}
        self.assertEqual(returns.walk(10, 6, instructions.get),
                         {"exits": [(15, 0)], "issues": []})

    def test_partial_path_never_certifies_the_other_exit(self):
        for op, problem in [((2, "jump", None), "indirect"), ((2, "jump", 16), "outside-span"),
                            ((3, "return", 4), "truncated"), ((1, "unsupported", None), "unsupported"),
                            (None, "decode")]:
            with self.subTest(op=op):
                flow = {10: (2, "branch", 14), 12: (1, "return", 0), 14: op}
                self.assertEqual(returns.walk(10, 6, flow.get),
                                 {"exits": [(12, 0)], "issues": [problem]})

    def test_no_return_and_overlapping_instructions(self):
        self.assertEqual(returns.walk(10, 2, {10: (2, "jump", 10)}.get)["issues"], ["no-return"])
        flow = {10: (2, "branch", 13), 12: (3, "return", 4), 13: (1, "return", 0)}
        self.assertEqual(returns.walk(10, 5, flow.get)["issues"], ["overlap"])

    def test_status_and_partial_contradiction(self):
        for predicted, values, issues, expected in [
            (4, [4, 4], [], "agree"), (None, [4], [], "unknown"),
            (0, [], ["no-return"], "incomplete"), (0, [0], ["indirect"], "incomplete"),
            (4, [8], ["indirect"], "mismatch"), (4, [4, 0], [], "mismatch"),
        ]:
            with self.subTest(expected=expected, values=values):
                fn = SimpleNamespace(cleanup=predicted, site="x:1", signature="f")
                row = dict(exits=list(enumerate(values)), issues=issues)
                result = returns.compare({"a": fn}, {"a": row})
                self.assertEqual(result["a"]["status"], expected)
                self.assertEqual(result["a"]["issues"], issues)
        with self.assertRaises(ValueError):
            returns.compare({"a": fn}, {})

    def test_switch_edges_are_checked(self):
        flow = {10: (3, "jump", None), 13: (1, "return", 0), 14: (3, "return", 8)}
        pred = {}
        row = returns.walk(10, 7, flow.get, pred, (10, [13, 14, 17]))
        self.assertEqual(pred[14], {10})
        self.assertEqual(row["exits"], [(13, 0), (14, 8)])
        self.assertEqual(row["issues"], ["outside-span"])

    def test_table_evidence_is_exact(self):
        data = (11).to_bytes(4, "little") + (15).to_bytes(4, "little")
        bases = [(16, 20)]
        evidence = [("switch_base", 16, 20), ("switch_entry", 20, 11), ("switch_entry", 24, 15)]

        def check(sites, content=data):
            return returns.check_switch(10, 28, 20, None, 2,
                                        lambda pc, n: content[pc-20:pc-20+n], sites, bases)

        self.assertEqual(check(evidence), [11, 15])
        for altered in (evidence[1:], evidence[:-1], evidence + evidence[1:2],
                        evidence[:2] + [("switch_entry", 24, 14)]):
            with self.subTest(sites=altered), self.assertRaises(ValueError):
                check(altered)
        with self.assertRaisesRegex(ValueError, "outside code"):
            check(evidence, data[:4] + (20).to_bytes(4, "little"))

    def test_remap_must_be_dense_and_packed(self):
        def check(mapping, end):
            data = (10).to_bytes(4, "little") + (11).to_bytes(4, "little") + mapping
            bases = [(12, 20), (16, 28)]
            sites = [("switch_base", 12, 20), ("switch_base", 16, 28),
                     ("switch_entry", 20, 10), ("switch_entry", 24, 11)]
            return returns.check_switch(10, end, 20, 28, 3,
                                        lambda pc, n: data[pc-20:pc-20+n], sites, bases)

        self.assertEqual(check(bytes([1, 0, 1]), 31), [10, 11])
        for values, end in [([0, 2, 0], 31), ([1, 0, 1], 32), ([0, 0, 0], 31)]:
            with self.subTest(values=values, end=end), self.assertRaises(ValueError):
                check(bytes(values), end)

    def test_span_identity(self):
        a, b = "0x00400000", "0x00400010"
        marked = {k: SimpleNamespace(site="x:1") for k in (a, b)}
        progress = dict(tracked_funcs=2, functions={
            k: dict(va=k, orig_size=16, compiled_size=16, file="x", exact=True, byte_diffs=0)
            for k in marked})
        self.assertEqual(returns.ranges_for(progress, marked), {a: 16, b: 16})
        for changes in (dict(orig_size=17, compiled_size=17), dict(va=b), dict(file="y"),
                        dict(exact=False), dict(compiled_size=0), dict(byte_diffs=1)):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                bad = dict(progress["functions"])
                bad[a] = dict(bad[a], **changes)
                returns.ranges_for(dict(progress, functions=bad), marked)


    def test_walk_records_only_direct_unconditional_tail_jumps(self):
        flow = {10: (2, "branch", 30), 12: (2, "jump", 40)}
        tails = set()
        row = returns.walk(10, 4, flow.get, tails=tails)
        self.assertEqual(tails, {40})
        self.assertEqual(row["issues"], ["no-return", "outside-span"])

        fallthrough = {10: (2, "next", None), 12: (2, "call", None)}
        tails = set()
        row = returns.walk(10, 4, fallthrough.get, tails=tails)
        self.assertEqual(tails, set())
        self.assertEqual(row["issues"], ["no-return", "outside-span"])

    def test_resolve_tails_landed_chains_cycles_and_contradictions(self):
        a, b, c = "0x00000010", "0x00000020", "0x00000030"
        rows = {
            a: {"exits": [], "issues": ["no-return"]},
            b: {"exits": [], "issues": ["no-return"]},
            c: {"exits": [(0x32, 4)], "issues": []},
        }
        resolved = returns.resolve_tails(rows, {a: {0x20}, b: {0x30}})
        self.assertEqual(resolved[a], {"exits": [(0x32, 4)], "issues": [], "tails": [0x20, 0x30]})
        self.assertEqual(resolved[b], {"exits": [(0x32, 4)], "issues": [], "tails": [0x30]})

        # Respect bounded hop depth.
        shallow = returns.resolve_tails(rows, {a: {0x20}, b: {0x30}}, max_depth=1)
        self.assertEqual(shallow[a]["issues"], ["no-return", "tail-depth"])

        # Pure cycle stays incomplete (no-return); cycle with base exit resolves cleanly.
        cyc = {a: {"exits": [], "issues": ["no-return"]},
               b: {"exits": [], "issues": ["no-return"]}}
        cyc_res = returns.resolve_tails(cyc, {a: {0x20}, b: {0x10}})
        self.assertEqual(cyc_res[a]["issues"], ["no-return"])
        cyc_with_base = {a: {"exits": [(0x12, 8)], "issues": []},
                         b: {"exits": [], "issues": ["no-return"]}}
        cyc_ok = returns.resolve_tails(cyc_with_base, {a: {0x20}, b: {0x10}})
        self.assertEqual(cyc_ok[b]["exits"], [(0x12, 8)])
        self.assertEqual(cyc_ok[b]["issues"], [])

        # Partial contradiction from an incomplete callee still surfaces both exits.
        bad = {a: {"exits": [(0x12, 4)], "issues": []},
               b: {"exits": [(0x22, 8)], "issues": ["indirect"]}}
        bad_res = returns.resolve_tails(bad, {a: {0x20}})
        self.assertEqual(bad_res[a]["exits"], [(0x12, 4), (0x22, 8)])
        self.assertEqual(bad_res[a]["issues"], ["indirect"])
        fn = SimpleNamespace(cleanup=4, site="x:1", signature="f")
        self.assertEqual(returns.compare({a: fn}, {a: bad_res[a]})[a]["status"], "mismatch")

    def test_walk_leaf_allows_call_free_and_rejects_calls_or_hazards(self):
        clean = {100: (2, "branch", 104), 102: (2, "next", None),
                 104: (3, "return", 4)}
        self.assertEqual(returns.walk_leaf(100, clean.get), [(104, 4)])

        # Multi-cleanup leaf returns both values so compare() detects mismatch.
        split = {100: (2, "branch", 105), 102: (3, "return", 4), 105: (3, "return", 8)}
        self.assertEqual(returns.walk_leaf(100, split.get), [(102, 4), (105, 8)])

        for label, flow in [
            ("call", {100: (5, "call", None), 105: (1, "return", 0)}),
            ("indirect", {100: (2, "jump", None)}),
            ("unsupported", {100: (1, "unsupported", None), 101: (1, "return", 0)}),
            ("loop-no-return", {100: (2, "jump", 100)}),
            ("overlap", {100: (2, "branch", 103), 102: (3, "return", 0), 103: (1, "return", 0)}),
            ("decode-miss", {100: (2, "next", None)}),
        ]:
            with self.subTest(label=label):
                self.assertIsNone(returns.walk_leaf(100, flow.get))
        self.assertIsNone(returns.walk_leaf(100, clean.get, max_steps=1))

        # Integration with resolve_tails: unlanded leaf resolves; unlanded with call stays outside-span.
        a = "0x00000010"
        base_rows = {a: {"exits": [], "issues": ["no-return"]}}
        ok = returns.resolve_tails(base_rows, {a: {100}},
                                   lambda addr: returns.walk_leaf(addr, clean.get))
        self.assertEqual(ok[a], {"exits": [(104, 4)], "issues": [], "tails": [100]})
        held = returns.resolve_tails(base_rows, {a: {100}},
                                     lambda addr: returns.walk_leaf(addr, {100: (5, "call", None), 105: (1, "return", 0)}.get))
        self.assertEqual(held[a], {"exits": [], "issues": ["no-return", "outside-span"]})

    def test_walk_unlanded_exact_esp_and_direct_callees(self):
        # Unlanded target calling a recursively proven __thiscall (ret 4) and a seeded __cdecl (ret 0).
        flow = {
            100: (3, "next", None, ("delta", -16)),           # sub esp, 0x10
            103: (1, "next", None, ("delta", -4)),            # push arg
            104: (5, "call", ("direct", 200), None),          # call unlanded __thiscall (ret 4)
            109: (1, "next", None, ("delta", -4)),            # push arg
            110: (5, "call", ("direct", 300), None),          # call seeded __cdecl (ret 0)
            115: (3, "next", None, ("delta", 20)),            # add esp, 0x14
            118: (3, "return", 8, None),                      # ret 8
            # Unlanded callee 200: ret 4
            200: (1, "next", None, ("delta", -4)),            # push esi
            201: (1, "next", None, ("delta", 4)),             # pop esi
            202: (3, "return", 4, None),                      # ret 4
        }
        self.assertEqual(returns.walk_unlanded(100, flow.get, known_cleanups={300: 0}),
                         [(118, 8)])

        # Multi-cleanup unlanded target surfaces both exits so compare() reports mismatch.
        multi = {
            100: (2, "branch", 105, None),
            102: (3, "return", 4, None),
            105: (3, "return", 8, None),
        }
        self.assertEqual(returns.walk_unlanded(100, multi.get), [(102, 4), (105, 8)])

        # Negative cases: unbalanced ESP, join mismatch, multi-ret callee, unknown ESP op,
        # trap, overlap, decode miss, unknown call without frame, depth/step bounds.
        negatives = [
            ("unbalanced-ret", {100: (1, "next", None, ("delta", -4)), 101: (1, "return", 0, None)}),
            ("join-conflict", {
                100: (2, "branch", 104, None),
                102: (1, "next", None, ("delta", -4)),
                103: (1, "next", None, ("delta", 0)),
                104: (1, "return", 0, None),
            }),
            ("multi-ret-callee", {
                100: (5, "call", ("direct", 200), None),
                105: (1, "return", 0, None),
                200: (2, "branch", 205, None),
                202: (3, "return", 4, None),
                205: (3, "return", 8, None),
            }),
            ("unknown-esp-write", {
                100: (1, "next", None, ("unknown", None)),
                101: (1, "return", 0, None),
            }),
            ("trap-int3", {
                100: (1, "unsupported", None, None),
                101: (1, "return", 0, None),
            }),
            ("overlap", {
                100: (2, "branch", 103, None),
                102: (3, "return", 0, None),
                103: (1, "return", 0, None),
            }),
            ("decode-miss", {100: (2, "next", None, ("delta", 0))}),
            ("unknown-call-frameless", {
                100: (2, "call", ("unknown", None), None),
                102: (1, "return", 0, None),
            }),
            ("mutual-cycle", {
                100: (5, "call", ("direct", 200), None),
                105: (1, "return", 0, None),
                200: (5, "call", ("direct", 100), None),
                205: (1, "return", 0, None),
            }),
        ]
        for label, bad in negatives:
            with self.subTest(label=label):
                self.assertIsNone(returns.walk_unlanded(100, bad.get))

        self.assertIsNone(returns.walk_unlanded(100, flow.get, known_cleanups={300: 0}, max_steps=2))
        self.assertIsNone(returns.walk_unlanded(100, flow.get, known_cleanups={300: 0}, max_depth=0))

        # Depth-limited failure must not poison the shared memo for shallow calls.
        memo = {}
        self.assertIsNone(returns.walk_unlanded(100, flow.get, known_cleanups={300: 0},
                                                max_depth=0, _memo=memo))
        self.assertEqual(returns.walk_unlanded(200, flow.get, known_cleanups={300: 0},
                                               max_depth=1, _memo=memo), [(202, 4)])

    def test_walk_unlanded_ebp_frame_restore_and_counterexamples(self):
        # Positive: push ebp; mov ebp, esp; and esp, -8; call unknown; mov esp, ebp; pop ebp; ret 4.
        framed_mov = {
            100: (1, "next", None, ("delta", -4)),
            101: (2, "next", None, ("set_ebp", 0)),
            103: (3, "next", None, ("align", 0)),
            106: (2, "call", ("unknown", None), None),
            108: (2, "next", None, ("from_ebp", 0)),
            110: (1, "next", None, ("clobber_ebp", 4)),
            111: (3, "return", 4, None),
        }
        self.assertEqual(returns.walk_unlanded(100, framed_mov.get), [(111, 4)])

        # Positive: push ebx; push ebp; mov ebp, esp; call unknown; leave; pop ebx; ret 0.
        framed_leave = {
            100: (1, "next", None, ("delta", -4)),
            101: (1, "next", None, ("delta", -4)),
            102: (2, "next", None, ("set_ebp", 0)),
            104: (2, "call", ("unknown", None), None),
            106: (1, "next", None, ("leave", 0)),
            107: (1, "next", None, ("delta", 4)),
            108: (1, "return", 0, None),
        }
        self.assertEqual(returns.walk_unlanded(100, framed_leave.get), [(108, 0)])

        # Negative: missing pop ebp leaves esp == -4.
        missing_pop = dict(framed_mov)
        missing_pop[110] = (3, "return", 4, None)
        self.assertIsNone(returns.walk_unlanded(100, missing_pop.get))

        # Negative: EBP clobbered before mov esp, ebp.
        clobbered = dict(framed_mov)
        clobbered[106] = (2, "next", None, ("clobber_ebp", 0))
        self.assertIsNone(returns.walk_unlanded(100, clobbered.get))

        # Negative: fallthrough after unknown call into another function's push ebp; mov ebp, esp
        # cannot re-anchor EBP because esp is already unknown.
        fallthrough_next_fn = {
            100: (1, "next", None, ("delta", -4)),
            101: (2, "next", None, ("set_ebp", 0)),
            103: (2, "call", ("unknown", None), None),
            105: (1, "next", None, ("delta", -4)),
            106: (2, "next", None, ("set_ebp", 0)),
            108: (1, "next", None, ("leave", 0)),
            109: (3, "return", 8, None),
        }
        self.assertIsNone(returns.walk_unlanded(100, fallthrough_next_fn.get))

    def test_walk_unlanded_seh_prolog4_epilog4(self):
        # Positive: push size; push table; call __SEH_prolog4; call unknown; call __SEH_epilog4; ret 0.
        seh_ok = {
            100: (2, "next", None, ("delta", -4)),
            102: (5, "next", None, ("delta", -4)),
            107: (5, "call", ("seh_prolog4", None), None),
            112: (2, "call", ("unknown", None), None),
            114: (5, "call", ("seh_epilog4", None), None),
            119: (1, "return", 0, None),
        }
        self.assertEqual(returns.walk_unlanded(100, seh_ok.get), [(119, 0)])

        # Negative: wrong entry stack depth before __SEH_prolog4 (missing one push).
        bad_entry = {
            100: (2, "next", None, ("delta", -4)),
            102: (5, "call", ("seh_prolog4", None), None),
            107: (5, "call", ("seh_epilog4", None), None),
            112: (1, "return", 0, None),
        }
        self.assertIsNone(returns.walk_unlanded(100, bad_entry.get))

        # Negative: __SEH_epilog4 without active frame.
        no_frame = {
            100: (5, "call", ("seh_epilog4", None), None),
            105: (1, "return", 0, None),
        }
        self.assertIsNone(returns.walk_unlanded(100, no_frame.get))

        # Negative: __SEH_prolog4 without matching __SEH_epilog4 before return.
        no_epilog = {
            100: (2, "next", None, ("delta", -4)),
            102: (5, "next", None, ("delta", -4)),
            107: (5, "call", ("seh_prolog4", None), None),
            112: (1, "return", 0, None),
        }
        self.assertIsNone(returns.walk_unlanded(100, no_epilog.get))

    def test_walk_unlanded_self_recursion_induction(self):
        # Positive: base case returns 4; recursive call pops 4 and also returns 4.
        rec_ok = {
            100: (2, "branch", 112, None),
            102: (1, "next", None, ("delta", -4)),
            103: (5, "call", ("direct", 100), None),
            108: (3, "return", 4, None),
            112: (3, "return", 4, None),
        }
        self.assertEqual(returns.walk_unlanded(100, rec_ok.get), [(108, 4), (112, 4)])

        # Negative: infinite self-recursion with no base case (even inside an EBP frame).
        no_base = {
            100: (1, "next", None, ("delta", -4)),
            101: (2, "next", None, ("set_ebp", 0)),
            103: (5, "call", ("direct", 100), None),
            108: (1, "next", None, ("leave", 0)),
            109: (3, "return", 4, None),
        }
        self.assertIsNone(returns.walk_unlanded(100, no_base.get))

        # Negative: conflicting cleanup between base case (ret 4) and recursive path (ret 8).
        rec_conflict = dict(rec_ok)
        rec_conflict[108] = (3, "return", 8, None)
        self.assertIsNone(returns.walk_unlanded(100, rec_conflict.get))

    def test_walk_unlanded_local_switch_and_decorated_iat(self):
        # Positive: guarded local switch with intact linear guard chain and non-overlapping table.
        sw_flow = {
            100: (3, "next", None, ("delta", 0)),             # cmp eax, 1
            103: (2, "branch", 120, None),                    # ja default
            105: (7, "jump", None, None),                     # jmp [eax*4 + table]
            112: (3, "return", 4, None),                      # case 0
            115: (3, "return", 4, None),                      # case 1
            120: (3, "return", 4, None),                      # default
        }
        def ok_switch(pc, incoming):
            if pc == 105:
                return ([112, 115], [105, 103, 100], [(200, 208)])
            return None
        self.assertEqual(returns.walk_unlanded(100, sw_flow.get, resolve_switch=ok_switch),
                         [(112, 4), (115, 4), (120, 4)])

        # Negative: a case edge jumps directly into the indirect jmp, bypassing the guard.
        bypass_flow = dict(sw_flow)
        bypass_flow[112] = (2, "jump", 105, None)
        self.assertIsNone(returns.walk_unlanded(100, bypass_flow.get, resolve_switch=ok_switch))

        # Negative: switch data table overlaps decoded code bytes.
        def overlap_switch(pc, incoming):
            if pc == 105:
                return ([112, 115], [105, 103, 100], [(112, 120)])
            return None
        self.assertIsNone(returns.walk_unlanded(100, sw_flow.get, resolve_switch=overlap_switch))

        # Positive & Negative: PE-decorated @N stdcall IAT import call.
        iat_ok = {
            100: (1, "next", None, ("delta", -4)),
            101: (1, "next", None, ("delta", -4)),
            102: (6, "call", ("iat", 8), None),
            108: (3, "return", 4, None),
        }
        self.assertEqual(returns.walk_unlanded(100, iat_ok.get), [(108, 4)])
        iat_unbalanced = {
            100: (1, "next", None, ("delta", -4)),
            101: (6, "call", ("iat", 8), None),
            107: (3, "return", 4, None),
        }
        self.assertIsNone(returns.walk_unlanded(100, iat_unbalanced.get))

        # Integration with resolve_tails: unlanded target with call resolves cleanly.
        a = "0x00000010"
        base_rows = {a: {"exits": [], "issues": ["no-return"]}}
        res = returns.resolve_tails(base_rows, {a: {100}},
                                    lambda addr: returns.walk_unlanded(addr, iat_ok.get))
        self.assertEqual(res[a], {"exits": [(108, 4)], "issues": [], "tails": [100]})

    def test_pe_cdecl_export_name_and_cfg_verification(self):
        # Positive: plain MSVC non-member __cdecl export names.
        for name in (
            "?ClearPreparedEvents@SoundEngine@AK@@YA?AW4AKRESULT@@XZ",
            "?SetActiveListeners@SoundEngine@AK@@YA?AW4AKRESULT@@IK@Z",
            "?SimpleFunc@@YAXXZ",
        ):
            with self.subTest(good=name):
                self.assertTrue(returns.is_msvc_cdecl_export(name))

        # Negative: stdcall, fastcall, thiscall, data exports, templates, constructors, C names.
        for name in (
            "",
            "QueryPerformanceCounter",
            "_BinkSetVideoOnOff@8",
            "?Foo@@YGXXZ",
            "?Foo@@YIXXZ",
            "?Foo@Bar@@QAEXXZ",
            "?Foo@Bar@@UAEXXZ",
            "?m_pStreamMgr@IAkStreamMgr@AK@@1PAV12@A",
            "?Foo@?$Bar@H@@YAXXZ",
            "??0Foo@@QAE@XZ",
            "?Foo@@YAZ",
            "?Foo@@YAXX",
            "?Foo@@YAXXZ ",
        ):
            with self.subTest(bad=name):
                self.assertFalse(returns.is_msvc_cdecl_export(name))

        # Positive CFG cross-check: calls allowed, every reachable return pops 0.
        clean_export = {
            200: (3, "next", None),
            203: (2, "branch", 215),
            205: (5, "call", None),
            210: (4, "next", None),
            214: (1, "return", 0),
            215: (1, "return", 0),
        }
        exits = returns.verify_cdecl_export(200, clean_export.get)
        self.assertEqual(exits, [(214, 0), (215, 0)])

        # Negative CFG cross-checks: non-zero ret, mixed ret, trap, indirect jmp, loop, overlap, decode, steps.
        for label, bad in [
            ("nonzero-ret", {200: (5, "call", None), 205: (3, "return", 4)}),
            ("mixed-ret", {200: (2, "branch", 205), 202: (1, "return", 0), 205: (3, "return", 4)}),
            ("trap-int3", {200: (2, "branch", 203), 202: (1, "return", 0), 203: (1, "unsupported", None)}),
            ("indirect-jmp", {200: (2, "jump", None)}),
            ("no-return-loop", {200: (2, "jump", 200)}),
            ("overlap", {200: (2, "branch", 203), 202: (3, "return", 0), 203: (1, "return", 0)}),
            ("decode-miss", {200: (5, "call", None)}),
        ]:
            with self.subTest(label=label):
                self.assertIsNone(returns.verify_cdecl_export(200, bad.get))
        self.assertIsNone(returns.verify_cdecl_export(200, clean_export.get, max_steps=2))

        # Integration with walk_unlanded: direct tail-jump and caller calling verified export.
        known_exits = {200: exits}
        # Tail-jump directly to verified export returns its verified ret-0 PCs.
        self.assertEqual(returns.walk_unlanded(200, {}.get, known_exits=known_exits),
                         [(214, 0), (215, 0)])
        # Unlanded caller calls verified __cdecl export, cleans 8 bytes, and balances to ret 4.
        caller = {
            100: (1, "next", None, ("delta", -4)),
            101: (1, "next", None, ("delta", -4)),
            102: (5, "call", ("direct", 200), None),
            107: (3, "next", None, ("delta", 8)),
            110: (3, "return", 4, None),
        }
        self.assertEqual(returns.walk_unlanded(100, caller.get, known_exits=known_exits),
                         [(110, 4)])
        # Negative: caller forgets to clean stack after __cdecl export call -> unbalanced ESP fails.
        caller_unbal = dict(caller)
        caller_unbal[107] = (3, "next", None, ("delta", 4))
        self.assertIsNone(returns.walk_unlanded(100, caller_unbal.get, known_exits=known_exits))
        # Negative: conflicting exits in known_exits cannot be used as a unique callee cleanup.
        self.assertIsNone(returns.walk_unlanded(100, caller.get, known_exits={200: [(214, 0), (215, 4)]}))

if __name__ == "__main__":
    unittest.main()
