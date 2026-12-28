# Global size conflicts at `2e99a55`

The ABI audit confirms four disagreements between source declarations. All 16 reported sites declare `extern` objects. All eight decorated data symbols are unresolved in the VC9 x86 report. No storage definition establishes an allocation size. The one-byte sizes come from empty types used only to call methods.

Coverage counts COFF sites with an observed base over total sites. `3U` denotes a struct and `3V` a class in the data symbol. Neither decoration encodes size. All 44 observed sites carry a multiple-symbol review note. Twelve sites lack a target.

| Global | Source sizes in bytes | Observed base | COFF coverage by type | v4 global sites |
| --- | --- | --- | --- | --- |
| `g_InputControlSetManagerA` | 352 / 1 | `0x01209E98` | `3V` manager 6/6, `3V` proxy 1/1 | 7 verified |
| `g_ResourceManager` | 2,613,400 / 16 / 1 | `0x01732BF0` | `3U` 22/28, `3V` 2/4 | 24 verified |
| `g_ResourceObjectPoolOwner` | 10,316 / 1 | `0x019B3BE0` | `3U` 4/4, `3V` 2/3 | 6 verified |
| `g_UidTable` | 8 / 1 | `0x00FEE178` | `3U` 2/2, `3V` 5/8 | 7 unproven |

## InputControlSetManagerA

The [constructor](../decomp/src/profile/input_control_sets.cpp#L457) writes the [final pointer](../decomp/include/profile/InputControlSets.h#L120) at `+0x15C`. [ProfileExt](../decomp/include/profile/ProfileExt.h#L84) and [ProfileManager](../decomp/include/profile/ProfileManager.h#L55) use opaque `0x160` arrays. [CopyActionSlot](../decomp/src/profile/profile_ext.cpp#L412) references A and B separately. B at `0x01209FF8` is exactly `0x160` beyond A, supporting that extent without proving the allocation boundary.

The [world proxy](../decomp/include/world/WorldStreaming.h#L58) only [calls GetCompiledActionTable](../decomp/src/world/world_streaming.cpp#L11). The relocation at `0x0058060D` reaches the [const implementation](../decomp/src/profile/input_control_sets.cpp#L175) at `0x005018B0`. CI flags `matched_va_mismatch` and v4 leaves the binding unproven.

### Two strides for compiled actions

The [range array](../symbols/fields.jsonl#L3799) starts at manager offset `+0xD4`. Each player has four 16-byte range descriptors. The pointer in each descriptor refers to a separate table. Two consumers use different arithmetic on that table.

| Consumer | Evidence in saved VC9 listings under `build/relocs/archive_07eb825/decomp/src/` |
|---|---|
| [InitDualPlayer](../progress/matches.json#L7742) | `world/world_streaming.cpp.cod` lines 343–348 form `table + 4 + 28 * count` for the end pointer. This agrees with the [six-slot builder evidence](../symbols/functions.jsonl#L4198). |
| [IsActionBoundToAxis](../progress/matches.json#L4582) | `profile/input_control_sets.cpp.cod` lines 2146–2153 load the range's pointer and test `table + 10 + 12 * (actionId - first)`. The [source](../decomp/src/profile/input_control_sets.cpp#L186) uses the [two-slot raw entry](../decomp/include/profile/InputControlSets.h#L27). The [axis check ledger](../symbols/functions.jsonl#L4200) records the same 12-byte step. |

At index zero the primary button byte would be at offset 10 in both views. At index one it would be at 22 or 38. The [accessor](../progress/matches.json#L4572) returns the pointer without stepping through entries. Its destination cannot resolve this discrepancy. Establish which table representation reaches each consumer, including group selection and the meaning of the index, before sharing an entry type.

## ResourceManager

The [field layout](../decomp/include/render/GraphicsResourceMgr.h#L118) spans `0x27E098`. [InitializeArenas](../decomp/src/render/graphics_resource_mgr.cpp#L649) links 131,072 slots and writes the final pointer at `+0x27E094`. The separately named [pending pointers, UIDs and count](../decomp/src/render/graphics_manager_core.cpp#L90) have relocation bases `0x0185A6B8`, `0x0186A6B8` and `0x0188A6B8`. Their offsets agree with `+0x127AC8`, `+0x137AC8` and `+0x157AC8`. These support the interior layout. The exact end remains inferred.

[Graphics core](../decomp/include/render/GraphicsManagerCore.h#L119) and [renderer math](../decomp/include/render/RendererMathParams.h#L156) declare only 16 bytes of padding under the same `3U` symbol as the full model. [Menu](../decomp/include/ui/MenuControllerOps.h#L130) and [font](../decomp/include/ui/UiFontDialog.h#L263) declare only `UnregisterRef` with different pointer types. Both call forms target `0x00BAEA80` where observed.

## ResourceObjectPoolOwner

[Renderer math](../decomp/include/render/RendererMathParams.h#L150) declares only `pad[0x284C]` and calls [SelectActivePool](../decomp/src/render/renderer_math_params.cpp#L319). [Graphics](../decomp/include/render/GraphicsResourceMgr.h#L356) and [minimap](../decomp/include/minimap/MinimapMspace.h#L156) are method-only views used for [Shutdown](../decomp/src/render/graphics_resource_mgr.cpp#L334) and [Free](../decomp/src/minimap/minimap_mspace.cpp#L421). Two additional [g_ResourceObjectPool allocation](../decomp/src/render/graphics_manager_core.cpp#L136) sites share the base and are unproven. The proposed end `0x019B642C` falls four bytes before [g_RenderQueue_DeferredResetPending](../decomp/src/render/graphics_manager_core.cpp#L380) at `0x019B6430`. No member access establishes the extent or distinguishes a pool at offset zero from an alias.

## UidTable

[Sky](../decomp/include/world/SkyDomeAnimatedProp.h#L109) and [vehicle](../decomp/src/vehicle/vehicle_spec_vsct.cpp#L25) declare only `Insert` and `Remove` respectively. [Minimap](../decomp/include/minimap/TrafficLaneMovie.h#L111) declares `uint64_t m_entries[1]` at offset zero and [indexes it by the insertion result](../decomp/include/minimap/TrafficLaneMovie.h#L315). [Reset](../decomp/src/minimap/traffic_lane_movie.cpp#L139) has relocations at `0x007686B5` and `0x007686BC` with addends 0 and 4, consistent with two halves of one entry. The database labels the base `g_UidTableEntries`. Neither table capacity nor ownership of the backing array follows from the eight-byte view.

## Reproduce offline

Under `build/`, filter `abi_2e99a55.json` findings to `code == "global-size"` and `level == "confirmed"`. Follow each site's declaration and search the exact global name in `decomp/include` and `decomp/src`. In `ci_v4_integrity23/report.json`, select `unresolved` keys starting with `?` + name + `@@`. Read `coverage.sites_with_target`, `sites` and `by_target`. Check that `relocation_evidence.input_digest` equals `relocs/v4_local_slots_5.json`'s `input_digest`. Group the latter's global `sites` by exact `symbol`, `base`, `addend` and `status`. Inspect `aliases[base]` and subtract bases for the named neighboring globals. Count additional aliases separately.
