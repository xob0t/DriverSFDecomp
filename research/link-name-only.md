# Unknown link owners from name lookup

**157 decorated names, 199 file/name pairs, 317 COFF sites in 29 files.** CI recovered no caller or target at any of them. V4 covers 292 sites, including 56 with local evidence for the candidate address. **All 157 owners remain unknown.** A registry label, shared address or matching lookup key cannot establish a provider or ABI.

| CI ownership reason | V4 target support | Names | Pairs | Sites | Joined |
|---|---|---:|---:|---:|---:|
| `name_only` | Address only | 116 | 125 | 130 | 130 |
| | Conflicting | 6 | 14 | 32 | 27 |
| | Partial | 3 | 11 | 84 | 73 |
| | Unobserved | 6 | 6 | 9 | 0 |
| **Subtotal** | | **131** | **156** | **255** | **230** |
| `unique_name_candidate` | Corroborated | 21 | 38 | 56 | 56 |
| | Address only | 1 | 1 | 2 | 2 |
| | Contradicted | 4 | 4 | 4 | 4 |
| **Subtotal** | | **26** | **43** | **62** | **62** |

Coverage is full for 147 names, partial for four and absent for six. Of the 199 pairs, 177 are fully observed, 13 partly observed and nine unobserved. [Conflict takes precedence over partial coverage](../tools/ci_reloc_evidence.py#L167) for `LuaReflectionModuleBase::BindToLua`. The 292 observations cover 262 distinct image fields. Each joins once, with zero addend. Use `owner_file` for attribution because 36 table walks start in a different file. V4 reports 56 verified, 205 unproven and 31 failed sites. Of the failures, 24 have only binding errors, four only local errors and three both.

## Where the references come from

Each name's referrers fall in one `decomp/src` directory. The triples count **names / pairs / sites**. Lua and Zap account for 223 of 317 sites.

| Directory | Name only | Candidate | Joined / sites | Source evidence |
|---|---:|---:|---:|---|
| lua | 34/46/132 | — | 117/132 | [Reflection slots](../decomp/include/lua/LuaMarkersProps.h#L205) |
| zap | 40/48/53 | 12/25/38 | 88/91 | [Component methods](../decomp/include/zap/ZapComponentBase.h#L20) |
| ui | 23/28/31 | 4/4/4 | 32/35 | [MenuController](../decomp/include/ui/MenuControllerOps.h#L375) alone contributes 12/17/17 |
| vehicle | 4/4/6 | 5/9/13 | 17/19 | [Traffic events](../decomp/include/vehicle/FelonyEventsLists.h#L228) and spawners |
| network | 4/4/6 | 5/5/7 | 13/13 | [NetReplicatedObject](../decomp/include/network/SnoSnvManagers.h#L384) and [SNO](../decomp/include/network/SnoSnvManagers.h#L415) |
| render | 11/11/11 | — | 11/11 | [MdxnWrapperBase](../decomp/include/render/GraphicsResourceMgr.h#L420) has eight Stub names plus Bind, Release and Update |
| audio | 5/5/5 | — | 5/5 | [Two pool sizes](../decomp/include/audio/CommentaryManagerCore.h#L357) each reference Slot0C and GetBank, plus a [listener](../decomp/include/audio/CommentaryManagerCore.h#L106) |
| scoring | 4/4/4 | — | 4/4 | [Join and update methods](../decomp/include/scoring/PlayerGamePlay.h#L288) on [two classes](../decomp/include/scoring/PlayerGamePlay.h#L367) |
| core | 3/3/3 | — | 3/3 | [GearSocket and derivatives](../decomp/include/core/GearCore.h#L197) declare IsOpen |
| cutscene | 1/1/2 | — | 0/2 | [Local statics](../decomp/src/cutscene/cutscene_track_types.cpp#L207) |
| fx | 1/1/1 | — | 1/1 | [Geometry builder](../decomp/include/fx/DynamicLightPool.h#L296) |
| profile | 1/1/1 | — | 1/1 | [Platform user event](../decomp/include/profile/ProfileExt.h#L429) |

**306 sites** are DIR32 fields in 107 `.rdata` sections keyed by `??_7`. V4 observes 288 as vtable function pointers. The **11 code fields** comprise nine REL32 and two SECREL. Addresses and offsets are hexadecimal. [CI recovery](../tools/_ci_msvc.py#L118) requires a recorded function, a supported relocation and a successful whole-span comparison. The four joined code fields are all in [MenuRenderJob_Execute](../decomp/src/ui/frontend_singleplayer_hud.cpp#L80), section 135. At `+7A`, `IsCurrentThread` reaches [008FC840](../symbols/functions.jsonl#L17723) with local support. At `+CC`, `Render` reaches shared `00AB7680`. The [two thread-local pointers](../decomp/include/ui/FrontendSingleplayerHud.h#L296) at `+A8/+AE` have unresolved SECREL definitions. CI records no reason for the two missing REL32 targets.

### All 25 gaps

Each of these 13 file/section pairs has one definition at offset zero. None appears as a v4 owner or provider section. Section numbers are decimal and local to the file. A gap gives no destination.

| COFF origin | Missing fields |
|---|---|
| `LuaReflectionModuleBase` vtables in [markers](../decomp/include/lua/LuaMarkersProps.h#L225) 163, [felony/shop](../decomp/include/lua/LuaModulesFelonyShop.h#L177) 168, [race/atlas](../decomp/include/lua/LuaRaceAtlasModules.h#L226) 145, [spawn/routes](../decomp/include/lua/LuaSpawnRoutesModules.h#L269) 157 and [spool/props](../decomp/include/lua/LuaSpoolPropsModules.h#L257) 161 | 15, one each at `+04/+10/+18` in all five base tables |
| [ZapInputComponentBase](../decomp/include/zap/ZapInputController.h#L104) 6 | 3 at `+00/+08/+0C`. Only Init also occurs under the same decoration in the [derived table](../decomp/include/zap/ZapInputController.h#L110), where section 52 points to `009275C0`. SetEnabled and Update have no observation. |
| `cutscene_track_types` 250, 252 | 2 at `+06` in `.text$yd`, exit wrappers for `s_driverSaloon` and `s_vehicleDefault` referencing [~AnimNameHash](../decomp/include/cutscene/CutsceneTrackTypes.h#L283) |
| `mmdk_menu_controller` 8, 71, 118 | 3 at `+04/+01/+04` referencing [~MmDkIResourceFactory](../decomp/include/ui/MmDkMenuController.h#L206) from two deleting destructors and the [derived](../decomp/include/ui/MmDkMenuController.h#L244) destructor |
| `felony_events_lists` 38, 55 | 2 at `+04` from deleting destructors referencing [~TrafficEventPlayerTargeted and ~TrafficFelony](../decomp/include/vehicle/FelonyEventsLists.h#L237) |

## What the addresses establish

Rebuilding the [lookup index](../tools/ci_compile_link_diag.py#L520) gives zero VAs for all 131 `name_only` keys and one each for the other 26. No selected key collides with another unresolved spelling. Across v4, 40 selected decorations touch 16 bases shared with other decorations. Even among `name_only`, 49 observations for 13 names reach seven landed addresses under other symbols. For example, [four widget methods](../decomp/include/ui/FrontendSingleplayerHud.h#L323) and [OnBackEvent](../decomp/include/ui/SingleplayerHudOnline.h#L456) share [00588650](../symbols/functions.jsonl#L5962) despite differing argument types.

**LuaReflectionModuleBase accounts for 3/15/101.** GetName and OnUnbindCleanup each have 36 of 41 sites observed at [00647B70](../symbols/functions.jsonl#L8234) and [00488A40](../symbols/functions.jsonl#L1659) respectively. BindToLua has 14 of 19 observed across **12 bases**. The [race](../decomp/include/lua/LuaRaceAtlasModules.h#L234) and [spawn](../decomp/include/lua/LuaSpawnRoutesModules.h#L277) macros inherit that slot, yielding six and eight observed references. The [marker](../decomp/include/lua/LuaMarkersProps.h#L251), [felony](../decomp/include/lua/LuaModulesFelonyShop.h#L221) and [spool](../decomp/include/lua/LuaSpoolPropsModules.h#L283) declarations introduce separate overrides. The remaining 31 Lua names each contribute one site, comprising 22 BindToLua, five InitMetadata reaching [`_purecall`](../symbols/functions.jsonl#L18894), three UnbindFromLua and [OnPropFound](../decomp/include/lua/LuaSpoolPropsModules.h#L375).

**Five more decorations have conflicting bindings.** Together with BindToLua these account for all 27 binding errors.

| Reference | Observed bases in table order |
|---|---|
| [IZapTransitionTask](../decomp/include/zap/ZapEventsTasks.h#L76), then LeaveLevel5 and EnterLevel5 | Init `+0C` → `007C5CE0 / 009275C0 / 009275C0`. Abort `+14` → `0097D7B0 / 007C5980 / 007C66D0`. InitLeaveLevel0 `+24` → `6150415A / 400F29F7 / 400F29F7`. All three `+24` fields fail the absolute code pointer check. Recheck the table extent. |
| [MenuController](../decomp/include/ui/MenuControllerOps.h#L378), then [OnlineMenuController](../decomp/include/ui/SingleplayerHudOnline.h#L1067) | OnLoaded `+0C` → `0097D7B0 / 006D3890` |
| [TrafficEventPlayerTargeted and TrafficFelony](../decomp/include/vehicle/FelonyEventsLists.h#L232) | TrafficEvent::StartEvent `+0C` → `007F04B0 / 007F18C0` |

### All 26 candidates

CI classifies 17/26/43 as `unmatched_native`, 7/7/9 as `matched_va_mismatch` and 2/10/10 as `import`. The following groups partition the 26 names.

**Four contradicted slots** each contribute one pair and one site. The three UI candidates have exported nonvirtual definitions. The Zap candidate has no landed definition.

| Virtual declaration | Field | Lookup → observed | Independent check |
|---|---|---|---|
| [MenuDescriptor::GetController](../decomp/include/ui/MmDkMenuController.h#L385) | `00DDD328` | `006D2520 → 00C28B85` | The [nonvirtual accessor](../decomp/include/ui/SingleplayerHudOnline.h#L429) [returns a cached member](../decomp/src/ui/singleplayer_hud_online.cpp#L303). The observed field reaches `_purecall`. |
| [MenuController::RegisterCallbacks](../decomp/include/ui/MenuControllerOps.h#L385) | `00E190A0` | `006CA230 → 006CC230` | The [landed address](../decomp/src/ui/mmdk_menu_controller.cpp#L268) appears at `+48`, labeled InitMenu. |
| [MenuController::UnregisterCallbacks](../decomp/include/ui/MenuControllerOps.h#L386) | `00E190A4` | `006CA280 → 006CB460` | The [landed address](../decomp/src/ui/mmdk_menu_controller.cpp#L283) appears at `+4C`, labeled DestroyMenu. [Another header](../decomp/include/ui/MmDkMenuController.h#L418) leaves `+40…+4C` unnamed and declares both callback methods nonvirtual. |
| [ZapTransitionTask_EnterLevel0Base::OnComplete](../decomp/include/zap/ZapTransitionEnterL0.h#L628) | `00E2E898` | `007CAC00 → 0097D7B0` | The [table record](../symbols/vtables.jsonl#L611) places the lookup VA at index 4 (`+10`). The header puts OnComplete at `+14`, which reaches a [shared empty return](../symbols/functions.jsonl#L18057). |

**The other four landed candidates** account for six sites. [Virtual declarations](../decomp/include/network/SnoSnvManagers.h#L386) and [SNO overrides](../decomp/include/network/SnoSnvManagers.h#L419) request `UAE/UBE` where [NetReplicatedObject](../decomp/include/network/NetworkEventSno.h#L509) and [SNO](../decomp/include/network/NetworkEventSno.h#L553) export `QAE/QBE`. SetMigrationType (2), UnpackUpdate (1) and GetPosition (1) have local corroboration with signature warnings. AttachComponent is address-only. Both `+2C` fields (`00E2D31C` and `00E2D4B4`) reach [007A1190](../decomp/src/network/network_event_sno.cpp#L141) with a callee spelling warning. All seven landed candidates are cross-file decoration mismatches.

**The other 18 corroborated candidates** contribute 35 pairs and 52 sites. All 56 corroborated observations cite `function DB`. The two [TU-29](../builds/tu-atlas.jsonl#L29) addresses below explain the two CI `import` classifications without settling ownership.

| Methods | Names / pairs / sites |
|---|---:|
| [ZapComponentBase](../decomp/include/zap/ZapComponentBase.h#L20) SetEnabled (19 sites), [Init](../symbols/functions.jsonl#L18055) and [Update](../symbols/functions.jsonl#L18057) (five each, shared TU-29 bases `009275C0` and `0097D7B0`) | 3/16/29 |
| [TrafficEventSpawnerBase](../decomp/include/vehicle/TrafficEventSpawnerBase.h#L33) GetSpawnProbability, AddEntry, GetEntryCount and GetEntry (three each), plus [TrafficEventLocationSpawner::TriggerSpawn](../decomp/include/vehicle/PlayerAnalysisFelony.h#L406) | 5/9/13 |
| [OnLeaveLevel and OnExitZap](../decomp/include/zap/ZapEventsTasks.h#L200) Execute, [ZapVehicleListMgr](../decomp/include/zap/ZapListsSettings.h#L131) Init and Update, [height and yaw](../decomp/include/zap/ZapCameraCtrls.h#L87) and [input](../decomp/include/zap/ZapInputController.h#L137) controller Update, [EnterLevel0Base::InitExtended](../decomp/include/zap/ZapTransitionEnterL0.h#L633) | 8/8/8 |
| [SNO::PackUpdate](../decomp/include/network/SnoSnvManagers.h#L419) and [ThreadAffinityGuard::IsCurrentThread](../decomp/src/ui/frontend_singleplayer_hud.cpp#L83) | 2/2/2 |

## Reproduce the selection

The v4 text SHA-256 begins `3a1b365c54702f90` and agrees with `relocation_evidence.report_sha256`. This prints one row per recorded field, including gaps. Filter [ownership reason](../tools/ci_compile_link_diag.py#L504) because [CI coverage](../tools/ci_compile_link_diag.py#L556) labels both groups `name_only`. The counters compare the [exact COFF locations](../tools/ci_reloc_evidence.py#L89) in both directions without collapsing repeated table addresses.

```python
from collections import Counter
from pathlib import Path
import json

build = Path("build")
ci = json.loads((build / "ci_v4_integrity23/report.json").read_text(encoding="utf8"))
v4 = json.loads((build / "relocs/v4_local_slots_5.json").read_text(encoding="utf8"))
ev = ci["relocation_evidence"]
names = {n: r for n, r in ci["unresolved"].items() if r["estimated_owner"] == "unknown"
         and r["ownership_reason"] in {"name_only", "unique_name_candidate"}}
rows = [(n, t) for n in names for t in ev["unresolved"][n]["sites"]]
def field(n, f, t):
    return n, f, t["section"], t["section_offset"], t["type"]
coff = Counter(field(n, a["path"], t) for a in ci["units"]
               for n, ts in a.get("coff", {}).get("undefined", {}).items() if n in names for t in ts)
assert coff == Counter(field(n, t["owner_file"], t) for n, t in rows)
assert {(n, f) for n, f, *_ in coff} == {(n, f) for n in names for f in names[n]["referrers"]}
raw = Counter((o["symbol"], o["owner_file"], o["owner_section"],
               o["owner_offset"] + int(o["va"], 16) - int(o["owner_va"], 16),
               o["relocation"], o["va"], o["base"]) for o in v4["sites"]
              if o["symbol"] in names and o["binding_scope"] == "")
assert raw == Counter((*field(n, t["owner_file"], t), o["va"], o["base"])
                      for n, t in rows for o in t["observations"])
assert (len(names), len({(n, f) for n, f, *_ in coff}), len(rows), sum(raw.values())) == (157, 199, 317, 292)
for n, t in rows:
    print(*field(n, t["owner_file"], t), names[n]["ownership_reason"],
          ev["unresolved"][n]["target_support"]["state"], [o["base"] for o in t["observations"]])
```
