# Driver: San Francisco · PC 1.04 matching progress

Regenerate with `python tools/generate_dashboard.py`. Run `python tools/generate_dashboard.py --validate` to check without writing.
Open [the interactive dashboard](dashboard.html) offline or read [the JSON report](dashboard.json).

- **Indexed code coverage** · 491,843 / 4,117,174 B (11.9461%) across 6,107 indexed functions
- **Matched-span coverage** · 510,631 / 4,117,174 B (12.4025%) with relocations masked
- **Fuzzy coverage** · 12.4025% by weighted span

**6,637 / 18,242 functions** (36.3831%) · 6,637 tracked · 180 landed source files · 20 subsystems · 28 / 28 active bands

0 fuzzy-only functions (0 B). Weighted fuzzy coverage totals 510,631.0 B.

## Span reconciliation

The denominator sums Reflections engine code in the TU atlas within the PE `.text` section. The landing gate compares original spans with relocation fields masked. Remaining counts subtract landed spans and functions from atlas totals.

The AOT index agrees with the atlas in every native band. 1012 `SIZE` annotations account for +18,788 B net.

| Component | Bytes |
|---|---:|
| Indexed code | 491,843 |
| Switch-table data (67 tables) | +3,567 |
| Switch-table alignment | +106 |
| Internal alignment gaps | +2,285 |
| Additional code beyond indexed sizes | +932 |
| Tail exclusions | −402 |
| Unindexed functions (530) | +12,400 |
| Gaps and switch data already counted above | −100 |
| **Matched spans** | **510,631** |

Unindexed entries · `0x00404E40` `0x00404E50` `0x00404F80` `0x00407B80` `0x00407B90` `0x004123C0` `0x00462A10` `0x00462A40` `0x00462A50` `0x00462A60` `0x00462A70` `0x00462A80` `0x00462AA0` `0x00462AB0` `0x00462AD0` `0x00462AE0` `0x00462AF0` `0x00462B00` `0x00462C90` `0x00463130` `0x00484020` `0x004876E0` `0x00487710` `0x00487720` `0x00487770` `0x00489D10` `0x00508180` `0x0050A170` `0x0050D080` `0x005196E0` `0x00519700` `0x00519740` `0x00519750` `0x00519760` `0x00519790` `0x005197A0` `0x005197B0` `0x005197C0` `0x005197F0` `0x00519810` `0x00519840` `0x0051A840` `0x0051A850` `0x0051A860` `0x0051A870` `0x0051A8A0` `0x0051A900` `0x0051A920` `0x0051A960` `0x0051A970` `0x0051A980` `0x0051A9B0` `0x0051A9C0` `0x0051A9D0` `0x0051A9E0` `0x0051AA10` `0x0051AA30` `0x0051AA60` `0x0051AD00` `0x0051AD10` `0x0051AD20` `0x0051AD30` `0x0051AD60` `0x0051ADF0` `0x0051AE10` `0x0051AE50` `0x0051AE60` `0x0051AE70` `0x0051AEA0` `0x0051AEB0` `0x0051AEC0` `0x0051AED0` `0x0051AF00` `0x0051AF20` `0x0051AF50` `0x0051B220` `0x0051B230` `0x0051B240` `0x0051B250` `0x0051B280` `0x0051B2E0` `0x0051B300` `0x0051B340` `0x0051B350` `0x0051B360` `0x0051B390` `0x0051B3A0` `0x0051B3B0` `0x0051B3C0` `0x0051B3F0` `0x0051B410` `0x0051B440` `0x0051B660` `0x0051B670` `0x0051B680` `0x0051B690` `0x0051B6C0` `0x0051B720` `0x0051B740` `0x0051B780` `0x0051B790` `0x0051B7A0` `0x0051B7D0` `0x0051B7E0` `0x0051B7F0` `0x0051B800` `0x0051B830` `0x0051B850` `0x0051B880` `0x0051BB40` `0x0051BB50` `0x0051BB60` `0x0051BB70` `0x0051BBA0` `0x0051BC00` `0x0051BC20` `0x0051BC60` `0x0051BC70` `0x0051BC80` `0x0051BCB0` `0x0051BCC0` `0x0051BCD0` `0x0051BCE0` `0x0051BD10` `0x0051BD30` `0x0051BD60` `0x0051C020` `0x0051C030` `0x0051C040` `0x0051C050` `0x0051C080` `0x0051C0E0` `0x0051C100` `0x0051C140` `0x0051C150` `0x0051C160` `0x0051C190` `0x0051C1A0` `0x0051C1B0` `0x0051C1C0` `0x0051C1F0` `0x0051C210` `0x0051C240` `0x0051C510` `0x0051C520` `0x0051C530` `0x0051C540` `0x0051C570` `0x0051C600` `0x0051C6B0` `0x0051C6C0` `0x0051C770` `0x0051CAC0` `0x0051CAD0` `0x0051CAE0` `0x0051CAF0` `0x0051CB20` `0x0051E790` `0x00543CC0` `0x0054B1E0` `0x00559410` `0x005594A0` `0x0055A120` `0x00566990` `0x00566A70` `0x00566CA0` `0x00566D70` `0x00566E50` `0x00567290` `0x00567B30` `0x00583000` `0x00586FE0` `0x00597B30` `0x0059AB70` `0x0059AC30` `0x0059ACA0` `0x0059ACE0` `0x0059ACF0` `0x0059AD20` `0x0059AD70` `0x0059AD80` `0x0059AD90` `0x0059ADA0` `0x0059AE10` `0x0059AE20` `0x0059AE30` `0x0059AFD0` `0x0059AFF0` `0x0059B000` `0x0059C250` `0x0059C270` `0x0059C290` `0x0059C2C0` `0x0059C2E0` `0x0059C2F0` `0x0059C300` `0x0059C310` `0x0059C320` `0x0059C330` `0x0059C340` `0x0059C350` `0x0059C360` `0x0059C370` `0x0059C380` `0x0059C390` `0x0059C3C0` `0x0059C3D0` `0x0059C3E0` `0x0059C3F0` `0x0059C410` `0x0059C450` `0x0059C460` `0x005A8540` `0x005A8570` `0x005AB5D0` `0x005AB5E0` `0x005AB5F0` `0x005ACB70` `0x005ACBE0` `0x005ACC00` `0x005B5A70` `0x005B5A80` `0x005BB160` `0x005BB260` `0x005BEF70` `0x005BEF80` `0x005C6860` `0x005CB790` `0x005D47C0` `0x00699960` `0x00699970` `0x00699D30` `0x006B3DB0` `0x006B3DC0` `0x006B3DD0` `0x006C4330` `0x006C4350` `0x006C4520` `0x006C45F0` `0x006C4F50` `0x006C4F70` `0x006C5150` `0x006C5160` `0x006C52D0` `0x006C55A0` `0x006C55C0` `0x006C55E0` `0x006C5620` `0x006C5670` `0x006C7D00` `0x006C7D10` `0x006C7D40` `0x006C83E0` `0x006C8400` `0x006C8420` `0x006C8440` `0x006C90A0` `0x006C90B0` `0x006C90C0` `0x006C90D0` `0x006C90E0` `0x006C90F0` `0x006C9100` `0x006C95D0` `0x006C95E0` `0x006C9610` `0x006C9620` `0x006C9630` `0x006C9640` `0x006C9650` `0x006C9660` `0x006C9670` `0x006C9680` `0x006C9690` `0x006C96A0` `0x006C96C0` `0x006CA0E0` `0x006CA100` `0x0071A850` `0x0071AD20` `0x0071AD50` `0x0071AD80` `0x0071ADB0` `0x0071ADE0` `0x0071AE10` `0x0071AE40` `0x0071AE70` `0x0071AEA0` `0x0071B020` `0x0072F820` `0x00730F60` `0x00730FD0` `0x00731030` `0x00731050` `0x00731080` `0x00731090` `0x007310C0` `0x007310D0` `0x00731190` `0x00731250` `0x00731370` `0x00731470` `0x00731490` `0x007314D0` `0x007315D0` `0x007315F0` `0x00731630` `0x007316F0` `0x00745530` `0x0075A340` `0x0075A360` `0x0075A380` `0x0075A3C0` `0x0075A3E0` `0x0075A400` `0x0075A420` `0x0075A440` `0x0075A460` `0x0075A480` `0x0075A530` `0x0075A570` `0x0075A590` `0x0075A5B0` `0x0075A5D0` `0x0075A5F0` `0x0075A610` `0x0075A630` `0x0075A650` `0x0075A690` `0x0075A6B0` `0x0075A6D0` `0x0075A6F0` `0x0075A710` `0x0075A730` `0x0075A750` `0x0075A770` `0x0075A830` `0x0075A850` `0x0075A870` `0x0075A890` `0x0075A9A0` `0x0075A9C0` `0x0075AB00` `0x0075B0B0` `0x0079DB70` `0x0079FC20` `0x007B1860` `0x007B6650` `0x007B6BB0` `0x007B7BA0` `0x007B8E60` `0x007BAAC0` `0x007BB900` `0x007BB9C0` `0x007BBB40` `0x007C2C80` `0x007C3A70` `0x007CBFC0` `0x007CBFD0` `0x007CBFF0` `0x007CC000` `0x007CC020` `0x007CC030` `0x007CC050` `0x007CC060` `0x007CC080` `0x007CC090` `0x007CC0B0` `0x007CC0C0` `0x007CC0E0` `0x007CC0F0` `0x007CC110` `0x007CC210` `0x007CC310` `0x007CC330` `0x007CC350` `0x007CC370` `0x007CC3A0` `0x007CC3B0` `0x007CD770` `0x007CE950` `0x007CE9B0` `0x007CE9D0` `0x007CE9E0` `0x007CE9F0` `0x007CEA00` `0x007CEA20` `0x007CEA40` `0x007CEA60` `0x007CEA70` `0x007CEAC0` `0x007CEAE0` `0x007CEAF0` `0x007D5990` `0x007D5BA0` `0x007D8020` `0x007E4690` `0x007E46A0` `0x007E46B0` `0x007E46D0` `0x007E46F0` `0x007E4710` `0x007E48D0` `0x007E48F0` `0x007E6BC0` `0x007EB3A0` `0x007EB3C0` `0x007EB3E0` `0x007EB400` `0x007EDFF0` `0x007EE000` `0x007EFEC0` `0x007F2E60` `0x007F2E80` `0x007F4FC0` `0x007F4FE0` `0x007F5000` `0x007F54C0` `0x007FD840` `0x007FD860` `0x00801870` `0x008019A0` `0x00802940` `0x00802950` `0x00802960` `0x008029B0` `0x008065E0` `0x008065F0` `0x00806600` `0x00806DA0` `0x00806DB0` `0x00807AB0` `0x00807AC0` `0x00807AD0` `0x00807AE0` `0x00807AF0` `0x00807B00` `0x0080CB80` `0x0080CB90` `0x0080CBA0` `0x0080CBB0` `0x0080CBC0` `0x0080CBD0` `0x0080CBE0` `0x0080CBF0` `0x0080CC00` `0x0080CC10` `0x0080CC50` `0x0080CC60` `0x0080CC90` `0x0080CCA0` `0x0080CCB0` `0x0080CCC0` `0x0080CD10` `0x00814510` `0x00814680` `0x00815200` `0x00815890` `0x00815A50` `0x00815B50` `0x00815C00` `0x00815CB0` `0x008161F0` `0x00816350` `0x0081A050` `0x0081D710` `0x00829170` `0x00829180` `0x00829190` `0x008291A0` `0x008291B0` `0x008291C0` `0x0082CBF0` `0x0082CC00` `0x00831990` `0x008319B0` `0x00831A30` `0x00844DF0` `0x0084BE70` `0x0084BE80` `0x00857850` `0x00857A20` `0x00859330` `0x00859340` `0x0085DD60` `0x0085DF80` `0x00867A80` `0x00867BA0` `0x00867BB0` `0x00867BC0` `0x00867C00` `0x00867C10` `0x00867C20` `0x00867C30` `0x00867C50` `0x00868640` `0x00868650` `0x0086C500` `0x0086C540` `0x0086C600` `0x0086C670` `0x0088CFB0` `0x008A1B80` `0x008A1C40` `0x008CD520` `0x008EC2E0` `0x008EC300` `0x008EC320` `0x008EC340` `0x008EC350` `0x008EC380` `0x008EC390` `0x008EC3B0` `0x008EC3C0` `0x008EC3D0` `0x008EC3E0` `0x008ECAE0` `0x008ECD40` `0x008ECD60` `0x008ECD70` `0x008ECDA0` `0x008ECDB0` `0x008ECDC0` `0x008ECDD0` `0x008ED0D0` `0x008F7040` `0x008F7060` `0x009072F0` `0x00BA9720` `0x00BAFF90`
`decomp/src/ai/ai_small_leaves.cpp` · `decomp/src/ai/ai_vehicle_pathfinder.cpp` · `decomp/src/audio/audio_small_leaves.cpp` · `decomp/src/audio/audio_subsystems.cpp` · `decomp/src/audio/commentary_event_accessors.cpp` · `decomp/src/audio/commentary_manager_core.cpp` · `decomp/src/audio/speech_particle_commentary.cpp` · `decomp/src/camera/camera.cpp` · `decomp/src/camera/camera_controller_scene.cpp` · `decomp/src/citylock/citylock_barriers.cpp` · `decomp/src/citylock/route_arrows_tracking.cpp` · `decomp/src/cockpit/cockpit_occupant.cpp` · `decomp/src/cockpit/pedestrian_accessories.cpp` · `decomp/src/common/lua_cb_race_infra_leaves.cpp` · `decomp/src/common/misc_high_fanin_leaves.cpp` · `decomp/src/core/core_input_scheduler_leaves.cpp` · `decomp/src/core/gear_core.cpp` · `decomp/src/core/vehicle_shadow_engine_slots.cpp` · `decomp/src/cutscene/cutscene_track_types.cpp` · `decomp/src/fx/dynamic_light_pool.cpp` · `decomp/src/fx/particle_explosions.cpp` · `decomp/src/fx/shift_input_particle_leaves.cpp` · `decomp/src/minimap/minimap_marker_manager.cpp` · `decomp/src/minimap/minimap_mspace.cpp` · `decomp/src/minimap/traffic_lane_reset.cpp` · `decomp/src/network/party_bus_manager.cpp` · `decomp/src/profile/profile_ext.cpp` · `decomp/src/profile/profile_manager.cpp` · `decomp/src/render/graphics_manager_core.cpp` · `decomp/src/render/render_d3d_leaves.cpp` · `decomp/src/render/render_small_leaves.cpp` · `decomp/src/replay/replay_gameplay_leaves.cpp` · `decomp/src/replay/replay_stream.cpp` · `decomp/src/scoring/flow_states_scoring.cpp` · `decomp/src/scoring/flow_states_tail.cpp` · `decomp/src/ui/frontend_singleplayer_hud.cpp` · `decomp/src/ui/garage_frontend.cpp` · `decomp/src/ui/mmdk_menu_controller.cpp` · `decomp/src/ui/mmdk_ui_helpers.cpp` · `decomp/src/vehicle/felony_events_lists.cpp` · `decomp/src/vehicle/game_vehicle_kinematics.cpp` · `decomp/src/vehicle/player_analysis_felony.cpp` · `decomp/src/vehicle/traffic_spooler_leaves.cpp` · `decomp/src/vehicle/vehicle_1hop.cpp` · `decomp/src/vehicle/vehicle_sim_arbiter.cpp` · `decomp/src/vehicle/vehicle_small_leaves.cpp` · `decomp/src/vehicle/vehicle_spec_vsct.cpp` · `decomp/src/vehicle/vehicle_swap_leaves.cpp` · `decomp/src/world/hinf_prop_system.cpp` · `decomp/src/world/orphanage_assist.cpp` · `decomp/src/world/world_small_leaves.cpp` · `decomp/src/world/world_streaming.cpp` · `decomp/src/zap/citylock_autopilot.cpp` · `decomp/src/zap/player_zap_controller.cpp` · `decomp/src/zap/zap_camera_ctrls.cpp` · `decomp/src/zap/zap_core_extended.cpp` · `decomp/src/zap/zap_lists_settings.cpp` · `decomp/src/zap/zap_selector_spawn.cpp` · `decomp/src/zap/zap_state.cpp` · `decomp/src/zap/zap_visual_controller.cpp`

## Relocation verification

measured · `90fc0678` · verifier v4

A failed field takes precedence over an unproven one. Verified functions have neither. The verifier follows each named vtable at its PE address. The dashboard also counts failures from other table names at that address. Shared vtable slots count once. The code-only columns exclude table slots. Review flags can overlap any outcome.

| Outcome | Dashboard functions | Dashboard bytes | Verifier functions | Verifier bytes | Code-only functions | Code-only bytes |
|---|---:|---:|---:|---:|---:|---:|
| verified | 6,251 | 477,994 | 6,251 | 477,994 | 6,358 | 486,930 |
| unproven | 386 | 32,637 | 386 | 32,637 | 279 | 23,701 |
| failed | 0 | 0 | 0 | 0 | 0 | 0 |
| unknown | 0 | 0 | 0 | 0 | 0 | 0 |

**Relocation-verified coverage** · 34.2671% of native functions and 11.6098% by matched span. 3,013 verified functions have no relocation fields. 0 symbols have contradictory bindings (0 in code). 0 failed literal or constant checks.

16,777 observations cover 16,592 COFF fields at 16,380 distinct PE addresses. Several providers can share an address, and one COFF field can appear at several addresses.

| Observations | Verified | Unproven | Failed |
|---|---:|---:|---:|
| Annotated code | 14,244 | 413 | 0 |
| Additional slots | 1,554 | 566 | 0 |
| Total | 15,798 | 979 | 0 |

