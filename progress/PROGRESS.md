# Driver: San Francisco · PC 1.04 matching progress

Regenerate with `python tools/generate_dashboard.py`. Run `python tools/generate_dashboard.py --validate` to check without writing.
Open [the interactive dashboard](dashboard.html) offline or read [the JSON report](dashboard.json).

- **Indexed code coverage** · 425,608 / 4,117,174 B (10.3374%) across 5,378 indexed functions
- **Matched-span coverage** · 431,765 / 4,117,174 B (10.4869%) with relocations masked
- **Fuzzy coverage** · 10.4869% by weighted span

**5,425 / 18,242 functions** (29.7391%) · 5,425 tracked · 176 landed source files · 20 subsystems · 28 / 28 active bands

0 fuzzy-only functions (0 B). Weighted fuzzy coverage totals 431,765.0 B.

## Span reconciliation

The denominator sums Reflections engine code in the TU atlas within the PE `.text` section. The landing gate compares original spans with relocation fields masked. Remaining counts subtract landed spans and functions from atlas totals.

The AOT index agrees with the atlas in every native band. 293 `SIZE` annotations account for +6,157 B net.

| Component | Bytes |
|---|---:|
| Indexed code | 425,608 |
| Switch-table data (65 tables) | +3,523 |
| Switch-table alignment | +106 |
| Internal alignment gaps | +811 |
| Additional code beyond indexed sizes | +932 |
| Tail exclusions | −401 |
| Unindexed functions (47) | +1,186 |
| **Matched spans** | **431,765** |

Unindexed entries · `0x00484020` `0x0050D080` `0x0059C350` `0x00731630` `0x007316F0` `0x0075A340` `0x0075A360` `0x0075A380` `0x0075A3C0` `0x0075A3E0` `0x0075A400` `0x0075A420` `0x0075A440` `0x0075A460` `0x0075A480` `0x0075A570` `0x0075A590` `0x0075A5B0` `0x0075A690` `0x0075A6B0` `0x0075A6D0` `0x0075A6F0` `0x0075A710` `0x0075A730` `0x0075A770` `0x0075A830` `0x0075A850` `0x0075A870` `0x0075A890` `0x007BAAC0` `0x007C2C80` `0x007C3A70` `0x007EDFF0` `0x007EE000` `0x007EFEC0` `0x00831990` `0x008319B0` `0x00831A30` `0x0084BE70` `0x0084BE80` `0x0086C500` `0x0086C540` `0x0086C600` `0x0086C670` `0x0088CFB0` `0x008F7040` `0x008F7060`
`decomp/src/audio/audio_subsystems.cpp` · `decomp/src/audio/commentary_manager_core.cpp` · `decomp/src/fx/dynamic_light_pool.cpp` · `decomp/src/minimap/minimap_mspace.cpp` · `decomp/src/network/party_bus_manager.cpp` · `decomp/src/vehicle/felony_events_lists.cpp` · `decomp/src/vehicle/vehicle_sim_arbiter.cpp` · `decomp/src/vehicle/vehicle_spec_vsct.cpp` · `decomp/src/world/orphanage_assist.cpp` · `decomp/src/zap/zap_selector_spawn.cpp` · `decomp/src/zap/zap_state.cpp`

## Relocation verification

measured · `837a8a62` · verifier v4

A failed field takes precedence over an unproven one. Verified functions have neither. The verifier follows each named vtable at its PE address. The dashboard also counts failures from other table names at that address. Shared vtable slots count once. The code-only columns exclude table slots. Review flags can overlap any outcome.

| Outcome | Dashboard functions | Dashboard bytes | Verifier functions | Verifier bytes | Code-only functions | Code-only bytes |
|---|---:|---:|---:|---:|---:|---:|
| verified | 4,800 | 372,783 | 4,800 | 372,783 | 4,892 | 380,740 |
| unproven | 248 | 29,534 | 266 | 31,435 | 325 | 34,402 |
| failed | 377 | 29,448 | 359 | 27,547 | 208 | 16,623 |
| unknown | 0 | 0 | 0 | 0 | 0 | 0 |

**Relocation-verified coverage** · 26.3129% of native functions and 9.0543% by matched span. 2,246 verified functions have no relocation fields. 62 symbols have contradictory bindings (10 in code). 0 failed literal or constant checks.

15,042 observations cover 14,998 COFF fields at 14,820 distinct PE addresses. Several providers can share an address, and one COFF field can appear at several addresses.

| Observations | Verified | Unproven | Failed |
|---|---:|---:|---:|
| Annotated code | 12,749 | 614 | 220 |
| Additional slots | 797 | 398 | 264 |
| Total | 13,546 | 1,012 | 484 |

## CI and link readiness

measured · `837a8a62`

**176 / 176 TUs compiled (100.00%)** · 509 / 509 standalone headers · 9 `/W3` warnings (0 in headers).

**Link probe failed** · 0 LNK2005 symbols (0 strong duplicates, 0 COMDAT mismatches). The probe omits libraries and an entry point. The linker reported 1,882 unresolved externals. COFF identified 1,882 distinct names across 2,636 file/name pairs.

| Unresolved COFF names | Count |
|---|---:|
| Landed VA mismatch | 24 |
| Unmatched native | 1,516 |
| Expected CRT / Win32 / middleware | 286 |
| Synthetic | 56 |


## Regressions

0 regressions in comparable metrics.

## Native bands

| Band | Area | Functions | Left | Func % | Span B | Left | Span % | Mean B |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| TU-01 | Core Bootstrap & Engine Singleton | 121 / 412 | 291 | 29.37% | 7,982 / 48,818 | 40,836 | 16.35% | 66.0 |
| TU-02 | Native AI, Pathfinder & Behaviour Trees | 193 / 1,154 | 961 | 16.72% | 16,678 / 405,797 | 389,119 | 4.11% | 86.4 |
| TU-03 | Resource & Spool Chunk Providers | 209 / 576 | 367 | 36.28% | 16,271 / 97,951 | 81,680 | 16.61% | 77.8 |
| TU-04 | GameNetwork Bridge (Kiev Game Layer) | 238 / 1,997 | 1,759 | 11.92% | 16,431 / 313,797 | 297,366 | 5.24% | 69.0 |
| TU-05 | ProfileManager & Save Serialization | 170 / 304 | 134 | 55.92% | 17,854 / 64,342 | 46,488 | 27.75% | 105.0 |
| TU-06 | ParticleSystem, Explosions & Terrain Markers | 55 / 246 | 191 | 22.36% | 5,020 / 103,140 | 98,120 | 4.87% | 91.3 |
| TU-07 | Simulation 120 Hz Core, Audio Bridge & Characters | 145 / 758 | 613 | 19.13% | 10,819 / 137,147 | 126,328 | 7.89% | 74.6 |
| TU-08 | Cockpit, Occupant Pose & In-Car Animation | 63 / 334 | 271 | 18.86% | 6,482 / 112,078 | 105,596 | 5.78% | 102.9 |
| TU-09 | World Streaming, PropSystem, FrameUpdate & Spooler | 238 / 732 | 494 | 32.51% | 18,037 / 143,417 | 125,380 | 12.58% | 75.8 |
| TU-10 | Camera System, Transitions & Shift Render Config | 132 / 702 | 570 | 18.80% | 8,379 / 183,184 | 174,805 | 4.57% | 63.5 |
| TU-11 | Lua Script Host & Engine Bridge | 47 / 50 | 3 | 94.00% | 4,398 / 17,283 | 12,885 | 25.45% | 93.6 |
| TU-13 | Lua Reflection Registrar & API Wrappers | 207 / 1,263 | 1,056 | 16.39% | 23,650 / 207,242 | 183,592 | 11.41% | 114.2 |
| TU-14 | ActiveVehicles, World LOD & Shift Renderer | 77 / 612 | 535 | 12.58% | 7,056 / 196,158 | 189,102 | 3.60% | 91.6 |
| TU-15 | Frontend UI, HUD, Garage/Shop & MmDk Bridge | 461 / 1,342 | 881 | 34.35% | 32,503 / 276,682 | 244,179 | 11.75% | 70.5 |
| TU-16 | OneShotSound, Speech & CommentaryManager | 215 / 315 | 100 | 68.25% | 19,284 / 50,185 | 30,901 | 38.43% | 89.7 |
| TU-17 | Native Replay Engine (Stream v0x25) | 242 / 533 | 291 | 45.40% | 20,336 / 108,045 | 87,709 | 18.82% | 84.0 |
| TU-18 | MinimapManager, PIP & Civilian Traffic | 221 / 350 | 129 | 63.14% | 18,216 / 131,455 | 113,239 | 13.86% | 82.4 |
| TU-19 | ScoringSystem, PlayerGamePlay & Pause/SimTime | 199 / 419 | 220 | 47.49% | 12,015 / 81,422 | 69,407 | 14.76% | 60.4 |
| TU-20 | SNO/SNV Replication, PlayerVehicleMgr & Abilities | 171 / 317 | 146 | 53.94% | 11,843 / 43,754 | 31,911 | 27.07% | 69.3 |
| TU-21 | Shift / Zap Core Subsystem | 276 / 383 | 107 | 72.06% | 23,195 / 99,640 | 76,445 | 23.28% | 84.0 |
| TU-22 | CityLock, RouteArrows, OnlineRace & RadiusCallbacks | 160 / 505 | 345 | 31.68% | 10,981 / 106,266 | 95,285 | 10.33% | 68.6 |
| TU-23 | Felony / Chase / Getaway & World Markers | 244 / 684 | 440 | 35.67% | 21,132 / 162,441 | 141,309 | 13.01% | 86.6 |
| TU-24 | CutsceneDirector, PartyBus UI & EvidenceBoard | 215 / 704 | 489 | 30.54% | 16,202 / 124,444 | 108,242 | 13.02% | 75.4 |
| TU-25 | Audio/Bink/Input Managers & MainLoop FrameScheduler | 172 / 544 | 372 | 31.62% | 10,925 / 76,215 | 65,290 | 14.33% | 63.5 |
| TU-26 | ClassFactory, InputActionMap & Vehicle Physics Core | 235 / 950 | 715 | 24.74% | 19,457 / 338,298 | 318,841 | 5.75% | 82.8 |
| TU-27 | VehicleManager, GameVehicle Core & VehicleSwapMgr | 305 / 770 | 465 | 39.61% | 19,916 / 169,355 | 149,439 | 11.76% | 65.3 |
| TU-28 | Archive/Chunk Streamer, Demo, Atlas & Utilities | 168 / 531 | 363 | 31.64% | 14,071 / 174,574 | 160,503 | 8.06% | 83.8 |
| TU-35 | Low-Level D3D9 Renderer & Graphics Resource Pools | 246 / 755 | 509 | 32.58% | 22,632 / 144,044 | 121,412 | 15.71% | 92.0 |

## Estimated remaining difficulty by native subsystem

Heuristic points = (remaining functions + remaining bytes / 256) × (1 + mean remaining bytes / 512) + 2 per unmatched indexed function ≥ 512 B. Without an index the large-function term is unknown and omitted. Control flow, EH and SIMD complexity are unknown. Atlas bands define the subsystem denominators. Source folders have no measured remaining totals.

