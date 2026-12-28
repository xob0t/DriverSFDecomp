# Player Zap registry review at `3fb451e`

Saved `type_registry_methods17.json`, filtered by explicit canonical owner or exact type fallback. [Original grouping](../tools/triage_registry.py#L267) retains each comparison reference. Counts are **rows / groups**.

| Owner | Errors | Warnings | Total |
|---|---:|---:|---:|
| `PlayerZapController` | 87 / 52 | 85 / 46 | 172 / 98 |
| `PlayerZapState` | 27 / 11 | 32 / 8 | 59 / 19 |
| Both | 114 / 63 | 117 / 54 | 231 / 117 |

These include 33 rows spelled `dsf_PlayerZapController` (13 errors) and two warnings spelled `dsf_PlayerZapState`. All 45 repeated member or layout comparisons span multiple [recorded owner layouts](../tools/triage_registry.py#L245). Keep the six controller and five state `assert.missing` warnings grouped by spelling only.

## Incompatible complete definitions

Each owner has one `odr.layout` error. Ten controller definitions differ in size, alignment, methods and fields. Five have the [portable stride](../types/include/ZapController.h#L294) of `0xEE4`. The [method-only declaration](../decomp/include/world/OrphanageAssist.h#L297) occupies one byte. Four `layout.prefix` warnings cover [0xC4](../decomp/include/zap/ZapCameraCtrls.h#L81), [0x3CC](../decomp/include/zap/ZapListsSettings.h#L56) and two `0xEE0` views in [ZapEventsTasks](../decomp/include/zap/ZapEventsTasks.h#L171) and [ZapSelectorSpawn](../decomp/include/zap/ZapSelectorSpawn.h#L132). Both omit the [trailing flag](../symbols/fields.jsonl#L5823). Isolate partial definitions before sharing types or indexing arrays.

## Embedded and partial views

All 31 `field.size` errors belong to the controller. The following four [embedded members](../decomp/include/zap/ZapCoreExtended.h#L1040) account for 18. Each portable `ptr32_t` describes the leading word. The registry compares declarations to that word and the word back to the ledger.

| Offset | Declaration | Ledger extent | Portable member | Size rows |
|---|---|---|---|---:|
| `+0xC4` | [`m_inputController`](../decomp/include/zap/PlayerZapController.h#L182) | [`input_controller` 0x44](../symbols/fields.jsonl#L5777) | [`zap_input_controller_vtbl`](../types/include/ZapController.h#L239) | 6 |
| `+0x108` | [`m_attackController`](../decomp/include/zap/ZapTransitionEnterL0.h#L1019) | [`attack_controller` 0x230](../symbols/fields.jsonl#L5778) | [`online_controller_a_vtbl`](../types/include/ZapController.h#L241) | 4 |
| `+0x5A8` | [`m_yawController`](../decomp/include/zap/ZapEventsTasks.h#L181) | [`yaw_controller` 0x30](../symbols/fields.jsonl#L5805) | [`hud_element_5a8_vtbl`](../types/include/ZapController.h#L256) | 4 |
| `+0x5D8` | [`m_rollController`](../decomp/include/zap/ZapEventsTasks.h#L182) | [`roll_controller` 0x24](../symbols/fields.jsonl#L5806) | [`reticle_widget_5d8_vtbl`](../types/include/ZapController.h#L258) | 4 |

- **`+0xB58` (7 size rows).** Six `m_settings` type rows compare `ZapSettings` with [`levels`, `dsf_ZapLevelSettings[9]`](../types/include/ZapController.h#L267). Five [0x380 declarations](../decomp/include/zap/ZapCoreExtended.h#L1055) exceed the portable array. The [sixth](../decomp/include/zap/PlayerZapController.h#L195) and array each span [`0x2F4`](../decomp/include/zap/PlayerZapController.h#L147) against [`settings`, `dsf_ZapSettings` 0x380](../symbols/fields.jsonl#L5813). Preserve the [0x8C tail](../decomp/include/zap/PlayerZapController.h#L196) starting at [`target_sel_params`](../types/include/ZapController.h#L268) and ending just before [`local_id`](../symbols/fields.jsonl#L5821). The [extended view](../decomp/include/zap/ZapTransitionEnterL0.h#L975) names fields there.
- **`+0xB0C` (4).** [`online_controller_b`](../symbols/fields.jsonl#L5810) records four bytes of `dsf_IZapComponent`. [`ZapSpawnController`](../decomp/include/zap/ZapCoreExtended.h#L1053), [`ZapSpawnValidator`](../decomp/include/zap/ZapTransitionEnterL0.h#L1031) and [`spawn_validator`](../types/include/ZapController.h#L265) reserve `0x2C` to [`+0xB38`](../symbols/fields.jsonl#L5811). Verify concrete identity separately from dispatch.
- **`+0x3CC` (2).** One [`m_cameraMovementCtrl`](../decomp/include/zap/ZapEventsTasks.h#L176) spans `0x7C` plus `0xC` padding against both [`camera_movement_ctrl`](../symbols/fields.jsonl#L5788) and [`cam_target_ctrl`](../types/include/ZapController.h#L248) at `0x88`. [Pointers and flags](../decomp/include/zap/ZapTransitionEnterL0.h#L835) occupy that tail. Six [`m_visualController`](../decomp/include/zap/ZapEventsTasks.h#L178) warnings reflect [portable padding](../types/include/ZapController.h#L249) at the [next boundary](../symbols/fields.jsonl#L5797).

## Repeated type evidence

Of 55 controller `field.type` errors, 39 occur at those seven offsets. Ten more compare five `Full` types against two references each. For example, [`PlayerZapStateFull`](../decomp/include/zap/PlayerZapController.h#L186) meets `dsf_PlayerZapState` in both the [ledger](../symbols/fields.jsonl#L5786) and [portable header](../types/include/ZapController.h#L247). Review the remaining pairs separately. [`ZapEventDispatcher`](../decomp/include/zap/ZapTransitionEnterL0.h#L1025) and [`dsf_ZapCallbackMgr`](../symbols/fields.jsonl#L5800) share a `0x28` extent. [`Camera *` and `bool`](../decomp/include/zap/ZapState.h#L227) differ from [`ZapCamera *` and `bool8_t`](../symbols/fields.jsonl#L5822) at equal widths. Width alone cannot establish type identity.

Seven `PlayerZapState` definitions differ in methods and fields. All occupy [0x30 bytes](../decomp/include/zap/ZapCoreExtended.h#L748) with four-byte alignment. Of 26 type errors, 24 compare four-byte [`ZapLevel` wrappers](../decomp/include/zap/ZapState.h#L69) at `+0x14/18/1C/24` in [CoreExtended](../decomp/include/zap/ZapCoreExtended.h#L725), [State](../decomp/include/zap/ZapState.h#L164) and [TransitionEnterL0](../decomp/include/zap/ZapTransitionEnterL0.h#L801) against both [ledger](../symbols/fields.jsonl#L5824) and [portable](../types/include/ZapController.h#L150) `int32_t` fields. Preserve `m_level1C`, [`m_activeLevel`](../decomp/include/zap/ZapVisualController.h#L152), [`level_1c`](../symbols/fields.jsonl#L5826) and [`active_level`](../types/include/ZapController.h#L152) pending semantic review.

The remaining two compare [`bool`](../decomp/include/zap/ZapState.h#L170) with [`bool8_t`](../symbols/fields.jsonl#L5830). Six definitions expose `m_flag2C` and `m_overrideAltitude` inside [`_pad_2C`](../types/include/ZapController.h#L156), generating twelve unmapped warnings. The [embedded state](../types/include/ZapController.h#L247) puts [`override_altitude_flag`](../symbols/fields.jsonl#L5831) at controller offset `0x39C + 0x2D = 0x3C9`. Reconcile its use with [`enter_level0_spline_active`](../symbols/fields.jsonl#L5787) before naming that byte.