## CI and link readiness

measured · `90fc0678`

**180 / 180 TUs compiled (100.00%)** · 589 / 589 standalone headers · 11 `/W3` warnings (1 in headers).

**Link probe failed** · 0 LNK2005 symbols (0 strong duplicates, 0 COMDAT mismatches). The probe omits libraries and an entry point. The linker reported 1,721 unresolved externals. COFF identified 1,721 distinct names across 2,461 file/name pairs.

| Unresolved COFF names | Count |
|---|---:|
| Landed VA mismatch | 0 |
| Unmatched native | 1,393 |
| Expected CRT / Win32 / middleware | 273 |
| Synthetic | 55 |


## Regressions

78 regressions in comparable metrics.
- `reloc_unproven_funcs` · 378 → 386
- `reloc_unproven_bytes` · 31696 → 32637
- `unproven_fields` · 958 → 979
- `unresolved_total` · 1678 → 1721
- `unmatched_native` · 1351 → 1393
- `import` · 272 → 273
- `unresolved_total in decomp/src/cutscene/cutscene_director_audio.cpp` · 30 → 31
- `unresolved_total in decomp/src/minimap/traffic_road_selector.cpp` · 22 → 26
- `unresolved_total in decomp/src/scoring/player_gameplay.cpp` · 30 → 34
- `unresolved_total in decomp/src/zap/zap_core_extended.cpp` · 43 → 45
- `unresolved_total in decomp/src/zap/zap_transition_enter_l0.cpp` · 36 → 38
- `unresolved_references` · 2426 → 2461
- `Unmatched native · ??0AmbientAlertEffectAdapter@@QAE@PBU?$VehicleKeyedMap16@$0BA@@@@Z` · absent → present
- `Unmatched native · ??0AmbientPoolEffectAdapter@@QAE@PBU?$VehicleFixedPoolList12@PAVGameVehicle@@$0BA@@@@Z` · absent → present
- `Unmatched native · ??0VehicleDynamicsSnapshot@@QAE@XZ` · absent → present
- `Unmatched native · ??0VehicleSpecAllocator@@QAE@XZ` · absent → present
- `Unmatched native · ?ApplyTransformState@PhysicsVehicle@@QAEXPAVVehicleDynamicsSnapshot@@@Z` · absent → present
- `Unmatched native · ?CommitAsyncCarrierStep@GameVehicle@@QAEXXZ` · absent → present
- `Unmatched native · ?CreateAndInsertSpec@VehicleSpecManager@@QAEXHPBUVehicleSpecResourceInfo@@H@Z` · absent → present
- `Unmatched native · ?DefaultErrorSink_GetSingleton@@YAPAVIErrorSink@@XZ` · absent → present
- `Unmatched native · ?Destruct@ShiftRenderOwner@@QAEXXZ` · absent → present
- `Unmatched native · ?DetachWheelByIndex@PhysicsVehicle@@QAEXHH@Z` · absent → present
- `Unmatched native · ?Engine_DestroyServiceSlotVirtual4@@YAXH@Z` · absent → present
- `Unmatched native · ?Engine_ShutdownSubsystems@@YIXPAVSimWorldSession@@@Z` · absent → present
- `Unmatched native · ?ErrorService_AssertHandler@@YAXXZ` · absent → present
- `Unmatched native · ?FileLayer_SectorSize@@YAIXZ` · absent → present
- `Unmatched native · ?FileLayer_Seek@@YAHHI@Z` · absent → present
- `Unmatched native · ?FileLayer_WaitWhileBusy@@YAXH@Z` · absent → present
- `Unmatched native · ?FillAudioRecord@PhysicsVehicle@@QBEXPAX@Z` · absent → present
- `Unmatched native · ?FindOrInsertSlot@InputActionDigitalPoolOps@@QAEPAUInputActionDigitalSlotVal@@PBH@Z` · absent → present
- `Unmatched native · ?GetActionBindingIcon@InputControlSetManager@@QBEIHHH_N@Z` · absent → present
- `Unmatched native · ?GetAxisValue@InputMgr@@QAEMHI@Z` · absent → present
- `Unmatched native · ?GetButtonValue@InputMgr@@QAEMHI@Z` · absent → present
- `Unmatched native · ?InputControlDesc_Evaluate@@YAMPAPBEIHH@Z` · absent → present
- `Unmatched native · ?NetworkController_GetAssertHandlerSlot@@YAPAP6AXXZXZ` · absent → present
- `Unmatched native · ?ObjectPoolTable_Teardown@@YAXXZ` · absent → present
- `Unmatched native · ?OpenSyncHeader@ChunkReader@@QAE_NXZ` · absent → present
- `Unmatched native · ?OperatorIndex@SpidPayloadMap@@QAEPAPAXPBH@Z` · absent → present
- `Unmatched native · ?RefreshAmbientTrafficEffectSet@GameVehicleManager@@QAEXPAVAmbientTrafficSetAdapterBase@@@Z` · absent → present
- `Unmatched native · ?ServiceCreatorTable_Create@@YAPAUClassCreatorTable@@XZ` · absent → present
- `Unmatched native · ?SetMotionMode@PhysicsVehicle@@QAEEH@Z` · absent → present
- `Unmatched native · ?SetRigidBodyMotionType@PhysicsVehicle@@QAEHI@Z` · absent → present
- `Unmatched native · ?SetRigidBodyUserData@PhysicsVehicle@@QAEHPAX@Z` · absent → present
- `Unmatched native · ?Setup@VehicleSpecPool@@QAEII@Z` · absent → present
- `Unmatched native · ?StepDynamicControl@GameVehicle@@QAEXXZ` · absent → present
- `Unmatched native · ?Tick@CarrierBlendController@@QAEXPAVVehicleCarrierControlProxy@@@Z` · absent → present
- `Unmatched native · ?UpdateDeadCarAutoBrakeFlag@PhysicsVehicle@@QAEXXZ` · absent → present
- `Unmatched native · ?VehicleProviderEDEF_Vtable@@3PAPAXA` · absent → present
- `Unmatched native · ?g_ActiveErrorSink@@3PAVIErrorSink@@A` · absent → present
- `Unmatched native · ?g_ActiveSpoolSlotOwner@@3PAXA` · absent → present
- `Unmatched native · ?g_AssertHandlerCallbackSlotPtr@@3PAP6AXXZA` · absent → present
- `Unmatched native · ?g_ControlRemapPageRowTables@@3PAPAUControlRemapRowEntry@@A` · absent → present
- `Unmatched native · ?g_DefaultErrorSink@@3PAVIErrorSink@@A` · absent → present
- `Unmatched native · ?g_ErrorService_Vtable@@3PAPAXA` · absent → present
- `Unmatched native · ?g_ObjectPoolTable@@3PAUObjectPoolSlot@@A` · absent → present
- `Unmatched native · ?g_ObjectPoolTableTeardownNode@@3USingletonDestructorNode@@A` · absent → present
- `Unmatched native · ?g_ObjectPoolTable_Storage@@3PAUObjectPoolSlot@@A` · absent → present
- `Unmatched native · ?g_PhysicsVehicleByteSize@@3IA` · absent → present
- `Unmatched native · ?g_ServiceCreatorTable@@3PAUClassCreatorTable@@A` · absent → present
- `Unmatched native · ?g_SpoolBufferCritSec@@3UCriticalSection@@A` · absent → present
- `Unmatched native · ?g_SpoolOverflowBuffer@@3PAXA` · absent → present
- `Unmatched native · ?g_SpoolOverflowCapacity@@3IA` · absent → present
- `Unmatched native · ?g_SpoolStaticBuffer@@3PAEA` · absent → present
- `Unmatched native · ?g_VehicleDynamicsByteSize@@3IA` · absent → present
- `Unmatched native · ?g_VehicleSpecAllocator@@3PAUVehicleSpecAllocator@@A` · absent → present
- `Unmatched native · ?g_VehicleSpecByteSize@@3IA` · absent → present
- `Expected CRT / Win32 / middleware · ?Dispatch@AsyncTaskGroup@@QAEXXZ` · absent → present
- `Expected CRT / Win32 / middleware · ?Gear_GearDefaultAllocator_Dtor@@YIXPAVGearDefaultAllocator@@@Z` · absent → present
- `Expected CRT / Win32 / middleware · ?Gear_GearFileOwnerA_Dtor@@YIXPAVGearFileOwnerA@@@Z` · absent → present
- `Expected CRT / Win32 / middleware · ?Gear_GearObject004010D0_Dtor@@YIXPAVGearObject004010D0@@@Z` · absent → present
- `Expected CRT / Win32 / middleware · ?Gear_GearObject00401130_Dtor@@YIXPAVGearObject00401130@@@Z` · absent → present
- `Expected CRT / Win32 / middleware · ?Gear_GearObject004012E0_Dtor@@YIXPAVGearObject004012E0@@@Z` · absent → present
- `Expected CRT / Win32 / middleware · ?Gear_GearObject00401360_Dtor@@YIXPAVGearObject00401360@@@Z` · absent → present
- `Expected CRT / Win32 / middleware · ?Gear_GearThreadDerived_Dtor@@YIXPAVGearThreadDerived@@@Z` · absent → present
- `Expected CRT / Win32 / middleware · ?mg_OrbitClient_ExecuteAction@@YIXPAVDirectoryDeleter@@@Z` · absent → present
- `Expected CRT / Win32 / middleware · ?mg_OrbitClient_GetSingleton@@YAPAVOnlineSessionService@@XZ` · absent → present
- `Expected CRT / Win32 / middleware · ?mg_OrbitClient_GetSingleton@@YGPAVDirectoryDeleter@@PB_W@Z` · absent → present
- `Synthetic · ?VaListHelper_ConsumeThis@@YIXPAD@Z` · absent → present

## Native bands

| Band | Area | Functions | Left | Func % | Span B | Left | Span % | Mean B |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| TU-01 | Core Bootstrap & Engine Singleton | 137 / 412 | 275 | 33.25% | 8,995 / 48,818 | 39,823 | 18.43% | 65.7 |
| TU-02 | Native AI, Pathfinder & Behaviour Trees | 237 / 1,154 | 917 | 20.54% | 18,666 / 405,797 | 387,131 | 4.60% | 78.8 |
| TU-03 | Resource & Spool Chunk Providers | 222 / 576 | 354 | 38.54% | 17,395 / 97,951 | 80,556 | 17.76% | 78.4 |
| TU-04 | GameNetwork Bridge (Kiev Game Layer) | 251 / 1,997 | 1,746 | 12.57% | 17,376 / 313,797 | 296,421 | 5.54% | 69.2 |
| TU-05 | ProfileManager & Save Serialization | 205 / 304 | 99 | 67.43% | 19,839 / 64,342 | 44,503 | 30.83% | 96.8 |
| TU-06 | ParticleSystem, Explosions & Terrain Markers | 190 / 246 | 56 | 77.24% | 8,693 / 103,140 | 94,447 | 8.43% | 45.8 |
| TU-07 | Simulation 120 Hz Core, Audio Bridge & Characters | 201 / 758 | 557 | 26.52% | 20,796 / 137,147 | 116,351 | 15.16% | 103.5 |
| TU-08 | Cockpit, Occupant Pose & In-Car Animation | 89 / 334 | 245 | 26.65% | 7,918 / 112,078 | 104,160 | 7.06% | 89.0 |
| TU-09 | World Streaming, PropSystem, FrameUpdate & Spooler | 321 / 732 | 411 | 43.85% | 21,024 / 143,417 | 122,393 | 14.66% | 65.5 |
| TU-10 | Camera System, Transitions & Shift Render Config | 182 / 702 | 520 | 25.93% | 12,728 / 183,184 | 170,456 | 6.95% | 69.9 |
| TU-11 | Lua Script Host & Engine Bridge | 47 / 50 | 3 | 94.00% | 4,398 / 17,283 | 12,885 | 25.45% | 93.6 |
| TU-13 | Lua Reflection Registrar & API Wrappers | 223 / 1,263 | 1,040 | 17.66% | 28,119 / 207,242 | 179,123 | 13.57% | 126.1 |
| TU-14 | ActiveVehicles, World LOD & Shift Renderer | 120 / 612 | 492 | 19.61% | 9,298 / 196,158 | 186,860 | 4.74% | 77.5 |
| TU-15 | Frontend UI, HUD, Garage/Shop & MmDk Bridge | 539 / 1,342 | 803 | 40.16% | 35,302 / 276,682 | 241,380 | 12.76% | 65.5 |
| TU-16 | OneShotSound, Speech & CommentaryManager | 237 / 315 | 78 | 75.24% | 20,756 / 50,185 | 29,429 | 41.36% | 87.6 |
| TU-17 | Native Replay Engine (Stream v0x25) | 247 / 533 | 286 | 46.34% | 21,408 / 108,045 | 86,637 | 19.81% | 86.7 |
| TU-18 | MinimapManager, PIP & Civilian Traffic | 242 / 350 | 108 | 69.14% | 19,519 / 131,455 | 111,936 | 14.85% | 80.7 |
| TU-19 | ScoringSystem, PlayerGamePlay & Pause/SimTime | 232 / 419 | 187 | 55.37% | 20,827 / 81,422 | 60,595 | 25.58% | 89.8 |
| TU-20 | SNO/SNV Replication, PlayerVehicleMgr & Abilities | 173 / 317 | 144 | 54.57% | 12,620 / 43,754 | 31,134 | 28.84% | 73.0 |
| TU-21 | Shift / Zap Core Subsystem | 322 / 383 | 61 | 84.07% | 24,754 / 99,640 | 74,886 | 24.84% | 76.9 |
| TU-22 | CityLock, RouteArrows, OnlineRace & RadiusCallbacks | 201 / 505 | 304 | 39.80% | 13,965 / 106,266 | 92,301 | 13.14% | 69.5 |
| TU-23 | Felony / Chase / Getaway & World Markers | 315 / 684 | 369 | 46.05% | 23,146 / 162,441 | 139,295 | 14.25% | 73.5 |
| TU-24 | CutsceneDirector, PartyBus UI & EvidenceBoard | 238 / 704 | 466 | 33.81% | 17,722 / 124,444 | 106,722 | 14.24% | 74.5 |
| TU-25 | Audio/Bink/Input Managers & MainLoop FrameScheduler | 227 / 544 | 317 | 41.73% | 13,724 / 76,215 | 62,491 | 18.01% | 60.5 |
| TU-26 | ClassFactory, InputActionMap & Vehicle Physics Core | 320 / 950 | 630 | 33.68% | 26,520 / 338,298 | 311,778 | 7.84% | 82.9 |
| TU-27 | VehicleManager, GameVehicle Core & VehicleSwapMgr | 400 / 770 | 370 | 51.95% | 23,438 / 169,355 | 145,917 | 13.84% | 58.6 |
| TU-28 | Archive/Chunk Streamer, Demo, Atlas & Utilities | 250 / 531 | 281 | 47.08% | 18,429 / 174,574 | 156,145 | 10.56% | 73.7 |
| TU-35 | Low-Level D3D9 Renderer & Graphics Resource Pools | 269 / 755 | 486 | 35.63% | 23,256 / 144,044 | 120,788 | 16.15% | 86.5 |

## Estimated remaining difficulty by native subsystem

Heuristic points = (remaining functions + remaining bytes / 256) × (1 + mean remaining bytes / 512) + 2 per unmatched indexed function ≥ 512 B. Without an index the large-function term is unknown and omitted. Control flow, EH and SIMD complexity are unknown. Atlas bands define the subsystem denominators. Source folders have no measured remaining totals.

| Band | Subsystem | Functions left | Bytes left | Mean left (B) | ≥ 512 B | Heuristic points |
|---|---|---:|---:|---:|---:|---:|
| TU-01 | Core Bootstrap & Engine Singleton | 275 | 39,823 | 144.81 | 6 | 564.34 |
| TU-02 | Native AI, Pathfinder & Behaviour Trees | 917 | 387,131 | 422.17 | 187 | 4,806.26 |
| TU-03 | Resource & Spool Chunk Providers | 354 | 80,556 | 227.56 | 31 | 1,027.86 |
| TU-04 | GameNetwork Bridge (Kiev Game Layer) | 1,746 | 296,421 | 169.77 | 82 | 4,030.78 |
| TU-05 | ProfileManager & Save Serialization | 99 | 44,503 | 449.53 | 21 | 554.39 |
| TU-06 | ParticleSystem, Explosions & Terrain Markers | 56 | 94,447 | 1686.55 | 52 | 1,928.69 |
| TU-07 | Simulation 120 Hz Core, Audio Bridge & Characters | 557 | 116,351 | 208.89 | 38 | 1,500.17 |
| TU-08 | Cockpit, Occupant Pose & In-Car Animation | 245 | 104,160 | 425.14 | 54 | 1,301.16 |
| TU-09 | World Streaming, PropSystem, FrameUpdate & Spooler | 411 | 122,393 | 297.79 | 59 | 1,524.22 |
| TU-10 | Camera System, Transitions & Shift Render Config | 520 | 170,456 | 327.80 | 95 | 2,135.06 |
| TU-11 | Lua Script Host & Engine Bridge | 3 | 12,885 | 4295.00 | 3 | 506.72 |
| TU-13 | Lua Reflection Registrar & API Wrappers | 1,040 | 179,123 | 172.23 | 43 | 2,410.92 |
| TU-14 | ActiveVehicles, World LOD & Shift Renderer | 492 | 186,860 | 379.80 | 78 | 2,284.33 |
| TU-15 | Frontend UI, HUD, Garage/Shop & MmDk Bridge | 803 | 241,380 | 300.60 | 120 | 3,010.91 |
| TU-16 | OneShotSound, Speech & CommentaryManager | 78 | 29,429 | 377.29 | 17 | 369.15 |
| TU-17 | Native Replay Engine (Stream v0x25) | 286 | 86,637 | 302.93 | 43 | 1,079.87 |
| TU-18 | MinimapManager, PIP & Civilian Traffic | 108 | 111,936 | 1036.44 | 66 | 1,781.00 |
| TU-19 | ScoringSystem, PlayerGamePlay & Pause/SimTime | 187 | 60,595 | 324.04 | 29 | 749.85 |
| TU-20 | SNO/SNV Replication, PlayerVehicleMgr & Abilities | 144 | 31,134 | 216.21 | 16 | 409.78 |
| TU-21 | Shift / Zap Core Subsystem | 61 | 74,886 | 1227.64 | 54 | 1,309.18 |
| TU-22 | CityLock, RouteArrows, OnlineRace & RadiusCallbacks | 304 | 92,301 | 303.62 | 52 | 1,162.64 |
| TU-23 | Felony / Chase / Getaway & World Markers | 369 | 139,295 | 377.49 | 66 | 1,718.36 |
| TU-24 | CutsceneDirector, PartyBus UI & EvidenceBoard | 466 | 106,722 | 229.02 | 50 | 1,377.80 |
| TU-25 | Audio/Bink/Input Managers & MainLoop FrameScheduler | 317 | 62,491 | 197.13 | 31 | 839.14 |
| TU-26 | ClassFactory, InputActionMap & Vehicle Physics Core | 630 | 311,778 | 494.89 | 148 | 3,930.00 |
| TU-27 | VehicleManager, GameVehicle Core & VehicleSwapMgr | 370 | 145,917 | 394.37 | 65 | 1,794.02 |
| TU-28 | Archive/Chunk Streamer, Demo, Atlas & Utilities | 281 | 156,145 | 555.68 | 85 | 2,027.88 |
| TU-35 | Low-Level D3D9 Renderer & Graphics Resource Pools | 486 | 120,788 | 248.53 | 60 | 1,542.78 |