| Band | Subsystem | Functions left | Bytes left | Mean left (B) | ≥ 512 B | Heuristic points |
|---|---|---:|---:|---:|---:|---:|
| TU-01 | Core Bootstrap & Engine Singleton | 291 | 40,836 | 140.33 | 6 | 585.99 |
| TU-02 | Native AI, Pathfinder & Behaviour Trees | 961 | 389,119 | 404.91 | 187 | 4,817.07 |
| TU-03 | Resource & Spool Chunk Providers | 367 | 81,680 | 222.56 | 31 | 1,046.29 |
| TU-04 | GameNetwork Bridge (Kiev Game Layer) | 1,759 | 297,366 | 169.05 | 82 | 4,048.92 |
| TU-05 | ProfileManager & Save Serialization | 134 | 46,488 | 346.93 | 21 | 571.44 |
| TU-06 | ParticleSystem, Explosions & Terrain Markers | 191 | 98,120 | 513.72 | 52 | 1,254.49 |
| TU-07 | Simulation 120 Hz Core, Audio Bridge & Characters | 613 | 126,328 | 206.08 | 38 | 1,627.83 |
| TU-08 | Cockpit, Occupant Pose & In-Car Animation | 271 | 105,596 | 389.65 | 54 | 1,311.64 |
| TU-09 | World Streaming, PropSystem, FrameUpdate & Spooler | 494 | 125,380 | 253.81 | 59 | 1,589.43 |
| TU-10 | Camera System, Transitions & Shift Render Config | 570 | 174,805 | 306.68 | 95 | 2,193.25 |
| TU-11 | Lua Script Host & Engine Bridge | 3 | 12,885 | 4295.00 | 3 | 506.72 |
| TU-13 | Lua Reflection Registrar & API Wrappers | 1,056 | 183,592 | 173.86 | 43 | 2,461.25 |
| TU-14 | ActiveVehicles, World LOD & Shift Renderer | 535 | 189,102 | 353.46 | 78 | 2,308.97 |
| TU-15 | Frontend UI, HUD, Garage/Shop & MmDk Bridge | 881 | 244,179 | 277.16 | 120 | 3,068.07 |
| TU-16 | OneShotSound, Speech & CommentaryManager | 100 | 30,901 | 309.01 | 17 | 387.91 |
| TU-17 | Native Replay Engine (Stream v0x25) | 291 | 87,709 | 301.41 | 43 | 1,092.61 |
| TU-18 | MinimapManager, PIP & Civilian Traffic | 129 | 113,239 | 877.82 | 66 | 1,682.90 |
| TU-19 | ScoringSystem, PlayerGamePlay & Pause/SimTime | 220 | 69,407 | 315.49 | 29 | 851.74 |
| TU-20 | SNO/SNV Replication, PlayerVehicleMgr & Abilities | 146 | 31,911 | 218.57 | 16 | 418.19 |
| TU-21 | Shift / Zap Core Subsystem | 107 | 76,445 | 714.44 | 54 | 1,079.60 |
| TU-22 | CityLock, RouteArrows, OnlineRace & RadiusCallbacks | 345 | 95,285 | 276.19 | 52 | 1,208.09 |
| TU-23 | Felony / Chase / Getaway & World Markers | 440 | 141,309 | 321.16 | 66 | 1,746.22 |
| TU-24 | CutsceneDirector, PartyBus UI & EvidenceBoard | 489 | 108,242 | 221.35 | 50 | 1,406.03 |
| TU-25 | Audio/Bink/Input Managers & MainLoop FrameScheduler | 372 | 65,290 | 175.51 | 31 | 903.98 |
| TU-26 | ClassFactory, InputActionMap & Vehicle Physics Core | 715 | 318,841 | 445.93 | 148 | 3,963.97 |
| TU-27 | VehicleManager, GameVehicle Core & VehicleSwapMgr | 465 | 149,439 | 321.37 | 65 | 1,837.03 |
| TU-28 | Archive/Chunk Streamer, Demo, Atlas & Utilities | 363 | 160,503 | 442.16 | 85 | 2,014.89 |
| TU-35 | Low-Level D3D9 Renderer & Graphics Resource Pools | 509 | 121,412 | 238.53 | 60 | 1,561.35 |

## Largest matches and next clusters

Candidate windows span 4 KiB and exclude tracked VAs. Indexed windows rank by the number of functions up to 256 B, then total bytes. With symbols alone they rank by entry count. These are leads for review.

| Band | Largest landed functions | Candidates by address window |
|---|---|---|
| TU-01 | `Quat_Multiply` (411 B)<br>`Mat4_TransformVec4` (346 B)<br>`Mat4_SetIdentity` (217 B) | `0x00406250–0x00406F90` · 39 funcs · `GearFormat_UInt32ToCStr`<br>`0x00407060–0x00407EE0` · 37 funcs · `Gear_StrChr` |
| TU-02 | `Mat4_FromQuatAndTranslation` (1345 B)<br>`Mat4_TransposeUpper3x3` (280 B)<br>`AIRoadCorridorBoundaryTemp_ZeroInit` (268 B) | `0x00468080–0x00468FE0` · 39 funcs · `AIBTSequence_GetName`<br>`0x00469000–0x00469F80` · 28 funcs · `ActiveLifeBehaviour_OnComplete` |
| TU-03 | `PropLuaWatchManager_RemoveWatchByCallbackAndHandle` (244 B)<br>`PropLuaWatchManager_RemoveWatchByCallbackAndContext` (234 B)<br>`SpeechChunkProvider_LoadBank` (216 B) | `0x00493120–0x00493FF0` · 42 funcs · `NetVehicleHistoryMap_EqualRange`<br>`0x004951E0–0x00495FE0` · 25 funcs · `SpolProvider_Create` |
| TU-04 | `OnlineError_GetBodyStringId` (300 B)<br>`OnlineSessionBaseManager_FinishCancelMatchmaking` (248 B)<br>`OnlineAccessDialog_OpenConnectingAscii` (244 B) | `0x004AE000–0x004AEDF0` · 50 funcs · `HermesVectorU32_PushBackThunk`<br>`0x004EC080–0x004ECE90` · 45 funcs · `OnlinePlayerManagerBase_Construct` |
| TU-05 | `InputControlSet_RemapKeyGlyph_French` (322 B)<br>`InputControlSet_LocalizeKeyEntry` (308 B)<br>`Std_AdjustHeap_DynamicLightEntry` (260 B) | `0x0050A020–0x0050AFC0` · 18 funcs · `ProfileStatistics_GetGameCompletionPercent`<br>`0x00508100–0x00508F50` · 17 funcs · `Profile_TestMissionFlag` |
| TU-06 | `Mat4_SetTransposedScalars` (304 B)<br>`VehicleExplosionManager_UpdateLights` (220 B)<br>`BlastCloudSlot_ApplyDirtyDesc` (215 B) | `0x00530000–0x00530F50` · 18 funcs · `SkidmarkPriorityPair_QuickSelect`<br>`0x0051E230–0x0051EF90` · 15 funcs · `thunk_BlastCloudManager_Tick120Hz` |
| TU-07 | `CharacterOccupant_RandomizeFemaleVariationMask` (317 B)<br>`SoundAmbienceOverrideService_LoadZoneTable` (216 B)<br>`VehicleShadowManager_SubmitRenderables` (205 B) | `0x0053D190–0x0053DFF0` · 30 funcs · `Sound_EnterAudioState`<br>`0x00543050–0x00543E30` · 28 funcs · `Music_Skip` |
| TU-08 | `DroppedAccessory_BuildRenderBounds` (335 B)<br>`Pedestrian_UpdateBounds` (305 B)<br>`VehicleOccupant_AddImpactForce` (211 B) | `0x00571010–0x00571FB0` · 36 funcs · `VehicleOccupantUpdateChannel_PrepareActiveSlice`<br>`0x00570380–0x00570F60` · 19 funcs · `CharSchedPool5C_Alloc` |
| TU-09 | `BallisticPropFragment_Init` (326 B)<br>`ShiftSectorVisibility_DecodeRleNibbleCount` (255 B)<br>`PropFragmentManager_Construct` (226 B) | `0x0059A0E0–0x0059AFA0` · 26 funcs · `ShiftGridTaskQueue_Remove`<br>`0x00599070–0x00599FC0` · 26 funcs · `AsyncSpoolJobManager_CancelAndRecycleJob` |
| TU-10 | `Vec4HistoryBuffer5_ComputeMeanDelta` (423 B)<br>`DriverEyeCamera_ClampEyeOffset` (272 B)<br>`CameraController_RegisterOrReplaceCamera` (210 B) | `0x005C6030–0x005C6F50` · 33 funcs · `ICamFlyToState_Reset`<br>`0x005DF030–0x005DFFF0` · 28 funcs · `PostProcessOverrideMap_AllocNode` |
| TU-11 | `Lua_GetMatrixFieldFromStackKey` (217 B)<br>`Lua_GetMatrixFieldTransposedFromStackKey` (217 B)<br>`Lua_SetMatrixAtIndex` (204 B) | `0x005E47A0–0x005E4C70` · 2 funcs · `CallLuaFunction`<br>`0x005E69C0–0x005E69C0` · 1 funcs · `Lua_UnregisterAllLibraries` |
| TU-13 | `LuaProp_Marker_SetAnimationType` (268 B)<br>`LuaWrap_Marker_AttachVehicle` (256 B)<br>`LuaProp_Marker_SetGameVehicle` (256 B) | `0x00620040–0x00620FB0` · 34 funcs · `LuaWrap_particleSystem_Get_particleSizeVariance`<br>`0x00621030–0x00621FA0` · 34 funcs · `LuaWrap_particleSystem_Get_restLength` |
| TU-14 | `ShadowPolyhedron_Copy6Planes` (221 B)<br>`Lua_Garages_SetRewards` (214 B)<br>`PlaneSet8_Copy` (202 B) | `0x0068D0B0–0x0068DFC0` · 26 funcs · `ActiveVehicles_OnRemoteVehiclesReceived`<br>`0x006B6000–0x006B6F80` · 23 funcs · `SectorCallbackPalette_Reset` |
| TU-15 | `MultiplayerHUD_ResetState` (413 B)<br>`SplitScreenHUD_Reset` (349 B)<br>`MmDkQuadBatch2D_AppendQuad` (296 B) | `0x0071A150–0x0071AAE0` · 23 funcs · `InputActionMap_IsActionJustPressed`<br>`0x006FA070–0x006FAFC0` · 23 funcs · `OnlineTutorialsScreen_SetHeaderIcon` |
| TU-16 | `CommentaryManager_Ctor` (889 B)<br>`UiQuad_Transform2DVertices` (557 B)<br>`UiTextureAtlasHashMap_FindOrInsert` (274 B) | `0x00736080–0x00736F40` · 28 funcs · `CharacterOccupantModelMgr_RecordRecentVoiceId`<br>`0x00737080–0x00737FA0` · 10 funcs · `Comdat_GetFloatAtOffset04` |
| TU-17 | `ReplayDirectorTrack_SerializeCustomShots` (374 B)<br>`ReplayDirectorTrack_GetShotResizeBounds` (315 B)<br>`ReplayUI_ShowWideDialog3` (308 B) | `0x00753130–0x00753FC0` · 19 funcs · `ReplayPropEventClient_RecordAttachRuntimeProp`<br>`0x00751020–0x00751FF0` · 19 funcs · `ReplayMultiplayerClient_RecordPlayerVehicleChange` |
| TU-18 | `TrafficVehiclePool_InitDirtDamageTable` (816 B)<br>`GridCellPair_MedianOf3ByDistSq` (303 B)<br>`RoadDirPair_IntroSort` (257 B) | `0x0077B2E0–0x0077BF40` · 20 funcs · `TrafficVehiclePool_ClearAll`<br>`0x0077A160–0x0077ADA0` · 13 funcs · `CivilianTrafficManager_IsLaneTrackStopped` |
| TU-19 | `StuntManeuverScoring_Construct` (219 B)<br>`EvidenceBoardFlowState_BeginLoadBoard` (216 B)<br>`PlayerGamePlay_OnPlayerLeft` (212 B) | `0x0078B1C0–0x0078BFC0` · 26 funcs · `OvertakingVehicleList_PushBack`<br>`0x007870E0–0x00787DC0` · 16 funcs · `OnlinePlayerManagerBase_ScalarDeletingDestructor_007870E0` |
| TU-20 | `ZapAutoPilot_Reset` (356 B)<br>`ZapAutoPilot_UpdateFollowedVehicleLookAhead` (322 B)<br>`AbilityPhysicsSnapshot_Reset` (315 B) | `0x007A5690–0x007A5FF0` · 21 funcs · `SNVMgr_NotifyCollisionEvent`<br>`0x007AD2E0–0x007AD860` · 18 funcs · `ZapEventDispatcher_Construct` |
| TU-21 | `ZapSpawn_ComputeClosestApproachDistSq` (525 B)<br>`LineSegmentQuery_Init` (380 B)<br>`PlayerZapTransition_Dispatch` (320 B) | `0x007C12E0–0x007C1F40` · 5 funcs · `PlayerZapTransition_CreateSimpleEnterLevel0Task`<br>`0x007B0090–0x007B09C0` · 4 funcs · `ZapAutoPilot_ResolveDirectionToTargetVehicle` |
| TU-22 | `GameplayTracking_InitEventNameMap` (839 B)<br>`GameplayTrackingZapStats_ResetMissionCounters` (216 B)<br>`CityLockManager_ShutdownActiveBarriers` (199 B) | `0x007E43D0–0x007E4FD0` · 18 funcs · `VehicleTransformTrail_CopyFrom`<br>`0x007E12E0–0x007E1F80` · 22 funcs · `RaceRoute_GetSpeedLimitAtDistance` |
| TU-23 | `MinimapMarker_CopyConstruct` (593 B)<br>`WorldMarker_ConstructAtPos` (578 B)<br>`TargetMarker_ConstructAtPos` (558 B) | `0x007F6070–0x007F6C40` · 20 funcs · `DrivingInAnAlleyTracker_GetScore`<br>`0x00806090–0x00806F10` · 20 funcs · `FelonyGetawayManager_UpdateAreaAndHud` |
| TU-24 | `IconEntry_MedianOfThree` (276 B)<br>`CutsceneMovieTrack_OpenMovie` (244 B)<br>`CutsceneDirector_RegisterLoadedScene` (243 B) | `0x00831170–0x00831F30` · 32 funcs · `CutsceneCoronaTrack_ScalarDeletingDtor`<br>`0x00839080–0x00839FC0` · 27 funcs · `ConstReturn16_SaveTaskSuccessOrQuazalSlot2` |
| TU-25 | `LzDict12_DecompressChunk` (481 B)<br>`ByteSwap_StructByFormat` (373 B)<br>`BinkPlayer_GetRenderFrameInfo` (251 B) | `0x0084E010–0x0084EFF0` · 38 funcs · `WwiseFileLayer_InitHook_Noop`<br>`0x0085A190–0x0085AF90` · 35 funcs · `FilePaths_SetRootDir` |
| TU-26 | `VehicleCollisionConfigMgr_SetPrimaryRoleMultipliers` (566 B)<br>`VehicleDeformablePart_GetHingeAngleLimits` (525 B)<br>`VehicleDeformablePart_GetHingePhysicsParams` (498 B) | `0x0086B120–0x0086BFA0` · 28 funcs · `VehicleDynamicsSnapshot_GetSteerInput`<br>`0x008620A0–0x00862F90` · 27 funcs · `InputAxisBinding_InitSteering` |
| TU-27 | `DynamicVehicleTrajectoryInput_Reset` (442 B)<br>`GameVehicle_BuildRenderBoundingBoxMatrix` (424 B)<br>`TowedRenderBounds_BuildBoundingCube` (412 B) | `0x008CE040–0x008CEF70` · 30 funcs · `GameVehicle_EndClosePanelsForSimDemotion`<br>`0x008DB010–0x008DBF60` · 27 funcs · `DynamicVehicleActor_UpgradeOccupants` |
| TU-28 | `VehicleTrajectoryBuffer_ComputeLinearAccelAtIndex` (656 B)<br>`ZLib_TreesGenBitlen` (531 B)<br>`ZLib_LongestMatch` (344 B) | `0x00909030–0x00909F40` · 23 funcs · `RoadSegment_GetLateralOffsetAtDistance_00909160`<br>`0x00907010–0x00907DE0` · 23 funcs · `RoadSegment_GetLanesBegin` |
| TU-35 | `Quat_PackSmallestThree32` (460 B)<br>`DDS_CalcTotalFileSize` (440 B)<br>`FastMath_Exp` (352 B) | `0x00BB8070–0x00BB8F90` · 27 funcs · `GpuQueryTracker_Construct`<br>`0x00BAF020–0x00BAFEB0` · 27 funcs · `FrameArena_SetOverride` |

