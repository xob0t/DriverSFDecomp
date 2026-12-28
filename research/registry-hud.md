# HUD registry review at `3fb451e`

The review covers issues in the original `build/type_registry_methods17.json` where `issue.get('canonical', issue['type'])` exactly matches an owner below. [Registry triage](../tools/triage_registry.py#L267) keeps different references separate. Each `odr.layout` counts once. [Missing assertions](../tools/triage_registry.py#L115) group by spelling alone.

| Owner | Errors | Error groups | Warnings | Warning groups |
|---|---:|---:|---:|---:|
| `MinimapViewport` | 14 | 14 | 56 | 56 |
| `SingleplayerHUD` | 8 | 7 | 37 | 35 |
| `MenuController` | 8 | 4 | 32 | 10 |
| **Total** | **30** | **25** | **125** | **101** |

**155 issues in 126 groups.** All eight repeated member comparisons span multiple [recorded layouts](../tools/triage_registry.py#L213). Shared storage alone cannot establish a common C++ definition.

## MinimapViewport

The [C++ record](../decomp/include/minimap/MinimapMspace.h#L405) and [sparse `dsf_MinimapViewport`](../types/include/UiAudioNetwork.h#L34) share a [`0x1A120` stride](../types/include/UiAudioNetwork.h#L301). The registry records incompatible alignments of 8 and 4 respectively. Of 44 unmapped warnings, 30 compare against the sparse header and 14 against the field catalog.

- At `+0x1091C`, [`FixedVector<MinimapHighlightEntry, 64>`](../decomp/include/minimap/MinimapMspace.h#L411) spans `0x204` bytes. The [`0x200` array](../symbols/fields.jsonl#L4347) plus [trailing count](../decomp/include/minimap/MinimapMspace.h#L228) at `+0x10B1C` explain the size difference. Both views leave the next field at `+0x10B20`.
- At `+0x19FE8`, [four successive stores](../decomp/src/minimap/minimap_mspace.cpp#L120) cover [`viewport_rect_params`](../symbols/fields.jsonl#L4366). Comparing only `m_viewportWidth` gives 4 versus 16 bytes. Both errors reported as `dsf_MinimapViewport` compare [`dsf_mat44f` and `dsf_vec4f`](../types/include/dsf_types.h#L31) with [`float[16]`](../symbols/fields.jsonl#L4356) and `float[4]`. [`Mat44f`](../decomp/include/dsf_decomp.h#L13) also spans 64 bytes.
- [`RenderTargetHandle`](../decomp/include/minimap/MinimapMspace.h#L73) wraps `uint32_t` at `+0x1115C`. At `+0x11160`, [`uint32_t m_renderViewHandle`](../decomp/src/minimap/minimap_mspace.cpp#L275) feeds marker updates. The [`int32_t hud_ready_state` zero test and `render_view_ptr` alias](../symbols/fields.jsonl#L4353) leave signedness and pointer identity open.

## SingleplayerHUD

[Frontend](../decomp/include/ui/FrontendSingleplayerHud.h#L681) and [Online](../decomp/include/ui/SingleplayerHudOnline.h#L852) share a `0x30` controller base. Their complementary partial definitions differ in size/alignment (`0xD08/4`, `0x15B0/8`). [Online unlock fields](../decomp/include/ui/SingleplayerHudOnline.h#L884) begin where Frontend ends.

- Both place [25 pointers](../symbols/fields.jsonl#L7389) at `+0x30`. Frontend extends `HudMenuVars` from `0x64` to `0x68` with [`m_flags64[2]` and padding](../decomp/include/ui/FrontendSingleplayerHud.h#L603). Its [zeroed flags](../decomp/src/ui/frontend_singleplayer_hud.cpp#L337) overlap Online's separately [updated `m_ssZapBlockedCache`](../decomp/include/ui/SingleplayerHudOnline.h#L922) at `+0x94`. Ownership remains open.
- [Ten markers and a count](../decomp/include/ui/FrontendSingleplayerHud.h#L695) occupy the [vector](../decomp/include/ui/SingleplayerHudOnline.h#L860) span `+0x138..+0x3E3`. Frontend [queues unsigned values](../decomp/src/ui/frontend_singleplayer_hud.cpp#L432) and Online [prints them as signed](../decomp/src/ui/singleplayer_hud_online.cpp#L194).
- Both declare [`MmDkPage *m_masterPage`](../decomp/include/ui/FrontendSingleplayerHud.h#L705) at [`+0x7E8`](../decomp/include/ui/SingleplayerHudOnline.h#L864). The [catalog](../symbols/fields.jsonl#L7411) spells it `MmDk_Page *`. Pointee equivalence is unproved.
- [Preview](../symbols/fields.jsonl#L7393), [dare and credit](../symbols/fields.jsonl#L7412) byte arrays fit `ZapVehiclePreviewInfo[2]`, `HudDareSlot[6]` and six `0x14` credit slots. [`HudCreditLineSlot`](../decomp/include/ui/FrontendSingleplayerHud.h#L662) uses integers where [`CreditLineSlot`](../decomp/include/ui/SingleplayerHudOnline.h#L805) declares text pointers. Their shared stride cannot resolve those types.

## MenuController

Of 13 definitions, four extend to `0x30`, six expose shorter prefixes ([`0xC`](../decomp/include/ui/UiFontDialog.h#L492), [`0x20`](../decomp/include/ui/GarageFrontend.h#L526), [`0x24`](../decomp/include/ui/MmDkMenuController.h#L388)), and [Profile](../decomp/include/profile/ProfileExt.h#L101), [FlowStatesTail](../decomp/include/scoring/FlowStatesTail.h#L471) and [ZapAttackShield](../decomp/include/zap/ZapAttackShield.h#L109) declare methods only. The ten definitions with fields share one missing-assertion group.

Four refine [`void *screen_list_provider`](../symbols/fields.jsonl#L4268) at `+0x10` to [`MenuScreenListProvider *`](../decomp/include/ui/MenuControllerOps.h#L360). Five share `m_callbackTable` and `m_field18` at `+0x14/+0x18`. The [constructor](../decomp/src/ui/menu_controller_ops.cpp#L154) clears both unmapped fields. [Callback registration](../decomp/src/ui/mmdk_menu_controller.cpp#L277) uses the first.

[Ops](../decomp/include/ui/MenuControllerOps.h#L368), [Multiplayer](../decomp/include/ui/MultiplayerOnlineHud.h#L408) and [Online](../decomp/include/ui/SingleplayerHudOnline.h#L391) each trigger size and type errors against [`button_state_p1`](../symbols/fields.jsonl#L4273) alone. [Indexing by player then buffer](../decomp/src/ui/menu_controller_ops.cpp#L125) maps `m_buttonStates[2][2]` onto [Frontend's two arrays](../decomp/include/ui/FrontendSingleplayerHud.h#L369) at `+0x24/+0x28`. Ops bits 0 and 1 share [`input_flags`](../symbols/fields.jsonl#L4276) at `+0x2D`.

At `+8`, [Zap's `MenuSceneNode *`](../decomp/include/zap/ZapCoreExtended.h#L278) and [`MmDkMenu *`](../decomp/include/ui/MmDkMenuController.h#L391) support analogous [sprite](../decomp/src/zap/zap_core_extended.cpp#L65) and [resource](../symbols/fields.jsonl#L491) lookups through `+0x280` and virtual slot `+0x14`. Identity remains unproved. Virtual destructor positions directly conflict between [Ops slot 0](../decomp/include/ui/MenuControllerOps.h#L375) and [Online slot 5](../decomp/include/ui/SingleplayerHudOnline.h#L403).