## Largest matches and next clusters

Candidate windows span 4 KiB and exclude tracked VAs. Indexed windows rank by the number of functions up to 256 B, then total bytes. With symbols alone they rank by entry count. These are leads for review.

| Band | Largest landed functions | Candidates by address window |
|---|---|---|
| TU-01 | `Quat_Multiply` (411 B)<br>`Mat4_TransformVec4` (346 B)<br>`Mat4_SetIdentity` (217 B) | `0x00406250–0x00406F90` · 38 funcs · `GearFormat_UInt32ToCStr`<br>`0x00407060–0x00407EE0` · 37 funcs · `Gear_StrChr` |
| TU-02 | `Mat4_FromQuatAndTranslation` (1345 B)<br>`AIVehicleObstacleBuffer_SetCorridorClipPlanes` (323 B)<br>`Mat4_TransposeUpper3x3` (280 B) | `0x00468080–0x00468FE0` · 39 funcs · `AIBTSequence_GetName`<br>`0x00469000–0x00469F80` · 28 funcs · `ActiveLifeBehaviour_OnComplete` |
| TU-03 | `ImaAdpcm_DecodeBlock` (420 B)<br>`ImaAdpcm_DecodeBlock_00489D10` (357 B)<br>`PropLuaWatchManager_RemoveWatchByCallbackAndHandle` (244 B) | `0x00493120–0x00493FF0` · 40 funcs · `NetVehicleHistoryMap_EqualRange`<br>`0x004951E0–0x00495FE0` · 24 funcs · `SpolProvider_Create` |
| TU-04 | `ImaAdpcm_DecodeStreamChunk` (420 B)<br>`ImaAdpcm_DecodeBuffer` (357 B)<br>`OnlineError_GetBodyStringId` (300 B) | `0x004AE000–0x004AEDF0` · 50 funcs · `HermesVectorU32_PushBackThunk`<br>`0x004EC080–0x004ECE90` · 45 funcs · `OnlinePlayerManagerBase_Construct` |
| TU-05 | `InputControlSet_RemapKeyGlyph_French` (322 B)<br>`InputControlSet_LocalizeKeyEntry` (308 B)<br>`ProfileStats_SubBlock1298_Init` (290 B) | `0x005001B0–0x00500C10` · 11 funcs · `thunk_PlayerGamePlayMgr_ReservePartyTeamSlots`<br>`0x00509160–0x00509C60` · 9 funcs · `ProfileStats_SubBlock0A9C_Init` |
| TU-06 | `Mat4_SetTransposedScalars` (304 B)<br>`ParticleRibbonPool_FreeSlot` (238 B)<br>`VehicleExplosionManager_UpdateLights` (220 B) | `0x00530000–0x00530F50` · 17 funcs · `SkidmarkPriorityPair_QuickSelect`<br>`0x0051E230–0x0051EF90` · 13 funcs · `thunk_BlastCloudManager_Tick120Hz` |
| TU-07 | `ImaAdpcm_DecodeStream_TU1` (420 B)<br>`ImaAdpcm_DecodeStream_TU2` (420 B)<br>`ImaAdpcm_DecodeStream_TU3` (420 B) | `0x0053D190–0x0053DFF0` · 30 funcs · `Sound_EnterAudioState`<br>`0x0053E020–0x0053EFC0` · 27 funcs · `SoundPreviewService_QueueMissionBank` |
| TU-08 | `DroppedAccessory_BuildRenderBounds` (335 B)<br>`Pedestrian_UpdateBounds` (305 B)<br>`VehicleOccupant_AddImpactForce` (211 B) | `0x00571010–0x00571FB0` · 36 funcs · `VehicleOccupantUpdateChannel_PrepareActiveSlice`<br>`0x00570380–0x00570F60` · 19 funcs · `CharSchedPool5C_Alloc` |
| TU-09 | `BallisticPropFragment_Init` (326 B)<br>`ShiftSectorVisibility_DecodeRleNibbleCount` (255 B)<br>`PropSystem_FindRuntimePropsFiltered` (240 B) | `0x0059E030–0x0059EE00` · 25 funcs · `SpoolRefCountMap_Erase`<br>`0x00599070–0x00599FC0` · 23 funcs · `AsyncSpoolJobManager_CancelAndRecycleJob` |
| TU-10 | `Vec4HistoryBuffer5_ComputeMeanDelta` (423 B)<br>`ImaAdpcm_DecodeStreamAndSmooth` (420 B)<br>`ImaAdpcm_DecodeChunkAndSmooth_Alt` (420 B) | `0x005DF030–0x005DFFF0` · 28 funcs · `PostProcessOverrideMap_AllocNode`<br>`0x005C6030–0x005C6F50` · 25 funcs · `ICamFlyToState_Reset` |
| TU-11 | `Lua_GetMatrixFieldFromStackKey` (217 B)<br>`Lua_GetMatrixFieldTransposedFromStackKey` (217 B)<br>`Lua_SetMatrixAtIndex` (204 B) | `0x005E47A0–0x005E4C70` · 2 funcs · `CallLuaFunction`<br>`0x005E69C0–0x005E69C0` · 1 funcs · `Lua_UnregisterAllLibraries` |
| TU-13 | `ImaAdpcm_Commentary_DecodeChunk` (420 B)<br>`ImaAdpcm_Music_DecodeChunk` (420 B)<br>`ImaAdpcm_OneShotSound_DecodeChunk` (420 B) | `0x00620040–0x00620FB0` · 34 funcs · `LuaWrap_particleSystem_Get_particleSizeVariance`<br>`0x00621030–0x00621FA0` · 34 funcs · `LuaWrap_particleSystem_Get_restLength` |
| TU-14 | `Box3_GetFaceCornerIndices` (280 B)<br>`ShiftHierarchy_SkipSubtreeVisibilityBits` (227 B)<br>`ShadowPolyhedron_Copy6Planes` (221 B) | `0x006B6000–0x006B6F80` · 20 funcs · `SectorCallbackPalette_Reset`<br>`0x0068D0B0–0x0068DFC0` · 19 funcs · `ActiveVehicles_OnRemoteVehiclesReceived` |
| TU-15 | `ImaAdpcm_DecodeStreamChunk_00708AF0` (420 B)<br>`MultiplayerHUD_ResetState` (413 B)<br>`ImaAdpcm_DecodeBuffer_00708980` (357 B) | `0x0071A150–0x0071AAE0` · 22 funcs · `InputActionMap_IsActionJustPressed`<br>`0x006FA070–0x006FAFC0` · 23 funcs · `OnlineTutorialsScreen_SetHeaderIcon` |
| TU-16 | `CommentaryManager_Ctor` (889 B)<br>`UiQuad_Transform2DVertices` (557 B)<br>`ReplayAudio_DecodeImaAdpcmStream_TuA` (420 B) | `0x007361A0–0x00736F40` · 27 funcs · `CommentaryManager_ScalarDeletingDtor`<br>`0x00737080–0x00737FA0` · 6 funcs · `Comdat_GetFloatAtOffset04` |
| TU-17 | `ReplayAudio_DecodeImaAdpcmStream` (420 B)<br>`ReplayDirectorTrack_SerializeCustomShots` (374 B)<br>`ReplayAudio_DecodeImaAdpcmBlock` (357 B) | `0x00753130–0x00753FC0` · 19 funcs · `ReplayPropEventClient_RecordAttachRuntimeProp`<br>`0x00751020–0x00751FF0` · 19 funcs · `ReplayMultiplayerClient_RecordPlayerVehicleChange` |
| TU-18 | `TrafficVehiclePool_InitDirtDamageTable` (816 B)<br>`Audio_DecodeImaAdpcmStream` (420 B)<br>`Audio_DecodeImaAdpcmBlock` (357 B) | `0x0077A530–0x0077ADA0` · 11 funcs · `TrafficVehiclePool_Reset`<br>`0x0077B2E0–0x0077BF40` · 14 funcs · `TrafficVehiclePool_ClearAll` |
| TU-19 | `ImaAdpcm_DecodeBlock_TU1` (420 B)<br>`ImaAdpcm_DecodeBlock_TU2_0078EC80` (420 B)<br>`ImaAdpcm_DecodeBlock_TU3_0078F9D0` (420 B) | `0x0078B1C0–0x0078BFC0` · 21 funcs · `OvertakingVehicleList_PushBack`<br>`0x007870E0–0x00787DC0` · 16 funcs · `OnlinePlayerManagerBase_ScalarDeletingDestructor_007870E0` |
| TU-20 | `ImaAdpcm_DecodeStreamChunk_007AE630` (420 B)<br>`ImaAdpcm_DecodeChunk` (357 B)<br>`ZapAutoPilot_Reset` (356 B) | `0x007A5690–0x007A5FF0` · 21 funcs · `SNVMgr_NotifyCollisionEvent`<br>`0x007AD2E0–0x007AD860` · 18 funcs · `ZapEventDispatcher_Construct` |
| TU-21 | `ZapSpawn_ComputeClosestApproachDistSq` (525 B)<br>`ImaAdpcm_DecodeStream_TU21` (420 B)<br>`LineSegmentQuery_Init` (380 B) | `0x007C12E0–0x007C1F40` · 5 funcs · `PlayerZapTransition_CreateSimpleEnterLevel0Task`<br>`0x007B0090–0x007B09C0` · 4 funcs · `ZapAutoPilot_ResolveDirectionToTargetVehicle` |
| TU-22 | `GameplayTracking_InitEventNameMap` (839 B)<br>`Audio_DecodeImaAdpcmStream_tu22` (420 B)<br>`Audio_DecodeImaAdpcmBlock_tu22` (357 B) | `0x007E43D0–0x007E4FD0` · 16 funcs · `VehicleTransformTrail_CopyFrom`<br>`0x007DE220–0x007DEE40` · 17 funcs · `OnlineRaceManager_GetCheckpointList` |
| TU-23 | `MinimapMarker_CopyConstruct` (593 B)<br>`WorldMarker_ConstructAtPos` (578 B)<br>`TargetMarker_ConstructAtPos` (558 B) | `0x007F6070–0x007F6C40` · 20 funcs · `DrivingInAnAlleyTracker_GetScore`<br>`0x00806090–0x00806F10` · 19 funcs · `FelonyGetawayManager_UpdateAreaAndHud` |
| TU-24 | `ImaAdpcm_DecodeStreamChunk_00826EA0` (420 B)<br>`ImaAdpcm_DecodeBlock_00826D30` (357 B)<br>`IconEntry_MedianOfThree` (276 B) | `0x00831170–0x00831F30` · 31 funcs · `CutsceneCoronaTrack_ScalarDeletingDtor`<br>`0x00835080–0x00835FA0` · 27 funcs · `OnlineSimpleConfirmDialogClient_Ctor` |
| TU-25 | `LzDict12_DecompressChunk` (481 B)<br>`ImaAdpcm_DecodeStream_TU25` (420 B)<br>`ByteSwap_StructByFormat` (373 B) | `0x0084E010–0x0084EFF0` · 33 funcs · `WwiseFileLayer_InitHook_Noop`<br>`0x0085A190–0x0085AF90` · 31 funcs · `FilePaths_SetRootDir` |
| TU-26 | `VehicleCollisionConfigMgr_SetPrimaryRoleMultipliers` (566 B)<br>`VehicleDeformablePart_GetHingeAngleLimits` (525 B)<br>`VehicleDeformablePart_GetHingePhysicsParams` (498 B) | `0x008671B0–0x00867EF0` · 24 funcs · `QuadBatchRenderer128_Construct`<br>`0x008610F0–0x00861FB0` · 19 funcs · `AnimGraph_Update` |
| TU-27 | `DynamicVehicleTrajectoryInput_Reset` (442 B)<br>`GameVehicle_BuildRenderBoundingBoxMatrix` (424 B)<br>`ImaAdpcm_DecodeStreamChunk_TU27` (420 B) | `0x008E5560–0x008E5FC0` · 24 funcs · `VehicleSystem_lights_LightPattern`<br>`0x008CE060–0x008CEF70` · 18 funcs · `GameVehicle_AdjustSimBudgetDistanceSq` |
| TU-28 | `VehicleTrajectoryBuffer_ComputeLinearAccelAtIndex` (656 B)<br>`ZLib_TreesGenBitlen` (531 B)<br>`ZLib_LongestMatch` (344 B) | `0x00909030–0x00909F40` · 18 funcs · `RoadSegment_GetLateralOffsetAtDistance_00909160`<br>`0x008F9090–0x008F9F50` · 15 funcs · `Pair8_MakeHeapPred` |
| TU-35 | `Quat_PackSmallestThree32` (460 B)<br>`DDS_CalcTotalFileSize` (440 B)<br>`FastMath_Exp` (352 B) | `0x00BAF020–0x00BAFEB0` · 27 funcs · `FrameArena_SetOverride`<br>`0x00BB5080–0x00BB5FD0` · 26 funcs · `ResourceObjectPoolOwner_Shutdown` |

## Subsystems and translation units

Counts show `SIZE` annotations and C++ token occurrences in source files. Log references point to lines in [REMATCH.md](../docs/REMATCH.md).