## Subsystems and translation units

Counts show `SIZE` annotations and C++ token occurrences in source files. Log references point to lines in [REMATCH.md](../docs/REMATCH.md).

| Subsystem / source | Functions | Bytes | SIZE | volatile | _ReadWriteBarrier | noinline | Log |
|---|---:|---:|---:|---:|---:|---:|---|
| **ai** | 196 | 15,642 | 3 | 7 | 8 | 0 |  |
| `ai_path_manager_stuck.cpp` | 45 | 4,214 | 2 | 3 | 0 | 0 | [91](../docs/REMATCH.md#L91), [110](../docs/REMATCH.md#L110), [191](../docs/REMATCH.md#L191), [222](../docs/REMATCH.md#L222), [265](../docs/REMATCH.md#L265), [275](../docs/REMATCH.md#L275), [640](../docs/REMATCH.md#L640) |
| `ai_small_leaves.cpp` | 68 | 5,282 | 1 | 0 | 3 | 0 | [379](../docs/REMATCH.md#L379), [381](../docs/REMATCH.md#L381), [405](../docs/REMATCH.md#L405), [446](../docs/REMATCH.md#L446), [453](../docs/REMATCH.md#L453), [551](../docs/REMATCH.md#L551), [576](../docs/REMATCH.md#L576), [582](../docs/REMATCH.md#L582), [594](../docs/REMATCH.md#L594), [634](../docs/REMATCH.md#L634) |
| `ai_vehicle_pathfinder.cpp` | 79 | 5,591 | 0 | 4 | 5 | 0 | [71](../docs/REMATCH.md#L71), [127](../docs/REMATCH.md#L127), [188](../docs/REMATCH.md#L188), [204](../docs/REMATCH.md#L204), [229](../docs/REMATCH.md#L229), [253](../docs/REMATCH.md#L253), [275](../docs/REMATCH.md#L275), [276](../docs/REMATCH.md#L276), [292](../docs/REMATCH.md#L292), [324](../docs/REMATCH.md#L324), [552](../docs/REMATCH.md#L552), [565](../docs/REMATCH.md#L565), [577](../docs/REMATCH.md#L577), [583](../docs/REMATCH.md#L583), [604](../docs/REMATCH.md#L604), [611](../docs/REMATCH.md#L611), [635](../docs/REMATCH.md#L635), [641](../docs/REMATCH.md#L641) |
| `ai_vehicle_traffic_leaves.cpp` | 4 | 555 | 0 | 0 | 0 | 0 | [347](../docs/REMATCH.md#L347) |
| **audio** | 337 | 25,841 | 19 | 3 | 4 | 3 |  |
| `audio_manager.cpp` | 49 | 3,366 | 1 | 0 | 0 | 0 | [35](../docs/REMATCH.md#L35), [124](../docs/REMATCH.md#L124), [198](../docs/REMATCH.md#L198), [245](../docs/REMATCH.md#L245) |
| `audio_small_leaves.cpp` | 39 | 1,248 | 0 | 0 | 0 | 0 | [499](../docs/REMATCH.md#L499), [519](../docs/REMATCH.md#L519), [530](../docs/REMATCH.md#L530), [578](../docs/REMATCH.md#L578), [584](../docs/REMATCH.md#L584), [595](../docs/REMATCH.md#L595), [605](../docs/REMATCH.md#L605), [625](../docs/REMATCH.md#L625) |
| `audio_subsystems.cpp` | 53 | 3,811 | 4 | 2 | 0 | 1 | [45](../docs/REMATCH.md#L45), [180](../docs/REMATCH.md#L180), [199](../docs/REMATCH.md#L199), [299](../docs/REMATCH.md#L299), [493](../docs/REMATCH.md#L493), [626](../docs/REMATCH.md#L626) |
| `commentary_event_accessors.cpp` | 5 | 103 | 0 | 0 | 0 | 0 | [157](../docs/REMATCH.md#L157), [202](../docs/REMATCH.md#L202) |
| `commentary_liab_leaves.cpp` | 7 | 656 | 0 | 0 | 0 | 0 | [337](../docs/REMATCH.md#L337), [566](../docs/REMATCH.md#L566) |
| `commentary_manager_core.cpp` | 44 | 3,603 | 5 | 1 | 0 | 2 | [93](../docs/REMATCH.md#L93), [218](../docs/REMATCH.md#L218), [261](../docs/REMATCH.md#L261), [273](../docs/REMATCH.md#L273), [295](../docs/REMATCH.md#L295), [300](../docs/REMATCH.md#L300), [454](../docs/REMATCH.md#L454) |
| `dialogs_leaderboard_oneshot.cpp` | 45 | 4,369 | 5 | 0 | 2 | 0 | [74](../docs/REMATCH.md#L74), [129](../docs/REMATCH.md#L129), [232](../docs/REMATCH.md#L232), [253](../docs/REMATCH.md#L253), [312](../docs/REMATCH.md#L312) |
| `particle_sound_median.cpp` | 1 | 273 | 0 | 0 | 0 | 0 | [336](../docs/REMATCH.md#L336) |
| `sim120hz_audio_bridge.cpp` | 47 | 3,663 | 2 | 0 | 0 | 0 | [67](../docs/REMATCH.md#L67), [211](../docs/REMATCH.md#L211), [268](../docs/REMATCH.md#L268), [303](../docs/REMATCH.md#L303) |
| `speech_particle_commentary.cpp` | 47 | 4,749 | 2 | 0 | 2 | 0 | [84](../docs/REMATCH.md#L84), [195](../docs/REMATCH.md#L195), [205](../docs/REMATCH.md#L205), [217](../docs/REMATCH.md#L217), [273](../docs/REMATCH.md#L273), [278](../docs/REMATCH.md#L278), [407](../docs/REMATCH.md#L407), [411](../docs/REMATCH.md#L411) |
| **camera** | 119 | 7,154 | 2 | 0 | 0 | 0 |  |
| `camera.cpp` | 54 | 2,645 | 1 | 0 | 0 | 0 | [62](../docs/REMATCH.md#L62), [455](../docs/REMATCH.md#L455), [520](../docs/REMATCH.md#L520), [553](../docs/REMATCH.md#L553), [585](../docs/REMATCH.md#L585) |
| `camera_controller_scene.cpp` | 42 | 2,669 | 1 | 0 | 0 | 0 | [48](../docs/REMATCH.md#L48), [309](../docs/REMATCH.md#L309) |
| `camera_scene_cross_tu.cpp` | 2 | 176 | 0 | 0 | 0 | 0 | [48](../docs/REMATCH.md#L48) |
| `camera_system.cpp` | 21 | 1,664 | 0 | 0 | 0 | 0 | [62](../docs/REMATCH.md#L62), [314](../docs/REMATCH.md#L314), [521](../docs/REMATCH.md#L521) |
| **citylock** | 118 | 9,889 | 5 | 3 | 1 | 2 |  |
| `citylock_active_barrier.cpp` | 1 | 17 | 0 | 0 | 0 | 0 | [178](../docs/REMATCH.md#L178) |
| `citylock_barrier_builder.cpp` | 1 | 38 | 0 | 0 | 0 | 0 | [166](../docs/REMATCH.md#L166) |
| `citylock_barriers.cpp` | 68 | 5,689 | 2 | 0 | 1 | 1 | [39](../docs/REMATCH.md#L39), [226](../docs/REMATCH.md#L226), [279](../docs/REMATCH.md#L279), [315](../docs/REMATCH.md#L315), [404](../docs/REMATCH.md#L404), [463](../docs/REMATCH.md#L463), [586](../docs/REMATCH.md#L586) |
| `route_arrow_array.cpp` | 2 | 182 | 0 | 0 | 0 | 0 | [146](../docs/REMATCH.md#L146) |
| `route_arrows_tracking.cpp` | 46 | 3,963 | 3 | 3 | 0 | 1 | [46](../docs/REMATCH.md#L46), [205](../docs/REMATCH.md#L205), [308](../docs/REMATCH.md#L308), [399](../docs/REMATCH.md#L399), [444](../docs/REMATCH.md#L444) |
| **cockpit** | 58 | 6,144 | 8 | 0 | 0 | 0 |  |
| `cockpit_occupant.cpp` | 49 | 5,835 | 8 | 0 | 0 | 0 | [49](../docs/REMATCH.md#L49), [168](../docs/REMATCH.md#L168), [170](../docs/REMATCH.md#L170), [422](../docs/REMATCH.md#L422), [433](../docs/REMATCH.md#L433), [587](../docs/REMATCH.md#L587) |
| `pedestrian_accessories.cpp` | 9 | 309 | 0 | 0 | 0 | 0 | [183](../docs/REMATCH.md#L183), [494](../docs/REMATCH.md#L494), [612](../docs/REMATCH.md#L612) |
| **common** | 271 | 21,850 | 21 | 3 | 2 | 11 |  |
| `chunk_rng_str_leaves.cpp` | 15 | 882 | 1 | 1 | 0 | 0 | [348](../docs/REMATCH.md#L348), [531](../docs/REMATCH.md#L531) |
| `chunk_str_math_leaves.cpp` | 26 | 1,885 | 2 | 2 | 2 | 0 | [338](../docs/REMATCH.md#L338), [481](../docs/REMATCH.md#L481), [554](../docs/REMATCH.md#L554) |
| `core_flow_cutscene_leaves.cpp` | 39 | 3,031 | 8 | 0 | 0 | 0 | [349](../docs/REMATCH.md#L349), [522](../docs/REMATCH.md#L522), [555](../docs/REMATCH.md#L555), [588](../docs/REMATCH.md#L588), [613](../docs/REMATCH.md#L613), [642](../docs/REMATCH.md#L642) |
| `core_math_1hop.cpp` | 4 | 439 | 1 | 0 | 0 | 0 | [364](../docs/REMATCH.md#L364), [462](../docs/REMATCH.md#L462) |
| `core_math_band_leaves.cpp` | 36 | 3,218 | 0 | 0 | 0 | 0 | [365](../docs/REMATCH.md#L365) |
| `core_math_leaves.cpp` | 11 | 3,038 | 0 | 0 | 0 | 0 | [327](../docs/REMATCH.md#L327), [392](../docs/REMATCH.md#L392), [420](../docs/REMATCH.md#L420), [532](../docs/REMATCH.md#L532) |
| `core_utils_leaves.cpp` | 35 | 2,092 | 3 | 0 | 0 | 0 | [339](../docs/REMATCH.md#L339), [471](../docs/REMATCH.md#L471), [533](../docs/REMATCH.md#L533), [606](../docs/REMATCH.md#L606), [614](../docs/REMATCH.md#L614) |
| `lua_cb_race_infra_leaves.cpp` | 32 | 1,737 | 2 | 0 | 0 | 0 | [350](../docs/REMATCH.md#L350), [437](../docs/REMATCH.md#L437), [439](../docs/REMATCH.md#L439), [472](../docs/REMATCH.md#L472), [523](../docs/REMATCH.md#L523) |
| `mat4_identity_leaf.cpp` | 1 | 115 | 0 | 0 | 0 | 0 | [366](../docs/REMATCH.md#L366) |
| `misc_high_fanin_leaves.cpp` | 26 | 2,024 | 2 | 0 | 0 | 0 | [351](../docs/REMATCH.md#L351), [406](../docs/REMATCH.md#L406), [445](../docs/REMATCH.md#L445), [464](../docs/REMATCH.md#L464), [485](../docs/REMATCH.md#L485) |
| `non_icf_stubs_leaves.cpp` | 14 | 18 | 0 | 0 | 0 | 0 | [470](../docs/REMATCH.md#L470), [473](../docs/REMATCH.md#L473) |
| `vcall_two_hop_leaves.cpp` | 14 | 517 | 1 | 0 | 0 | 0 | [367](../docs/REMATCH.md#L367), [443](../docs/REMATCH.md#L443), [596](../docs/REMATCH.md#L596) |
| `zlib_core_leaves.cpp` | 18 | 2,854 | 1 | 0 | 0 | 11 | [340](../docs/REMATCH.md#L340), [524](../docs/REMATCH.md#L524) |
| **core** | 178 | 10,909 | 4 | 0 | 1 | 13 |  |
| `calibration_core.cpp` | 4 | 276 | 0 | 0 | 0 | 0 | [285](../docs/REMATCH.md#L285) |
| `core_input_scheduler_leaves.cpp` | 36 | 1,913 | 0 | 0 | 0 | 0 | [352](../docs/REMATCH.md#L352), [426](../docs/REMATCH.md#L426), [525](../docs/REMATCH.md#L525) |
| `engine_service_trivial_dtors.cpp` | 13 | 17 | 0 | 0 | 0 | 0 | [421](../docs/REMATCH.md#L421) |
| `gear_core.cpp` | 64 | 2,783 | 0 | 0 | 0 | 11 | [59](../docs/REMATCH.md#L59), [109](../docs/REMATCH.md#L109), [410](../docs/REMATCH.md#L410), [462](../docs/REMATCH.md#L462), [567](../docs/REMATCH.md#L567), [607](../docs/REMATCH.md#L607), [627](../docs/REMATCH.md#L627), [636](../docs/REMATCH.md#L636) |
| `vehicle_shadow_engine_slots.cpp` | 61 | 5,920 | 4 | 0 | 1 | 2 | [56](../docs/REMATCH.md#L56), [174](../docs/REMATCH.md#L174), [181](../docs/REMATCH.md#L181), [304](../docs/REMATCH.md#L304), [384](../docs/REMATCH.md#L384), [556](../docs/REMATCH.md#L556), [615](../docs/REMATCH.md#L615), [628](../docs/REMATCH.md#L628), [637](../docs/REMATCH.md#L637) |
| **cutscene** | 145 | 12,468 | 8 | 1 | 5 | 14 |  |
| `cutscene_director_audio.cpp` | 44 | 4,433 | 4 | 1 | 1 | 7 | [88](../docs/REMATCH.md#L88), [115](../docs/REMATCH.md#L115), [240](../docs/REMATCH.md#L240), [303](../docs/REMATCH.md#L303), [310](../docs/REMATCH.md#L310) |
| `cutscene_track_core.cpp` | 51 | 3,399 | 2 | 0 | 1 | 3 | [65](../docs/REMATCH.md#L65), [114](../docs/REMATCH.md#L114), [425](../docs/REMATCH.md#L425), [495](../docs/REMATCH.md#L495), [638](../docs/REMATCH.md#L638) |
| `cutscene_track_types.cpp` | 50 | 4,636 | 2 | 0 | 3 | 4 | [98](../docs/REMATCH.md#L98), [133](../docs/REMATCH.md#L133), [274](../docs/REMATCH.md#L274), [293](../docs/REMATCH.md#L293) |
| **fx** | 98 | 9,431 | 2 | 0 | 1 | 18 |  |
| `dynamic_light_pool.cpp` | 42 | 4,584 | 2 | 0 | 0 | 18 | [52](../docs/REMATCH.md#L52), [154](../docs/REMATCH.md#L154), [508](../docs/REMATCH.md#L508) |
| `particle_explosions.cpp` | 48 | 4,555 | 0 | 0 | 1 | 0 | [50](../docs/REMATCH.md#L50), [111](../docs/REMATCH.md#L111), [128](../docs/REMATCH.md#L128), [158](../docs/REMATCH.md#L158), [175](../docs/REMATCH.md#L175), [210](../docs/REMATCH.md#L210), [597](../docs/REMATCH.md#L597) |
| `shift_input_particle_leaves.cpp` | 8 | 292 | 0 | 0 | 0 | 0 | [353](../docs/REMATCH.md#L353) |
| **lua** | 297 | 33,140 | 4 | 1 | 3 | 4 |  |
| `lua_host.cpp` | 47 | 4,398 | 0 | 0 | 0 | 1 | [36](../docs/REMATCH.md#L36), [171](../docs/REMATCH.md#L171) |
| `lua_markers_props.cpp` | 48 | 5,722 | 4 | 1 | 0 | 2 | [70](../docs/REMATCH.md#L70), [125](../docs/REMATCH.md#L125), [159](../docs/REMATCH.md#L159) |
| `lua_modules_felony_shop.cpp` | 48 | 5,331 | 0 | 0 | 0 | 1 | [54](../docs/REMATCH.md#L54), [125](../docs/REMATCH.md#L125) |
| `lua_race_atlas_modules.cpp` | 59 | 6,909 | 0 | 0 | 0 | 0 | [100](../docs/REMATCH.md#L100), [474](../docs/REMATCH.md#L474) |
| `lua_spawn_routes_modules.cpp` | 48 | 5,208 | 0 | 0 | 3 | 0 | [89](../docs/REMATCH.md#L89) |
| `lua_spool_props_modules.cpp` | 47 | 5,572 | 0 | 0 | 0 | 0 | [81](../docs/REMATCH.md#L81) |
| **minimap** | 346 | 28,818 | 38 | 4 | 1 | 15 |  |
| `minimap_citylock_zap_small_leaves.cpp` | 19 | 1,090 | 0 | 0 | 0 | 0 | [354](../docs/REMATCH.md#L354), [475](../docs/REMATCH.md#L475) |
| `minimap_marker_manager.cpp` | 86 | 9,188 | 2 | 2 | 0 | 0 | [326](../docs/REMATCH.md#L326) |
| `minimap_mspace.cpp` | 69 | 3,805 | 25 | 1 | 0 | 2 | [61](../docs/REMATCH.md#L61), [148](../docs/REMATCH.md#L148), [244](../docs/REMATCH.md#L244), [482](../docs/REMATCH.md#L482) |
| `pip_civilian_traffic.cpp` | 51 | 5,234 | 5 | 0 | 0 | 0 | [87](../docs/REMATCH.md#L87), [192](../docs/REMATCH.md#L192), [214](../docs/REMATCH.md#L214), [234](../docs/REMATCH.md#L234), [266](../docs/REMATCH.md#L266), [282](../docs/REMATCH.md#L282), [295](../docs/REMATCH.md#L295), [433](../docs/REMATCH.md#L433), [509](../docs/REMATCH.md#L509) |
| `traffic_lane_movie.cpp` | 58 | 3,587 | 1 | 1 | 1 | 1 | [75](../docs/REMATCH.md#L75), [235](../docs/REMATCH.md#L235), [238](../docs/REMATCH.md#L238), [266](../docs/REMATCH.md#L266), [287](../docs/REMATCH.md#L287), [300](../docs/REMATCH.md#L300), [408](../docs/REMATCH.md#L408), [510](../docs/REMATCH.md#L510) |
| `traffic_lane_reset.cpp` | 13 | 498 | 0 | 0 | 0 | 0 | [543](../docs/REMATCH.md#L543), [598](../docs/REMATCH.md#L598) |
| `traffic_road_selector.cpp` | 50 | 5,416 | 5 | 0 | 0 | 12 | [95](../docs/REMATCH.md#L95), [206](../docs/REMATCH.md#L206), [231](../docs/REMATCH.md#L231), [236](../docs/REMATCH.md#L236), [250](../docs/REMATCH.md#L250), [253](../docs/REMATCH.md#L253), [259](../docs/REMATCH.md#L259), [261](../docs/REMATCH.md#L261), [282](../docs/REMATCH.md#L282), [599](../docs/REMATCH.md#L599) |
| **network** | 368 | 25,818 | 34 | 8 | 3 | 11 |  |
| `async_net_ui_replay_1hop.cpp` | 6 | 392 | 0 | 0 | 0 | 0 | [368](../docs/REMATCH.md#L368) |
| `mood_loading_online_error.cpp` | 48 | 4,898 | 6 | 0 | 0 | 11 | [73](../docs/REMATCH.md#L73), [108](../docs/REMATCH.md#L108), [197](../docs/REMATCH.md#L197), [219](../docs/REMATCH.md#L219), [237](../docs/REMATCH.md#L237), [247](../docs/REMATCH.md#L247), [322](../docs/REMATCH.md#L322) |
| `network_event_sno.cpp` | 59 | 5,001 | 3 | 3 | 0 | 0 | [57](../docs/REMATCH.md#L57), [160](../docs/REMATCH.md#L160), [608](../docs/REMATCH.md#L608), [616](../docs/REMATCH.md#L616), [629](../docs/REMATCH.md#L629) |
| `network_small_leaves.cpp` | 56 | 1,914 | 2 | 0 | 0 | 0 | [355](../docs/REMATCH.md#L355), [500](../docs/REMATCH.md#L500), [541](../docs/REMATCH.md#L541), [544](../docs/REMATCH.md#L544), [617](../docs/REMATCH.md#L617) |
| `online_session_base.cpp` | 63 | 3,750 | 1 | 2 | 2 | 0 | [99](../docs/REMATCH.md#L99), [260](../docs/REMATCH.md#L260), [269](../docs/REMATCH.md#L269), [281](../docs/REMATCH.md#L281), [320](../docs/REMATCH.md#L320), [465](../docs/REMATCH.md#L465), [542](../docs/REMATCH.md#L542), [618](../docs/REMATCH.md#L618) |
| `orbit_string_online_access.cpp` | 49 | 4,712 | 13 | 1 | 1 | 0 | [86](../docs/REMATCH.md#L86), [130](../docs/REMATCH.md#L130), [152](../docs/REMATCH.md#L152), [163](../docs/REMATCH.md#L163), [186](../docs/REMATCH.md#L186), [313](../docs/REMATCH.md#L313), [320](../docs/REMATCH.md#L320) |
| `party_bus_manager.cpp` | 28 | 892 | 5 | 0 | 0 | 0 | [393](../docs/REMATCH.md#L393), [486](../docs/REMATCH.md#L486), [534](../docs/REMATCH.md#L534) |
| `sno_snv_managers.cpp` | 50 | 3,531 | 2 | 2 | 0 | 0 | [66](../docs/REMATCH.md#L66), [288](../docs/REMATCH.md#L288), [294](../docs/REMATCH.md#L294) |
| `snv_mgr_leaves.cpp` | 5 | 651 | 2 | 0 | 0 | 0 | [369](../docs/REMATCH.md#L369) |
| `snv_vehicle.cpp` | 1 | 12 | 0 | 0 | 0 | 0 | [144](../docs/REMATCH.md#L144) |
| `traffic_event_ids.cpp` | 3 | 65 | 0 | 0 | 0 | 0 | [143](../docs/REMATCH.md#L143) |
| **profile** | 128 | 13,422 | 13 | 0 | 0 | 0 |  |
| `input_control_sets.cpp` | 37 | 4,848 | 13 | 0 | 0 | 0 | [103](../docs/REMATCH.md#L103), [106](../docs/REMATCH.md#L106), [246](../docs/REMATCH.md#L246), [256](../docs/REMATCH.md#L256), [296](../docs/REMATCH.md#L296), [456](../docs/REMATCH.md#L456) |
| `profile_device_task.cpp` | 1 | 43 | 0 | 0 | 0 | 0 | [394](../docs/REMATCH.md#L394) |
| `profile_ext.cpp` | 46 | 4,926 | 0 | 0 | 0 | 0 | [35](../docs/REMATCH.md#L35), [38](../docs/REMATCH.md#L38), [151](../docs/REMATCH.md#L151), [187](../docs/REMATCH.md#L187), [200](../docs/REMATCH.md#L200), [203](../docs/REMATCH.md#L203), [208](../docs/REMATCH.md#L208), [209](../docs/REMATCH.md#L209), [228](../docs/REMATCH.md#L228), [299](../docs/REMATCH.md#L299), [452](../docs/REMATCH.md#L452), [501](../docs/REMATCH.md#L501) |
| `profile_manager.cpp` | 38 | 3,195 | 0 | 0 | 0 | 0 | [239](../docs/REMATCH.md#L239), [285](../docs/REMATCH.md#L285), [476](../docs/REMATCH.md#L476), [630](../docs/REMATCH.md#L630) |
| `profile_task_leaves.cpp` | 6 | 410 | 0 | 0 | 0 | 0 | [395](../docs/REMATCH.md#L395), [535](../docs/REMATCH.md#L535) |
| **render** | 312 | 27,248 | 22 | 17 | 6 | 21 |  |
| `d3d9_primitive_type.cpp` | 1 | 76 | 1 | 0 | 0 | 0 | [409](../docs/REMATCH.md#L409) |
| `d3d9_profiler.cpp` | 4 | 460 | 1 | 0 | 0 | 0 | [388](../docs/REMATCH.md#L388) |
| `d3d9_recycle_pool_ops.cpp` | 4 | 878 | 2 | 0 | 0 | 0 | [397](../docs/REMATCH.md#L397) |
| `d3d9_state_and_display_modes.cpp` | 17 | 923 | 0 | 0 | 0 | 0 | [396](../docs/REMATCH.md#L396) |
| `d3d9_texture_and_vertex_decl.cpp` | 5 | 1,022 | 0 | 0 | 0 | 0 | [398](../docs/REMATCH.md#L398) |
| `graphics_manager_core.cpp` | 70 | 5,074 | 5 | 6 | 3 | 0 | [77](../docs/REMATCH.md#L77), [131](../docs/REMATCH.md#L131), [263](../docs/REMATCH.md#L263), [446](../docs/REMATCH.md#L446), [457](../docs/REMATCH.md#L457), [477](../docs/REMATCH.md#L477) |
| `graphics_resource_mgr.cpp` | 49 | 5,546 | 5 | 2 | 2 | 20 | [92](../docs/REMATCH.md#L92), [134](../docs/REMATCH.md#L134), [204](../docs/REMATCH.md#L204), [224](../docs/REMATCH.md#L224), [243](../docs/REMATCH.md#L243), [413](../docs/REMATCH.md#L413), [487](../docs/REMATCH.md#L487) |
| `render_d3d_leaves.cpp` | 19 | 915 | 1 | 0 | 0 | 0 | [356](../docs/REMATCH.md#L356), [419](../docs/REMATCH.md#L419), [536](../docs/REMATCH.md#L536) |
| `render_small_leaves.cpp` | 38 | 2,012 | 5 | 3 | 0 | 0 | [380](../docs/REMATCH.md#L380), [450](../docs/REMATCH.md#L450), [488](../docs/REMATCH.md#L488), [537](../docs/REMATCH.md#L537), [568](../docs/REMATCH.md#L568), [619](../docs/REMATCH.md#L619) |
| `renderer_math_params.cpp` | 62 | 7,340 | 2 | 6 | 0 | 1 | [68](../docs/REMATCH.md#L68), [131](../docs/REMATCH.md#L131), [316](../docs/REMATCH.md#L316), [526](../docs/REMATCH.md#L526), [545](../docs/REMATCH.md#L545), [600](../docs/REMATCH.md#L600) |
| `scene_render_view.cpp` | 43 | 3,002 | 0 | 0 | 1 | 0 | [76](../docs/REMATCH.md#L76), [126](../docs/REMATCH.md#L126), [251](../docs/REMATCH.md#L251), [271](../docs/REMATCH.md#L271) |
| **replay** | 285 | 22,023 | 11 | 1 | 4 | 1 |  |
| `film_director_ui.cpp` | 42 | 5,067 | 1 | 0 | 0 | 0 | [41](../docs/REMATCH.md#L41), [185](../docs/REMATCH.md#L185), [269](../docs/REMATCH.md#L269) |
| `replay_core.cpp` | 5 | 98 | 0 | 0 | 0 | 0 |  |
| `replay_director_leaves.cpp` | 19 | 1,637 | 2 | 0 | 3 | 0 | [341](../docs/REMATCH.md#L341), [414](../docs/REMATCH.md#L414), [631](../docs/REMATCH.md#L631) |
| `replay_game_state.cpp` | 61 | 3,188 | 1 | 0 | 0 | 0 | [40](../docs/REMATCH.md#L40), [176](../docs/REMATCH.md#L176), [223](../docs/REMATCH.md#L223), [225](../docs/REMATCH.md#L225), [248](../docs/REMATCH.md#L248), [418](../docs/REMATCH.md#L418), [496](../docs/REMATCH.md#L496), [527](../docs/REMATCH.md#L527), [579](../docs/REMATCH.md#L579), [589](../docs/REMATCH.md#L589), [601](../docs/REMATCH.md#L601) |
| `replay_gameplay_leaves.cpp` | 35 | 1,944 | 2 | 0 | 0 | 0 | [357](../docs/REMATCH.md#L357), [430](../docs/REMATCH.md#L430), [447](../docs/REMATCH.md#L447), [609](../docs/REMATCH.md#L609) |
| `replay_spooler_snap.cpp` | 35 | 1,103 | 0 | 0 | 0 | 0 | [28](../docs/REMATCH.md#L28), [182](../docs/REMATCH.md#L182) |
| `replay_stream.cpp` | 27 | 2,517 | 0 | 0 | 0 | 0 | [29](../docs/REMATCH.md#L29), [257](../docs/REMATCH.md#L257), [416](../docs/REMATCH.md#L416), [643](../docs/REMATCH.md#L643) |
| `replay_system.cpp` | 19 | 2,171 | 0 | 1 | 0 | 0 | [138](../docs/REMATCH.md#L138), [262](../docs/REMATCH.md#L262) |
| `replay_system_leaves.cpp` | 6 | 291 | 1 | 0 | 1 | 0 | [342](../docs/REMATCH.md#L342) |
| `replay_ui_player_leaves.cpp` | 7 | 808 | 3 | 0 | 0 | 0 | [343](../docs/REMATCH.md#L343) |
| `replay_vehicle.cpp` | 24 | 2,326 | 1 | 0 | 0 | 1 | [104](../docs/REMATCH.md#L104), [105](../docs/REMATCH.md#L105), [164](../docs/REMATCH.md#L164), [248](../docs/REMATCH.md#L248), [259](../docs/REMATCH.md#L259), [415](../docs/REMATCH.md#L415) |
| `replay_vehicle_leaves.cpp` | 5 | 873 | 0 | 0 | 0 | 0 | [344](../docs/REMATCH.md#L344) |
| **scoring** | 202 | 12,555 | 9 | 0 | 0 | 15 |  |
| `flow_states_scoring.cpp` | 102 | 5,333 | 6 | 0 | 0 | 13 | [35](../docs/REMATCH.md#L35), [37](../docs/REMATCH.md#L37), [270](../docs/REMATCH.md#L270), [299](../docs/REMATCH.md#L299), [449](../docs/REMATCH.md#L449), [458](../docs/REMATCH.md#L458), [466](../docs/REMATCH.md#L466), [483](../docs/REMATCH.md#L483), [511](../docs/REMATCH.md#L511), [546](../docs/REMATCH.md#L546) |
| `flow_states_tail.cpp` | 51 | 4,473 | 0 | 0 | 0 | 2 | [51](../docs/REMATCH.md#L51), [184](../docs/REMATCH.md#L184), [267](../docs/REMATCH.md#L267), [417](../docs/REMATCH.md#L417), [639](../docs/REMATCH.md#L639) |
| `player_gameplay.cpp` | 47 | 2,694 | 3 | 0 | 0 | 0 | [42](../docs/REMATCH.md#L42), [227](../docs/REMATCH.md#L227), [547](../docs/REMATCH.md#L547) |
| `scoring_profile_replay_small_leaves.cpp` | 2 | 55 | 0 | 0 | 0 | 0 | [358](../docs/REMATCH.md#L358) |
| **ui** | 490 | 34,942 | 16 | 19 | 10 | 5 |  |
| `frontend_singleplayer_hud.cpp` | 48 | 3,124 | 2 | 0 | 1 | 0 | [85](../docs/REMATCH.md#L85), [207](../docs/REMATCH.md#L207), [320](../docs/REMATCH.md#L320) |
| `garage_frontend.cpp` | 56 | 4,355 | 2 | 3 | 2 | 1 | [78](../docs/REMATCH.md#L78), [215](../docs/REMATCH.md#L215), [258](../docs/REMATCH.md#L258), [271](../docs/REMATCH.md#L271), [489](../docs/REMATCH.md#L489), [512](../docs/REMATCH.md#L512), [569](../docs/REMATCH.md#L569) |
| `menu_controller_ops.cpp` | 49 | 4,459 | 2 | 0 | 3 | 0 | [82](../docs/REMATCH.md#L82), [196](../docs/REMATCH.md#L196), [302](../docs/REMATCH.md#L302), [570](../docs/REMATCH.md#L570) |
| `mmdk_math.cpp` | 42 | 2,175 | 0 | 0 | 0 | 0 | [359](../docs/REMATCH.md#L359), [497](../docs/REMATCH.md#L497), [548](../docs/REMATCH.md#L548) |
| `mmdk_menu_controller.cpp` | 48 | 1,945 | 1 | 6 | 2 | 1 | [80](../docs/REMATCH.md#L80) |
| `mmdk_ui_helpers.cpp` | 28 | 779 | 1 | 0 | 0 | 0 | [360](../docs/REMATCH.md#L360), [445](../docs/REMATCH.md#L445), [549](../docs/REMATCH.md#L549), [571](../docs/REMATCH.md#L571) |
| `multiplayer_online_hud.cpp` | 53 | 3,203 | 1 | 9 | 0 | 0 | [96](../docs/REMATCH.md#L96), [264](../docs/REMATCH.md#L264), [281](../docs/REMATCH.md#L281), [302](../docs/REMATCH.md#L302), [490](../docs/REMATCH.md#L490) |
| `singleplayer_hud_online.cpp` | 48 | 4,819 | 2 | 1 | 1 | 0 | [101](../docs/REMATCH.md#L101), [132](../docs/REMATCH.md#L132), [207](../docs/REMATCH.md#L207), [267](../docs/REMATCH.md#L267), [289](../docs/REMATCH.md#L289), [302](../docs/REMATCH.md#L302) |
| `ui_font_dialog.cpp` | 56 | 4,173 | 1 | 0 | 1 | 3 | [60](../docs/REMATCH.md#L60), [129](../docs/REMATCH.md#L129), [233](../docs/REMATCH.md#L233), [254](../docs/REMATCH.md#L254), [538](../docs/REMATCH.md#L538), [572](../docs/REMATCH.md#L572), [620](../docs/REMATCH.md#L620) |
| `ui_hud_leaves.cpp` | 19 | 1,856 | 1 | 0 | 0 | 0 | [345](../docs/REMATCH.md#L345) |
| `ui_hud_leaves_w8b.cpp` | 7 | 239 | 0 | 0 | 0 | 0 | [573](../docs/REMATCH.md#L573), [602](../docs/REMATCH.md#L602) |
| `ui_screens_leaves.cpp` | 17 | 1,483 | 3 | 0 | 0 | 0 | [346](../docs/REMATCH.md#L346), [574](../docs/REMATCH.md#L574) |
| `ui_text_and_atlas.cpp` | 19 | 2,332 | 0 | 0 | 0 | 0 | [361](../docs/REMATCH.md#L361), [478](../docs/REMATCH.md#L478) |
| **vehicle** | 723 | 54,862 | 46 | 10 | 5 | 28 |  |
| `dynamic_vehicle_actor_leaves_p2.cpp` | 22 | 1,887 | 0 | 0 | 2 | 0 | [335](../docs/REMATCH.md#L335), [428](../docs/REMATCH.md#L428), [429](../docs/REMATCH.md#L429), [502](../docs/REMATCH.md#L502), [590](../docs/REMATCH.md#L590) |
| `felony_events_lists.cpp` | 35 | 1,787 | 6 | 0 | 0 | 0 | [107](../docs/REMATCH.md#L107), [119](../docs/REMATCH.md#L119), [272](../docs/REMATCH.md#L272), [491](../docs/REMATCH.md#L491), [557](../docs/REMATCH.md#L557) |
| `felony_vehicle_core.cpp` | 6 | 138 | 0 | 0 | 0 | 0 | [272](../docs/REMATCH.md#L272), [432](../docs/REMATCH.md#L432) |
| `game_vehicle_core.cpp` | 54 | 1,426 | 0 | 0 | 0 | 1 | [117](../docs/REMATCH.md#L117), [161](../docs/REMATCH.md#L161), [438](../docs/REMATCH.md#L438), [440](../docs/REMATCH.md#L440), [459](../docs/REMATCH.md#L459), [515](../docs/REMATCH.md#L515) |
| `game_vehicle_ext.cpp` | 58 | 4,831 | 2 | 0 | 0 | 1 | [43](../docs/REMATCH.md#L43), [142](../docs/REMATCH.md#L142), [148](../docs/REMATCH.md#L148), [177](../docs/REMATCH.md#L177), [264](../docs/REMATCH.md#L264), [387](../docs/REMATCH.md#L387), [442](../docs/REMATCH.md#L442), [516](../docs/REMATCH.md#L516), [558](../docs/REMATCH.md#L558), [580](../docs/REMATCH.md#L580) |
| `game_vehicle_kinematics.cpp` | 64 | 5,756 | 1 | 0 | 1 | 1 | [55](../docs/REMATCH.md#L55), [189](../docs/REMATCH.md#L189), [301](../docs/REMATCH.md#L301), [436](../docs/REMATCH.md#L436), [443](../docs/REMATCH.md#L443), [559](../docs/REMATCH.md#L559), [575](../docs/REMATCH.md#L575) |
| `game_vehicle_leaves.cpp` | 11 | 232 | 0 | 0 | 0 | 0 | [439](../docs/REMATCH.md#L439) |
| `game_vehicle_leaves_p2.cpp` | 41 | 2,067 | 0 | 0 | 0 | 0 | [333](../docs/REMATCH.md#L333), [428](../docs/REMATCH.md#L428), [429](../docs/REMATCH.md#L429), [492](../docs/REMATCH.md#L492), [563](../docs/REMATCH.md#L563), [581](../docs/REMATCH.md#L581), [591](../docs/REMATCH.md#L591) |
| `lane_track_trajectory.cpp` | 44 | 4,463 | 2 | 0 | 1 | 0 | [72](../docs/REMATCH.md#L72), [118](../docs/REMATCH.md#L118), [190](../docs/REMATCH.md#L190), [201](../docs/REMATCH.md#L201), [305](../docs/REMATCH.md#L305) |
| `lane_track_trajectory_entries.cpp` | 2 | 4 | 0 | 0 | 0 | 0 | [179](../docs/REMATCH.md#L179) |
| `player_analysis_felony.cpp` | 49 | 4,634 | 2 | 0 | 0 | 0 | [47](../docs/REMATCH.md#L47), [139](../docs/REMATCH.md#L139), [142](../docs/REMATCH.md#L142), [216](../docs/REMATCH.md#L216), [255](../docs/REMATCH.md#L255), [385](../docs/REMATCH.md#L385), [560](../docs/REMATCH.md#L560) |
| `traffic_spooler_leaves.cpp` | 17 | 987 | 2 | 0 | 0 | 0 | [328](../docs/REMATCH.md#L328), [513](../docs/REMATCH.md#L513), [539](../docs/REMATCH.md#L539) |
| `vehicle_1hop.cpp` | 16 | 1,310 | 1 | 5 | 0 | 0 | [370](../docs/REMATCH.md#L370), [386](../docs/REMATCH.md#L386), [621](../docs/REMATCH.md#L621), [632](../docs/REMATCH.md#L632) |
| `vehicle_actors_leaves.cpp` | 27 | 1,355 | 1 | 0 | 0 | 0 | [329](../docs/REMATCH.md#L329), [400](../docs/REMATCH.md#L400), [517](../docs/REMATCH.md#L517) |
| `vehicle_containers_leaves.cpp` | 22 | 2,769 | 4 | 0 | 0 | 0 | [331](../docs/REMATCH.md#L331), [391](../docs/REMATCH.md#L391), [610](../docs/REMATCH.md#L610), [622](../docs/REMATCH.md#L622) |
| `vehicle_manager_leaves.cpp` | 10 | 763 | 1 | 0 | 1 | 0 | [330](../docs/REMATCH.md#L330), [401](../docs/REMATCH.md#L401) |
| `vehicle_pool_route_leaves.cpp` | 11 | 897 | 1 | 0 | 0 | 0 | [362](../docs/REMATCH.md#L362), [623](../docs/REMATCH.md#L623), [633](../docs/REMATCH.md#L633) |
| `vehicle_sim_anchor_getters.cpp` | 3 | 34 | 0 | 0 | 0 | 3 | [147](../docs/REMATCH.md#L147) |
| `vehicle_sim_arbiter.cpp` | 43 | 4,337 | 8 | 5 | 0 | 19 | [94](../docs/REMATCH.md#L94), [220](../docs/REMATCH.md#L220), [467](../docs/REMATCH.md#L467) |
| `vehicle_small_leaves.cpp` | 84 | 5,291 | 0 | 0 | 0 | 2 | [382](../docs/REMATCH.md#L382), [403](../docs/REMATCH.md#L403), [438](../docs/REMATCH.md#L438), [440](../docs/REMATCH.md#L440), [460](../docs/REMATCH.md#L460), [479](../docs/REMATCH.md#L479), [484](../docs/REMATCH.md#L484), [561](../docs/REMATCH.md#L561) |
| `vehicle_spatial_grid_leaves.cpp` | 33 | 3,769 | 5 | 0 | 0 | 0 | [332](../docs/REMATCH.md#L332), [389](../docs/REMATCH.md#L389), [518](../docs/REMATCH.md#L518), [562](../docs/REMATCH.md#L562) |
| `vehicle_spec_vsct.cpp` | 53 | 4,818 | 9 | 0 | 0 | 1 | [58](../docs/REMATCH.md#L58), [116](../docs/REMATCH.md#L116), [213](../docs/REMATCH.md#L213), [307](../docs/REMATCH.md#L307), [383](../docs/REMATCH.md#L383), [402](../docs/REMATCH.md#L402), [514](../docs/REMATCH.md#L514) |
| `vehicle_swap_leaves.cpp` | 18 | 1,307 | 1 | 0 | 0 | 0 | [334](../docs/REMATCH.md#L334), [390](../docs/REMATCH.md#L390), [432](../docs/REMATCH.md#L432), [435](../docs/REMATCH.md#L435), [550](../docs/REMATCH.md#L550) |
| **world** | 402 | 31,740 | 20 | 12 | 10 | 27 |  |
| `assist_manager_ctor.cpp` | 1 | 75 | 0 | 0 | 0 | 0 | [149](../docs/REMATCH.md#L149) |
| `atrd_record.cpp` | 1 | 53 | 0 | 0 | 0 | 0 | [150](../docs/REMATCH.md#L150) |
| `chunk_providers_async.cpp` | 47 | 3,718 | 4 | 0 | 0 | 8 | [69](../docs/REMATCH.md#L69), [173](../docs/REMATCH.md#L173), [270](../docs/REMATCH.md#L270) |
| `chunk_providers_audio.cpp` | 43 | 3,460 | 1 | 0 | 0 | 5 | [97](../docs/REMATCH.md#L97), [135](../docs/REMATCH.md#L135), [277](../docs/REMATCH.md#L277), [311](../docs/REMATCH.md#L311), [603](../docs/REMATCH.md#L603) |
| `chunk_providers_prop_bill.cpp` | 45 | 3,942 | 2 | 0 | 0 | 11 | [83](../docs/REMATCH.md#L83), [252](../docs/REMATCH.md#L252), [297](../docs/REMATCH.md#L297), [311](../docs/REMATCH.md#L311), [564](../docs/REMATCH.md#L564) |
| `hinf_prop_system.cpp` | 46 | 4,129 | 2 | 6 | 1 | 0 | [79](../docs/REMATCH.md#L79), [112](../docs/REMATCH.md#L112), [263](../docs/REMATCH.md#L263), [283](../docs/REMATCH.md#L283), [319](../docs/REMATCH.md#L319), [450](../docs/REMATCH.md#L450), [461](../docs/REMATCH.md#L461), [480](../docs/REMATCH.md#L480) |
| `orphanage_assist.cpp` | 43 | 3,578 | 3 | 1 | 0 | 0 | [63](../docs/REMATCH.md#L63), [167](../docs/REMATCH.md#L167), [503](../docs/REMATCH.md#L503) |
| `runtime_prop_fragments.cpp` | 48 | 4,578 | 2 | 0 | 4 | 0 | [90](../docs/REMATCH.md#L90), [136](../docs/REMATCH.md#L136), [249](../docs/REMATCH.md#L249), [262](../docs/REMATCH.md#L262), [283](../docs/REMATCH.md#L283), [297](../docs/REMATCH.md#L297), [317](../docs/REMATCH.md#L317), [319](../docs/REMATCH.md#L319) |
| `skydome_animated_prop.cpp` | 46 | 3,044 | 3 | 0 | 2 | 1 | [102](../docs/REMATCH.md#L102), [162](../docs/REMATCH.md#L162), [172](../docs/REMATCH.md#L172), [221](../docs/REMATCH.md#L221), [284](../docs/REMATCH.md#L284), [321](../docs/REMATCH.md#L321), [434](../docs/REMATCH.md#L434) |
| `speech_chunk_data.cpp` | 2 | 26 | 0 | 0 | 0 | 2 | [145](../docs/REMATCH.md#L145) |
| `spool_package_capacity.cpp` | 7 | 218 | 0 | 0 | 0 | 0 | [424](../docs/REMATCH.md#L424), [427](../docs/REMATCH.md#L427), [540](../docs/REMATCH.md#L540), [592](../docs/REMATCH.md#L592) |
| `world_cutscene_fx_1hop.cpp` | 4 | 518 | 0 | 1 | 0 | 0 | [371](../docs/REMATCH.md#L371), [504](../docs/REMATCH.md#L504), [593](../docs/REMATCH.md#L593) |
| `world_small_leaves.cpp` | 20 | 466 | 0 | 0 | 0 | 0 | [363](../docs/REMATCH.md#L363), [423](../docs/REMATCH.md#L423), [427](../docs/REMATCH.md#L427), [468](../docs/REMATCH.md#L468), [505](../docs/REMATCH.md#L505), [528](../docs/REMATCH.md#L528) |
| `world_streaming.cpp` | 49 | 3,935 | 3 | 4 | 3 | 0 | [64](../docs/REMATCH.md#L64), [137](../docs/REMATCH.md#L137), [169](../docs/REMATCH.md#L169), [256](../docs/REMATCH.md#L256), [259](../docs/REMATCH.md#L259), [306](../docs/REMATCH.md#L306), [318](../docs/REMATCH.md#L318), [412](../docs/REMATCH.md#L412), [529](../docs/REMATCH.md#L529) |
| **zap** | 352 | 27,869 | 8 | 7 | 0 | 1 |  |
| `ability_leaves.cpp` | 10 | 567 | 0 | 1 | 0 | 0 | [372](../docs/REMATCH.md#L372), [498](../docs/REMATCH.md#L498) |
| `citylock_autopilot.cpp` | 25 | 1,922 | 0 | 0 | 0 | 0 | [120](../docs/REMATCH.md#L120), [241](../docs/REMATCH.md#L241), [325](../docs/REMATCH.md#L325) |
| `ghost_car_leaves.cpp` | 5 | 638 | 0 | 0 | 0 | 0 | [373](../docs/REMATCH.md#L373) |
| `player_vehicle_mgr_leaves.cpp` | 8 | 404 | 0 | 0 | 0 | 0 | [374](../docs/REMATCH.md#L374), [469](../docs/REMATCH.md#L469) |
| `player_zap_controller.cpp` | 30 | 836 | 0 | 0 | 0 | 0 | [27](../docs/REMATCH.md#L27), [165](../docs/REMATCH.md#L165), [286](../docs/REMATCH.md#L286), [290](../docs/REMATCH.md#L290) |
| `zap_attack_shield.cpp` | 22 | 1,848 | 0 | 0 | 0 | 0 | [32](../docs/REMATCH.md#L32), [33](../docs/REMATCH.md#L33), [34](../docs/REMATCH.md#L34), [212](../docs/REMATCH.md#L212) |
| `zap_camera_ctrls.cpp` | 23 | 1,070 | 0 | 0 | 0 | 0 | [31](../docs/REMATCH.md#L31), [140](../docs/REMATCH.md#L140) |
| `zap_controller_band_leaves.cpp` | 25 | 826 | 0 | 0 | 0 | 0 | [375](../docs/REMATCH.md#L375) |
| `zap_core.cpp` | 12 | 364 | 0 | 0 | 0 | 0 | [141](../docs/REMATCH.md#L141) |
| `zap_core_extended.cpp` | 34 | 5,847 | 1 | 0 | 0 | 0 | [53](../docs/REMATCH.md#L53), [113](../docs/REMATCH.md#L113), [298](../docs/REMATCH.md#L298), [624](../docs/REMATCH.md#L624) |
| `zap_events_tasks.cpp` | 25 | 1,095 | 0 | 0 | 0 | 0 | [34](../docs/REMATCH.md#L34), [280](../docs/REMATCH.md#L280) |
| `zap_facade_leaves.cpp` | 10 | 307 | 0 | 0 | 0 | 0 | [376](../docs/REMATCH.md#L376) |
| `zap_gameplay_1hop.cpp` | 7 | 1,158 | 1 | 5 | 0 | 1 | [377](../docs/REMATCH.md#L377), [431](../docs/REMATCH.md#L431) |
| `zap_input_controller.cpp` | 27 | 1,186 | 2 | 0 | 0 | 0 | [30](../docs/REMATCH.md#L30), [242](../docs/REMATCH.md#L242), [291](../docs/REMATCH.md#L291), [441](../docs/REMATCH.md#L441), [445](../docs/REMATCH.md#L445), [448](../docs/REMATCH.md#L448), [451](../docs/REMATCH.md#L451) |
| `zap_lists_settings.cpp` | 17 | 1,594 | 0 | 0 | 0 | 0 | [141](../docs/REMATCH.md#L141), [156](../docs/REMATCH.md#L156) |
| `zap_math_settings_leaves.cpp` | 4 | 1,298 | 0 | 1 | 0 | 0 | [378](../docs/REMATCH.md#L378) |
| `zap_selector_spawn.cpp` | 16 | 1,179 | 2 | 0 | 0 | 0 | [121](../docs/REMATCH.md#L121), [153](../docs/REMATCH.md#L153), [230](../docs/REMATCH.md#L230), [506](../docs/REMATCH.md#L506) |
| `zap_state.cpp` | 11 | 782 | 2 | 0 | 0 | 0 | [122](../docs/REMATCH.md#L122), [193](../docs/REMATCH.md#L193), [507](../docs/REMATCH.md#L507) |
| `zap_transition_enter_l0.cpp` | 25 | 4,055 | 0 | 0 | 0 | 0 | [44](../docs/REMATCH.md#L44), [155](../docs/REMATCH.md#L155) |
| `zap_transition_tasks_l5.cpp` | 4 | 160 | 0 | 0 | 0 | 0 | [34](../docs/REMATCH.md#L34) |
| `zap_visual_controller.cpp` | 12 | 733 | 0 | 0 | 0 | 0 | [123](../docs/REMATCH.md#L123), [194](../docs/REMATCH.md#L194) |

## Verification and integration by source file

Outcome counts cover masked-exact functions. External names and collisions may affect several files. The global counts deduplicate names.

| Source | Verified | Unproven | Failed | Unknown | CI | /W3 | LNK2005 | Unresolved |
|---|---:|---:|---:|---:|---|---:|---:|---:|
| `ai/ai_path_manager_stuck.cpp` | 41 | 3 | 1 | 0 | unresolved | 0 | 0 | 16 |
| `ai/ai_small_leaves.cpp` | 68 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ai/ai_vehicle_pathfinder.cpp` | 77 | 0 | 2 | 0 | unresolved | 0 | 0 | 37 |
| `ai/ai_vehicle_traffic_leaves.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `audio/audio_manager.cpp` | 45 | 0 | 4 | 0 | unresolved | 0 | 0 | 23 |
| `audio/audio_small_leaves.cpp` | 39 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `audio/audio_subsystems.cpp` | 52 | 0 | 1 | 0 | unresolved | 0 | 0 | 33 |
| `audio/commentary_event_accessors.cpp` | 5 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/commentary_liab_leaves.cpp` | 7 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/commentary_manager_core.cpp` | 40 | 1 | 3 | 0 | unresolved | 0 | 0 | 14 |
| `audio/dialogs_leaderboard_oneshot.cpp` | 39 | 4 | 2 | 0 | unresolved | 0 | 0 | 22 |
| `audio/particle_sound_median.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/sim120hz_audio_bridge.cpp` | 41 | 1 | 5 | 0 | unresolved | 0 | 0 | 21 |
| `audio/speech_particle_commentary.cpp` | 42 | 5 | 0 | 0 | unresolved | 1 | 0 | 30 |
| `camera/camera.cpp` | 54 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `camera/camera_controller_scene.cpp` | 36 | 1 | 5 | 0 | unresolved | 0 | 0 | 17 |
| `camera/camera_scene_cross_tu.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `camera/camera_system.cpp` | 20 | 0 | 1 | 0 | unresolved | 0 | 0 | 17 |
| `citylock/citylock_active_barrier.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/citylock_barrier_builder.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/citylock_barriers.cpp` | 68 | 0 | 0 | 0 | unresolved | 0 | 0 | 32 |
| `citylock/route_arrow_array.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/route_arrows_tracking.cpp` | 45 | 0 | 1 | 0 | unresolved | 0 | 0 | 24 |
| `cockpit/cockpit_occupant.cpp` | 46 | 1 | 2 | 0 | unresolved | 0 | 0 | 21 |
| `cockpit/pedestrian_accessories.cpp` | 9 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `common/chunk_rng_str_leaves.cpp` | 15 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/chunk_str_math_leaves.cpp` | 26 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/core_flow_cutscene_leaves.cpp` | 39 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `common/core_math_1hop.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `common/core_math_band_leaves.cpp` | 36 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/core_math_leaves.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/core_utils_leaves.cpp` | 35 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/lua_cb_race_infra_leaves.cpp` | 32 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/mat4_identity_leaf.cpp` | 1 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/misc_high_fanin_leaves.cpp` | 26 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/non_icf_stubs_leaves.cpp` | 14 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `common/vcall_two_hop_leaves.cpp` | 14 | 0 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `common/zlib_core_leaves.cpp` | 18 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `core/calibration_core.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `core/core_input_scheduler_leaves.cpp` | 36 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `core/engine_service_trivial_dtors.cpp` | 13 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `core/gear_core.cpp` | 39 | 2 | 23 | 0 | unresolved | 0 | 0 | 36 |
| `core/vehicle_shadow_engine_slots.cpp` | 26 | 1 | 34 | 0 | unresolved | 0 | 0 | 27 |
| `cutscene/cutscene_director_audio.cpp` | 42 | 2 | 0 | 0 | unresolved | 0 | 0 | 43 |
| `cutscene/cutscene_track_core.cpp` | 40 | 1 | 10 | 0 | unresolved | 0 | 0 | 13 |
| `cutscene/cutscene_track_types.cpp` | 36 | 2 | 12 | 0 | unresolved | 0 | 0 | 47 |
| `fx/dynamic_light_pool.cpp` | 41 | 1 | 0 | 0 | unresolved | 0 | 0 | 23 |
| `fx/particle_explosions.cpp` | 43 | 2 | 3 | 0 | unresolved | 0 | 0 | 27 |
| `fx/shift_input_particle_leaves.cpp` | 8 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `lua/lua_host.cpp` | 44 | 3 | 0 | 0 | unresolved | 3 | 0 | 60 |
| `lua/lua_markers_props.cpp` | 34 | 3 | 11 | 0 | unresolved | 0 | 0 | 69 |
| `lua/lua_modules_felony_shop.cpp` | 29 | 3 | 16 | 0 | unresolved | 0 | 0 | 65 |
| `lua/lua_race_atlas_modules.cpp` | 48 | 0 | 11 | 0 | unresolved | 0 | 0 | 67 |
| `lua/lua_spawn_routes_modules.cpp` | 32 | 1 | 15 | 0 | unresolved | 0 | 0 | 62 |
| `lua/lua_spool_props_modules.cpp` | 31 | 1 | 15 | 0 | unresolved | 1 | 0 | 72 |
| `minimap/minimap_citylock_zap_small_leaves.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `minimap/minimap_marker_manager.cpp` | 86 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `minimap/minimap_mspace.cpp` | 54 | 12 | 3 | 0 | unresolved | 0 | 0 | 28 |
| `minimap/pip_civilian_traffic.cpp` | 40 | 9 | 2 | 0 | unresolved | 0 | 0 | 21 |
| `minimap/traffic_lane_movie.cpp` | 49 | 7 | 2 | 0 | unresolved | 0 | 0 | 23 |
| `minimap/traffic_lane_reset.cpp` | 13 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `minimap/traffic_road_selector.cpp` | 45 | 3 | 2 | 0 | unresolved | 0 | 0 | 27 |
| `network/async_net_ui_replay_1hop.cpp` | 6 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `network/mood_loading_online_error.cpp` | 31 | 16 | 1 | 0 | unresolved | 0 | 0 | 28 |
| `network/network_event_sno.cpp` | 42 | 9 | 8 | 0 | unresolved | 0 | 0 | 19 |
| `network/network_small_leaves.cpp` | 56 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `network/online_session_base.cpp` | 32 | 31 | 0 | 0 | unresolved | 0 | 0 | 43 |
| `network/orbit_string_online_access.cpp` | 37 | 10 | 2 | 0 | unresolved | 0 | 0 | 42 |
| `network/party_bus_manager.cpp` | 28 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `network/sno_snv_managers.cpp` | 36 | 9 | 5 | 0 | unresolved | 0 | 0 | 29 |
| `network/snv_mgr_leaves.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `network/snv_vehicle.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `network/traffic_event_ids.cpp` | 3 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `profile/input_control_sets.cpp` | 33 | 2 | 2 | 0 | unresolved | 2 | 0 | 27 |
| `profile/profile_device_task.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `profile/profile_ext.cpp` | 41 | 0 | 5 | 0 | unresolved | 2 | 0 | 31 |
| `profile/profile_manager.cpp` | 37 | 0 | 1 | 0 | unresolved | 0 | 0 | 23 |
| `profile/profile_task_leaves.cpp` | 6 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_primitive_type.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_profiler.cpp` | 4 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_recycle_pool_ops.cpp` | 4 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_state_and_display_modes.cpp` | 17 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_texture_and_vertex_decl.cpp` | 5 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/graphics_manager_core.cpp` | 69 | 1 | 0 | 0 | unresolved | 0 | 0 | 39 |
| `render/graphics_resource_mgr.cpp` | 45 | 3 | 1 | 0 | unresolved | 0 | 0 | 56 |
| `render/render_d3d_leaves.cpp` | 19 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/render_small_leaves.cpp` | 38 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `render/renderer_math_params.cpp` | 61 | 1 | 0 | 0 | unresolved | 0 | 0 | 21 |
| `render/scene_render_view.cpp` | 34 | 0 | 9 | 0 | unresolved | 0 | 0 | 34 |
| `replay/film_director_ui.cpp` | 32 | 8 | 2 | 0 | unresolved | 0 | 0 | 51 |
| `replay/replay_core.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `replay/replay_director_leaves.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `replay/replay_game_state.cpp` | 60 | 1 | 0 | 0 | unresolved | 0 | 0 | 11 |
| `replay/replay_gameplay_leaves.cpp` | 35 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `replay/replay_spooler_snap.cpp` | 33 | 0 | 2 | 0 | unresolved | 0 | 0 | 9 |
| `replay/replay_stream.cpp` | 25 | 0 | 2 | 0 | unresolved | 0 | 0 | 10 |
| `replay/replay_system.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 22 |
| `replay/replay_system_leaves.cpp` | 6 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `replay/replay_ui_player_leaves.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `replay/replay_vehicle.cpp` | 24 | 0 | 0 | 0 | unresolved | 0 | 0 | 9 |
| `replay/replay_vehicle_leaves.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `scoring/flow_states_scoring.cpp` | 83 | 1 | 18 | 0 | unresolved | 0 | 0 | 41 |
| `scoring/flow_states_tail.cpp` | 32 | 2 | 17 | 0 | unresolved | 0 | 0 | 39 |
| `scoring/player_gameplay.cpp` | 45 | 2 | 0 | 0 | unresolved | 0 | 0 | 35 |
| `scoring/scoring_profile_replay_small_leaves.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `ui/frontend_singleplayer_hud.cpp` | 44 | 2 | 2 | 0 | unresolved | 0 | 0 | 48 |
| `ui/garage_frontend.cpp` | 52 | 1 | 3 | 0 | unresolved | 0 | 0 | 40 |
| `ui/menu_controller_ops.cpp` | 45 | 1 | 3 | 0 | unresolved | 0 | 0 | 37 |
| `ui/mmdk_math.cpp` | 42 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/mmdk_menu_controller.cpp` | 25 | 2 | 21 | 0 | unresolved | 0 | 0 | 62 |
| `ui/mmdk_ui_helpers.cpp` | 28 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/multiplayer_online_hud.cpp` | 52 | 0 | 1 | 0 | unresolved | 0 | 0 | 23 |
| `ui/singleplayer_hud_online.cpp` | 42 | 3 | 3 | 0 | unresolved | 0 | 0 | 38 |
| `ui/ui_font_dialog.cpp` | 50 | 5 | 1 | 0 | unresolved | 0 | 0 | 23 |
| `ui/ui_hud_leaves.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/ui_hud_leaves_w8b.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/ui_screens_leaves.cpp` | 17 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/ui_text_and_atlas.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/dynamic_vehicle_actor_leaves_p2.cpp` | 22 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/felony_events_lists.cpp` | 28 | 0 | 7 | 0 | unresolved | 0 | 0 | 16 |
| `vehicle/felony_vehicle_core.cpp` | 4 | 0 | 2 | 0 | unresolved | 0 | 0 | 6 |
| `vehicle/game_vehicle_core.cpp` | 54 | 0 | 0 | 0 | unresolved | 0 | 0 | 8 |
| `vehicle/game_vehicle_ext.cpp` | 58 | 0 | 0 | 0 | unresolved | 0 | 0 | 33 |
| `vehicle/game_vehicle_kinematics.cpp` | 63 | 1 | 0 | 0 | unresolved | 0 | 0 | 50 |
| `vehicle/game_vehicle_leaves.cpp` | 11 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/game_vehicle_leaves_p2.cpp` | 41 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/lane_track_trajectory.cpp` | 40 | 0 | 4 | 0 | unresolved | 0 | 0 | 36 |
| `vehicle/lane_track_trajectory_entries.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/player_analysis_felony.cpp` | 43 | 3 | 3 | 0 | unresolved | 0 | 0 | 17 |
| `vehicle/traffic_spooler_leaves.cpp` | 17 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/vehicle_1hop.cpp` | 16 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_actors_leaves.cpp` | 27 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_containers_leaves.cpp` | 22 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_manager_leaves.cpp` | 10 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_pool_route_leaves.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_sim_anchor_getters.cpp` | 3 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/vehicle_sim_arbiter.cpp` | 38 | 4 | 1 | 0 | unresolved | 0 | 0 | 27 |
| `vehicle/vehicle_small_leaves.cpp` | 84 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_spatial_grid_leaves.cpp` | 33 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_spec_vsct.cpp` | 50 | 2 | 1 | 0 | unresolved | 0 | 0 | 17 |
| `vehicle/vehicle_swap_leaves.cpp` | 18 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `world/assist_manager_ctor.cpp` | 0 | 1 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/atrd_record.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/chunk_providers_async.cpp` | 36 | 1 | 10 | 0 | unresolved | 0 | 0 | 22 |
| `world/chunk_providers_audio.cpp` | 36 | 0 | 7 | 0 | unresolved | 0 | 0 | 26 |
| `world/chunk_providers_prop_bill.cpp` | 35 | 5 | 5 | 0 | unresolved | 0 | 0 | 20 |
| `world/hinf_prop_system.cpp` | 40 | 4 | 2 | 0 | unresolved | 0 | 0 | 20 |
| `world/orphanage_assist.cpp` | 40 | 0 | 3 | 0 | unresolved | 0 | 0 | 26 |
| `world/runtime_prop_fragments.cpp` | 37 | 10 | 1 | 0 | unresolved | 0 | 0 | 23 |
| `world/skydome_animated_prop.cpp` | 32 | 13 | 1 | 0 | unresolved | 0 | 0 | 32 |
| `world/speech_chunk_data.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/spool_package_capacity.cpp` | 7 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/world_cutscene_fx_1hop.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `world/world_small_leaves.cpp` | 20 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/world_streaming.cpp` | 41 | 8 | 0 | 0 | unresolved | 0 | 0 | 36 |
| `zap/ability_leaves.cpp` | 10 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/citylock_autopilot.cpp` | 25 | 0 | 0 | 0 | unresolved | 0 | 0 | 25 |
| `zap/ghost_car_leaves.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/player_vehicle_mgr_leaves.cpp` | 8 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/player_zap_controller.cpp` | 30 | 0 | 0 | 0 | unresolved | 0 | 0 | 5 |
| `zap/zap_attack_shield.cpp` | 10 | 10 | 2 | 0 | unresolved | 0 | 0 | 13 |
| `zap/zap_camera_ctrls.cpp` | 12 | 2 | 9 | 0 | unresolved | 0 | 0 | 19 |
| `zap/zap_controller_band_leaves.cpp` | 25 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_core.cpp` | 12 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `zap/zap_core_extended.cpp` | 31 | 2 | 1 | 0 | unresolved | 0 | 0 | 55 |
| `zap/zap_events_tasks.cpp` | 17 | 0 | 8 | 0 | unresolved | 0 | 0 | 24 |
| `zap/zap_facade_leaves.cpp` | 10 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_gameplay_1hop.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_input_controller.cpp` | 23 | 2 | 2 | 0 | unresolved | 0 | 0 | 12 |
| `zap/zap_lists_settings.cpp` | 15 | 0 | 2 | 0 | unresolved | 0 | 0 | 8 |
| `zap/zap_math_settings_leaves.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_selector_spawn.cpp` | 12 | 1 | 3 | 0 | unresolved | 0 | 0 | 15 |
| `zap/zap_state.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 16 |
| `zap/zap_transition_enter_l0.cpp` | 21 | 0 | 4 | 0 | unresolved | 0 | 0 | 44 |
| `zap/zap_transition_tasks_l5.cpp` | 0 | 0 | 4 | 0 | unresolved | 0 | 0 | 4 |
| `zap/zap_visual_controller.cpp` | 12 | 0 | 0 | 0 | unresolved | 0 | 0 | 10 |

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

## Knowledge base

19,531 functions · 9,752 fields · 2,222 globals · 1,680 vtables · 2,597 lua records
