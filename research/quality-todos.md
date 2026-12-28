# PC 1.04 matching TODOs

**All 20 historical markers were removed.** The [earlier report](../docs/QUALITY_AUDIT.md#L20) counted 49 comments. Its 20 `stale_todo` rows each named a VA already owned elsewhere. Each VA still has exactly one `FUNCTION` annotation in the owner file named by the audit. The [progress records](../progress/matches.json) report `exact: true` and `byte_diffs: 0` for all 20. This review used source and records only.

## Historical advisories

The first column gives the old line under `decomp/src/`. The removal links show the surrounding code today. Each VA links to its progress entry and each owner links to the current annotation.

| Former marker | VA | Disposition | Current owner |
|---|---|---|---|
| `profile/profile_manager.cpp:233` | [`0x005047F0`](../progress/matches.json#L4992) | [Removed, L231-233](../decomp/src/profile/profile_manager.cpp#L231-L233) | [profile_ext.cpp:39](../decomp/src/profile/profile_ext.cpp#L39) `ProfileManager::ResolveInputDeviceType` |
| `vehicle/felony_events_lists.cpp:140` | [`0x007F20C0`](../progress/matches.json#L28162) | [Removed, L137-141](../decomp/src/vehicle/felony_events_lists.cpp#L137-L141) | [player_analysis_felony.cpp:8](../decomp/src/vehicle/player_analysis_felony.cpp#L8) `TrafficEventLocationSpawner::TrafficEventLocationSpawner` |
| `zap/zap_events_tasks.cpp:195` | [`0x007C58F0`](../progress/matches.json#L26352) | [Removed, L192-201](../decomp/src/zap/zap_events_tasks.cpp#L192-L201) | [zap_transition_tasks_l5.cpp:6](../decomp/src/zap/zap_transition_tasks_l5.cpp#L6) `ZapTransitionTask_LeaveLevel5::ZapTransitionTask_LeaveLevel5` |
| `zap/zap_events_tasks.cpp:201` | [`0x007C5C30`](../progress/matches.json#L26362) | [Removed, L192-201](../decomp/src/zap/zap_events_tasks.cpp#L192-L201) | [zap_transition_tasks_l5.cpp:15](../decomp/src/zap/zap_transition_tasks_l5.cpp#L15) `ZapTransitionTask_LeaveLevel5::ScalarDeletingDtor` |
| `zap/zap_events_tasks.cpp:203` | [`0x007C6640`](../progress/matches.json#L26412) | [Removed, L192-201](../decomp/src/zap/zap_events_tasks.cpp#L192-L201) | [zap_transition_tasks_l5.cpp:24](../decomp/src/zap/zap_transition_tasks_l5.cpp#L24) `ZapTransitionTask_EnterLevel5::ZapTransitionTask_EnterLevel5` |
| `zap/zap_events_tasks.cpp:209` | [`0x007C6990`](../progress/matches.json#L26422) | [Removed, L192-201](../decomp/src/zap/zap_events_tasks.cpp#L192-L201) | [zap_transition_tasks_l5.cpp:32](../decomp/src/zap/zap_transition_tasks_l5.cpp#L32) `ZapTransitionTask_EnterLevel5::ScalarDeletingDtor` |
| `zap/zap_lists_settings.cpp:25` | [`0x007BBAA0`](../progress/matches.json#L25582) | [Removed, L23-25](../decomp/src/zap/zap_lists_settings.cpp#L23-L25) | [zap_core_extended.cpp:443](../decomp/src/zap/zap_core_extended.cpp#L443) `ZapVehicleListMgr::RemoveLockedVehicle` |
| `zap/zap_lists_settings.cpp:27` | [`0x007BBAF0`](../progress/matches.json#L25592) | [Removed, L23-25](../decomp/src/zap/zap_lists_settings.cpp#L23-L25) | [zap_core_extended.cpp:454](../decomp/src/zap/zap_core_extended.cpp#L454) `ZapVehicleListMgr::RemoveUnlockedVehicle` |
| `zap/zap_selector_spawn.cpp:70` | [`0x007C2BF0`](../progress/matches.json#L26112) | [Removed, L68-70](../decomp/src/zap/zap_selector_spawn.cpp#L68-L70) | [zap_transition_enter_l0.cpp:72](../decomp/src/zap/zap_transition_enter_l0.cpp#L72) `ZapTargetSelector::ClearTargets` |
| `zap/zap_state.cpp:9` | [`0x007B6500`](../progress/matches.json#L24832) | [Removed, L7-9](../decomp/src/zap/zap_state.cpp#L7-L9) | [zap_core_extended.cpp:199](../decomp/src/zap/zap_core_extended.cpp#L199) `ZapLevel::operator--` |
| `zap/zap_state.cpp:54` | [`0x007BB150`](../progress/matches.json#L25502) | [Removed, L50-52](../decomp/src/zap/zap_state.cpp#L50-L52) | [zap_core_extended.cpp:414](../decomp/src/zap/zap_core_extended.cpp#L414) `PlayerZapState::SetCurrentLevel` |
| `zap/zap_state.cpp:81` | [`0x007BB880`](../progress/matches.json#L25542) | [Removed, L75-77](../decomp/src/zap/zap_state.cpp#L75-L77) | [zap_core_extended.cpp:432](../decomp/src/zap/zap_core_extended.cpp#L432) `ZapLevel::operator++` |
| `zap/zap_state.cpp:97` | [`0x007BD9C0`](../progress/matches.json#L25812) | [Removed, L88-89](../decomp/src/zap/zap_state.cpp#L88-L89) | [zap_core_extended.cpp:474](../decomp/src/zap/zap_core_extended.cpp#L474) `ZapTimeController::SetTimeControlDisabled` |
| `zap/zap_visual_controller.cpp:3` | [`0x007B81E0`](../progress/matches.json#L25022) | [Removed, L1-3](../decomp/src/zap/zap_visual_controller.cpp#L1-L3) | [zap_core_extended.cpp:304](../decomp/src/zap/zap_core_extended.cpp#L304) `ZapVisualController::UpdateLevel5RenderDetail` |
| `zap/zap_visual_controller.cpp:71` | [`0x007B8EF0`](../progress/matches.json#L25102) | [Removed, L67-69](../decomp/src/zap/zap_visual_controller.cpp#L67-L69) | [zap_core_extended.cpp:311](../decomp/src/zap/zap_core_extended.cpp#L311) `ZapVisualController::~ZapVisualController` |
| `zap/zap_visual_controller.cpp:73` | [`0x007B8FA0`](../progress/matches.json#L25112) | [Removed, L67-69](../decomp/src/zap/zap_visual_controller.cpp#L67-L69) | [zap_core_extended.cpp:319](../decomp/src/zap/zap_core_extended.cpp#L319) `ZapVisualController::SetCoronaVisible` |
| `zap/zap_visual_controller.cpp:87` | [`0x007B9410`](../progress/matches.json#L25132) | [Removed, L79-81](../decomp/src/zap/zap_visual_controller.cpp#L79-L81) | [zap_core_extended.cpp:327](../decomp/src/zap/zap_core_extended.cpp#L327) `ZapVisualController::UpdateCoronaFromPanInput` |
| `zap/zap_visual_controller.cpp:89` | [`0x007B94A0`](../progress/matches.json#L25142) | [Removed, L79-81](../decomp/src/zap/zap_visual_controller.cpp#L79-L81) | [zap_core_extended.cpp:337](../decomp/src/zap/zap_core_extended.cpp#L337) `ZapVisualController::SetOrOverrideCorona` |
| `zap/zap_visual_controller.cpp:91` | [`0x007B9A90`](../progress/matches.json#L25152) | [Removed, L79-81](../decomp/src/zap/zap_visual_controller.cpp#L79-L81) | [zap_core_extended.cpp:356](../decomp/src/zap/zap_core_extended.cpp#L356) `ZapVisualController::PlayZoomInDeniedSound` |
| `zap/zap_visual_controller.cpp:98` | [`0x007B9DE0`](../progress/matches.json#L25182) | [Removed, L84-86](../decomp/src/zap/zap_visual_controller.cpp#L84-L86) | [zap_core_extended.cpp:387](../decomp/src/zap/zap_core_extended.cpp#L387) `ZapVisualController::DestroyShiftRenderEffect` |

## Open work

A scan of 93 source files and 110 headers under `decomp/` found **29 `TODO(match)` comments and 29 VA references** in 10 files. Each comment names one distinct VA. **Zero** appear among the 3,485 annotated VAs in `progress/matches.json` or the 20 historical advisories. The [100.0% spike note](../decomp/src/zap/zap_events_tasks.cpp#L59) remains open because the VA lacks a progress entry.

| File under `decomp/src/` | Comments | Open VAs linked to current comments |
|---|---:|---|
| `profile/input_control_sets.cpp` | 3 | [`0x00502150`](../decomp/src/profile/input_control_sets.cpp#L391), [`0x00502420`](../decomp/src/profile/input_control_sets.cpp#L393), [`0x00502830`](../decomp/src/profile/input_control_sets.cpp#L395) |
| `replay/replay_system.cpp` | 5 | [`0x00738DA0`](../decomp/src/replay/replay_system.cpp#L146), [`0x00738E30`](../decomp/src/replay/replay_system.cpp#L148), [`0x00739CB0`](../decomp/src/replay/replay_system.cpp#L156), [`0x0073C3C0`](../decomp/src/replay/replay_system.cpp#L214), [`0x0073C790`](../decomp/src/replay/replay_system.cpp#L225) |
| `replay/replay_vehicle.cpp` | 4 | [`0x0074A2F0`](../decomp/src/replay/replay_vehicle.cpp#L119), [`0x0074A350`](../decomp/src/replay/replay_vehicle.cpp#L121), [`0x0074A430`](../decomp/src/replay/replay_vehicle.cpp#L131), [`0x0074A800`](../decomp/src/replay/replay_vehicle.cpp#L169) |
| `vehicle/felony_events_lists.cpp` | 5 | [`0x007F0620`](../decomp/src/vehicle/felony_events_lists.cpp#L9), [`0x007F1180`](../decomp/src/vehicle/felony_events_lists.cpp#L33), [`0x007F15A0`](../decomp/src/vehicle/felony_events_lists.cpp#L52), [`0x007F1ED0`](../decomp/src/vehicle/felony_events_lists.cpp#L133), [`0x007F2040`](../decomp/src/vehicle/felony_events_lists.cpp#L135) |
| `vehicle/game_vehicle_core.cpp` | 2 | [`0x008CF000`](../decomp/src/vehicle/game_vehicle_core.cpp#L3), [`0x008CFEF0`](../decomp/src/vehicle/game_vehicle_core.cpp#L199) |
| `vehicle/game_vehicle_ext.cpp` | 3 | [`0x008D1E30`](../decomp/src/vehicle/game_vehicle_ext.cpp#L162), [`0x008D2900`](../decomp/src/vehicle/game_vehicle_ext.cpp#L298), [`0x008D3650`](../decomp/src/vehicle/game_vehicle_ext.cpp#L407) |
| `zap/zap_events_tasks.cpp` | 2 | [`0x007C1F40`](../decomp/src/zap/zap_events_tasks.cpp#L59), [`0x007C4110`](../decomp/src/zap/zap_events_tasks.cpp#L112) |
| `zap/zap_lists_settings.cpp` | 1 | [`0x007BD820`](../decomp/src/zap/zap_lists_settings.cpp#L193) |
| `zap/zap_selector_spawn.cpp` | 3 | [`0x007BE7D0`](../decomp/src/zap/zap_selector_spawn.cpp#L31), [`0x007C2B30`](../decomp/src/zap/zap_selector_spawn.cpp#L68), [`0x007C3530`](../decomp/src/zap/zap_selector_spawn.cpp#L102) |
| `zap/zap_state.cpp` | 1 | [`0x007BAFF0`](../decomp/src/zap/zap_state.cpp#L50) |
