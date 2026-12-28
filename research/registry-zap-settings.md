# Zap settings and camera registry review at `3fb451e`

Offline review of `type_registry_methods17.json`. Each cell gives **issue rows / original groups** from [triage_registry.py](../tools/triage_registry.py#L267), filtered by `issue.get('canonical', issue['type'])`. Unmapped rows are included in warnings.

| Owner | Errors | Warnings | `field.unmapped` |
|---|---:|---:|---:|
| ZapLevelSettings | 3 / 3 | 63 / 28 | 52 / 23 |
| CityLockManager | 6 / 5 | 57 / 35 | 47 / 28 |
| ZapCameraTargetController | 19 / 11 | 39 / 22 | 21 / 11 |
| ZapCutsceneStateSnapshot | 9 / 8 | 31 / 16 | 28 / 14 |
| Camera | 17 / 16 | 23 / 13 | 10 / 6 |
| **Total** | **54 / 43** | **213 / 114** | **158 / 82** |

All 267 rows in 157 groups remain open, including one `odr.layout` per owner and 16 missing assertions grouped by spelling alone. Of 91 repeated member/layout groups, all 11 error groups and 63 warning groups span two recorded layouts. The other 17 repeat one settings layout.

**117 unmapped rows** against [ZapController.h](../types/include/ZapController.h#L132) have a symbol at the same offset and width (52 settings, 47 CityLock, 18 target controller). Type identity remains unproven. The other 41 rows cover ten camera comparisons, three controller comparisons and 28 snapshot comparisons.

## Conflicting extents and partial views

**Camera.** The [0x208 core](../types/include/CameraAndScheduler.h#L114) cannot contain the two 0x4E8 Zap views. [ZapState](../decomp/include/zap/ZapState.h#L21) and [ZapCoreExtended](../decomp/include/zap/ZapCoreExtended.h#L152) expose `m_zapTargetHeight` +0x4BC and `m_zapHeightDirty` +0x4E4. Only the latter exposes `m_orbitYawRad` +0x4C0. Both references lack these five sites. [Derived ZapCamera](../decomp/include/zap/ZapTransitionEnterL0.h#L324) places members at all three offsets. [Camera symbols](../symbols/fields.jsonl#L1314) extend into effect and scene data without establishing Zap ownership. [ReplayCore](../decomp/include/replay/ReplayCore.h#L6) and [ReplaySystem](../decomp/include/replay/ReplaySystem.h#L43) expose +0x1FC/1FD flags in 0x1FE/1 and 0x200/4 prefixes (size/alignment). Six fieldless declarations leave the full extent unknown.

Twelve type errors compare six [Mat44fOps matrices](../decomp/include/camera/CameraControllerScene.h#L165) at +0x08/48/88/C8/108/148 against `dsf_mat44f` in both header and [symbols](../symbols/fields.jsonl#L1292). [CameraSystem](../decomp/include/camera/CameraSystem.h#L125) adds `void *` versus `void **` at +4.

**CityLockManager.** [Barriers](../decomp/include/citylock/CityLockBarriers.h#L287) measures 0xAC0/8. Its [16-byte tangent](../symbols/fields.jsonl#L1709) starts at +0xAAC, exactly where the [0xAAC/4 reference](../types/include/ZapController.h#L225) ends. [AutoPilot](../decomp/include/zap/CityLockAutoPilot.h#L273) is a 0xA98/8 prefix sharing 18 unmapped fields from `m_worldOverlayMode` +0xA48 through `m_luaLoadCallbackRef` +0xA94. [Shield](../decomp/include/zap/ZapAttackShield.h#L47) repeats only `m_maskUvTransform` +0x18 in 0x28 bytes. Three fieldless definitions give no extent evidence. [Symbols](../symbols/fields.jsonl#L1674) disagree on the +0x10 road mask (`uint32_t` versus `ptr32_t`) and +0xD0 list (class versus 0x918 raw bytes).

## Repeated fields and representation differences

**ZapLevelSettings.** All five views span 0x54. [Extended](../decomp/include/zap/ZapCoreExtended.h#L948) and [Lists](../decomp/include/zap/ZapListsSettings.h#L149) repeat 30 fields plus padding. [Transition](../decomp/include/zap/ZapTransitionEnterL0.h#L955) repeats seven [symbolized floats](../symbols/fields.jsonl#L9337) at +0x00–0x18 under header padding. [State](../decomp/include/zap/ZapState.h#L149) repeats `m_targetHeight` +0x28 where [symbols](../symbols/fields.jsonl#L9350) say height and the [header](../types/include/ZapController.h#L137) says orbit radius. Symbols also list the header names at +0x30 and +0x49 as aliases. The [collision setter](../decomp/src/zap/player_zap_controller.cpp#L167) supports [Player’s](../decomp/include/zap/PlayerZapController.h#L141) +0x21 usage. Its alignment 1 versus 4 and `bool` versus [bool8_t](../symbols/fields.jsonl#L9346) remain distinct.

**ZapCameraTargetController.** [Controllers](../decomp/include/zap/ZapCameraCtrls.h#L145) and [Transition](../decomp/include/zap/ZapTransitionEnterL0.h#L823) share 0x88 bytes but disagree on the listener base at +0x14 (`IVehicleListener` versus `IVehicleDeletionListener`). Sixteen errors across [header](../types/include/ZapController.h#L189) and [symbols](../symbols/fields.jsonl#L9282) compare +0x40 `Vec4Point` and +0x54 `Vec4Vector` with `dsf_vec4f`, and the [four-float smoother](../decomp/include/zap/ZapCameraCtrls.h#L30) at +0x64 with its first float (type and size). The header exposes current and target at +0x64/68, padding over the two rates, then mode at +0x74.

At +0 the registry compares a 0x14 base with its four-byte vftable pointer. +0x78 `m_field78`/`saved_mode_444` lacks a symbol. [Core](../decomp/include/zap/ZapCore.h#L97) stops at 0x54. [Selector](../decomp/include/zap/ZapSelectorSpawn.h#L112) and [Extended](../decomp/include/zap/ZapCoreExtended.h#L751) pad to 0x88.

**ZapCutsceneStateSnapshot.** [Player](../decomp/include/zap/PlayerZapController.h#L151) and [Transition](../decomp/include/zap/ZapTransitionEnterL0.h#L988) both measure 0x1C/4. [Capture](../decomp/src/zap/zap_transition_enter_l0.cpp#L400) writes 15 separate flags. [Symbols](../symbols/fields.jsonl#L9310) group them as `bool8_t[15]`, producing size/type conflicts at zero and 28 unmapped interior rows. The views also differ on `bool` versus `bool8_t` through +0x10 and `int32_t` versus `ZapLevel` at +0x14/18.
