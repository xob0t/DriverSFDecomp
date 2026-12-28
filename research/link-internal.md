# Internal unresolved names in the v4 link snapshot

**2,071 exact names span 2,502 file/name pairs and 8,840 COFF sites.** Of these, 272 names point to at least one landed definition under another spelling. The remaining 1,799 account for 2,205 pairs and 8,345 sites. Four ClassFactory destinations reach 28 files and merit declaration review. Three `LaggedFibRng` methods lead the search for missing functions with consistent spellings.

## Reconciliation

| CI classification | Names | Pairs | Sites | Joined | Unobserved |
|---|---:|---:|---:|---:|---:|
| `unmatched_native` functions | 1,431 | 1,714 | 4,408 | 3,576 | 832 |
| `unmatched_native` globals | 364 | 487 | 3,933 | 3,046 | 887 |
| `unmatched_native` vtables | 4 | 4 | 4 | 4 | 0 |
| `matched_va_mismatch` decoration | 152 | 173 | 267 | 256 | 11 |
| `matched_va_mismatch` name | 120 | 124 | 228 | 188 | 40 |
| **Total** | **2,071** | **2,502** | **8,840** | **7,070** | **1,770** |

All 2,502 pairs across 91 translation units have an observation. The 1,770 remaining sites lack both caller and target. Each joined site has one v4 observation agreeing with the recorded target after addend adjustment. Overall v4 status is verified for 4,798, unproven for 2,255 and failed for 17. Address agreement alone cannot validate a binding.

