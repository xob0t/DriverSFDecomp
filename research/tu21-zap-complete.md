# TU-21 Complete Closure — Shift / Zap Core, Camera Controllers & AutoPilot (`0x007B0000–0x007D0000`)

**Coverage:** **383 / 383 functions (`100.0%`)** across Campaign C Band 3 and Campaign E Wave E1 (`TU-21_p01`, `TU-21_p02`).

## Key Architectural Recoveries (Wave E1 Closure)
- **`dsf_PlayerZapController` (`0xEE4` B) Embedded Sub-Objects Closed:** Resolved all remaining unnamed embedded sub-objects inside `dsf_PlayerZapController`:
  - `dsf_ZapRoadTracker` (`+0x004`, `0xC0` B)
  - `dsf_ZapInputController` (`+0x0C4`, `0x44` B)
  - `dsf_ZapAttackController` (`+0x108`, `0x230` B — resolves `online_controller_a_vtbl`, proves `PlayerZapController+0x18C` is `attack_controller.state`, and links `ZapTargetEligibility_IsUnblocked` `0x007B18F0` to `post_attack_cooldown_ticks +0xA4`)
  - `dsf_ZapVisualController` (`+0x454`, `0xF0` B, embedding `dsf_ZapClipPlaneController` at `+0x18`)
  - `dsf_ZapCameraHeightController` (`+0x56C`, `0x3C` B), `dsf_ZapCameraYawController` (`+0x5A8`, `0x30` B), `dsf_ZapCameraRollController` (`+0x5D8`, `0x24` B), and `dsf_ZapCameraRoadBoundaryController` (`+0xB38`, `0x20` B).
- **`dsf_ZapTransitionTask_EnterLevel0Base` (`ClassFactory 0xBD`, `0x98` B, `0x007CA460–0x007CB940`):** Closed base lifecycle, delayed `((t - t0)/(1 - t0))^6` camera interpolation, `IsMultiplayerBus` DriverEye override, `zap.transitionOver` completion, and `IAIRouteCallback` binding.
- **`dsf_ZapCutsceneStateSnapshot` (`0x1C` B) & `dsf_ZapAIPresenceMgr` (`Engine+0x680`, `ClassFactory 0x1A0`):** Cutscene capture/disable/restore lifecycle and AI-presence tracking during Shift.
- **`dsf_ZapAutoPilot` (`Engine+0x67C`):** Closed remaining `0x007B0090+` tail of the automated Zap road-network autopilot started in `TU-20`.
- **11 Zap Component / NetMsg Vtables (`0x00E2DDD0–0x00E2E910`) & Sigmoid Curve (`0x00F2DFBC`):** Fully registered alongside 23+ X360 porting anchors.