| Subsystem / source | Functions | Bytes | SIZE | volatile | _ReadWriteBarrier | noinline | Log |
|---|---:|---:|---:|---:|---:|---:|---|
| **ai** | 243 | 17,678 | 25 | 7 | 8 | 0 |  |
| `ai_path_manager_stuck.cpp` | 48 | 4,378 | 2 | 3 | 0 | 0 | [91](../docs/REMATCH.md#L91), [110](../docs/REMATCH.md#L110), [191](../docs/REMATCH.md#L191), [222](../docs/REMATCH.md#L222), [265](../docs/REMATCH.md#L265), [275](../docs/REMATCH.md#L275), [640](../docs/REMATCH.md#L640), [654](../docs/REMATCH.md#L654), [672](../docs/REMATCH.md#L672), [708](../docs/REMATCH.md#L708), [815](../docs/REMATCH.md#L815) |
| `ai_small_leaves.cpp` | 96 | 6,309 | 15 | 0 | 3 | 0 | [379](../docs/REMATCH.md#L379), [381](../docs/REMATCH.md#L381), [405](../docs/REMATCH.md#L405), [446](../docs/REMATCH.md#L446), [453](../docs/REMATCH.md#L453), [551](../docs/REMATCH.md#L551), [576](../docs/REMATCH.md#L576), [582](../docs/REMATCH.md#L582), [594](../docs/REMATCH.md#L594), [634](../docs/REMATCH.md#L634), [646](../docs/REMATCH.md#L646), [655](../docs/REMATCH.md#L655), [673](../docs/REMATCH.md#L673), [816](../docs/REMATCH.md#L816), [829](../docs/REMATCH.md#L829) |
| `ai_vehicle_pathfinder.cpp` | 88 | 6,230 | 2 | 4 | 5 | 0 | [71](../docs/REMATCH.md#L71), [127](../docs/REMATCH.md#L127), [188](../docs/REMATCH.md#L188), [204](../docs/REMATCH.md#L204), [229](../docs/REMATCH.md#L229), [253](../docs/REMATCH.md#L253), [275](../docs/REMATCH.md#L275), [276](../docs/REMATCH.md#L276), [292](../docs/REMATCH.md#L292), [324](../docs/REMATCH.md#L324), [552](../docs/REMATCH.md#L552), [565](../docs/REMATCH.md#L565), [577](../docs/REMATCH.md#L577), [583](../docs/REMATCH.md#L583), [604](../docs/REMATCH.md#L604), [611](../docs/REMATCH.md#L611), [635](../docs/REMATCH.md#L635), [641](../docs/REMATCH.md#L641), [656](../docs/REMATCH.md#L656), [691](../docs/REMATCH.md#L691), [817](../docs/REMATCH.md#L817) |
| `ai_vehicle_traffic_leaves.cpp` | 11 | 761 | 6 | 0 | 0 | 0 | [347](../docs/REMATCH.md#L347), [674](../docs/REMATCH.md#L674), [830](../docs/REMATCH.md#L830) |
| **audio** | 485 | 64,958 | 151 | 3 | 4 | 3 |  |
| `audio_manager.cpp` | 49 | 3,366 | 1 | 0 | 0 | 0 | [35](../docs/REMATCH.md#L35), [124](../docs/REMATCH.md#L124), [198](../docs/REMATCH.md#L198), [245](../docs/REMATCH.md#L245) |
| `audio_small_leaves.cpp` | 170 | 39,900 | 115 | 0 | 0 | 0 | [499](../docs/REMATCH.md#L499), [519](../docs/REMATCH.md#L519), [530](../docs/REMATCH.md#L530), [578](../docs/REMATCH.md#L578), [584](../docs/REMATCH.md#L584), [595](../docs/REMATCH.md#L595), [605](../docs/REMATCH.md#L605), [625](../docs/REMATCH.md#L625), [657](../docs/REMATCH.md#L657), [675](../docs/REMATCH.md#L675), [690](../docs/REMATCH.md#L690), [692](../docs/REMATCH.md#L692), [779](../docs/REMATCH.md#L779), [783](../docs/REMATCH.md#L783), [802](../docs/REMATCH.md#L802), [839](../docs/REMATCH.md#L839) |
| `audio_subsystems.cpp` | 53 | 3,811 | 4 | 2 | 0 | 1 | [45](../docs/REMATCH.md#L45), [180](../docs/REMATCH.md#L180), [199](../docs/REMATCH.md#L199), [299](../docs/REMATCH.md#L299), [493](../docs/REMATCH.md#L493), [626](../docs/REMATCH.md#L626) |
| `commentary_event_accessors.cpp` | 15 | 284 | 10 | 0 | 0 | 0 | [157](../docs/REMATCH.md#L157), [202](../docs/REMATCH.md#L202), [725](../docs/REMATCH.md#L725) |
| `commentary_liab_leaves.cpp` | 7 | 656 | 0 | 0 | 0 | 0 | [337](../docs/REMATCH.md#L337), [566](../docs/REMATCH.md#L566) |
| `commentary_manager_core.cpp` | 50 | 3,859 | 11 | 1 | 0 | 2 | [93](../docs/REMATCH.md#L93), [218](../docs/REMATCH.md#L218), [261](../docs/REMATCH.md#L261), [273](../docs/REMATCH.md#L273), [295](../docs/REMATCH.md#L295), [300](../docs/REMATCH.md#L300), [454](../docs/REMATCH.md#L454), [726](../docs/REMATCH.md#L726) |
| `dialogs_leaderboard_oneshot.cpp` | 45 | 4,369 | 5 | 0 | 2 | 0 | [74](../docs/REMATCH.md#L74), [129](../docs/REMATCH.md#L129), [232](../docs/REMATCH.md#L232), [253](../docs/REMATCH.md#L253), [312](../docs/REMATCH.md#L312) |
| `particle_sound_median.cpp` | 1 | 273 | 0 | 0 | 0 | 0 | [336](../docs/REMATCH.md#L336) |
| `sim120hz_audio_bridge.cpp` | 47 | 3,663 | 2 | 0 | 0 | 0 | [67](../docs/REMATCH.md#L67), [211](../docs/REMATCH.md#L211), [268](../docs/REMATCH.md#L268), [303](../docs/REMATCH.md#L303), [731](../docs/REMATCH.md#L731) |
| `speech_particle_commentary.cpp` | 48 | 4,777 | 3 | 0 | 2 | 0 | [84](../docs/REMATCH.md#L84), [195](../docs/REMATCH.md#L195), [205](../docs/REMATCH.md#L205), [217](../docs/REMATCH.md#L217), [273](../docs/REMATCH.md#L273), [278](../docs/REMATCH.md#L278), [407](../docs/REMATCH.md#L407), [411](../docs/REMATCH.md#L411), [818](../docs/REMATCH.md#L818) |
| **camera** | 157 | 8,135 | 21 | 0 | 0 | 0 |  |
| `camera.cpp` | 87 | 3,550 | 17 | 0 | 0 | 0 | [62](../docs/REMATCH.md#L62), [455](../docs/REMATCH.md#L455), [520](../docs/REMATCH.md#L520), [553](../docs/REMATCH.md#L553), [585](../docs/REMATCH.md#L585), [745](../docs/REMATCH.md#L745), [756](../docs/REMATCH.md#L756), [760](../docs/REMATCH.md#L760), [803](../docs/REMATCH.md#L803), [831](../docs/REMATCH.md#L831), [840](../docs/REMATCH.md#L840) |
| `camera_controller_scene.cpp` | 45 | 2,713 | 4 | 0 | 0 | 0 | [48](../docs/REMATCH.md#L48), [309](../docs/REMATCH.md#L309), [746](../docs/REMATCH.md#L746) |
| `camera_scene_cross_tu.cpp` | 2 | 176 | 0 | 0 | 0 | 0 | [48](../docs/REMATCH.md#L48) |
| `camera_system.cpp` | 23 | 1,696 | 0 | 0 | 0 | 0 | [62](../docs/REMATCH.md#L62), [314](../docs/REMATCH.md#L314), [521](../docs/REMATCH.md#L521) |
| **citylock** | 132 | 10,677 | 10 | 3 | 1 | 2 |  |
| `citylock_active_barrier.cpp` | 2 | 60 | 0 | 0 | 0 | 0 | [178](../docs/REMATCH.md#L178), [849](../docs/REMATCH.md#L849) |
| `citylock_barrier_builder.cpp` | 1 | 38 | 0 | 0 | 0 | 0 | [166](../docs/REMATCH.md#L166) |
| `citylock_barriers.cpp` | 71 | 5,706 | 4 | 0 | 1 | 1 | [39](../docs/REMATCH.md#L39), [226](../docs/REMATCH.md#L226), [279](../docs/REMATCH.md#L279), [315](../docs/REMATCH.md#L315), [404](../docs/REMATCH.md#L404), [463](../docs/REMATCH.md#L463), [586](../docs/REMATCH.md#L586), [819](../docs/REMATCH.md#L819), [848](../docs/REMATCH.md#L848) |
| `route_arrow_array.cpp` | 2 | 182 | 0 | 0 | 0 | 0 | [146](../docs/REMATCH.md#L146) |
| `route_arrows_tracking.cpp` | 56 | 4,691 | 6 | 3 | 0 | 1 | [46](../docs/REMATCH.md#L46), [205](../docs/REMATCH.md#L205), [308](../docs/REMATCH.md#L308), [399](../docs/REMATCH.md#L399), [444](../docs/REMATCH.md#L444), [658](../docs/REMATCH.md#L658), [732](../docs/REMATCH.md#L732), [747](../docs/REMATCH.md#L747), [832](../docs/REMATCH.md#L832), [850](../docs/REMATCH.md#L850) |
| **cockpit** | 78 | 6,932 | 18 | 0 | 0 | 0 |  |
| `cockpit_occupant.cpp` | 63 | 6,552 | 17 | 0 | 0 | 0 | [49](../docs/REMATCH.md#L49), [168](../docs/REMATCH.md#L168), [170](../docs/REMATCH.md#L170), [422](../docs/REMATCH.md#L422), [433](../docs/REMATCH.md#L433), [587](../docs/REMATCH.md#L587), [717](../docs/REMATCH.md#L717), [748](../docs/REMATCH.md#L748), [761](../docs/REMATCH.md#L761), [833](../docs/REMATCH.md#L833), [841](../docs/REMATCH.md#L841) |
| `pedestrian_accessories.cpp` | 15 | 380 | 1 | 0 | 0 | 0 | [183](../docs/REMATCH.md#L183), [494](../docs/REMATCH.md#L494), [612](../docs/REMATCH.md#L612), [841](../docs/REMATCH.md#L841) |
| **common** | 335 | 25,803 | 29 | 4 | 2 | 12 |  |
| `chunk_rng_str_leaves.cpp` | 18 | 1,059 | 1 | 1 | 0 | 0 | [348](../docs/REMATCH.md#L348), [531](../docs/REMATCH.md#L531) |
| `chunk_str_math_leaves.cpp` | 34 | 2,686 | 4 | 2 | 2 | 0 | [338](../docs/REMATCH.md#L338), [481](../docs/REMATCH.md#L481), [554](../docs/REMATCH.md#L554), [676](../docs/REMATCH.md#L676), [693](../docs/REMATCH.md#L693), [784](../docs/REMATCH.md#L784), [842](../docs/REMATCH.md#L842) |
| `core_flow_cutscene_leaves.cpp` | 43 | 3,382 | 8 | 0 | 0 | 0 | [349](../docs/REMATCH.md#L349), [522](../docs/REMATCH.md#L522), [555](../docs/REMATCH.md#L555), [588](../docs/REMATCH.md#L588), [613](../docs/REMATCH.md#L613), [642](../docs/REMATCH.md#L642), [647](../docs/REMATCH.md#L647), [659](../docs/REMATCH.md#L659) |
| `core_math_1hop.cpp` | 4 | 439 | 1 | 0 | 0 | 0 | [364](../docs/REMATCH.md#L364), [462](../docs/REMATCH.md#L462) |
| `core_math_band_leaves.cpp` | 36 | 3,218 | 0 | 0 | 0 | 0 | [365](../docs/REMATCH.md#L365) |
| `core_math_leaves.cpp` | 20 | 3,972 | 0 | 0 | 0 | 0 | [327](../docs/REMATCH.md#L327), [392](../docs/REMATCH.md#L392), [420](../docs/REMATCH.md#L420), [532](../docs/REMATCH.md#L532), [677](../docs/REMATCH.md#L677), [708](../docs/REMATCH.md#L708), [733](../docs/REMATCH.md#L733) |
| `core_utils_leaves.cpp` | 48 | 2,172 | 6 | 1 | 0 | 0 | [339](../docs/REMATCH.md#L339), [471](../docs/REMATCH.md#L471), [533](../docs/REMATCH.md#L533), [606](../docs/REMATCH.md#L606), [614](../docs/REMATCH.md#L614), [757](../docs/REMATCH.md#L757), [791](../docs/REMATCH.md#L791) |
| `input_factory_leaves.cpp` | 22 | 1,453 | 0 | 0 | 0 | 0 | [855](../docs/REMATCH.md#L855) |
| `lua_cb_race_infra_leaves.cpp` | 34 | 1,757 | 3 | 0 | 0 | 0 | [350](../docs/REMATCH.md#L350), [437](../docs/REMATCH.md#L437), [439](../docs/REMATCH.md#L439), [472](../docs/REMATCH.md#L472), [523](../docs/REMATCH.md#L523), [820](../docs/REMATCH.md#L820) |
| `mat4_identity_leaf.cpp` | 1 | 115 | 0 | 0 | 0 | 0 | [366](../docs/REMATCH.md#L366) |
| `misc_high_fanin_leaves.cpp` | 27 | 2,061 | 3 | 0 | 0 | 0 | [351](../docs/REMATCH.md#L351), [406](../docs/REMATCH.md#L406), [445](../docs/REMATCH.md#L445), [464](../docs/REMATCH.md#L464), [485](../docs/REMATCH.md#L485), [821](../docs/REMATCH.md#L821) |
| `non_icf_stubs_leaves.cpp` | 15 | 40 | 1 | 0 | 0 | 0 | [470](../docs/REMATCH.md#L470), [473](../docs/REMATCH.md#L473), [785](../docs/REMATCH.md#L785) |
| `vcall_two_hop_leaves.cpp` | 14 | 517 | 1 | 0 | 0 | 0 | [367](../docs/REMATCH.md#L367), [443](../docs/REMATCH.md#L443), [596](../docs/REMATCH.md#L596) |
| `zlib_core_leaves.cpp` | 19 | 2,932 | 1 | 0 | 0 | 12 | [340](../docs/REMATCH.md#L340), [524](../docs/REMATCH.md#L524), [853](../docs/REMATCH.md#L853) |
| **core** | 243 | 13,272 | 34 | 0 | 1 | 13 |  |
| `calibration_core.cpp` | 11 | 761 | 0 | 0 | 0 | 0 | [285](../docs/REMATCH.md#L285), [678](../docs/REMATCH.md#L678), [749](../docs/REMATCH.md#L749) |
| `core_input_scheduler_leaves.cpp` | 61 | 2,418 | 14 | 0 | 0 | 0 | [352](../docs/REMATCH.md#L352), [426](../docs/REMATCH.md#L426), [525](../docs/REMATCH.md#L525), [679](../docs/REMATCH.md#L679), [727](../docs/REMATCH.md#L727), [775](../docs/REMATCH.md#L775) |
| `engine_service_trivial_dtors.cpp` | 13 | 17 | 0 | 0 | 0 | 0 | [421](../docs/REMATCH.md#L421) |
| `file_layer_io.cpp` | 13 | 740 | 0 | 0 | 0 | 0 | [854](../docs/REMATCH.md#L854) |
| `gear_core.cpp` | 71 | 2,924 | 6 | 0 | 0 | 11 | [59](../docs/REMATCH.md#L59), [109](../docs/REMATCH.md#L109), [410](../docs/REMATCH.md#L410), [462](../docs/REMATCH.md#L462), [567](../docs/REMATCH.md#L567), [607](../docs/REMATCH.md#L607), [627](../docs/REMATCH.md#L627), [636](../docs/REMATCH.md#L636), [680](../docs/REMATCH.md#L680), [762](../docs/REMATCH.md#L762), [804](../docs/REMATCH.md#L804) |
| `vehicle_shadow_engine_slots.cpp` | 74 | 6,412 | 14 | 0 | 1 | 2 | [56](../docs/REMATCH.md#L56), [174](../docs/REMATCH.md#L174), [181](../docs/REMATCH.md#L181), [304](../docs/REMATCH.md#L304), [384](../docs/REMATCH.md#L384), [556](../docs/REMATCH.md#L556), [615](../docs/REMATCH.md#L615), [628](../docs/REMATCH.md#L628), [637](../docs/REMATCH.md#L637), [776](../docs/REMATCH.md#L776), [792](../docs/REMATCH.md#L792), [822](../docs/REMATCH.md#L822) |
| **cutscene** | 165 | 13,037 | 18 | 1 | 5 | 14 |  |
| `cutscene_director_audio.cpp` | 46 | 4,570 | 5 | 1 | 1 | 7 | [88](../docs/REMATCH.md#L88), [115](../docs/REMATCH.md#L115), [240](../docs/REMATCH.md#L240), [303](../docs/REMATCH.md#L303), [310](../docs/REMATCH.md#L310), [660](../docs/REMATCH.md#L660), [805](../docs/REMATCH.md#L805) |
| `cutscene_track_core.cpp` | 58 | 3,739 | 2 | 0 | 1 | 3 | [65](../docs/REMATCH.md#L65), [114](../docs/REMATCH.md#L114), [425](../docs/REMATCH.md#L425), [495](../docs/REMATCH.md#L495), [638](../docs/REMATCH.md#L638), [850](../docs/REMATCH.md#L850) |
| `cutscene_track_types.cpp` | 61 | 4,728 | 11 | 0 | 3 | 4 | [98](../docs/REMATCH.md#L98), [133](../docs/REMATCH.md#L133), [274](../docs/REMATCH.md#L274), [293](../docs/REMATCH.md#L293), [734](../docs/REMATCH.md#L734), [750](../docs/REMATCH.md#L750), [843](../docs/REMATCH.md#L843) |
| **fx** | 232 | 12,913 | 132 | 0 | 1 | 18 |  |
| `dynamic_light_pool.cpp` | 42 | 4,584 | 2 | 0 | 0 | 18 | [52](../docs/REMATCH.md#L52), [154](../docs/REMATCH.md#L154), [508](../docs/REMATCH.md#L508) |
| `particle_explosions.cpp` | 180 | 7,991 | 128 | 0 | 1 | 0 | [50](../docs/REMATCH.md#L50), [111](../docs/REMATCH.md#L111), [128](../docs/REMATCH.md#L128), [158](../docs/REMATCH.md#L158), [175](../docs/REMATCH.md#L175), [210](../docs/REMATCH.md#L210), [597](../docs/REMATCH.md#L597), [648](../docs/REMATCH.md#L648), [661](../docs/REMATCH.md#L661), [709](../docs/REMATCH.md#L709), [710](../docs/REMATCH.md#L710), [711](../docs/REMATCH.md#L711), [712](../docs/REMATCH.md#L712), [713](../docs/REMATCH.md#L713), [714](../docs/REMATCH.md#L714), [715](../docs/REMATCH.md#L715), [716](../docs/REMATCH.md#L716) |
| `shift_input_particle_leaves.cpp` | 10 | 338 | 2 | 0 | 0 | 0 | [353](../docs/REMATCH.md#L353), [786](../docs/REMATCH.md#L786), [834](../docs/REMATCH.md#L834) |
| **lua** | 297 | 33,140 | 4 | 1 | 3 | 4 |  |
| `lua_host.cpp` | 47 | 4,398 | 0 | 0 | 0 | 1 | [36](../docs/REMATCH.md#L36), [171](../docs/REMATCH.md#L171) |
| `lua_markers_props.cpp` | 48 | 5,722 | 4 | 1 | 0 | 2 | [70](../docs/REMATCH.md#L70), [125](../docs/REMATCH.md#L125), [159](../docs/REMATCH.md#L159) |
| `lua_modules_felony_shop.cpp` | 48 | 5,331 | 0 | 0 | 0 | 1 | [54](../docs/REMATCH.md#L54), [125](../docs/REMATCH.md#L125) |
| `lua_race_atlas_modules.cpp` | 59 | 6,909 | 0 | 0 | 0 | 0 | [100](../docs/REMATCH.md#L100), [474](../docs/REMATCH.md#L474) |
| `lua_spawn_routes_modules.cpp` | 48 | 5,208 | 0 | 0 | 3 | 0 | [89](../docs/REMATCH.md#L89) |
| `lua_spool_props_modules.cpp` | 47 | 5,572 | 0 | 0 | 0 | 0 | [81](../docs/REMATCH.md#L81) |
| **minimap** | 430 | 32,125 | 98 | 4 | 1 | 15 |  |
| `minimap_citylock_zap_small_leaves.cpp` | 19 | 1,090 | 0 | 0 | 0 | 0 | [354](../docs/REMATCH.md#L354), [475](../docs/REMATCH.md#L475) |
| `minimap_marker_manager.cpp` | 100 | 10,142 | 12 | 2 | 0 | 0 | [326](../docs/REMATCH.md#L326), [735](../docs/REMATCH.md#L735) |
| `minimap_mspace.cpp` | 81 | 4,104 | 36 | 1 | 0 | 2 | [61](../docs/REMATCH.md#L61), [148](../docs/REMATCH.md#L148), [244](../docs/REMATCH.md#L244), [482](../docs/REMATCH.md#L482), [780](../docs/REMATCH.md#L780), [806](../docs/REMATCH.md#L806), [844](../docs/REMATCH.md#L844) |
| `pip_civilian_traffic.cpp` | 51 | 5,234 | 5 | 0 | 0 | 0 | [87](../docs/REMATCH.md#L87), [192](../docs/REMATCH.md#L192), [214](../docs/REMATCH.md#L214), [234](../docs/REMATCH.md#L234), [266](../docs/REMATCH.md#L266), [282](../docs/REMATCH.md#L282), [295](../docs/REMATCH.md#L295), [433](../docs/REMATCH.md#L433), [509](../docs/REMATCH.md#L509) |
| `traffic_lane_movie.cpp` | 67 | 3,836 | 9 | 1 | 1 | 1 | [75](../docs/REMATCH.md#L75), [235](../docs/REMATCH.md#L235), [238](../docs/REMATCH.md#L238), [266](../docs/REMATCH.md#L266), [287](../docs/REMATCH.md#L287), [300](../docs/REMATCH.md#L300), [408](../docs/REMATCH.md#L408), [510](../docs/REMATCH.md#L510), [681](../docs/REMATCH.md#L681), [787](../docs/REMATCH.md#L787) |
| `traffic_lane_reset.cpp` | 59 | 2,216 | 28 | 0 | 0 | 0 | [543](../docs/REMATCH.md#L543), [598](../docs/REMATCH.md#L598), [788](../docs/REMATCH.md#L788), [793](../docs/REMATCH.md#L793), [853](../docs/REMATCH.md#L853) |
| `traffic_road_selector.cpp` | 53 | 5,503 | 8 | 0 | 0 | 12 | [95](../docs/REMATCH.md#L95), [206](../docs/REMATCH.md#L206), [231](../docs/REMATCH.md#L231), [236](../docs/REMATCH.md#L236), [250](../docs/REMATCH.md#L250), [253](../docs/REMATCH.md#L253), [259](../docs/REMATCH.md#L259), [261](../docs/REMATCH.md#L261), [282](../docs/REMATCH.md#L282), [599](../docs/REMATCH.md#L599), [794](../docs/REMATCH.md#L794), [835](../docs/REMATCH.md#L835), [853](../docs/REMATCH.md#L853) |
| **network** | 394 | 26,638 | 34 | 8 | 3 | 11 |  |
| `async_net_ui_replay_1hop.cpp` | 6 | 392 | 0 | 0 | 0 | 0 | [368](../docs/REMATCH.md#L368) |
| `mood_loading_online_error.cpp` | 49 | 5,004 | 6 | 0 | 0 | 11 | [73](../docs/REMATCH.md#L73), [108](../docs/REMATCH.md#L108), [197](../docs/REMATCH.md#L197), [219](../docs/REMATCH.md#L219), [237](../docs/REMATCH.md#L237), [247](../docs/REMATCH.md#L247), [322](../docs/REMATCH.md#L322), [682](../docs/REMATCH.md#L682) |
| `network_event_sno.cpp` | 59 | 5,001 | 3 | 3 | 0 | 0 | [57](../docs/REMATCH.md#L57), [160](../docs/REMATCH.md#L160), [608](../docs/REMATCH.md#L608), [616](../docs/REMATCH.md#L616), [629](../docs/REMATCH.md#L629) |
| `network_small_leaves.cpp` | 66 | 2,052 | 2 | 0 | 0 | 0 | [355](../docs/REMATCH.md#L355), [500](../docs/REMATCH.md#L500), [541](../docs/REMATCH.md#L541), [544](../docs/REMATCH.md#L544), [617](../docs/REMATCH.md#L617) |
| `online_session_base.cpp` | 63 | 3,750 | 1 | 2 | 2 | 0 | [99](../docs/REMATCH.md#L99), [260](../docs/REMATCH.md#L260), [269](../docs/REMATCH.md#L269), [281](../docs/REMATCH.md#L281), [320](../docs/REMATCH.md#L320), [465](../docs/REMATCH.md#L465), [542](../docs/REMATCH.md#L542), [618](../docs/REMATCH.md#L618), [731](../docs/REMATCH.md#L731) |
| `orbit_string_online_access.cpp` | 49 | 4,712 | 13 | 1 | 1 | 0 | [86](../docs/REMATCH.md#L86), [130](../docs/REMATCH.md#L130), [152](../docs/REMATCH.md#L152), [163](../docs/REMATCH.md#L163), [186](../docs/REMATCH.md#L186), [313](../docs/REMATCH.md#L313), [320](../docs/REMATCH.md#L320) |
| `party_bus_manager.cpp` | 35 | 1,184 | 5 | 0 | 0 | 0 | [393](../docs/REMATCH.md#L393), [486](../docs/REMATCH.md#L486), [534](../docs/REMATCH.md#L534) |
| `sno_snv_managers.cpp` | 50 | 3,531 | 2 | 2 | 0 | 0 | [66](../docs/REMATCH.md#L66), [288](../docs/REMATCH.md#L288), [294](../docs/REMATCH.md#L294) |
| `snv_mgr_leaves.cpp` | 13 | 935 | 2 | 0 | 0 | 0 | [369](../docs/REMATCH.md#L369), [851](../docs/REMATCH.md#L851) |
| `snv_vehicle.cpp` | 1 | 12 | 0 | 0 | 0 | 0 | [144](../docs/REMATCH.md#L144) |
| `traffic_event_ids.cpp` | 3 | 65 | 0 | 0 | 0 | 0 | [143](../docs/REMATCH.md#L143) |
| **profile** | 162 | 14,992 | 16 | 0 | 0 | 2 |  |
| `input_control_sets.cpp` | 39 | 4,895 | 14 | 0 | 0 | 2 | [103](../docs/REMATCH.md#L103), [106](../docs/REMATCH.md#L106), [246](../docs/REMATCH.md#L246), [256](../docs/REMATCH.md#L256), [296](../docs/REMATCH.md#L296), [456](../docs/REMATCH.md#L456), [644](../docs/REMATCH.md#L644), [662](../docs/REMATCH.md#L662), [807](../docs/REMATCH.md#L807) |
| `profile_device_task.cpp` | 1 | 43 | 0 | 0 | 0 | 0 | [394](../docs/REMATCH.md#L394) |
| `profile_ext.cpp` | 68 | 5,753 | 1 | 0 | 0 | 0 | [35](../docs/REMATCH.md#L35), [38](../docs/REMATCH.md#L38), [151](../docs/REMATCH.md#L151), [187](../docs/REMATCH.md#L187), [200](../docs/REMATCH.md#L200), [203](../docs/REMATCH.md#L203), [208](../docs/REMATCH.md#L208), [209](../docs/REMATCH.md#L209), [228](../docs/REMATCH.md#L228), [299](../docs/REMATCH.md#L299), [452](../docs/REMATCH.md#L452), [501](../docs/REMATCH.md#L501), [694](../docs/REMATCH.md#L694), [845](../docs/REMATCH.md#L845), [851](../docs/REMATCH.md#L851) |
| `profile_manager.cpp` | 48 | 3,891 | 1 | 0 | 0 | 0 | [239](../docs/REMATCH.md#L239), [285](../docs/REMATCH.md#L285), [476](../docs/REMATCH.md#L476), [630](../docs/REMATCH.md#L630), [663](../docs/REMATCH.md#L663), [736](../docs/REMATCH.md#L736) |
| `profile_task_leaves.cpp` | 6 | 410 | 0 | 0 | 0 | 0 | [395](../docs/REMATCH.md#L395), [535](../docs/REMATCH.md#L535) |
| **render** | 371 | 30,165 | 32 | 17 | 6 | 24 |  |
| `d3d9_primitive_type.cpp` | 1 | 76 | 1 | 0 | 0 | 0 | [409](../docs/REMATCH.md#L409) |
| `d3d9_profiler.cpp` | 4 | 460 | 1 | 0 | 0 | 0 | [388](../docs/REMATCH.md#L388) |
| `d3d9_recycle_pool_ops.cpp` | 20 | 1,294 | 2 | 0 | 0 | 3 | [397](../docs/REMATCH.md#L397), [853](../docs/REMATCH.md#L853) |
| `d3d9_state_and_display_modes.cpp` | 17 | 923 | 0 | 0 | 0 | 0 | [396](../docs/REMATCH.md#L396) |
| `d3d9_texture_and_vertex_decl.cpp` | 7 | 1,080 | 0 | 0 | 0 | 0 | [398](../docs/REMATCH.md#L398), [853](../docs/REMATCH.md#L853) |
| `graphics_manager_core.cpp` | 75 | 5,230 | 9 | 6 | 3 | 0 | [77](../docs/REMATCH.md#L77), [131](../docs/REMATCH.md#L131), [263](../docs/REMATCH.md#L263), [446](../docs/REMATCH.md#L446), [457](../docs/REMATCH.md#L457), [477](../docs/REMATCH.md#L477), [718](../docs/REMATCH.md#L718), [849](../docs/REMATCH.md#L849) |
| `graphics_resource_mgr.cpp` | 49 | 5,546 | 5 | 2 | 2 | 20 | [92](../docs/REMATCH.md#L92), [134](../docs/REMATCH.md#L134), [204](../docs/REMATCH.md#L204), [224](../docs/REMATCH.md#L224), [243](../docs/REMATCH.md#L243), [413](../docs/REMATCH.md#L413), [487](../docs/REMATCH.md#L487) |
| `render_d3d_leaves.cpp` | 20 | 927 | 2 | 0 | 0 | 0 | [356](../docs/REMATCH.md#L356), [419](../docs/REMATCH.md#L419), [536](../docs/REMATCH.md#L536), [719](../docs/REMATCH.md#L719) |
| `render_small_leaves.cpp` | 70 | 3,993 | 10 | 3 | 0 | 0 | [380](../docs/REMATCH.md#L380), [450](../docs/REMATCH.md#L450), [488](../docs/REMATCH.md#L488), [537](../docs/REMATCH.md#L537), [568](../docs/REMATCH.md#L568), [619](../docs/REMATCH.md#L619), [649](../docs/REMATCH.md#L649), [664](../docs/REMATCH.md#L664), [683](../docs/REMATCH.md#L683), [695](../docs/REMATCH.md#L695), [720](../docs/REMATCH.md#L720), [795](../docs/REMATCH.md#L795) |
| `renderer_math_params.cpp` | 64 | 7,394 | 2 | 6 | 0 | 1 | [68](../docs/REMATCH.md#L68), [131](../docs/REMATCH.md#L131), [316](../docs/REMATCH.md#L316), [526](../docs/REMATCH.md#L526), [545](../docs/REMATCH.md#L545), [600](../docs/REMATCH.md#L600), [853](../docs/REMATCH.md#L853) |
| `scene_render_view.cpp` | 44 | 3,242 | 0 | 0 | 1 | 0 | [76](../docs/REMATCH.md#L76), [126](../docs/REMATCH.md#L126), [251](../docs/REMATCH.md#L251), [271](../docs/REMATCH.md#L271), [665](../docs/REMATCH.md#L665) |
| **replay** | 297 | 22,837 | 17 | 1 | 4 | 1 |  |
| `film_director_ui.cpp` | 42 | 5,067 | 1 | 0 | 0 | 0 | [41](../docs/REMATCH.md#L41), [185](../docs/REMATCH.md#L185), [269](../docs/REMATCH.md#L269), [731](../docs/REMATCH.md#L731) |
| `replay_core.cpp` | 5 | 98 | 0 | 0 | 0 | 0 | [855](../docs/REMATCH.md#L855) |
| `replay_director_leaves.cpp` | 19 | 1,637 | 2 | 0 | 3 | 0 | [341](../docs/REMATCH.md#L341), [414](../docs/REMATCH.md#L414), [631](../docs/REMATCH.md#L631) |
| `replay_game_state.cpp` | 64 | 3,232 | 3 | 0 | 0 | 0 | [40](../docs/REMATCH.md#L40), [176](../docs/REMATCH.md#L176), [223](../docs/REMATCH.md#L223), [225](../docs/REMATCH.md#L225), [248](../docs/REMATCH.md#L248), [418](../docs/REMATCH.md#L418), [496](../docs/REMATCH.md#L496), [527](../docs/REMATCH.md#L527), [579](../docs/REMATCH.md#L579), [589](../docs/REMATCH.md#L589), [601](../docs/REMATCH.md#L601), [796](../docs/REMATCH.md#L796), [823](../docs/REMATCH.md#L823) |
| `replay_gameplay_leaves.cpp` | 40 | 2,360 | 5 | 0 | 0 | 0 | [357](../docs/REMATCH.md#L357), [430](../docs/REMATCH.md#L430), [447](../docs/REMATCH.md#L447), [609](../docs/REMATCH.md#L609), [666](../docs/REMATCH.md#L666), [696](../docs/REMATCH.md#L696), [836](../docs/REMATCH.md#L836) |
| `replay_spooler_snap.cpp` | 35 | 1,103 | 0 | 0 | 0 | 0 | [28](../docs/REMATCH.md#L28), [182](../docs/REMATCH.md#L182), [851](../docs/REMATCH.md#L851) |
| `replay_stream.cpp` | 28 | 2,524 | 1 | 0 | 0 | 0 | [29](../docs/REMATCH.md#L29), [257](../docs/REMATCH.md#L257), [416](../docs/REMATCH.md#L416), [643](../docs/REMATCH.md#L643), [848](../docs/REMATCH.md#L848) |
| `replay_system.cpp` | 21 | 2,295 | 0 | 1 | 0 | 0 | [138](../docs/REMATCH.md#L138), [262](../docs/REMATCH.md#L262), [851](../docs/REMATCH.md#L851) |
| `replay_system_leaves.cpp` | 6 | 291 | 1 | 0 | 1 | 0 | [342](../docs/REMATCH.md#L342) |
| `replay_ui_player_leaves.cpp` | 7 | 808 | 3 | 0 | 0 | 0 | [343](../docs/REMATCH.md#L343) |
| `replay_vehicle.cpp` | 24 | 2,326 | 1 | 0 | 0 | 1 | [104](../docs/REMATCH.md#L104), [105](../docs/REMATCH.md#L105), [164](../docs/REMATCH.md#L164), [248](../docs/REMATCH.md#L248), [259](../docs/REMATCH.md#L259), [415](../docs/REMATCH.md#L415) |
| `replay_vehicle_leaves.cpp` | 6 | 1,096 | 0 | 0 | 0 | 0 | [344](../docs/REMATCH.md#L344), [684](../docs/REMATCH.md#L684) |
| **scoring** | 219 | 13,361 | 19 | 0 | 0 | 15 |  |
| `flow_states_scoring.cpp` | 113 | 6,052 | 12 | 0 | 0 | 13 | [35](../docs/REMATCH.md#L35), [37](../docs/REMATCH.md#L37), [270](../docs/REMATCH.md#L270), [299](../docs/REMATCH.md#L299), [449](../docs/REMATCH.md#L449), [458](../docs/REMATCH.md#L458), [466](../docs/REMATCH.md#L466), [483](../docs/REMATCH.md#L483), [511](../docs/REMATCH.md#L511), [546](../docs/REMATCH.md#L546), [667](../docs/REMATCH.md#L667), [808](../docs/REMATCH.md#L808) |
| `flow_states_tail.cpp` | 55 | 4,510 | 4 | 0 | 0 | 2 | [51](../docs/REMATCH.md#L51), [184](../docs/REMATCH.md#L184), [267](../docs/REMATCH.md#L267), [417](../docs/REMATCH.md#L417), [639](../docs/REMATCH.md#L639), [797](../docs/REMATCH.md#L797) |
| `player_gameplay.cpp` | 49 | 2,744 | 3 | 0 | 0 | 0 | [42](../docs/REMATCH.md#L42), [227](../docs/REMATCH.md#L227), [547](../docs/REMATCH.md#L547), [824](../docs/REMATCH.md#L824) |
| `scoring_profile_replay_small_leaves.cpp` | 2 | 55 | 0 | 0 | 0 | 0 | [358](../docs/REMATCH.md#L358) |
| **ui** | 586 | 37,051 | 91 | 19 | 10 | 5 |  |
| `frontend_singleplayer_hud.cpp` | 56 | 3,494 | 6 | 0 | 1 | 0 | [85](../docs/REMATCH.md#L85), [207](../docs/REMATCH.md#L207), [320](../docs/REMATCH.md#L320), [650](../docs/REMATCH.md#L650), [751](../docs/REMATCH.md#L751) |
| `garage_frontend.cpp` | 98 | 4,972 | 43 | 3 | 2 | 1 | [78](../docs/REMATCH.md#L78), [215](../docs/REMATCH.md#L215), [258](../docs/REMATCH.md#L258), [271](../docs/REMATCH.md#L271), [489](../docs/REMATCH.md#L489), [512](../docs/REMATCH.md#L512), [569](../docs/REMATCH.md#L569), [731](../docs/REMATCH.md#L731), [758](../docs/REMATCH.md#L758), [768](../docs/REMATCH.md#L768), [773](../docs/REMATCH.md#L773), [777](../docs/REMATCH.md#L777), [789](../docs/REMATCH.md#L789) |
| `menu_controller_ops.cpp` | 52 | 4,517 | 5 | 0 | 3 | 0 | [82](../docs/REMATCH.md#L82), [196](../docs/REMATCH.md#L196), [302](../docs/REMATCH.md#L302), [570](../docs/REMATCH.md#L570), [809](../docs/REMATCH.md#L809) |
| `mmdk_math.cpp` | 42 | 2,175 | 0 | 0 | 0 | 0 | [359](../docs/REMATCH.md#L359), [497](../docs/REMATCH.md#L497), [548](../docs/REMATCH.md#L548) |
| `mmdk_menu_controller.cpp` | 64 | 2,235 | 17 | 6 | 2 | 1 | [80](../docs/REMATCH.md#L80), [742](../docs/REMATCH.md#L742), [759](../docs/REMATCH.md#L759), [769](../docs/REMATCH.md#L769) |
| `mmdk_ui_helpers.cpp` | 50 | 1,327 | 12 | 0 | 0 | 0 | [360](../docs/REMATCH.md#L360), [445](../docs/REMATCH.md#L445), [549](../docs/REMATCH.md#L549), [571](../docs/REMATCH.md#L571), [668](../docs/REMATCH.md#L668), [697](../docs/REMATCH.md#L697), [770](../docs/REMATCH.md#L770) |
| `multiplayer_online_hud.cpp` | 54 | 3,238 | 1 | 9 | 0 | 0 | [96](../docs/REMATCH.md#L96), [264](../docs/REMATCH.md#L264), [281](../docs/REMATCH.md#L281), [302](../docs/REMATCH.md#L302), [490](../docs/REMATCH.md#L490) |
| `singleplayer_hud_online.cpp` | 48 | 4,819 | 2 | 1 | 1 | 0 | [101](../docs/REMATCH.md#L101), [132](../docs/REMATCH.md#L132), [207](../docs/REMATCH.md#L207), [267](../docs/REMATCH.md#L267), [289](../docs/REMATCH.md#L289), [302](../docs/REMATCH.md#L302), [731](../docs/REMATCH.md#L731) |
| `ui_font_dialog.cpp` | 56 | 4,173 | 1 | 0 | 1 | 3 | [60](../docs/REMATCH.md#L60), [129](../docs/REMATCH.md#L129), [233](../docs/REMATCH.md#L233), [254](../docs/REMATCH.md#L254), [538](../docs/REMATCH.md#L538), [572](../docs/REMATCH.md#L572), [620](../docs/REMATCH.md#L620) |
| `ui_hud_leaves.cpp` | 20 | 1,872 | 1 | 0 | 0 | 0 | [345](../docs/REMATCH.md#L345) |
| `ui_hud_leaves_w8b.cpp` | 7 | 239 | 0 | 0 | 0 | 0 | [573](../docs/REMATCH.md#L573), [602](../docs/REMATCH.md#L602) |
| `ui_screens_leaves.cpp` | 20 | 1,658 | 3 | 0 | 0 | 0 | [346](../docs/REMATCH.md#L346), [574](../docs/REMATCH.md#L574) |
| `ui_text_and_atlas.cpp` | 19 | 2,332 | 0 | 0 | 0 | 0 | [361](../docs/REMATCH.md#L361), [478](../docs/REMATCH.md#L478) |
| **vehicle** | 885 | 60,189 | 133 | 10 | 5 | 28 |  |
| `dynamic_vehicle_actor_leaves_p2.cpp` | 25 | 2,259 | 1 | 0 | 2 | 0 | [335](../docs/REMATCH.md#L335), [428](../docs/REMATCH.md#L428), [429](../docs/REMATCH.md#L429), [502](../docs/REMATCH.md#L502), [590](../docs/REMATCH.md#L590), [685](../docs/REMATCH.md#L685), [698](../docs/REMATCH.md#L698) |
| `felony_events_lists.cpp` | 60 | 2,208 | 28 | 0 | 0 | 0 | [107](../docs/REMATCH.md#L107), [119](../docs/REMATCH.md#L119), [272](../docs/REMATCH.md#L272), [491](../docs/REMATCH.md#L491), [557](../docs/REMATCH.md#L557), [669](../docs/REMATCH.md#L669), [728](../docs/REMATCH.md#L728), [778](../docs/REMATCH.md#L778), [810](../docs/REMATCH.md#L810) |
| `felony_vehicle_core.cpp` | 7 | 155 | 0 | 0 | 0 | 0 | [272](../docs/REMATCH.md#L272), [432](../docs/REMATCH.md#L432), [840](../docs/REMATCH.md#L840) |
| `game_vehicle_core.cpp` | 63 | 1,706 | 0 | 0 | 0 | 1 | [117](../docs/REMATCH.md#L117), [161](../docs/REMATCH.md#L161), [438](../docs/REMATCH.md#L438), [440](../docs/REMATCH.md#L440), [459](../docs/REMATCH.md#L459), [515](../docs/REMATCH.md#L515), [699](../docs/REMATCH.md#L699), [825](../docs/REMATCH.md#L825) |
| `game_vehicle_ext.cpp` | 73 | 5,497 | 6 | 0 | 0 | 1 | [43](../docs/REMATCH.md#L43), [142](../docs/REMATCH.md#L142), [148](../docs/REMATCH.md#L148), [177](../docs/REMATCH.md#L177), [264](../docs/REMATCH.md#L264), [387](../docs/REMATCH.md#L387), [442](../docs/REMATCH.md#L442), [516](../docs/REMATCH.md#L516), [558](../docs/REMATCH.md#L558), [580](../docs/REMATCH.md#L580), [651](../docs/REMATCH.md#L651), [670](../docs/REMATCH.md#L670), [686](../docs/REMATCH.md#L686), [790](../docs/REMATCH.md#L790), [837](../docs/REMATCH.md#L837) |
| `game_vehicle_kinematics.cpp` | 81 | 5,978 | 18 | 0 | 1 | 1 | [55](../docs/REMATCH.md#L55), [189](../docs/REMATCH.md#L189), [301](../docs/REMATCH.md#L301), [436](../docs/REMATCH.md#L436), [443](../docs/REMATCH.md#L443), [559](../docs/REMATCH.md#L559), [575](../docs/REMATCH.md#L575), [781](../docs/REMATCH.md#L781), [798](../docs/REMATCH.md#L798), [811](../docs/REMATCH.md#L811) |
| `game_vehicle_leaves.cpp` | 11 | 232 | 0 | 0 | 0 | 0 | [439](../docs/REMATCH.md#L439) |
| `game_vehicle_leaves_p2.cpp` | 41 | 2,067 | 0 | 0 | 0 | 0 | [333](../docs/REMATCH.md#L333), [428](../docs/REMATCH.md#L428), [429](../docs/REMATCH.md#L429), [492](../docs/REMATCH.md#L492), [563](../docs/REMATCH.md#L563), [581](../docs/REMATCH.md#L581), [591](../docs/REMATCH.md#L591) |
| `lane_track_trajectory.cpp` | 44 | 4,463 | 2 | 0 | 1 | 0 | [72](../docs/REMATCH.md#L72), [118](../docs/REMATCH.md#L118), [190](../docs/REMATCH.md#L190), [201](../docs/REMATCH.md#L201), [305](../docs/REMATCH.md#L305) |
| `lane_track_trajectory_entries.cpp` | 2 | 4 | 0 | 0 | 0 | 0 | [179](../docs/REMATCH.md#L179) |
| `player_analysis_felony.cpp` | 55 | 4,718 | 8 | 0 | 0 | 0 | [47](../docs/REMATCH.md#L47), [139](../docs/REMATCH.md#L139), [142](../docs/REMATCH.md#L142), [216](../docs/REMATCH.md#L216), [255](../docs/REMATCH.md#L255), [385](../docs/REMATCH.md#L385), [560](../docs/REMATCH.md#L560), [729](../docs/REMATCH.md#L729), [771](../docs/REMATCH.md#L771) |
| `traffic_spooler_leaves.cpp` | 25 | 1,390 | 4 | 0 | 0 | 0 | [328](../docs/REMATCH.md#L328), [513](../docs/REMATCH.md#L513), [539](../docs/REMATCH.md#L539), [700](../docs/REMATCH.md#L700), [752](../docs/REMATCH.md#L752) |
| `vehicle_1hop.cpp` | 18 | 1,389 | 3 | 5 | 0 | 0 | [370](../docs/REMATCH.md#L370), [386](../docs/REMATCH.md#L386), [621](../docs/REMATCH.md#L621), [632](../docs/REMATCH.md#L632), [812](../docs/REMATCH.md#L812) |
| `vehicle_actors_leaves.cpp` | 27 | 1,355 | 1 | 0 | 0 | 0 | [329](../docs/REMATCH.md#L329), [400](../docs/REMATCH.md#L400), [517](../docs/REMATCH.md#L517) |
| `vehicle_containers_leaves.cpp` | 26 | 3,313 | 7 | 0 | 0 | 0 | [331](../docs/REMATCH.md#L331), [391](../docs/REMATCH.md#L391), [610](../docs/REMATCH.md#L610), [622](../docs/REMATCH.md#L622), [701](../docs/REMATCH.md#L701) |
| `vehicle_manager_batch3.cpp` | 21 | 1,023 | 0 | 0 | 0 | 0 | [855](../docs/REMATCH.md#L855) |
| `vehicle_manager_leaves.cpp` | 23 | 1,058 | 1 | 0 | 1 | 0 | [330](../docs/REMATCH.md#L330), [401](../docs/REMATCH.md#L401), [702](../docs/REMATCH.md#L702), [853](../docs/REMATCH.md#L853) |
| `vehicle_pool_route_leaves.cpp` | 11 | 897 | 1 | 0 | 0 | 0 | [362](../docs/REMATCH.md#L362), [623](../docs/REMATCH.md#L623), [633](../docs/REMATCH.md#L633) |
| `vehicle_sim_anchor_getters.cpp` | 3 | 34 | 0 | 0 | 0 | 3 | [147](../docs/REMATCH.md#L147) |
| `vehicle_sim_arbiter.cpp` | 43 | 4,337 | 8 | 5 | 0 | 19 | [94](../docs/REMATCH.md#L94), [220](../docs/REMATCH.md#L220), [467](../docs/REMATCH.md#L467) |
| `vehicle_small_leaves.cpp` | 118 | 6,095 | 27 | 0 | 0 | 2 | [382](../docs/REMATCH.md#L382), [403](../docs/REMATCH.md#L403), [438](../docs/REMATCH.md#L438), [440](../docs/REMATCH.md#L440), [460](../docs/REMATCH.md#L460), [479](../docs/REMATCH.md#L479), [484](../docs/REMATCH.md#L484), [561](../docs/REMATCH.md#L561), [652](../docs/REMATCH.md#L652), [721](../docs/REMATCH.md#L721), [743](../docs/REMATCH.md#L743), [799](../docs/REMATCH.md#L799) |
| `vehicle_spatial_grid_leaves.cpp` | 35 | 3,836 | 6 | 0 | 0 | 0 | [332](../docs/REMATCH.md#L332), [389](../docs/REMATCH.md#L389), [518](../docs/REMATCH.md#L518), [562](../docs/REMATCH.md#L562), [687](../docs/REMATCH.md#L687), [800](../docs/REMATCH.md#L800) |
| `vehicle_spec_vsct.cpp` | 53 | 4,818 | 9 | 0 | 0 | 1 | [58](../docs/REMATCH.md#L58), [116](../docs/REMATCH.md#L116), [213](../docs/REMATCH.md#L213), [307](../docs/REMATCH.md#L307), [383](../docs/REMATCH.md#L383), [402](../docs/REMATCH.md#L402), [514](../docs/REMATCH.md#L514) |
| `vehicle_swap_leaves.cpp` | 20 | 1,357 | 3 | 0 | 0 | 0 | [334](../docs/REMATCH.md#L334), [390](../docs/REMATCH.md#L390), [432](../docs/REMATCH.md#L432), [435](../docs/REMATCH.md#L435), [550](../docs/REMATCH.md#L550), [763](../docs/REMATCH.md#L763) |
| **world** | 526 | 37,773 | 77 | 12 | 10 | 27 |  |
| `assist_manager_ctor.cpp` | 1 | 75 | 0 | 0 | 0 | 0 | [149](../docs/REMATCH.md#L149) |
| `atrd_record.cpp` | 1 | 53 | 0 | 0 | 0 | 0 | [150](../docs/REMATCH.md#L150) |
| `chunk_providers_async.cpp` | 49 | 3,841 | 4 | 0 | 0 | 8 | [69](../docs/REMATCH.md#L69), [173](../docs/REMATCH.md#L173), [270](../docs/REMATCH.md#L270) |
| `chunk_providers_audio.cpp` | 43 | 3,460 | 1 | 0 | 0 | 5 | [97](../docs/REMATCH.md#L97), [135](../docs/REMATCH.md#L135), [277](../docs/REMATCH.md#L277), [311](../docs/REMATCH.md#L311), [603](../docs/REMATCH.md#L603) |
| `chunk_providers_prop_bill.cpp` | 45 | 3,942 | 2 | 0 | 0 | 11 | [83](../docs/REMATCH.md#L83), [252](../docs/REMATCH.md#L252), [297](../docs/REMATCH.md#L297), [311](../docs/REMATCH.md#L311), [564](../docs/REMATCH.md#L564) |
| `chunk_spool_pool.cpp` | 22 | 2,131 | 0 | 0 | 0 | 0 | [855](../docs/REMATCH.md#L855) |
| `hinf_prop_system.cpp` | 48 | 4,445 | 3 | 6 | 1 | 0 | [79](../docs/REMATCH.md#L79), [112](../docs/REMATCH.md#L112), [263](../docs/REMATCH.md#L263), [283](../docs/REMATCH.md#L283), [319](../docs/REMATCH.md#L319), [450](../docs/REMATCH.md#L450), [461](../docs/REMATCH.md#L461), [480](../docs/REMATCH.md#L480), [741](../docs/REMATCH.md#L741), [753](../docs/REMATCH.md#L753), [846](../docs/REMATCH.md#L846) |
| `orphanage_assist.cpp` | 47 | 3,626 | 7 | 1 | 0 | 0 | [63](../docs/REMATCH.md#L63), [167](../docs/REMATCH.md#L167), [503](../docs/REMATCH.md#L503), [764](../docs/REMATCH.md#L764), [801](../docs/REMATCH.md#L801) |
| `runtime_prop_fragments.cpp` | 50 | 4,785 | 2 | 0 | 4 | 0 | [90](../docs/REMATCH.md#L90), [136](../docs/REMATCH.md#L136), [249](../docs/REMATCH.md#L249), [262](../docs/REMATCH.md#L262), [283](../docs/REMATCH.md#L283), [297](../docs/REMATCH.md#L297), [317](../docs/REMATCH.md#L317), [319](../docs/REMATCH.md#L319), [645](../docs/REMATCH.md#L645), [703](../docs/REMATCH.md#L703), [826](../docs/REMATCH.md#L826) |
| `skydome_animated_prop.cpp` | 46 | 3,044 | 3 | 0 | 2 | 1 | [102](../docs/REMATCH.md#L102), [162](../docs/REMATCH.md#L162), [172](../docs/REMATCH.md#L172), [221](../docs/REMATCH.md#L221), [284](../docs/REMATCH.md#L284), [321](../docs/REMATCH.md#L321), [434](../docs/REMATCH.md#L434) |
| `speech_chunk_data.cpp` | 2 | 26 | 0 | 0 | 0 | 2 | [145](../docs/REMATCH.md#L145) |
| `spool_package_capacity.cpp` | 15 | 702 | 0 | 0 | 0 | 0 | [424](../docs/REMATCH.md#L424), [427](../docs/REMATCH.md#L427), [540](../docs/REMATCH.md#L540), [592](../docs/REMATCH.md#L592), [704](../docs/REMATCH.md#L704), [722](../docs/REMATCH.md#L722) |
| `world_cutscene_fx_1hop.cpp` | 5 | 674 | 0 | 1 | 0 | 0 | [371](../docs/REMATCH.md#L371), [504](../docs/REMATCH.md#L504), [593](../docs/REMATCH.md#L593), [688](../docs/REMATCH.md#L688) |
| `world_small_leaves.cpp` | 57 | 2,121 | 11 | 0 | 0 | 0 | [363](../docs/REMATCH.md#L363), [423](../docs/REMATCH.md#L423), [427](../docs/REMATCH.md#L427), [468](../docs/REMATCH.md#L468), [505](../docs/REMATCH.md#L505), [528](../docs/REMATCH.md#L528), [653](../docs/REMATCH.md#L653), [671](../docs/REMATCH.md#L671), [689](../docs/REMATCH.md#L689), [754](../docs/REMATCH.md#L754), [765](../docs/REMATCH.md#L765), [772](../docs/REMATCH.md#L772), [813](../docs/REMATCH.md#L813), [827](../docs/REMATCH.md#L827), [838](../docs/REMATCH.md#L838), [847](../docs/REMATCH.md#L847), [851](../docs/REMATCH.md#L851) |
| `world_streaming.cpp` | 95 | 4,848 | 44 | 4 | 3 | 0 | [64](../docs/REMATCH.md#L64), [137](../docs/REMATCH.md#L137), [169](../docs/REMATCH.md#L169), [256](../docs/REMATCH.md#L256), [259](../docs/REMATCH.md#L259), [306](../docs/REMATCH.md#L306), [318](../docs/REMATCH.md#L318), [412](../docs/REMATCH.md#L412), [529](../docs/REMATCH.md#L529), [705](../docs/REMATCH.md#L705), [723](../docs/REMATCH.md#L723), [740](../docs/REMATCH.md#L740), [744](../docs/REMATCH.md#L744), [755](../docs/REMATCH.md#L755), [766](../docs/REMATCH.md#L766), [814](../docs/REMATCH.md#L814), [828](../docs/REMATCH.md#L828) |
| **zap** | 400 | 28,955 | 53 | 9 | 0 | 1 |  |
| `ability_leaves.cpp` | 10 | 567 | 0 | 1 | 0 | 0 | [372](../docs/REMATCH.md#L372), [498](../docs/REMATCH.md#L498) |
| `citylock_autopilot.cpp` | 39 | 2,122 | 14 | 0 | 0 | 0 | [120](../docs/REMATCH.md#L120), [241](../docs/REMATCH.md#L241), [325](../docs/REMATCH.md#L325), [767](../docs/REMATCH.md#L767), [774](../docs/REMATCH.md#L774) |
| `ghost_car_leaves.cpp` | 5 | 638 | 0 | 0 | 0 | 0 | [373](../docs/REMATCH.md#L373) |
| `player_vehicle_mgr_leaves.cpp` | 8 | 404 | 0 | 0 | 0 | 0 | [374](../docs/REMATCH.md#L374), [469](../docs/REMATCH.md#L469) |
| `player_zap_controller.cpp` | 41 | 967 | 11 | 0 | 0 | 0 | [27](../docs/REMATCH.md#L27), [165](../docs/REMATCH.md#L165), [286](../docs/REMATCH.md#L286), [290](../docs/REMATCH.md#L290), [782](../docs/REMATCH.md#L782) |
| `zap_attack_shield.cpp` | 23 | 1,935 | 0 | 0 | 0 | 0 | [32](../docs/REMATCH.md#L32), [33](../docs/REMATCH.md#L33), [34](../docs/REMATCH.md#L34), [212](../docs/REMATCH.md#L212), [706](../docs/REMATCH.md#L706) |
| `zap_camera_ctrls.cpp` | 26 | 1,100 | 3 | 0 | 0 | 0 | [31](../docs/REMATCH.md#L31), [140](../docs/REMATCH.md#L140), [737](../docs/REMATCH.md#L737) |
| `zap_controller_band_leaves.cpp` | 25 | 826 | 0 | 0 | 0 | 0 | [375](../docs/REMATCH.md#L375) |
| `zap_core.cpp` | 12 | 364 | 0 | 0 | 0 | 0 | [141](../docs/REMATCH.md#L141) |
| `zap_core_extended.cpp` | 37 | 5,879 | 4 | 0 | 0 | 0 | [53](../docs/REMATCH.md#L53), [113](../docs/REMATCH.md#L113), [298](../docs/REMATCH.md#L298), [624](../docs/REMATCH.md#L624), [730](../docs/REMATCH.md#L730) |
| `zap_events_tasks.cpp` | 25 | 1,095 | 0 | 0 | 0 | 0 | [34](../docs/REMATCH.md#L34), [280](../docs/REMATCH.md#L280) |
| `zap_facade_leaves.cpp` | 10 | 307 | 0 | 0 | 0 | 0 | [376](../docs/REMATCH.md#L376) |
| `zap_gameplay_1hop.cpp` | 10 | 1,375 | 2 | 5 | 0 | 1 | [377](../docs/REMATCH.md#L377), [431](../docs/REMATCH.md#L431), [707](../docs/REMATCH.md#L707) |
| `zap_input_controller.cpp` | 27 | 1,186 | 2 | 0 | 0 | 0 | [30](../docs/REMATCH.md#L30), [242](../docs/REMATCH.md#L242), [291](../docs/REMATCH.md#L291), [441](../docs/REMATCH.md#L441), [445](../docs/REMATCH.md#L445), [448](../docs/REMATCH.md#L448), [451](../docs/REMATCH.md#L451) |
| `zap_lists_settings.cpp` | 19 | 1,809 | 2 | 2 | 0 | 0 | [141](../docs/REMATCH.md#L141), [156](../docs/REMATCH.md#L156), [738](../docs/REMATCH.md#L738) |
| `zap_math_settings_leaves.cpp` | 4 | 1,298 | 0 | 1 | 0 | 0 | [378](../docs/REMATCH.md#L378) |
| `zap_selector_spawn.cpp` | 24 | 1,275 | 10 | 0 | 0 | 0 | [121](../docs/REMATCH.md#L121), [153](../docs/REMATCH.md#L153), [230](../docs/REMATCH.md#L230), [506](../docs/REMATCH.md#L506), [724](../docs/REMATCH.md#L724), [850](../docs/REMATCH.md#L850) |
| `zap_state.cpp` | 11 | 782 | 2 | 0 | 0 | 0 | [122](../docs/REMATCH.md#L122), [193](../docs/REMATCH.md#L193), [507](../docs/REMATCH.md#L507) |
| `zap_transition_enter_l0.cpp` | 25 | 4,055 | 0 | 0 | 0 | 0 | [44](../docs/REMATCH.md#L44), [155](../docs/REMATCH.md#L155), [850](../docs/REMATCH.md#L850) |
| `zap_transition_tasks_l5.cpp` | 4 | 160 | 0 | 0 | 0 | 0 | [34](../docs/REMATCH.md#L34) |
| `zap_visual_controller.cpp` | 15 | 811 | 3 | 0 | 0 | 0 | [123](../docs/REMATCH.md#L123), [194](../docs/REMATCH.md#L194), [739](../docs/REMATCH.md#L739) |

## Verification and integration by source file

Outcome counts cover masked-exact functions. External names and collisions may affect several files. The global counts deduplicate names.

| Source | Verified | Unproven | Failed | Unknown | CI | /W3 | LNK2005 | Unresolved |
|---|---:|---:|---:|---:|---|---:|---:|---:|
| `ai/ai_path_manager_stuck.cpp` | 44 | 4 | 0 | 0 | unresolved | 0 | 0 | 13 |
| `ai/ai_small_leaves.cpp` | 96 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ai/ai_vehicle_pathfinder.cpp` | 86 | 2 | 0 | 0 | unresolved | 0 | 0 | 32 |
| `ai/ai_vehicle_traffic_leaves.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `audio/audio_manager.cpp` | 47 | 2 | 0 | 0 | unresolved | 0 | 0 | 19 |
| `audio/audio_small_leaves.cpp` | 170 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `audio/audio_subsystems.cpp` | 52 | 1 | 0 | 0 | unresolved | 0 | 0 | 30 |
| `audio/commentary_event_accessors.cpp` | 15 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/commentary_liab_leaves.cpp` | 7 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/commentary_manager_core.cpp` | 46 | 4 | 0 | 0 | unresolved | 0 | 0 | 11 |
| `audio/dialogs_leaderboard_oneshot.cpp` | 40 | 5 | 0 | 0 | unresolved | 0 | 0 | 16 |
| `audio/particle_sound_median.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/sim120hz_audio_bridge.cpp` | 46 | 1 | 0 | 0 | unresolved | 0 | 0 | 18 |
| `audio/speech_particle_commentary.cpp` | 45 | 3 | 0 | 0 | unresolved | 1 | 0 | 23 |
| `camera/camera.cpp` | 87 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `camera/camera_controller_scene.cpp` | 41 | 4 | 0 | 0 | unresolved | 0 | 0 | 12 |
| `camera/camera_scene_cross_tu.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `camera/camera_system.cpp` | 23 | 0 | 0 | 0 | unresolved | 0 | 0 | 16 |
| `citylock/citylock_active_barrier.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/citylock_barrier_builder.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/citylock_barriers.cpp` | 71 | 0 | 0 | 0 | unresolved | 0 | 0 | 27 |
| `citylock/route_arrow_array.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/route_arrows_tracking.cpp` | 55 | 1 | 0 | 0 | unresolved | 0 | 0 | 21 |
| `cockpit/cockpit_occupant.cpp` | 61 | 2 | 0 | 0 | unresolved | 0 | 0 | 18 |
| `cockpit/pedestrian_accessories.cpp` | 15 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `common/chunk_rng_str_leaves.cpp` | 15 | 3 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `common/chunk_str_math_leaves.cpp` | 34 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/core_flow_cutscene_leaves.cpp` | 43 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `common/core_math_1hop.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `common/core_math_band_leaves.cpp` | 36 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/core_math_leaves.cpp` | 20 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/core_utils_leaves.cpp` | 48 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/input_factory_leaves.cpp` | 17 | 5 | 0 | 0 | unresolved | 0 | 0 | 25 |
| `common/lua_cb_race_infra_leaves.cpp` | 34 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/mat4_identity_leaf.cpp` | 1 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/misc_high_fanin_leaves.cpp` | 27 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/non_icf_stubs_leaves.cpp` | 15 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `common/vcall_two_hop_leaves.cpp` | 14 | 0 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `common/zlib_core_leaves.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `core/calibration_core.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `core/core_input_scheduler_leaves.cpp` | 61 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `core/engine_service_trivial_dtors.cpp` | 13 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `core/file_layer_io.cpp` | 2 | 11 | 0 | 0 | unresolved | 0 | 0 | 18 |
| `core/gear_core.cpp` | 55 | 16 | 0 | 0 | unresolved | 0 | 0 | 35 |
| `core/vehicle_shadow_engine_slots.cpp` | 73 | 1 | 0 | 0 | unresolved | 0 | 0 | 22 |
| `cutscene/cutscene_director_audio.cpp` | 44 | 2 | 0 | 0 | unresolved | 0 | 0 | 31 |
| `cutscene/cutscene_track_core.cpp` | 47 | 11 | 0 | 0 | unresolved | 0 | 0 | 8 |
| `cutscene/cutscene_track_types.cpp` | 49 | 12 | 0 | 0 | unresolved | 0 | 0 | 42 |
| `fx/dynamic_light_pool.cpp` | 41 | 1 | 0 | 0 | unresolved | 0 | 0 | 18 |
| `fx/particle_explosions.cpp` | 176 | 4 | 0 | 0 | unresolved | 0 | 0 | 26 |
| `fx/shift_input_particle_leaves.cpp` | 10 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `lua/lua_host.cpp` | 45 | 2 | 0 | 0 | unresolved | 3 | 0 | 53 |
| `lua/lua_markers_props.cpp` | 35 | 13 | 0 | 0 | unresolved | 0 | 0 | 65 |
| `lua/lua_modules_felony_shop.cpp` | 29 | 19 | 0 | 0 | unresolved | 0 | 0 | 62 |
| `lua/lua_race_atlas_modules.cpp` | 48 | 11 | 0 | 0 | unresolved | 0 | 0 | 61 |
| `lua/lua_spawn_routes_modules.cpp` | 32 | 16 | 0 | 0 | unresolved | 0 | 0 | 57 |
| `lua/lua_spool_props_modules.cpp` | 31 | 16 | 0 | 0 | unresolved | 1 | 0 | 68 |
| `minimap/minimap_citylock_zap_small_leaves.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `minimap/minimap_marker_manager.cpp` | 100 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `minimap/minimap_mspace.cpp` | 75 | 6 | 0 | 0 | unresolved | 0 | 0 | 26 |
| `minimap/pip_civilian_traffic.cpp` | 48 | 3 | 0 | 0 | unresolved | 0 | 0 | 19 |
| `minimap/traffic_lane_movie.cpp` | 65 | 2 | 0 | 0 | unresolved | 0 | 0 | 20 |
| `minimap/traffic_lane_reset.cpp` | 56 | 3 | 0 | 0 | unresolved | 0 | 0 | 16 |
| `minimap/traffic_road_selector.cpp` | 49 | 4 | 0 | 0 | unresolved | 0 | 0 | 26 |
| `network/async_net_ui_replay_1hop.cpp` | 6 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `network/mood_loading_online_error.cpp` | 45 | 4 | 0 | 0 | unresolved | 0 | 0 | 27 |
| `network/network_event_sno.cpp` | 50 | 9 | 0 | 0 | unresolved | 0 | 0 | 23 |
| `network/network_small_leaves.cpp` | 66 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `network/online_session_base.cpp` | 60 | 3 | 0 | 0 | unresolved | 0 | 0 | 43 |
| `network/orbit_string_online_access.cpp` | 46 | 3 | 0 | 0 | unresolved | 0 | 0 | 38 |
| `network/party_bus_manager.cpp` | 35 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `network/sno_snv_managers.cpp` | 47 | 3 | 0 | 0 | unresolved | 0 | 0 | 28 |
| `network/snv_mgr_leaves.cpp` | 11 | 2 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `network/snv_vehicle.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `network/traffic_event_ids.cpp` | 3 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `profile/input_control_sets.cpp` | 39 | 0 | 0 | 0 | unresolved | 2 | 0 | 16 |
| `profile/profile_device_task.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `profile/profile_ext.cpp` | 65 | 3 | 0 | 0 | unresolved | 2 | 0 | 29 |
| `profile/profile_manager.cpp` | 48 | 0 | 0 | 0 | unresolved | 0 | 0 | 21 |
| `profile/profile_task_leaves.cpp` | 6 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_primitive_type.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_profiler.cpp` | 4 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_recycle_pool_ops.cpp` | 16 | 4 | 0 | 0 | unresolved | 0 | 0 | 30 |
| `render/d3d9_state_and_display_modes.cpp` | 17 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_texture_and_vertex_decl.cpp` | 5 | 2 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `render/graphics_manager_core.cpp` | 75 | 0 | 0 | 0 | unresolved | 0 | 0 | 33 |
| `render/graphics_resource_mgr.cpp` | 45 | 4 | 0 | 0 | unresolved | 0 | 0 | 51 |
| `render/render_d3d_leaves.cpp` | 20 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/render_small_leaves.cpp` | 70 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `render/renderer_math_params.cpp` | 63 | 1 | 0 | 0 | unresolved | 0 | 0 | 14 |
| `render/scene_render_view.cpp` | 41 | 3 | 0 | 0 | unresolved | 0 | 0 | 23 |
| `replay/film_director_ui.cpp` | 42 | 0 | 0 | 0 | unresolved | 0 | 0 | 36 |
| `replay/replay_core.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `replay/replay_director_leaves.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `replay/replay_game_state.cpp` | 63 | 1 | 0 | 0 | unresolved | 0 | 0 | 11 |
| `replay/replay_gameplay_leaves.cpp` | 40 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `replay/replay_spooler_snap.cpp` | 33 | 2 | 0 | 0 | unresolved | 0 | 0 | 8 |
| `replay/replay_stream.cpp` | 26 | 2 | 0 | 0 | unresolved | 0 | 0 | 10 |
| `replay/replay_system.cpp` | 19 | 2 | 0 | 0 | unresolved | 0 | 0 | 15 |
| `replay/replay_system_leaves.cpp` | 6 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `replay/replay_ui_player_leaves.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `replay/replay_vehicle.cpp` | 24 | 0 | 0 | 0 | unresolved | 0 | 0 | 8 |
| `replay/replay_vehicle_leaves.cpp` | 6 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `scoring/flow_states_scoring.cpp` | 100 | 13 | 0 | 0 | unresolved | 0 | 0 | 36 |
| `scoring/flow_states_tail.cpp` | 44 | 11 | 0 | 0 | unresolved | 0 | 0 | 34 |
| `scoring/player_gameplay.cpp` | 47 | 2 | 0 | 0 | unresolved | 0 | 0 | 34 |
| `scoring/scoring_profile_replay_small_leaves.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `ui/frontend_singleplayer_hud.cpp` | 53 | 3 | 0 | 0 | unresolved | 0 | 0 | 41 |
| `ui/garage_frontend.cpp` | 95 | 3 | 0 | 0 | unresolved | 0 | 0 | 31 |
| `ui/menu_controller_ops.cpp` | 48 | 4 | 0 | 0 | unresolved | 0 | 0 | 35 |
| `ui/mmdk_math.cpp` | 42 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/mmdk_menu_controller.cpp` | 58 | 6 | 0 | 0 | unresolved | 0 | 0 | 61 |
| `ui/mmdk_ui_helpers.cpp` | 50 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/multiplayer_online_hud.cpp` | 53 | 1 | 0 | 0 | unresolved | 0 | 0 | 18 |
| `ui/singleplayer_hud_online.cpp` | 45 | 3 | 0 | 0 | unresolved | 0 | 0 | 32 |
| `ui/ui_font_dialog.cpp` | 55 | 1 | 0 | 0 | unresolved | 0 | 0 | 21 |
| `ui/ui_hud_leaves.cpp` | 20 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/ui_hud_leaves_w8b.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/ui_screens_leaves.cpp` | 20 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/ui_text_and_atlas.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/dynamic_vehicle_actor_leaves_p2.cpp` | 25 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/felony_events_lists.cpp` | 55 | 5 | 0 | 0 | unresolved | 0 | 0 | 12 |
| `vehicle/felony_vehicle_core.cpp` | 5 | 2 | 0 | 0 | unresolved | 0 | 0 | 5 |
| `vehicle/game_vehicle_core.cpp` | 63 | 0 | 0 | 0 | unresolved | 0 | 0 | 10 |
| `vehicle/game_vehicle_ext.cpp` | 73 | 0 | 0 | 0 | unresolved | 0 | 0 | 30 |
| `vehicle/game_vehicle_kinematics.cpp` | 80 | 1 | 0 | 0 | unresolved | 0 | 0 | 44 |
| `vehicle/game_vehicle_leaves.cpp` | 11 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/game_vehicle_leaves_p2.cpp` | 41 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/lane_track_trajectory.cpp` | 44 | 0 | 0 | 0 | unresolved | 0 | 0 | 29 |
| `vehicle/lane_track_trajectory_entries.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/player_analysis_felony.cpp` | 49 | 6 | 0 | 0 | unresolved | 1 | 0 | 15 |
| `vehicle/traffic_spooler_leaves.cpp` | 25 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/vehicle_1hop.cpp` | 18 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_actors_leaves.cpp` | 27 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_containers_leaves.cpp` | 26 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_manager_batch3.cpp` | 17 | 4 | 0 | 0 | unresolved | 0 | 0 | 22 |
| `vehicle/vehicle_manager_leaves.cpp` | 21 | 2 | 0 | 0 | unresolved | 0 | 0 | 6 |
| `vehicle/vehicle_pool_route_leaves.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_sim_anchor_getters.cpp` | 3 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/vehicle_sim_arbiter.cpp` | 41 | 2 | 0 | 0 | unresolved | 0 | 0 | 21 |
| `vehicle/vehicle_small_leaves.cpp` | 118 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_spatial_grid_leaves.cpp` | 35 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_spec_vsct.cpp` | 52 | 1 | 0 | 0 | unresolved | 0 | 0 | 12 |
| `vehicle/vehicle_swap_leaves.cpp` | 20 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `world/assist_manager_ctor.cpp` | 0 | 1 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/atrd_record.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/chunk_providers_async.cpp` | 41 | 8 | 0 | 0 | unresolved | 0 | 0 | 19 |
| `world/chunk_providers_audio.cpp` | 36 | 7 | 0 | 0 | unresolved | 0 | 0 | 23 |
| `world/chunk_providers_prop_bill.cpp` | 37 | 8 | 0 | 0 | unresolved | 0 | 0 | 15 |
| `world/chunk_spool_pool.cpp` | 13 | 9 | 0 | 0 | unresolved | 0 | 0 | 34 |
| `world/hinf_prop_system.cpp` | 46 | 2 | 0 | 0 | unresolved | 0 | 0 | 15 |
| `world/orphanage_assist.cpp` | 44 | 3 | 0 | 0 | unresolved | 0 | 0 | 24 |
| `world/runtime_prop_fragments.cpp` | 45 | 5 | 0 | 0 | unresolved | 0 | 0 | 21 |
| `world/skydome_animated_prop.cpp` | 42 | 4 | 0 | 0 | unresolved | 0 | 0 | 30 |
| `world/speech_chunk_data.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/spool_package_capacity.cpp` | 15 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/world_cutscene_fx_1hop.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `world/world_small_leaves.cpp` | 57 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/world_streaming.cpp` | 90 | 5 | 0 | 0 | unresolved | 0 | 0 | 28 |
| `zap/ability_leaves.cpp` | 10 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/citylock_autopilot.cpp` | 39 | 0 | 0 | 0 | unresolved | 0 | 0 | 24 |
| `zap/ghost_car_leaves.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/player_vehicle_mgr_leaves.cpp` | 8 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/player_zap_controller.cpp` | 41 | 0 | 0 | 0 | unresolved | 0 | 0 | 5 |
| `zap/zap_attack_shield.cpp` | 22 | 1 | 0 | 0 | unresolved | 0 | 0 | 12 |
| `zap/zap_camera_ctrls.cpp` | 20 | 6 | 0 | 0 | unresolved | 0 | 0 | 16 |
| `zap/zap_controller_band_leaves.cpp` | 25 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_core.cpp` | 12 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `zap/zap_core_extended.cpp` | 35 | 2 | 0 | 0 | unresolved | 0 | 0 | 45 |
| `zap/zap_events_tasks.cpp` | 22 | 3 | 0 | 0 | unresolved | 0 | 0 | 17 |
| `zap/zap_facade_leaves.cpp` | 10 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_gameplay_1hop.cpp` | 10 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_input_controller.cpp` | 27 | 0 | 0 | 0 | unresolved | 0 | 0 | 11 |
| `zap/zap_lists_settings.cpp` | 17 | 2 | 0 | 0 | unresolved | 0 | 0 | 6 |
| `zap/zap_math_settings_leaves.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_selector_spawn.cpp` | 20 | 4 | 0 | 0 | unresolved | 0 | 0 | 13 |
| `zap/zap_state.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 16 |
| `zap/zap_transition_enter_l0.cpp` | 21 | 4 | 0 | 0 | unresolved | 0 | 0 | 38 |
| `zap/zap_transition_tasks_l5.cpp` | 0 | 4 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `zap/zap_visual_controller.cpp` | 15 | 0 | 0 | 0 | unresolved | 0 | 0 | 9 |

## Progress by commit

| Milestone | Date | Commit | Functions | Δ funcs | Bytes | Δ bytes |
|---|---|---|---:|---:|---:|---:|
| F1 | 2026-12-26 | `b967da96` | 26 | — | 858 | — |
| F2 · 1 | 2026-12-26 | `d9b764ad` | 157 | +131 | 6,552 | +5,694 |
| F2 · 2 | 2026-12-26 | `7205c23c` | 464 | +307 | 29,823 | +23,271 |
| F3 · 1 | 2026-12-26 | `dd681c13` | 730 | +266 | 51,496 | +21,673 |
| F3 · 2 | 2026-12-26 | `8c959f63` | 932 | +202 | 70,336 | +18,840 |
| F3 · 3 | 2026-12-26 | `d2e032f0` | 1,207 | +275 | 94,049 | +23,713 |
| F3 · 4 | 2026-12-26 | `110dcf4a` | 1,376 | +169 | 115,013 | +20,964 |
| F3 · 5 | 2026-12-26 | `57621fcf` | 1,512 | +136 | 127,153 | +12,140 |
| F3 · 6 | 2026-12-26 | `b374fe38` | 1,690 | +178 | 140,608 | +13,455 |
| F3 · 7 | 2026-12-26 | `e5856a80` | 1,873 | +183 | 153,941 | +13,333 |
| F3 · 8 | 2026-12-26 | `ca761e32` | 2,012 | +139 | 167,580 | +13,639 |
| F3 · 9 | 2026-12-26 | `adb69c56` | 2,241 | +229 | 187,425 | +19,845 |
| F3 · 10 | 2026-12-26 | `a43ffb43` | 2,380 | +139 | 198,513 | +11,088 |
| F3 · 11 | 2026-12-26 | `f676e811` | 2,517 | +137 | 209,721 | +11,208 |
| F3 · 12 | 2026-12-26 | `961f2919` | 2,656 | +139 | 222,966 | +13,245 |
| F3 · 13 | 2026-12-26 | `15f4b8bd` | 2,842 | +186 | 239,222 | +16,256 |
| F3 · 14 | 2026-12-26 | `3eca1e39` | 2,978 | +136 | 252,668 | +13,446 |
| F3 · 15 | 2026-12-26 | `ad832ea7` | 3,250 | +272 | 277,737 | +25,069 |
| F3 · 16 | 2026-12-26 | `e93239cb` | 3,442 | +192 | 297,012 | +19,275 |
| F3 · 17 | 2026-12-26 | `1b429702` | 3,485 | +43 | 299,951 | +2,939 |
| ce142071 | 2026-12-26 | `ce142071` | 3,491 | +6 | 300,640 | +689 |
| a4890289 | 2026-12-26 | `a4890289` | 3,503 | +12 | 302,555 | +1,915 |
| 219f1df1 | 2026-12-26 | `219f1df1` | 3,504 | +1 | 302,703 | +148 |
| a540d8a0 | 2026-12-26 | `a540d8a0` | 3,505 | +1 | 302,814 | +111 |
| 3a8a7e4c | 2026-12-27 | `3a8a7e4c` | 3,506 | +1 | 303,012 | +198 |
| bf89925a | 2026-12-27 | `bf89925a` | 3,507 | +1 | 303,165 | +153 |
| f699bd23 | 2026-12-30 | `f699bd23` | 3,586 | +79 | 310,264 | +7,099 |
| 1a265626 | 2026-12-30 | `1a265626` | 3,697 | +111 | 319,859 | +9,595 |
| b0a34774 | 2026-12-30 | `b0a34774` | 3,819 | +122 | 332,845 | +12,986 |
| e9e427e9 | 2026-12-30 | `e9e427e9` | 4,030 | +211 | 343,972 | +11,127 |
| 8c2df9fd | 2026-12-30 | `8c2df9fd` | 4,161 | +131 | 355,015 | +11,043 |
| c7e2ff65 | 2026-12-30 | `c7e2ff65` | 4,191 | +30 | 359,441 | +4,426 |
| 035e6f78 | 2026-12-30 | `035e6f78` | 4,206 | +15 | 361,624 | +2,183 |
| 0cd0d8cf | 2026-12-30 | `0cd0d8cf` | 4,229 | +23 | 363,512 | +1,888 |
| 26196cfa | 2026-12-30 | `26196cfa` | 4,251 | +22 | 366,789 | +3,277 |
| 2aca8c52 | 2026-12-30 | `2aca8c52` | 4,280 | +29 | 371,673 | +4,884 |
| 64d333a3 | 2026-12-30 | `64d333a3` | 4,377 | +97 | 378,246 | +6,573 |
| a4c29aa1 | 2026-12-30 | `a4c29aa1` | 4,450 | +73 | 386,862 | +8,616 |
| 8051a6ef | 2026-12-30 | `8051a6ef` | 4,480 | +30 | 391,438 | +4,576 |
| b1e0e63e | 2026-12-30 | `b1e0e63e` | 4,520 | +40 | 396,426 | +4,988 |
| cd0374ab | 2026-12-30 | `cd0374ab` | 4,540 | +20 | 398,627 | +2,201 |
| 363ad722 | 2026-12-30 | `363ad722` | 4,551 | +11 | 400,101 | +1,474 |
| bd5695e6 | 2026-12-30 | `bd5695e6` | 4,555 | +4 | 401,787 | +1,686 |
| ed36ee5b | 2026-12-30 | `ed36ee5b` | 4,562 | +7 | 402,058 | +271 |
| b7cb5f9c | 2026-12-30 | `b7cb5f9c` | 4,568 | +6 | 402,219 | +161 |
| 635fa7e3 | 2026-12-30 | `635fa7e3` | 4,572 | +4 | 402,599 | +380 |
| f7fcd404 | 2026-12-30 | `f7fcd404` | 4,578 | +6 | 402,782 | +183 |
| a8e25892 | 2026-12-30 | `a8e25892` | 4,579 | +1 | 402,870 | +88 |
| d069c604 | 2026-12-30 | `d069c604` | 4,582 | +3 | 403,019 | +149 |
| 40f18dc5 | 2026-12-30 | `40f18dc5` | 4,591 | +9 | 403,447 | +428 |
| a3a332cc | 2026-12-30 | `a3a332cc` | 4,596 | +5 | 403,731 | +284 |
| 14bca36f | 2026-12-30 | `14bca36f` | 4,602 | +6 | 404,151 | +420 |
| 067111a2 | 2026-12-30 | `067111a2` | 4,609 | +7 | 404,517 | +366 |
| 317db690 | 2026-12-30 | `317db690` | 4,608 | -1 | 404,492 | -25 |
| 396035bb | 2026-12-30 | `396035bb` | 4,611 | +3 | 404,628 | +136 |
| fed69a07 | 2026-12-30 | `fed69a07` | 4,624 | +13 | 404,859 | +231 |
| 84f37b07 | 2026-12-30 | `84f37b07` | 4,698 | +74 | 406,134 | +1,275 |
| f4a64876 | 2026-12-30 | `f4a64876` | 4,729 | +31 | 406,584 | +450 |
| 94ea6a7d | 2026-12-30 | `94ea6a7d` | 4,778 | +49 | 407,839 | +1,255 |
| 87ad789e | 2026-12-30 | `87ad789e` | 4,841 | +63 | 409,266 | +1,427 |
| d767344c | 2026-12-30 | `d767344c` | 4,882 | +41 | 409,656 | +390 |
| 903c9e03 | 2026-12-30 | `903c9e03` | 4,912 | +30 | 410,107 | +451 |
| 940f242c | 2026-12-30 | `940f242c` | 4,936 | +24 | 410,976 | +869 |
| 962d1059 | 2026-12-30 | `962d1059` | 4,951 | +15 | 411,269 | +293 |
| 084c19bd | 2026-12-30 | `084c19bd` | 4,960 | +9 | 411,461 | +192 |
| dcf62930 | 2026-12-30 | `dcf62930` | 5,000 | +40 | 412,672 | +1,211 |
| ffef416d | 2026-12-30 | `ffef416d` | 5,031 | +31 | 414,086 | +1,414 |
| 61a333aa | 2026-12-30 | `61a333aa` | 5,066 | +35 | 415,258 | +1,172 |
| 97f8ff22 | 2026-12-30 | `97f8ff22` | 5,096 | +30 | 416,772 | +1,514 |
| 484cb36c | 2026-12-30 | `484cb36c` | 5,133 | +37 | 417,342 | +570 |
| 5aecff0a | 2026-12-30 | `5aecff0a` | 5,166 | +33 | 417,832 | +490 |
| 5f6b7890 | 2026-12-30 | `5f6b7890` | 5,206 | +40 | 419,322 | +1,490 |
| 1605c0f9 | 2026-12-30 | `1605c0f9` | 5,236 | +30 | 420,745 | +1,423 |
| 2fda6df0 | 2026-12-30 | `2fda6df0` | 5,267 | +31 | 421,889 | +1,144 |
| 878d3aa7 | 2026-12-30 | `878d3aa7` | 5,298 | +31 | 423,498 | +1,609 |
| ec3a819e | 2026-12-30 | `ec3a819e` | 5,331 | +33 | 425,408 | +1,910 |
| 333dd9c4 | 2026-12-30 | `333dd9c4` | 5,362 | +31 | 427,297 | +1,889 |
| d5a1d70a | 2026-12-30 | `d5a1d70a` | 5,394 | +32 | 428,761 | +1,464 |
| 837a8a62 | 2026-12-30 | `837a8a62` | 5,425 | +31 | 431,765 | +3,004 |
| 7fae83d2 | 2026-12-30 | `7fae83d2` | 5,457 | +32 | 433,914 | +2,149 |
| 33baafe3 | 2026-12-30 | `33baafe3` | 5,502 | +45 | 438,440 | +4,526 |
| 4e3bd754 | 2026-12-30 | `4e3bd754` | 5,532 | +30 | 441,194 | +2,754 |
| ee22347f | 2026-12-31 | `ee22347f` | 5,623 | +91 | 476,705 | +35,511 |
| c90cd8b1 | 2026-12-31 | `c90cd8b1` | 5,655 | +32 | 481,105 | +4,400 |
| 701b61b5 | 2026-12-31 | `701b61b5` | 5,783 | +128 | 483,917 | +2,812 |
| dd69dc68 | 2026-12-31 | `dd69dc68` | 5,820 | +37 | 484,798 | +881 |
| fdc3356c | 2026-12-31 | `fdc3356c` | 5,857 | +37 | 485,630 | +832 |
| 2ae5ebcf | 2026-12-31 | `2ae5ebcf` | 5,891 | +34 | 487,970 | +2,340 |
| 3743c439 | 2026-12-31 | `3743c439` | 5,935 | +44 | 488,634 | +664 |
| 0f5fde4c | 2026-12-31 | `0f5fde4c` | 5,965 | +30 | 489,532 | +898 |
| 7f4fb684 | 2026-12-31 | `7f4fb684` | 5,996 | +31 | 490,022 | +490 |
| 6c9ba110 | 2026-12-31 | `6c9ba110` | 6,026 | +30 | 490,623 | +601 |
| ba15bc91 | 2026-12-31 | `ba15bc91` | 6,057 | +31 | 491,087 | +464 |
| c69c160a | 2026-12-31 | `c69c160a` | 6,087 | +30 | 491,380 | +293 |
| afeebfea | 2026-12-31 | `afeebfea` | 6,118 | +31 | 491,662 | +282 |
| 54e0a4be | 2026-12-31 | `54e0a4be` | 6,151 | +33 | 492,169 | +507 |
| 13380fb7 | 2026-12-31 | `13380fb7` | 6,200 | +49 | 493,074 | +905 |
| 9f13b19d | 2026-12-31 | `9f13b19d` | 6,232 | +32 | 493,459 | +385 |
| 9dbbd739 | 2026-12-31 | `9dbbd739` | 6,266 | +34 | 494,190 | +731 |
| d2a8e9a3 | 2026-12-31 | `d2a8e9a3` | 6,297 | +31 | 495,680 | +1,490 |
| 4ce71258 | 2026-12-31 | `4ce71258` | 6,329 | +32 | 496,302 | +622 |
| e0fe22da | 2026-12-31 | `e0fe22da` | 6,367 | +38 | 497,765 | +1,463 |
| 7ca2b59f | 2026-12-31 | `7ca2b59f` | 6,426 | +59 | 500,041 | +2,276 |
| 2f5d97cf | 2026-12-31 | `2f5d97cf` | 6,494 | +68 | 502,781 | +2,740 |
| 643784dd | 2026-12-31 | `643784dd` | 6,559 | +65 | 505,284 | +2,503 |
| ead4c80a | 2026-12-31 | `ead4c80a` | 6,572 | +13 | 506,024 | +740 |
| 90fc0678 | 2026-12-31 | `90fc0678` | 6,637 | +65 | 510,631 | +4,607 |

## Knowledge base

19,893 functions · 9,845 fields · 2,236 globals · 1,680 vtables · 2,597 lua records