The [ownership rule](../tools/ci_compile_link_diag.py#L486) assigns all selected names `registered_engine_or_data`. This is a hypothesis about the destination. All joined references have external linkage. No exact name has a direct provider or [weak or alternate fallback](../tools/ci_compile_link_diag.py#L426). The 272 mismatches reach 222 distinct landed addresses with exported symbols. [Decoration](../tools/ci_compile_link_diag.py#L569) means the lookup keys agree after signature information is stripped. The other 120 differ in key, including one mixed name counted once.

## Reach across independent files

The [ClassFactory declaration review](provider-factories.md) traces the four destinations across 28 files. The [archived object comparison](../progress/provider-comparison.md#classfactory) independently groups all 417 fields by operation before comparing observed destinations.

Only 211 exact names span multiple files. Group the 2,068 names with one observed base by that base, retaining all their COFF sites. This gives 1,789 groups, 139 with multiple internal spellings. Rank by distinct referring files, then total sites. Below are all groups reaching at least ten files except the [previously covered](abi-engine-views.md#L3) bases `00FE7228` and `0040A690`. The nine rows together reach **59 files, 35 names, 142 pairs and 497/659 joined sites**. Callers count distinct observed function addresses.

| Base | Destination | Files | Callers | Names | Pairs | Joined / sites | Landed |
|---|---|---:|---:|---:|---:|---:|---|
| `00869DA0` | ClassFactory_FreeObject | 24 | 85 | 3 | 24 | 89/159 | No |
| `00869E30` | ClassFactory_ClassOf | 24 | 84 | 3 | 24 | 87/157 | No |
| `0122B498` | g_lua_State | 22 | 54 | 3 | 22 | 159/169 | No |
| `0086A360` | ClassFactory_MakeObject | 14 | 42 | 5 | 14 | 46/52 | No |
| `0086A400` | ClassFactory_GetClassInfo | 14 | 42 | 4 | 14 | 43/49 | No |
| `005E47A0` | CallLuaFunction | 12 | 14 | 2 | 12 | 15/15 | No |
| `008D3880` | GameVehicle_UnregisterDeletionListener | 10 | 17 | 11 | 12 | 24/24 | Yes |
| `00903E90` | Game_Snprintf | 10 | 20 | 2 | 10 | 21/21 | No |
| `005E4760` | Lua_PCall | 10 | 13 | 2 | 10 | 13/13 | Yes |

**Landed definitions.** All 13 `Lua_PCall` sites request four arguments, 12 with `lua_State *` and one with [`void *`](../decomp/include/ui/GarageFrontend.h#L95). [Zap](../decomp/src/zap/zap_attack_shield.cpp#L83) (site `007B1978`) and [Garage](../decomp/src/ui/garage_frontend.cpp#L438) (`006C84C0`) pass a final 1. The [three-argument provider](../decomp/src/lua/lua_host.cpp#L29) passes 0 to `lua_pcall` and returns 0. All 13 sites are verified with signature review. An alias would leave the extra argument unexplained.

At `008D3880`, nine decorations and two differently named methods reach a [provider](../decomp/src/vehicle/game_vehicle_ext.cpp#L449) taking `void *, const char *` and ignoring the latter. [Minimap](../decomp/src/minimap/minimap_mspace.cpp#L189) passes a [pointer wrapper](../decomp/include/minimap/MinimapMspace.h#L87) and `false`. [Zap](../decomp/include/zap/ZapTransitionEnterL0.h#L419) requests both the ordinary and V forms in one file. Eight sites remain unproven. Neither the ignored parameter nor a shared address establishes wrapper compatibility.

**Shared bases without a landed definition.** ClassOf and FreeObject reach the same 24 files. [AI](../decomp/src/ai/ai_path_manager_stuck.cpp#L163) and [audio](../decomp/src/audio/sim120hz_audio_bridge.cpp#L37) forward signed and unsigned IDs after the same equality test. More consequentially, [lane tracking](../decomp/src/vehicle/lane_track_trajectory.cpp#L117) reads a [returned handle](../decomp/include/vehicle/LaneTrackTrajectory.h#L120) while [shadows](../decomp/src/core/vehicle_shadow_engine_slots.cpp#L19) pass an explicit output pointer. Both discard GetClassInfo's result. Check result storage before unifying MakeObject. The four bases account for 15 names, 76 pairs and 265/417 joined sites.

The [Lua state ledger](../symbols/globals.jsonl#L1345) records `lua_State *`. The underscored typed and [opaque](../decomp/include/cutscene/CutsceneDirectorAudio.h#L121) spellings have 121 and 13 verified sites. All 25 [`g_luaState`](../decomp/include/zap/ZapAttackShield.h#L248) sites are unproven. For CallLuaFunction, [two fixed arguments](../decomp/include/network/OnlineSessionBase.h#L19) fit some calls, but [Zap passes two additional outputs](../decomp/src/zap/zap_attack_shield.cpp#L154), supporting the [variadic declaration](../decomp/include/zap/ZapAttackShield.h#L256). Conversely, even one C symbol `_Game_Snprintf` hides [int](../decomp/include/minimap/TrafficLaneMovie.h#L26) and [void](../decomp/src/vehicle/vehicle_spec_vsct.cpp#L12) returns alongside the [C++ spelling](../decomp/include/citylock/RouteArrowsTracking.h#L22).

## Candidates for missing definitions

Restrict `unmatched_native` to at least two referring files, [corroborated support](../tools/ci_reloc_evidence.py#L152) and no other external spelling at the observed base. This leaves **46 functions (106 pairs, 151 sites)** and **12 globals (28 pairs, 64 sites)**. The only functions reaching four files are [LaggedFibRng](../symbols/functions.jsonl#L15864) Seed (`00866370`, 5 files, 6 sites), default constructor (`00866500`, 4, 5) and NextFloat01 (`00866320`, 4, 4). Six files contribute 15 verified sites across ten callers. The registry alias `LaggedFibRng_Seed` explains the `framework_seed` label.

[Autopilot](../decomp/src/zap/citylock_autopilot.cpp#L90) constructs then seeds. [Lane tracking](../decomp/include/vehicle/LaneTrackTrajectory.h#L173) and [felony analysis](../decomp/include/vehicle/PlayerAnalysisFelony.h#L121) agree on a 32-bit index and 17 state words, 0x48 bytes total. [Network](../decomp/include/network/OnlineSessionBase.h#L285) declares methods only yet [seeds the member](../decomp/src/network/online_session_base.cpp#L182). Its enclosing layout and the generator algorithm remain open.

`LuaFunctionTable::Register` at `0063EB80` contributes 90 sites from just five files, three per caller. The [repeated table calls](../decomp/src/lua/lua_modules_felony_shop.cpp#L51) use [two explicit parameters](../decomp/include/lua/LuaModulesFelonyShop.h#L132) where the [registry](../symbols/functions.jsonl#L8130) lists three. All 90 are unproven.

## Reproduction and limits

1. Use `build/ci_v4_integrity23/report.json` and `build/relocs/v4_local_slots_5.json` with the [paired SHA-256s](verification-v4.md#L87). The v4 hash and input digest agree with CI's `relocation_evidence`. Select only `report.unresolved` entries with `estimated_owner == "internal"`. Preserve each exact key. Rebuild pairs and sites from [unit COFF undefined entries](../tools/ci_compile_link_diag.py#L416) and compare with `referrers` and `coverage.sites`.
2. Join external v4 rows on [owner file, section, field offset, relocation type and exact symbol](../tools/ci_reloc_evidence.py#L86). Field offset is `owner_offset + int(va,16) - int(owner_va,16)`. Compare CI `target` to v4 `base`. Count each field once. Union files across spellings. Use neither lookup keys nor the verifier's aliases list to join.
3. Keep three mixed names in totals only (3 pairs, 8 sites, 6 joined, all 6 failed). The [AI weight tables](../decomp/src/ai/ai_vehicle_pathfinder.cpp#L189) for indices 1 and 2 both also reach the table for index 3 at `00DD68E4`. The saved driving-listener reference reaches both `007D7430` and `007D8490`. The current [destructor](../decomp/src/citylock/route_arrows_tracking.cpp#L399) and [thunk](../decomp/src/citylock/route_arrows_tracking.cpp#L538) already use separate names. These source checks cannot establish a new link result.
