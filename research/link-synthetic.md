# Synthetic names in the VC9 link probe

All **135 unresolved names, 164 file/name pairs and 318 recorded COFF sites** are accounted for across 21 source files. Every pair has a relocation. The [link probe](../progress/link-evidence.md#L11-L26) found no definition under any of these exact decorations. Ownership remains unknown for all 135 names.

- **132 names, 161 pairs, 281 sites** are references to functions in 69 `.rdata` vtable sections (`??_7`, type 6). These entries alone cannot establish runtime dispatch.
- **3 names, 3 pairs, 37 sites** are actual `.text` references (type 20) inside nine static helpers. Only these three names lack any verifier observation.

## What the verifier supports

| [Target support](../tools/ci_reloc_evidence.py#L152-L185) | Names | Pairs | Sites | Joined | Missing |
| --- | ---: | ---: | ---: | ---: | ---: |
| `address_only` | 69 | 81 | 90 | 90 | 0 |
| `partial` | 35 | 39 | 109 | 70 | 39 |
| `conflicting` | 28 | 41 | 82 | 82 | 0 |
| `unobserved` | 3 | 3 | 37 | 0 | 37 |
| **Total** | **135** | **164** | **318** | **242** | **76** |

The 242 joined sites cover 240 distinct slot addresses. Each has one v4 observation with `source=vtable`, `kind=function_pointer`, zero addend and `target_status=unproven`. None has local verification or a target error. Overall `status` is unproven at 160 and failed at 82 due to contradictory bindings. The totals include all 76 gaps. Their 15 sections never appear as v4 owners or providers.

## Where the references come from

The table groups names by declaring class, including inherited slots in derived tables. Numbered slots account for 123 names, 152 pairs and 272 sites. In names/pairs/sites order, `VSlot` contributes 77/97/140, `vslot` 24/33/75 and `Slot` 22/22/57. Eight [macro-generated](../decomp/include/ui/MenuControllerOps.h#L87-L88) menu entries and one dummy method complete the vtable group.

| Family | Names | Pairs | Sites | Joined | Binding failures (sites) |
| --- | ---: | ---: | ---: | ---: | ---: |
| [MmDkIResourceFactory](../decomp/include/ui/MmDkMenuController.h#L200-L250) VSlot01–34 | 34 | 34 | 68 | 34 | 0 |
| [GearSocket](../decomp/include/core/GearCore.h#L177-L197) Slot01–17 | 17 | 17 | 51 | 51 | 51 |
| [LuaReflectionModuleBase](../decomp/include/lua/LuaMarkersProps.h#L203-L228) vslot3 | 1 | 5 | 41 | 36 | 0 |
| [`_Gear_OpaqueExternal`](../decomp/src/core/gear_core.cpp#L6-L63) | 1 | 1 | 33 | 0 | 0 |
| [MenuController](../decomp/include/ui/MenuControllerOps.h#L375-L385) 9 VSlot and 8 mc entries | 17 | 29 | 29 | 29 | 11 |
| [MenuScreen](../decomp/include/ui/SingleplayerHudOnline.h#L447-L455) VSlot00–08 | 9 | 17 | 26 | 26 | 9 |
| [MmDkIResBase](../decomp/include/ui/MmDkMenuController.h#L33-L74) VSlot01–03 and 06–23 | 21 | 21 | 21 | 21 | 0 |
| [IZapTransitionTask](../decomp/include/zap/ZapEventsTasks.h#L66-L81) | 5 | 10 | 15 | 15 | 9 |
| EnterLevel0 [Base](../decomp/include/zap/ZapTransitionEnterL0.h#L623-L632) and [BaseExtern](../decomp/include/zap/ZapTransitionEnterL0.h#L683-L692) | 10 | 10 | 10 | 10 | 0 |
| [NetReplicatedObject and SNO](../decomp/include/network/SnoSnvManagers.h#L381-L423) | 6 | 6 | 7 | 7 | 0 |
| [VaListHelper consumers](../decomp/src/ui/ui_font_dialog.cpp#L440-L455) | 2 | 2 | 4 | 0 | 0 |
| [CommentaryBankPool](../decomp/include/audio/CommentaryManagerCore.h#L289-L301) Slot04 and Slot18, two specializations | 4 | 4 | 4 | 4 | 0 |
| [MenuDescriptor](../decomp/include/ui/MmDkMenuController.h#L375-L384) | 3 | 3 | 3 | 3 | 0 |
| [TrafficEvent](../decomp/include/vehicle/FelonyEventsLists.h#L215-L237) Slot1 | 1 | 1 | 2 | 2 | 2 |
| [ZapSpawnValidator](../decomp/include/zap/ZapSelectorSpawn.h#L147-L153) | 2 | 2 | 2 | 2 | 0 |
| [NetMsg_CoreStatsSnapshot](../decomp/include/scoring/PlayerGamePlay.h#L123-L129) DummyVMethod | 1 | 1 | 1 | 1 | 0 |
| [GameVehicle](../decomp/include/vehicle/GameVehicleKinematics.h#L489) VSlot00 | 1 | 1 | 1 | 1 | 0 |
| **Total** | **135** | **164** | **318** | **242** | **82** |

**Helper references.** Seven Gear stubs call the [opaque declaration](../decomp/include/core/GearCore.h#L20-L27) 5, 6, 5, 5, 5, 5 and 2 times in source order. Both formatter stubs call `VaListHelper::ConsumeThis` and `VaListHelper_ConsumeArgs` once each. The source describes register-convention scaffolding. The 14 Gear and three UI observations of calls *into* those helpers are separate, unproven and outside the 318.

**Partial coverage.** In [the MmDk menu unit](../decomp/src/ui/mmdk_menu_controller.cpp#L152-L163), each factory decoration appears in the interface table (section 6, unobserved) and the derived table (69, observed). Lua contributes the other five gaps, one base table per file. Its 36 observed entries at +0x0C all point to `0x00640F50`. Atlas and Spawn each have two distinct COFF fields sharing one slot VA (`0x00E0DA04` and `0x00E0AC28`, respectively). Deduplicating by VA would lose two sites.

## Why a provider cannot be selected

- **One name, multiple destinations.** Each GearSocket slot has three destinations across the base and [two derived tables](../decomp/include/core/GearCore.h#L207-L246). Slot01 reaches `0x00CE9000`, `0x00C28B85` and `0x00CEDBB0` respectively. The other 11 conflicting names are MenuController VSlot02–05, MenuScreen VSlot03/06/07, IZapTransitionTask vslot1/4/8 and TrafficEvent Slot1.
- **Multiple names, one address.** Of 159 observed bases, 17 appear in CI’s `shared_bases` (44 selected names, 59 sites). For example, [mc1_0](../decomp/include/ui/MenuControllerOps.h#L383) and [VSlot08](../decomp/include/ui/FrontendSingleplayerHud.h#L386) both reach `0x006CADC0`. Across the selection, 31 sites reach 24 entries marked `exact` in [the match ledger](../progress/matches.json), all under different decorations. At `0x006C93D0` the factory's void VSlot06 overlaps [CreateCResText(void *)](../decomp/src/ui/mmdk_menu_controller.cpp#L72-L75), which returns a resource pointer. This cannot justify an alias or fill the missing interface slot.
- **Competing table definitions.** Five parent references to NetReplicatedObject and SNO at `0x00E2D2F0` and `0x00E2D488` flag [different provider extents](../tools/verify_relocs.py#L1089-L1094). The [event unit](../decomp/include/network/NetworkEventSNO.h#L497-L511) supplies three slots per table and the [manager unit](../decomp/include/network/SnoSnvManagers.h#L381-L423) supplies 15. All seven selected fields belong to the manager unit (sections 161 and 169), although v4 records the event unit as caller. The five parent references are outside the 318 sites. Neither a longer declaration nor an observed address proves the selected implementation or ABI.

## Reproduction and limits

1. In `build/ci_v4_integrity23/report.json` select only `unresolved` entries with `ownership_reason == "synthetic_name"`. All have `estimated_owner=unknown`, `evidence=name_only` and zero CI targets. A [spelling search alone](../tools/ci_compile_link_diag.py#L556-L592) would add seven unrelated `Anchor` names. The [source](../tools/ci_compile_link_diag.py#L65-L86) and [lookup](../tools/ci_compile_link_diag.py#L108-L111) digests match the checkout after CRLF normalization.
2. Count each decoration once, each distinct `(referrer path, decoration)` once and every `units[].coff.undefined[name]` relocation. Match section indices within the owning file. The pair set agrees with 158 LNK2001 and six LNK2019 entries in `link.log` via `units[].object`. Site multiplicities agree with `coverage.sites` and `relocation_evidence.unresolved[name].sites`.
3. The SHA-256 of `build/relocs/v4_local_slots_5.json` matches `relocation_evidence.report_sha256`, and both input digests agree. For exact selected symbols with empty `binding_scope`, [join](../tools/ci_reloc_evidence.py#L52-L106) by owner file, owner section, `owner_offset + va - owner_va`, relocation type and decoration. Compare against the recorded COFF section offset and retain unmatched COFF rows. Every selected v4 observation joined. This offline review makes no claim about unobserved targets, runtime use or safe link substitutions.
