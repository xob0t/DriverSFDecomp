# Relocation audit of PC 1.04

## Reading the v3 audit

The [93-TU review at `ef8d561`](verification-ef8d561.md) separates incorrect targets from binding conflicts, estimates ownership of unresolved names and explains the 17 differences between verifier and dashboard verdicts.

Use [the current progress report](../progress/PROGRESS.md#relocation-verification) for totals. Version 3 checks every external vtable definition available to the linker, including when the caller supplies its own definition. A slot's `file` identifies the caller and `owner_file` identifies the object providing that slot. Multiple providers can produce distinct checks at the same PE address. A shared check affects every dependent function. For `SECREL`, a matching address alone cannot establish the target's COFF section.

The first 93-TU v3 run added 69 slot checks to the previous 13,883 checks. Three previously unproven functions acquired failed dependencies without changes to their code fields.

| Caller VA | Table VA | Evidence |
|---|---|---|
| `0x007F1D20`, `0x007F20B0` | `0x00E2FF0C` | The `TrafficEventSpawnerBase` definition from `player_analysis_felony.cpp` emits six additional `__purecall` slots with different PE targets. |
| `0x007B6E40` | `0x00E2DDD0` | The `ZapComponentBase` definition from `zap_state.cpp` emits `__purecall` at `0x00E2DDD4`. Its target, `0x00C28B85`, participates in the global binding conflict. |

These failures identify inconsistent declarations across the build. They do not establish which provider or slot should change. The three additional contradictory symbols are `IOnlineErrorListener::OnError`, `OnPreDialog` and `SuppressesError`.

## Spawner and Zap slot checks

The follow-up audit reads PC 1.04 data words directly and checks the target bodies on `dsf-build`. The five tables below have 27 slots in [the vtable ledger](../symbols/vtables.jsonl). Slot numbers start at zero. Names describe the observed operations. The original source names and the meaning of each spawner entry remain unknown.

| Table | Slots | Boundary and dispatch evidence |
|---|---:|---|
| `0x00E2FF0C` TrafficEventSpawnerBase | 6 | Destructors at `0x007F1D20` and `0x007F20B0` install this pointer. The next table starts at +0x18. Slot 5 is pure. |
| `0x00E2FF24` TrafficEventSpawner | 6 | Constructor `0x007F1ED0` installs this pointer. Slot 5 updates the spawner at `0x007F1F60`. The next word is float data. |
| `0x00E2FF8C` TrafficEventLocationSpawner | 7 | Constructor `0x007F20C0` installs this pointer. Slot 5 at `0x007F2140` calls slots 1 and 6. Slot 6 at `0x007F2210` creates the event. Float data follows. |
| `0x00E2DDD0` ZapComponentBase | 4 | Destructor `0x007B6E40` installs this pointer. The next component table starts at +0x10. Slot 1 holds the CRT pure virtual handler despite the out-of-line destructor body. |
| `0x00E2E088` ZapVehicleListMgr | 4 | The secondary table starts at +0x10. Slot 0 stores the owner argument at +4. Slot 2 shares the base implementation. Slot 3 jumps to `0x007BBD80`, which returns without popping arguments. |

All three spawners share a deleting destructor at `0x007F2290`. It installs the base vptr and conditionally frees the object. They also share a probability getter at `0x0059C350`. The base entry methods at `0x007EE1C0`, `0x007EDFF0` and `0x007EE000` use five words at +4 and a count at +0x18. The weighted spawner uses event-specific overrides. Two of those methods were already catalogued as `TrafficEventConfig` lookups. The argument signedness and the entry names in the C++ declarations are reconstruction choices.

The full audit still rejects the three original destructor sites. Their own slot targets now agree with the PE, including `__purecall` at `0x00C28B85`. Across the build, 62 references to that symbol reach the CRT handler and 43 reach other targets. Of the 43, 30 come from five providers of `ILuaReflectionModule`. Inspect `target_status` separately from `binding_error` in the full JSON audit. The three sites remain failed until the conflicting definitions are resolved.

To repeat the focused checks, run `python tests/test_verify_relocs.py SpawnerAndZapTables`. Set `DSF_RELOC_LIVE=1` to include the PE and VC9 object checks on a machine with the pinned executable and SSH access to `dsf-build`.

## Original 79-TU audit

Audited source revision `15f4b8bde4d49d68c16bceae9e7ea4ab86668958` with the repository VC9 flags on `dsf-build`. Both executable copies have SHA-256 `847224A7DF8536E653A6D39C65D9A242E7A42F4E9D87F14A3D02DCABCF5DC34B`. No C++ or symbol records changed.

**331 of 9,979 masked fields failed** across 257 functions in 47 TUs. All 79 TUs and 2,842 annotated functions were checked, including 664 functions with no relocations. The fields comprise 5,475 REL32, 4,502 DIR32 and two SECREL. All 45 functions with inline switch tables passed.

| Reference | Verified target | Unproven | Failed |
|---|---:|---:|---:|
| Call or branch | 3,775 | 1,489 | 211 |
| Function pointer | 10 | 46 | 0 |
| Global | 1,585 | 1,043 | 80 |
| Vtable pointer | 175 | 318 | 29 |
| Import address table | 29 | 0 | 0 |
| TLS | 2 | 2 | 0 |
| Float | 368 | 0 | 1 |
| Double | 4 | 0 | 2 |
| SIMD mask | 5 | 0 | 0 |
| String | 265 | 0 | 7 |
| Other constant | 8 | 0 | 1 |
| Switch table or index map address | 60 | 0 | 0 |
| Switch entry | 464 | 0 | 0 |
| **Total in annotated code** | **6,750** | **2,898** | **331** |
| Additional COFF vtable slots | 44 | 585 | 492 |

A verified target has independent evidence from raw bytes, function offsets, exact annotated COFF definitions, unique confirmed database names, PE directory entries or the x86 TEB layout. Unproven sites lack a unique anchor. A conflict marks **all** references to the affected symbol, including the uses that may be correct. Of the 331 failed fields, 310 involve 50 contradictory symbols. Separate review flags include aliases and signature differences, even for an otherwise verified address. Only 3,729 code fields have both positive evidence and no review flag.

## Reproduce

Use Python with `pefile`, SSH to `dsf-build`, and the local game executable. Override its path with `--exe`. The tool compiles fresh objects with `cl9.sh` and maps each PROC by /FAsc. It reads the PE as data and checks unmasked spans before accepting a result. It never launches the game. All VAs and offsets below are hexadecimal.

```powershell
python tools/verify_relocs.py --strict --json | Set-Content -Encoding utf8 audit.json
python tests/test_verify_relocs.py
$env:DSF_RELOC_LIVE = '1'
python tests/test_verify_relocs.py
.\tests\run_all.ps1
```

Use `python tools/verify_relocs.py --strict [file.cpp ...]` after a successful `match.py` or `landing_gate.py` invocation. Omit files to compare bindings across the entire tree. Partial runs use other landed definitions from the progress file and check consistency among selected references only. Exit 1 reports discrepancies, including unproven targets and review flags under `--strict`. Exit 2 reports an incomplete check. The current tree returns 1 even without strict mode. JSON contains every field, owning symbol, addend, actual VA, normalized base, section, raw literal bytes, evidence, errors, reviews and reverse aliases. Filter `sites` by `source == ".text"` and `status == "failed"` for the primary findings.

## Literal differences

| Function + field offset | PE target | Compiled → original |
|---|---|---|
| 0072F5E0+04 | 00E29524 | `"VoiceChat"` → `"VOIP"` |
| 007D6590+0C, +13 | 00E2ED24, 00E2ED20 | `"YES"`, `"NO"` → `"Yes"`, `"No"` |
| 00824900+41, 005E4A70+19, 00505A10+6D, 00504C60+46 | 00DDB730 | `""` → `">"` |
| 0089E9B0+1C | 00E3A020 | float bits `400F29F7` → `3D98B71C` (2.2369363 → 0.0745680) |
| 007B6860+15, +28 | 00DE3008 | double bits `401921FB54442D18` → `401921FB60000000` (2π rounded to float then widened in the original) |
| 007389B0+33 | 00E2989C | Both read 2.0f. VC9 reused `kPresets+8`. Its full 24 bytes match at 00E29F2C in 0073D380, but differ at the inferred base 00E29894 here. This is a storage difference. |

## Address discrepancies in code

Normalized bases below subtract the original COFF addend, including negative offsets. Observed entry addresses remain distinct even if a thunk reaches the expected routine.

| Symbol | Observations |
|---|---|
| `operator new`, `operator delete` | 00502AC1 → 00C27A03 versus 37 uses of 00C28780. 00500D9E → 00C296F2 versus 140 uses of 00C2875A. Both outliers are the localized key array in input control sets. |
| `lua_tolstring` | 00669D30+23 and +6B → 005F69C0. The database and 15 other calls use 005F2D20. |
| `lua_isvector` | 00668A10+4A → 005E94B0 (identified as `lua_isuserdata` in evidence for 005E8780). Four other calls use 005EF5D0. |
| `GameplayDrivingTracker::UnregisterCollidedVehicleListener` | 007D6930+04 → 007D7430, a JMP thunk. 007D7430+01 → 007D8490, the database entry. |
| `AIRoute::Clear` | 00413580+22/+39 and 007C8770+60/+77 → 0044FDB0, a JMP thunk to 0044F6F0. |
| `GameplayZapTracker::Reset` | 007D7400+0F → 007DA1C0, a JMP thunk to 007DA0E0. |
| `AsyncTaskGroup::Release` | 00514390, 00519560 and 00519650, each +26 → 00BC8850. Database name resolves to 00BC7D20. Other source calls 00BC8850 `Destroy`. |
| `g_AIRouteDifficultyWeight2Lut`, `...Weight1Lut` | 004126A0+24/+37 → 00DD68A4/00DD6904. Both 00412970+58/+71 use 00DD68E4+4 (Weight3). The three 32-byte tables happen to contain identical values. |
| `RepeatTimer::s_qpcFreq` | 00740DA0+2A → 00FEA750, +36 → 00E9949C in read-only data. At +30 `g_RepeatTimerDefaultSec` points to 00FEA750, the frequency cache. Check operand order. |
| `g_SplitScreenViewportRects` | 006C2F20+55 and 006C3090+55 imply 00F08624 versus the database's 00F0862C. The former matches `g_SplitScreenViewportRectTable`. The latter names its width field. This is a naming conflict. |
| `IVehicleDeletionListener`, `IOnlinePassScreenListener`, `ICameraEffectListener`, `IVehicleListener` vtables | Each uses both 00DE45EC and 00EA5C30. |
| `IOnlineErrorListener` vtable | 00DDB49C, 00DDB2AC and 00EA5C30. |
| `ICreditsSecondaryBase` vtable | 00EA5C30 and 00DD7938. |

Each of these 18 Lua modules binds **two** static symbols inconsistently. The table lists the two observed VAs for each symbol and the related virtual slot where the original stores 00C28B85 instead of the compiled `InitMetadata` target.

| Module | `s_instanceMethods` | `s_instanceProperties` | Slot VA |
|---|---|---|---|
| ZapControllerLuaModule | 0123B50C / 0123B594 | 0123B590 / 0123B598 | 00E028E8 |
| GamerTagLuaModule | 0123B6EC / 0123B774 | 0123B770 / 0123B778 | 00E06084 |
| MarkerLuaModule | 0123B828 / 0123B8B4 | 0123B8B0 / 0123B8B8 | 00E068C4 |
| ScorePromptLuaModule | 0123B998 / 0123BA24 | 0123BA20 / 0123BA28 | 00E07AFC |
| LuaModule_damageFakerVehicleList | 0123D668 / 0123D6F4 | 0123D6F0 / 0123D6F8 | 00E13F7C |
| LuaModule_AbandonedVehicles | 0123D7A8 / 0123D944 | 0123D830 / 0123D948 | 00E14170 |
| LuaModule_PlayerAnalysis | 0123D9F8 / 0123DA84 | 0123DA80 / 0123DA88 | 00E14308 |
| LuaModule_Shop | 0123DCF8 / 0123DD80 | 0123DCFC / 0123DD84 | 00E14AC4 |
| LuaModule_SplitScreen | 0123DD94 / 0123DE1C | 0123DE18 / 0123DE20 | 00E14C6C |
| LuaModule_Chase | 0123DE30 / 0123DEBC | 0123DEB8 / 0123DEC0 | 00E14D9C |
| LuaModule_FelonyVehicleSpawnManager | 0123DF78 / 0123E004 | 0123E000 / 0123E008 | 00E15460 |
| PropSystemLuaModule | 0123BAD8 / 0123BB64 | 0123BB60 / 0123BB68 | 00E07C00 |
| TransitionsLuaModule | 0123BC18 / 0123BCA4 | 0123BCA0 / 0123BCA8 | 00E088F4 |
| PvsDiagnosticsLuaModule | 0123BDE0 / 0123BE6C | 0123BE68 / 0123BE70 | 00E08BD8 |
| AlleyChaserLuaModule | 0123BF24 / 0123BFAC | 0123BFA8 / 0123BFB0 | 00E08DEC |
| BillboardManagerLuaModule | 0123BFBC / 0123C048 | 0123BFC0 / 0123C04C | 00E09014 |
| GuiSpoolerLuaModule | 0123C0DC / 0123C164 | 0123C160 / 0123C168 | 00E09608 |
| LocalisationSpoolerLuaModule | 0123C178 / 0123C204 | 0123C200 / 0123C208 | 00E09720 |

## Cross-TU review

All 522 same-TU and 378 cross-TU code references with identical annotated COFF symbols reached the expected VA. At 385 other sites the original target has a landed definition with a different decorated symbol. There are 186 signature differences and 199 name differences, 237 distinct symbol/VA pairs. For example, callers of `Lua_PCall` at 005E4760 declare an extra integer. C and C++ declarations of `lua_rawequal` disagree across TUs. The C reference at 00662334 goes to 005ED7A0 and the C++ references at 0048C9FA, 0048CAF3 and 0048CBE0 go to 005ED7E0.

The reverse index found 235 VAs with multiple symbols, including 185 referenced by code. Local engine type variations, reused stubs and identical COMDAT folding can cause this. The JSON `aliases` and per-site `review` fields retain the full lists. A spelling difference alone cannot establish a wrong callee. The verifier compares decorated declarations with landed definitions. It cannot reconstruct missing signatures from a stripped PE, and it does not treat free-form inferred database prototypes as ABI proof.

Twenty unanchored or conflicting references have non-const decorations but target read-only data. These include the two AI tables above, `g_InvalidBoardIndex`, `g_InvalidUserId`, `g_InvalidPlatformUserId`, `g_InvalidUserIndex`, `g_HiResMapATextureUid`, `g_HiResMapBTextureUid`, `g_HinfResourceTypeDesc` and `g_ZapInputPanDeadzoneX`. The two unresolved TLS offsets are 0C and 10 at 006CCB48 and 006CCB4E.

## Vtable layout checks

The 1,121 additional checks walk COFF slots once per TU, table definition and observed PE base. They concern reconstructed class layouts. A correct vptr address can still refer to a table whose declared slots are wrong. The 492 failed checks cover 409 unique PE slot addresses. Causes overlap.

- **42 anchored disagreements** include the 18 Lua slots above and `LuaModule_Getaway::InitMetadata` at 00E155A0, also pointing to 00C28B85. The remaining 23 are listed below.
- **53 non-code slot values** suggest oversized placeholder layouts. `CutsceneTrackBase` 00E30EB0+44..4C, flow tables 00E2C27C and 00E2C35C +1C..38, 00E2C5A8+1C..34, 00E2C97C+1C..28, 00E2C790/00E2CB40/00E2CBC8/00E2CC2C +1C..2C and transition tables 00E2E694/00E2E630/00E2E73C +24 reach data outside code.
- **461 slots** implicate 98 COFF symbols with conflicting targets. The affected symbols are grouped below. Placeholder methods and pure virtuals often extend past the apparent original table. Treat such conflicts as layout evidence.

<details>
<summary>Slot inventory</summary>

| Slot | Table and declared method | Expected | PE |
|---|---|---|---|
| 00DD9898 | OnlineOrphanage.OnVehicleLocalityOrControlChanged | 00482130 | 00482000 |
| 00DD99C0 | Orphanage.EvictOneDespawnableActiveEntry | 004866A0 | 00486740 |
| 00DD99C4 | Orphanage.EvictFarthestActiveEntry | 00486740 | 004866A0 |
| 00DDD328 | MenuDescriptor.GetController | 006D2520 | 00C28B85 |
| 00E09848 | SpoolSystemLuaModule.OnUnbindCleanup | 0066D5E0 | 00488A40 |
| 00E190A0 | MenuController.RegisterCallbacks | 006CA230 | 006CC230 |
| 00E190A4 | MenuController.UnregisterCallbacks | 006CA280 | 006CB460 |
| 00E2BAF4 | PlayerCoreStats.OnPlayerJoined | 004EBFA0 | 00781E00 |
| 00E2BAF8 | PlayerCoreStats.OnPlayerLeft | 00781E00 | 00781D20 |
| 00E2BB8C | PlayerGamePlay.OnPlayerJoined | 004EBFA0 | 00782E10 |
| 00E2BB90 | PlayerGamePlay.OnPlayerLeft | 00782E10 | 007853D0 |
| 00E2D2F4 | NetReplicatedObject.SetNetId | 007A10A0 | 007A1070 |
| 00E2D2F8 | NetReplicatedObject.SetIsLocal | 007A1070 | 007A10A0 |
| 00E2D300 | NetReplicatedObject.SetNetId | 007A10A0 | 007A1210 |
| 00E2D308 | NetReplicatedObject.SetIsLocal | 007A1070 | 00C28B85 |
| 00E2D33C | TrafficEventNetObj.SetNetId | 007A10A0 | 007A1070 |
| 00E2D340 | TrafficEventNetObj.SetIsLocal | 007A1070 | 007A10A0 |
| 00E2D48C | SNO.SetNetId | 007A10A0 | 007A2EC0 |
| 00E2D490 | SNO.SetIsLocal | 007A2EC0 | 007A10A0 |
| 00E2D498 | SNO.SetNetId | 007A10A0 | 007A5180 |
| 00E2D4A0 | SNO.SetIsLocal | 007A1070 | 007A2FD0 |
| 00E2E898 | ZapTransitionTask_EnterLevel0Base.OnComplete | 007CAC00 | 0097D7B0 |
| 00E86954 | MmDkCResFont.ReturnZeroFloat | 006C9320 | 00C7ED90 |

| Declaring class or symbol | Methods with contradictory bindings |
|---|---|
| Six interfaces with conflicting vptrs above | VC9 deleting destructor (`??_E`) for each |
| CameraBase | OnDeactivate, SetViewport, SnapshotPreviousState, SyncToRenderCamera, VSlot1/3/4 |
| CutsceneChannelBase | Activate |
| CutsceneTrackBase | EvaluateAtTime, GetParentTrackUid, VSlot04/18/20/2C/30/38/40/44/48 |
| GearSocket | Slot01 through Slot17 |
| IActiveLifeBehaviour | ChangeSubState, UnregisterMenuEvent, vslot04/08/0C/10/14/18/1C/20/24/28/30/34 |
| ICameraEffectListener, ICreditsSecondaryBase | OnCameraEvent, SecondaryStub respectively |
| IOrphanage | FindEntryByVehicle, VSlot01 through VSlot10 |
| IZapTransitionTask | Abort, Init, InitLeaveLevel0, vslot1/4/8 |
| LuaReflectionModuleBase | BindToLua |
| MenuController | VSlot02/05 |
| NetReplicatedObject | SetIsLocal, SetNetId, vslot04/0C/1C/20/24/28 |
| OnlinePlayerManagerBase | OnPlayerJoined, VSlot0 |
| ReplayStream | VFunc04/08/1C/20 |
| TrafficEvent | Slot1, StartEvent |
| ZapComponentBase | Init, SetEnabled, Update |
| CRT | `__purecall` |

</details>

## Negative controls

All 17 offline tests and seven live tests passed. For each of six C++ mutations compared against the original PE, `match.py` still reported zero masked byte differences. The verifier accepted the original control in normal mode and rejected the changed code. A seventh live test compared VC9 output for `"foo"` and `"bar"` with a synthetic image. The original game string for the same-length control is `"tvb"`.

| Mutation | Rejection |
|---|---|
| 008D0070, 1.0f → 2.0f | Float bytes |
| 0074BEA0, `"tvb"` → `"bar"` | String bytes |
| 006C2EA0 and 006C2EC0 both call the X getter | Extern resolves to both 006C3090 and 006C2F20 |
| Same change with both getter definitions compiled | Wrong annotated same-TU target |
| 006CC860, route case 2 to case 4 | Wrong function-relative switch destination |
| 00BAAF30 and 00BAAF40 both read width | One extern resolves to 016ECB1C and 016ECB20 |

The unmodified landing gate passed all 2,842 functions (239,222 bytes) and `tests/run_all.ps1` passed. Relocation checks remain opt-in.
