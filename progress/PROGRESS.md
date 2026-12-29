# Driver: San Francisco · PC 1.04 matching progress

Regenerate with `python tools/generate_dashboard.py`. Run `python tools/generate_dashboard.py --validate` to check without writing.
Open [the interactive dashboard](dashboard.html) offline or read [the JSON report](dashboard.json).

- **Indexed code coverage** · 299,512 / 4,117,174 B (7.2747%) across 3,502 indexed functions
- **Matched-span coverage** · 303,165 / 4,117,174 B (7.3634%) with relocations masked
- **Fuzzy coverage** · 7.3634% by weighted span

**3,507 / 18,242 functions** (19.2249%) · 3,507 tracked · 105 landed source files · 19 subsystems · 28 / 28 active bands

0 fuzzy-only functions (0 B). Weighted fuzzy coverage totals 303,165.0 B.

## Span reconciliation

The denominator sums Reflections engine code in the TU atlas within the PE `.text` section. The landing gate compares original spans with relocation fields masked. Remaining counts subtract landed spans and functions from atlas totals.

The AOT index agrees with the atlas in every native band. 160 `SIZE` annotations account for +3,653 B net.

| Component | Bytes |
|---|---:|
| Indexed code | 299,512 |
| Switch-table data (48 tables) | +2,416 |
| Switch-table alignment | +81 |
| Internal alignment gaps | +510 |
| Additional code beyond indexed sizes | +932 |
| Tail exclusions | −401 |
| Unindexed functions (5) | +115 |
| **Matched spans** | **303,165** |

Unindexed entries · `0x0086C500` `0x0086C540` `0x0086C600` `0x0086C670` `0x0088CFB0`
`decomp/src/vehicle/vehicle_spec_vsct.cpp`

## Relocation verification

measured · `7c5b6d8d` · verifier v4

A failed field takes precedence over an unproven one. Verified functions have neither. The verifier follows each named vtable at its PE address. The dashboard also counts failures from other table names at that address. Shared vtable slots count once. The code-only columns exclude table slots. Review flags can overlap any outcome.

| Outcome | Dashboard functions | Dashboard bytes | Verifier functions | Verifier bytes | Code-only functions | Code-only bytes |
|---|---:|---:|---:|---:|---:|---:|
| verified | 2,470 | 196,493 | 2,470 | 196,493 | 2,579 | 204,131 |
| unproven | 633 | 73,721 | 650 | 75,542 | 692 | 78,871 |
| failed | 404 | 32,951 | 387 | 31,130 | 236 | 20,163 |
| unknown | 0 | 0 | 0 | 0 | 0 | 0 |

**Relocation-verified coverage** · 13.5402% of native functions and 4.7725% by matched span. 820 verified functions have no relocation fields. 140 symbols have contradictory bindings (38 in code). 0 failed literal or constant checks.

13,978 observations cover 13,948 COFF fields at 13,735 distinct PE addresses. Several providers can share an address, and one COFF field can appear at several addresses.

| Observations | Verified | Unproven | Failed |
|---|---:|---:|---:|
| Annotated code | 10,290 | 1,852 | 289 |
| Additional slots | 199 | 729 | 619 |
| Total | 10,489 | 2,581 | 908 |

## CI and link readiness

measured · `7c5b6d8d`

**105 / 105 TUs compiled (100.00%)** · 242 / 242 standalone headers · 9 `/W3` warnings (0 in headers).

**Link probe failed** · 0 LNK2005 symbols (0 strong duplicates, 0 COMDAT mismatches). The probe omits libraries and an entry point. The linker reported 2,617 unresolved externals. COFF identified 2,617 distinct names across 3,453 file/name pairs.

| Unresolved COFF names | Count |
|---|---:|
| Landed VA mismatch | 42 |
| Unmatched native | 2,156 |
| Expected CRT / Win32 / middleware | 284 |
| Synthetic | 135 |


## Regressions

**Unknown** · Supply `--prev-dashboard previous/dashboard.json` to compare snapshots.

## Native bands

| Band | Area | Functions | Left | Func % | Span B | Left | Span % | Mean B |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| TU-01 | Core Bootstrap & Engine Singleton | 37 / 412 | 375 | 8.98% | 2,160 / 48,818 | 46,658 | 4.42% | 58.4 |
| TU-02 | Native AI, Pathfinder & Behaviour Trees | 87 / 1,154 | 1,067 | 7.54% | 7,998 / 405,797 | 397,799 | 1.97% | 91.9 |
| TU-03 | Resource & Spool Chunk Providers | 180 / 576 | 396 | 31.25% | 14,784 / 97,951 | 83,167 | 15.09% | 82.1 |
| TU-04 | GameNetwork Bridge (Kiev Game Layer) | 143 / 1,997 | 1,854 | 7.16% | 12,672 / 313,797 | 301,125 | 4.04% | 88.6 |
| TU-05 | ProfileManager & Save Serialization | 141 / 304 | 163 | 46.38% | 16,348 / 64,342 | 47,994 | 25.41% | 115.9 |
| TU-06 | ParticleSystem, Explosions & Terrain Markers | 46 / 246 | 200 | 18.70% | 4,419 / 103,140 | 98,721 | 4.28% | 96.1 |
| TU-07 | Simulation 120 Hz Core, Audio Bridge & Characters | 96 / 758 | 662 | 12.66% | 8,743 / 137,147 | 128,404 | 6.37% | 91.1 |
| TU-08 | Cockpit, Occupant Pose & In-Car Animation | 48 / 334 | 286 | 14.37% | 4,883 / 112,078 | 107,195 | 4.36% | 101.7 |
| TU-09 | World Streaming, PropSystem, FrameUpdate & Spooler | 180 / 732 | 552 | 24.59% | 15,195 / 143,417 | 128,222 | 10.60% | 84.4 |
| TU-10 | Camera System, Transitions & Shift Render Config | 77 / 702 | 625 | 10.97% | 4,800 / 183,184 | 178,384 | 2.62% | 62.3 |
| TU-11 | Lua Script Host & Engine Bridge | 47 / 50 | 3 | 94.00% | 4,398 / 17,283 | 12,885 | 25.45% | 93.6 |
| TU-13 | Lua Reflection Registrar & API Wrappers | 191 / 1,263 | 1,072 | 15.12% | 23,089 / 207,242 | 184,153 | 11.14% | 120.9 |
| TU-14 | ActiveVehicles, World LOD & Shift Renderer | 48 / 612 | 564 | 7.84% | 5,331 / 196,158 | 190,827 | 2.72% | 111.1 |
| TU-15 | Frontend UI, HUD, Garage/Shop & MmDk Bridge | 332 / 1,342 | 1,010 | 24.74% | 24,745 / 276,682 | 251,937 | 8.94% | 74.5 |
| TU-16 | OneShotSound, Speech & CommentaryManager | 186 / 315 | 129 | 59.05% | 16,518 / 50,185 | 33,667 | 32.91% | 88.8 |
| TU-17 | Native Replay Engine (Stream v0x25) | 190 / 533 | 343 | 35.65% | 15,222 / 108,045 | 92,823 | 14.09% | 80.1 |
| TU-18 | MinimapManager, PIP & Civilian Traffic | 189 / 350 | 161 | 54.00% | 16,117 / 131,455 | 115,338 | 12.26% | 85.3 |
| TU-19 | ScoringSystem, PlayerGamePlay & Pause/SimTime | 138 / 419 | 281 | 32.94% | 10,725 / 81,422 | 70,697 | 13.17% | 77.7 |
| TU-20 | SNO/SNV Replication, PlayerVehicleMgr & Abilities | 96 / 317 | 221 | 30.28% | 7,461 / 43,754 | 36,293 | 17.05% | 77.7 |
| TU-21 | Shift / Zap Core Subsystem | 269 / 383 | 114 | 70.23% | 21,810 / 99,640 | 77,830 | 21.89% | 81.1 |
| TU-22 | CityLock, RouteArrows, OnlineRace & RadiusCallbacks | 92 / 505 | 413 | 18.22% | 6,943 / 106,266 | 99,323 | 6.53% | 75.5 |
| TU-23 | Felony / Chase / Getaway & World Markers | 76 / 684 | 608 | 11.11% | 5,687 / 162,441 | 156,754 | 3.50% | 74.8 |
| TU-24 | CutsceneDirector, PartyBus UI & EvidenceBoard | 135 / 704 | 569 | 19.18% | 11,927 / 124,444 | 112,517 | 9.58% | 88.3 |
| TU-25 | Audio/Bink/Input Managers & MainLoop FrameScheduler | 93 / 544 | 451 | 17.10% | 6,364 / 76,215 | 69,851 | 8.35% | 68.4 |
| TU-26 | ClassFactory, InputActionMap & Vehicle Physics Core | 43 / 950 | 907 | 4.53% | 3,292 / 338,298 | 335,006 | 0.97% | 76.6 |
| TU-27 | VehicleManager, GameVehicle Core & VehicleSwapMgr | 126 / 770 | 644 | 16.36% | 10,133 / 169,355 | 159,222 | 5.98% | 80.4 |
| TU-28 | Archive/Chunk Streamer, Demo, Atlas & Utilities | 89 / 531 | 442 | 16.76% | 8,126 / 174,574 | 166,448 | 4.65% | 91.3 |
| TU-35 | Low-Level D3D9 Renderer & Graphics Resource Pools | 132 / 755 | 623 | 17.48% | 13,275 / 144,044 | 130,769 | 9.22% | 100.6 |

## Estimated remaining difficulty by native subsystem

Heuristic points = (remaining functions + remaining bytes / 256) × (1 + mean remaining bytes / 512) + 2 per unmatched indexed function ≥ 512 B. Without an index the large-function term is unknown and omitted. Control flow, EH and SIMD complexity are unknown. Atlas bands define the subsystem denominators. Source folders have no measured remaining totals.

| Band | Subsystem | Functions left | Bytes left | Mean left (B) | ≥ 512 B | Heuristic points |
|---|---|---:|---:|---:|---:|---:|
| TU-01 | Core Bootstrap & Engine Singleton | 375 | 46,658 | 124.42 | 6 | 704.68 |
| TU-02 | Native AI, Pathfinder & Behaviour Trees | 1,067 | 397,799 | 372.82 | 188 | 4,905.35 |
| TU-03 | Resource & Spool Chunk Providers | 396 | 83,167 | 210.02 | 31 | 1,078.57 |
| TU-04 | GameNetwork Bridge (Kiev Game Layer) | 1,854 | 301,125 | 162.42 | 82 | 4,155.55 |
| TU-05 | ProfileManager & Save Serialization | 163 | 47,994 | 294.44 | 21 | 594.03 |
| TU-06 | ParticleSystem, Explosions & Terrain Markers | 200 | 98,721 | 493.61 | 52 | 1,254.22 |
| TU-07 | Simulation 120 Hz Core, Audio Bridge & Characters | 662 | 128,404 | 193.96 | 38 | 1,680.38 |
| TU-08 | Cockpit, Occupant Pose & In-Car Animation | 286 | 107,195 | 374.81 | 54 | 1,328.63 |
| TU-09 | World Streaming, PropSystem, FrameUpdate & Spooler | 552 | 128,222 | 232.29 | 59 | 1,648.54 |
| TU-10 | Camera System, Transitions & Shift Render Config | 625 | 178,384 | 285.41 | 95 | 2,248.66 |
| TU-11 | Lua Script Host & Engine Bridge | 3 | 12,885 | 4295.00 | 3 | 506.72 |
| TU-13 | Lua Reflection Registrar & API Wrappers | 1,072 | 184,153 | 171.78 | 43 | 2,478.37 |
| TU-14 | ActiveVehicles, World LOD & Shift Renderer | 564 | 190,827 | 338.35 | 78 | 2,330.72 |
| TU-15 | Frontend UI, HUD, Garage/Shop & MmDk Bridge | 1,010 | 251,937 | 249.44 | 120 | 3,205.65 |
| TU-16 | OneShotSound, Speech & CommentaryManager | 129 | 33,667 | 260.98 | 18 | 429.30 |
| TU-17 | Native Replay Engine (Stream v0x25) | 343 | 92,823 | 270.62 | 43 | 1,164.53 |
| TU-18 | MinimapManager, PIP & Civilian Traffic | 161 | 115,338 | 716.39 | 67 | 1,601.20 |
| TU-19 | ScoringSystem, PlayerGamePlay & Pause/SimTime | 281 | 70,697 | 251.59 | 29 | 888.94 |
| TU-20 | SNO/SNV Replication, PlayerVehicleMgr & Abilities | 221 | 36,293 | 164.22 | 16 | 511.13 |
| TU-21 | Shift / Zap Core Subsystem | 114 | 77,830 | 682.72 | 55 | 1,085.43 |
| TU-22 | CityLock, RouteArrows, OnlineRace & RadiusCallbacks | 413 | 99,323 | 240.49 | 53 | 1,283.21 |
| TU-23 | Felony / Chase / Getaway & World Markers | 608 | 156,754 | 257.82 | 70 | 1,974.82 |
| TU-24 | CutsceneDirector, PartyBus UI & EvidenceBoard | 569 | 112,517 | 197.75 | 50 | 1,498.03 |
| TU-25 | Audio/Bink/Input Managers & MainLoop FrameScheduler | 451 | 69,851 | 154.88 | 31 | 1,004.82 |
| TU-26 | ClassFactory, InputActionMap & Vehicle Physics Core | 907 | 335,006 | 369.36 | 149 | 4,111.96 |
| TU-27 | VehicleManager, GameVehicle Core & VehicleSwapMgr | 644 | 159,222 | 247.24 | 65 | 2,007.28 |
| TU-28 | Archive/Chunk Streamer, Demo, Atlas & Utilities | 442 | 166,448 | 376.58 | 87 | 2,069.50 |
| TU-35 | Low-Level D3D9 Renderer & Graphics Resource Pools | 623 | 130,769 | 209.90 | 60 | 1,718.64 |

## Largest matches and next clusters

Candidate windows span 4 KiB and exclude tracked VAs. Indexed windows rank by the number of functions up to 256 B, then total bytes. With symbols alone they rank by entry count. These are leads for review.

| Band | Largest landed functions | Candidates by address window |
|---|---|---|
| TU-01 | `GearStringHashMap_Erase` (174 B)<br>`GearString_Equals` (114 B)<br>`GearDeviceEventListeners_Invoke` (113 B) | `0x00408000–0x00408F70` · 55 funcs · `Gear_InterfaceTrampoline_Vt0C`<br>`0x00407000–0x00407FE0` · 42 funcs · `Gear_StrLen` |
| TU-02 | `VehicleSpec_ComputeCollisionBoxHalfExtents` (234 B)<br>`AITrajectoryHistory_Ctor` (216 B)<br>`AIVehicleController_FindPredefinedRouteJoinNode` (210 B) | `0x00468080–0x00468FE0` · 45 funcs · `AIBTSequence_GetName`<br>`0x00469000–0x00469F80` · 30 funcs · `ActiveLifeBehaviour_OnComplete` |
| TU-03 | `PropLuaWatchManager_RemoveWatchByCallbackAndHandle` (244 B)<br>`PropLuaWatchManager_RemoveWatchByCallbackAndContext` (234 B)<br>`SpeechChunkProvider_LoadBank` (216 B) | `0x00493120–0x00493FF0` · 42 funcs · `NetVehicleHistoryMap_EqualRange`<br>`0x004980F0–0x00498FC0` · 32 funcs · `FrontEndSplashController_Create` |
| TU-04 | `OnlineError_GetBodyStringId` (300 B)<br>`OnlineSessionBaseManager_FinishCancelMatchmaking` (248 B)<br>`OnlineAccessDialog_OpenConnectingAscii` (244 B) | `0x004AE000–0x004AEDF0` · 51 funcs · `HermesVectorU32_PushBackThunk`<br>`0x004EC080–0x004ECE90` · 51 funcs · `OnlinePlayerManagerBase_Construct` |
| TU-05 | `InputControlSet_RemapKeyGlyph_French` (322 B)<br>`InputControlSet_LocalizeKeyEntry` (308 B)<br>`Std_AdjustHeap_DynamicLightEntry` (260 B) | `0x00509160–0x00509E80` · 27 funcs · `ProfileStats_SubBlock0A9C_Init`<br>`0x005071D0–0x00507FE0` · 24 funcs · `PlatformUserService_RegisterListener` |
| TU-06 | `VehicleExplosionManager_UpdateLights` (220 B)<br>`BlastCloudSlot_ApplyDirtyDesc` (215 B)<br>`BlastCloudManager_AttachToVehicle` (207 B) | `0x00530000–0x00530F50` · 18 funcs · `SkidmarkPriorityPair_QuickSelect`<br>`0x0051E230–0x0051EF90` · 16 funcs · `thunk_BlastCloudManager_Tick120Hz` |
| TU-07 | `SoundAmbienceOverrideService_LoadZoneTable` (216 B)<br>`VehicleShadowManager_SubmitRenderables` (205 B)<br>`SoundAbilityAudioService_OnCameraModeChanged` (187 B) | `0x0053D190–0x0053DFF0` · 37 funcs · `Sound_EnterAudioState`<br>`0x00543050–0x00543E30` · 30 funcs · `Music_Skip` |
| TU-08 | `VehicleOccupant_AddImpactForce` (211 B)<br>`PropFragmentManager_SpawnBallisticFragment` (197 B)<br>`PropFragmentManager_SpawnPhysicsFragment` (190 B) | `0x00571010–0x00571FB0` · 37 funcs · `VehicleOccupantUpdateChannel_PrepareActiveSlice`<br>`0x00570110–0x00570F60` · 23 funcs · `CharSchedPoolD8_Alloc` |
| TU-09 | `PropFragmentManager_Construct` (226 B)<br>`CollisionSeverityTracker_QueryTier` (220 B)<br>`RuntimeProp_BuildRenderSubmission` (218 B) | `0x005A8030–0x005A8F20` · 34 funcs · `VehicleLodSlot_UnloadInteriorLod`<br>`0x00599000–0x00599FC0` · 30 funcs · `AsyncSpoolJobManager_ReturnJobToIdle` |
| TU-10 | `CameraController_RegisterOrReplaceCamera` (210 B)<br>`CameraSceneManager_SetTrackingTargets` (197 B)<br>`CameraController_dtor` (160 B) | `0x005C6030–0x005C6F50` · 35 funcs · `ICamFlyToState_Reset`<br>`0x005DF030–0x005DFFF0` · 28 funcs · `PostProcessOverrideMap_AllocNode` |
| TU-11 | `Lua_GetMatrixFieldFromStackKey` (217 B)<br>`Lua_GetMatrixFieldTransposedFromStackKey` (217 B)<br>`Lua_SetMatrixAtIndex` (204 B) | `0x005E47A0–0x005E4C70` · 2 funcs · `CallLuaFunction`<br>`0x005E69C0–0x005E69C0` · 1 funcs · `Lua_UnregisterAllLibraries` |
| TU-13 | `LuaProp_Marker_SetAnimationType` (268 B)<br>`LuaWrap_Marker_AttachVehicle` (256 B)<br>`LuaProp_Marker_SetGameVehicle` (256 B) | `0x00620040–0x00620FB0` · 34 funcs · `LuaWrap_particleSystem_Get_particleSizeVariance`<br>`0x00621030–0x00621FA0` · 34 funcs · `LuaWrap_particleSystem_Get_restLength` |
| TU-14 | `Lua_Garages_SetRewards` (214 B)<br>`Lua_FelonyVehicleSpawnManager_AddModelType` (192 B)<br>`FelonyChaseSettings_ParseLuaTable` (185 B) | `0x0068D0B0–0x0068DFC0` · 26 funcs · `ActiveVehicles_OnRemoteVehiclesReceived`<br>`0x006B23D0–0x006B2F70` · 24 funcs · `ImposterCard_Dtor` |
| TU-15 | `FrontEndMenuController_OnMenuLoaded` (260 B)<br>`FrontendMenuManager_Destruct` (259 B)<br>`MultiplayerHUD_SyncDirtyPlayerNameplates` (250 B) | `0x0071A150–0x0071AF90` · 43 funcs · `InputActionMap_IsActionJustPressed`<br>`0x006D9100–0x006D9F70` · 40 funcs · `PauseMapHashTable_FindOrInsert` |
| TU-16 | `CommentaryManager_Ctor` (889 B)<br>`SpeechManager_Update` (251 B)<br>`SpeechManager_Initialize` (243 B) | `0x00736080–0x00736F40` · 36 funcs · `CharacterOccupantModelMgr_RecordRecentVoiceId`<br>`0x00737080–0x00737FA0` · 22 funcs · `Comdat_GetFloatAtOffset04` |
| TU-17 | `FilmDirectorUI_CycleShotCameraMode` (249 B)<br>`FilmDirectorUI_EnterState1_Preview` (245 B)<br>`FilmDirectorUI_EnterState10_ResizeShot` (241 B) | `0x0073D340–0x0073DF60` · 27 funcs · `ReplayVec3_Assign`<br>`0x0073F050–0x0073FEB0` · 23 funcs · `ReplayDirectorTrack_DeserializeFromHeader` |
| TU-18 | `RoadDirPair_IntroSort` (257 B)<br>`TrafficRoad_IsOneWayOrDivided` (241 B)<br>`CivilianTrafficManager_EvaluateSlotTransform` (233 B) | `0x0077B2E0–0x0077BF40` · 25 funcs · `TrafficVehiclePool_ClearAll`<br>`0x0077A160–0x0077ADA0` · 14 funcs · `CivilianTrafficManager_IsLaneTrackStopped` |
| TU-19 | `StuntManeuverScoring_Construct` (219 B)<br>`EvidenceBoardFlowState_BeginLoadBoard` (216 B)<br>`PlayerGamePlay_OnPlayerLeft` (212 B) | `0x0078B1C0–0x0078BFC0` · 47 funcs · `OvertakingVehicleList_PushBack`<br>`0x007870E0–0x00787DC0` · 35 funcs · `OnlinePlayerManagerBase_ScalarDeletingDestructor_007870E0` |
| TU-20 | `TrafficEventNetObj_GetPosition` (201 B)<br>`SNV_SetIsLocal` (197 B)<br>`NetworkEventMgr_DeleteEvent` (188 B) | `0x007AD2E0–0x007ADFE0` · 41 funcs · `ZapEventDispatcher_Construct`<br>`0x007A5360–0x007A5FF0` · 26 funcs · `SNVMgr_NotifyCollisionEvent` |
| TU-21 | `PlayerZapTransition_Dispatch` (320 B)<br>`ZapAttackController_UpdateBeingAttackedSound` (312 B)<br>`PlayerZapState_StepRequestedLevelDown` (309 B) | `0x007C12E0–0x007C1F40` · 6 funcs · `PlayerZapTransition_CreateSimpleEnterLevel0Task`<br>`0x007B0090–0x007B09C0` · 4 funcs · `ZapAutoPilot_ResolveDirectionToTargetVehicle` |
| TU-22 | `CityLockManager_ShutdownActiveBarriers` (199 B)<br>`CityLockManager_ClearActiveBarriers` (199 B)<br>`RouteArrowsManager_SetTargetVehicle` (191 B) | `0x007DF2F0–0x007DFE20` · 25 funcs · `OnlineRaceManager_PlayerCrossedFinishLine`<br>`0x007D7440–0x007D7F60` · 24 funcs · `GameplayTracking_OnDrivingCollision_Thunk` |
| TU-23 | `TrafficEventLocationSpawner_Update` (204 B)<br>`PlayerAnalysisChannel_CopyConstruct` (189 B)<br>`selfRightVehicleList_addTableOfVehicles` (186 B) | `0x008140B0–0x00814F80` · 33 funcs · `MinimapMarkerManager_Destruct`<br>`0x00815010–0x00815FC0` · 32 funcs · `MarkerManager_IsWorldMarkerVisible` |
| TU-24 | `CutsceneMovieTrack_OpenMovie` (244 B)<br>`CutsceneDirector_RegisterLoadedScene` (243 B)<br>`CutsceneMovieTrack_Construct` (242 B) | `0x00831170–0x00831FE0` · 53 funcs · `CutsceneCoronaTrack_ScalarDeletingDtor`<br>`0x00835080–0x00835FA0` · 36 funcs · `OnlineSimpleConfirmDialogClient_Ctor` |
| TU-25 | `AudioEmitter_UpdateListenerDistanceAndDoppler` (200 B)<br>`WwiseMotion_SetPlayerVibrationEnabled` (186 B)<br>`ChunkSoundBank_LoadFromChunk` (185 B) | `0x0084E010–0x0084EFF0` · 49 funcs · `WwiseFileLayer_InitHook_Noop`<br>`0x0085A190–0x0085AF90` · 37 funcs · `FilePaths_SetRootDir` |
| TU-26 | `CVehicleSpecification_GetCameraLookOffset` (223 B)<br>`CVehicleSpecification_FindPartTransformAndShape` (210 B)<br>`CVehicleSpecification_ExtractAttachmentTransform` (199 B) | `0x0086B000–0x0086BFA0` · 38 funcs · `VehicleDynamicsSnapshot_SetThrottleInput`<br>`0x0086A070–0x0086AFE0` · 37 funcs · `ObjectPool_Create` |
| TU-27 | `GameVehicle_SetWorldMatrix` (211 B)<br>`GameVehicle_ClearTrail` (205 B)<br>`GameVehicle_SetSiren` (195 B) | `0x008CE010–0x008CEF70` · 62 funcs · `GameVehicle_IsPanelClosePendingForDemotion`<br>`0x008CD090–0x008CDFE0` · 52 funcs · `ProximityVehicleFocusTracker_UpdateFocusPos` |
| TU-28 | `VehicleSimulationArbiter_AddVehicleTargetAnchor` (242 B)<br>`VehicleTrajectoryBuffer_SampleFiniteDiffVelocityAtTime` (198 B)<br>`LaneTrackDataService_FlushDeferredFrees` (196 B) | `0x008FB080–0x008FBF30` · 29 funcs · `FileLayer_WaitWhileBusy`<br>`0x00907010–0x00907DE0` · 27 funcs · `RoadSegment_GetLanesBegin` |
| TU-35 | `ShaderParamBlock_DeepCopy` (259 B)<br>`GraphicsManager_CreateTexture2DWithFormat` (248 B)<br>`ShaderParamBlock_AddFloatArrayCopy` (242 B) | `0x00BB8070–0x00BB8FF0` · 48 funcs · `GpuQueryTracker_Construct`<br>`0x00BAF020–0x00BAFFF0` · 42 funcs · `FrameArena_SetOverride` |

## Subsystems and translation units

Counts show `SIZE` annotations and C++ token occurrences in source files. Log references point to lines in [REMATCH.md](../docs/REMATCH.md).

| Subsystem / source | Functions | Bytes | SIZE | volatile | _ReadWriteBarrier | noinline | Log |
|---|---:|---:|---:|---:|---:|---:|---|
| **ai** | 87 | 7,998 | 2 | 5 | 5 | 0 |  |
| `ai_path_manager_stuck.cpp` | 41 | 3,867 | 2 | 1 | 0 | 0 | [91](../docs/REMATCH.md#L91), [110](../docs/REMATCH.md#L110), [191](../docs/REMATCH.md#L191), [222](../docs/REMATCH.md#L222), [265](../docs/REMATCH.md#L265), [275](../docs/REMATCH.md#L275) |
| `ai_vehicle_pathfinder.cpp` | 46 | 4,131 | 0 | 4 | 5 | 0 | [71](../docs/REMATCH.md#L71), [127](../docs/REMATCH.md#L127), [188](../docs/REMATCH.md#L188), [204](../docs/REMATCH.md#L204), [229](../docs/REMATCH.md#L229), [253](../docs/REMATCH.md#L253), [275](../docs/REMATCH.md#L275), [276](../docs/REMATCH.md#L276), [292](../docs/REMATCH.md#L292), [324](../docs/REMATCH.md#L324) |
| **audio** | 278 | 22,789 | 15 | 3 | 4 | 1 |  |
| `audio_manager.cpp` | 45 | 2,946 | 1 | 0 | 0 | 0 | [35](../docs/REMATCH.md#L35), [124](../docs/REMATCH.md#L124), [198](../docs/REMATCH.md#L198), [245](../docs/REMATCH.md#L245) |
| `audio_subsystems.cpp` | 49 | 3,649 | 2 | 2 | 0 | 1 | [45](../docs/REMATCH.md#L45), [180](../docs/REMATCH.md#L180), [199](../docs/REMATCH.md#L199), [299](../docs/REMATCH.md#L299) |
| `commentary_event_accessors.cpp` | 5 | 103 | 0 | 0 | 0 | 0 | [157](../docs/REMATCH.md#L157), [202](../docs/REMATCH.md#L202) |
| `commentary_manager_core.cpp` | 42 | 3,439 | 3 | 1 | 0 | 0 | [93](../docs/REMATCH.md#L93), [218](../docs/REMATCH.md#L218), [261](../docs/REMATCH.md#L261), [273](../docs/REMATCH.md#L273), [295](../docs/REMATCH.md#L295), [300](../docs/REMATCH.md#L300) |
| `dialogs_leaderboard_oneshot.cpp` | 45 | 4,369 | 5 | 0 | 2 | 0 | [74](../docs/REMATCH.md#L74), [129](../docs/REMATCH.md#L129), [232](../docs/REMATCH.md#L232), [253](../docs/REMATCH.md#L253), [312](../docs/REMATCH.md#L312) |
| `sim120hz_audio_bridge.cpp` | 47 | 3,663 | 2 | 0 | 0 | 0 | [67](../docs/REMATCH.md#L67), [211](../docs/REMATCH.md#L211), [268](../docs/REMATCH.md#L268), [303](../docs/REMATCH.md#L303) |
| `speech_particle_commentary.cpp` | 45 | 4,620 | 2 | 0 | 2 | 0 | [84](../docs/REMATCH.md#L84), [195](../docs/REMATCH.md#L195), [205](../docs/REMATCH.md#L205), [217](../docs/REMATCH.md#L217), [273](../docs/REMATCH.md#L273), [278](../docs/REMATCH.md#L278) |
| **camera** | 77 | 4,800 | 1 | 0 | 0 | 0 |  |
| `camera.cpp` | 14 | 327 | 0 | 0 | 0 | 0 | [62](../docs/REMATCH.md#L62) |
| `camera_controller_scene.cpp` | 42 | 2,669 | 1 | 0 | 0 | 0 | [48](../docs/REMATCH.md#L48), [309](../docs/REMATCH.md#L309) |
| `camera_scene_cross_tu.cpp` | 2 | 176 | 0 | 0 | 0 | 0 | [48](../docs/REMATCH.md#L48) |
| `camera_system.cpp` | 19 | 1,628 | 0 | 0 | 0 | 0 | [62](../docs/REMATCH.md#L62), [314](../docs/REMATCH.md#L314) |
| **citylock** | 92 | 6,943 | 3 | 3 | 0 | 0 |  |
| `citylock_active_barrier.cpp` | 1 | 17 | 0 | 0 | 0 | 0 | [178](../docs/REMATCH.md#L178) |
| `citylock_barrier_builder.cpp` | 1 | 38 | 0 | 0 | 0 | 0 | [166](../docs/REMATCH.md#L166) |
| `citylock_barriers.cpp` | 43 | 3,582 | 0 | 0 | 0 | 0 | [39](../docs/REMATCH.md#L39), [226](../docs/REMATCH.md#L226), [279](../docs/REMATCH.md#L279), [315](../docs/REMATCH.md#L315) |
| `route_arrow_array.cpp` | 2 | 182 | 0 | 0 | 0 | 0 | [146](../docs/REMATCH.md#L146) |
| `route_arrows_tracking.cpp` | 45 | 3,124 | 3 | 3 | 0 | 0 | [46](../docs/REMATCH.md#L46), [205](../docs/REMATCH.md#L205), [308](../docs/REMATCH.md#L308) |
| **cockpit** | 47 | 4,857 | 8 | 0 | 0 | 0 |  |
| `cockpit_occupant.cpp` | 45 | 4,855 | 8 | 0 | 0 | 0 | [49](../docs/REMATCH.md#L49), [168](../docs/REMATCH.md#L168), [170](../docs/REMATCH.md#L170) |
| `pedestrian_accessories.cpp` | 2 | 2 | 0 | 0 | 0 | 0 | [183](../docs/REMATCH.md#L183) |
| **core** | 89 | 7,458 | 3 | 0 | 1 | 13 |  |
| `calibration_core.cpp` | 4 | 276 | 0 | 0 | 0 | 0 | [285](../docs/REMATCH.md#L285) |
| `gear_core.cpp` | 37 | 2,160 | 0 | 0 | 0 | 11 | [59](../docs/REMATCH.md#L59), [109](../docs/REMATCH.md#L109) |
| `vehicle_shadow_engine_slots.cpp` | 48 | 5,022 | 3 | 0 | 1 | 2 | [56](../docs/REMATCH.md#L56), [174](../docs/REMATCH.md#L174), [181](../docs/REMATCH.md#L181), [304](../docs/REMATCH.md#L304) |
| **cutscene** | 135 | 11,927 | 7 | 1 | 4 | 14 |  |
| `cutscene_director_audio.cpp` | 44 | 4,433 | 4 | 1 | 1 | 7 | [88](../docs/REMATCH.md#L88), [115](../docs/REMATCH.md#L115), [240](../docs/REMATCH.md#L240), [303](../docs/REMATCH.md#L303), [310](../docs/REMATCH.md#L310) |
| `cutscene_track_core.cpp` | 44 | 3,047 | 2 | 0 | 0 | 3 | [65](../docs/REMATCH.md#L65), [114](../docs/REMATCH.md#L114) |
| `cutscene_track_types.cpp` | 47 | 4,447 | 1 | 0 | 3 | 4 | [98](../docs/REMATCH.md#L98), [133](../docs/REMATCH.md#L133), [274](../docs/REMATCH.md#L274), [293](../docs/REMATCH.md#L293) |
| **fx** | 87 | 8,981 | 1 | 0 | 1 | 18 |  |
| `dynamic_light_pool.cpp` | 41 | 4,562 | 1 | 0 | 0 | 18 | [52](../docs/REMATCH.md#L52), [154](../docs/REMATCH.md#L154) |
| `particle_explosions.cpp` | 46 | 4,419 | 0 | 0 | 1 | 0 | [50](../docs/REMATCH.md#L50), [111](../docs/REMATCH.md#L111), [128](../docs/REMATCH.md#L128), [158](../docs/REMATCH.md#L158), [175](../docs/REMATCH.md#L175), [210](../docs/REMATCH.md#L210) |
| **lua** | 286 | 32,818 | 4 | 1 | 3 | 4 |  |
| `lua_host.cpp` | 47 | 4,398 | 0 | 0 | 0 | 1 | [36](../docs/REMATCH.md#L36), [171](../docs/REMATCH.md#L171) |
| `lua_markers_props.cpp` | 48 | 5,722 | 4 | 1 | 0 | 2 | [70](../docs/REMATCH.md#L70), [125](../docs/REMATCH.md#L125), [159](../docs/REMATCH.md#L159) |
| `lua_modules_felony_shop.cpp` | 48 | 5,331 | 0 | 0 | 0 | 1 | [54](../docs/REMATCH.md#L54), [125](../docs/REMATCH.md#L125) |
| `lua_race_atlas_modules.cpp` | 48 | 6,587 | 0 | 0 | 0 | 0 | [100](../docs/REMATCH.md#L100) |
| `lua_spawn_routes_modules.cpp` | 48 | 5,208 | 0 | 0 | 3 | 0 | [89](../docs/REMATCH.md#L89) |
| `lua_spool_props_modules.cpp` | 47 | 5,572 | 0 | 0 | 0 | 0 | [81](../docs/REMATCH.md#L81) |
| **minimap** | 189 | 16,117 | 12 | 2 | 1 | 14 |  |
| `minimap_mspace.cpp` | 45 | 3,185 | 1 | 1 | 0 | 2 | [61](../docs/REMATCH.md#L61), [148](../docs/REMATCH.md#L148), [244](../docs/REMATCH.md#L244) |
| `pip_civilian_traffic.cpp` | 48 | 4,399 | 5 | 0 | 0 | 0 | [87](../docs/REMATCH.md#L87), [192](../docs/REMATCH.md#L192), [214](../docs/REMATCH.md#L214), [234](../docs/REMATCH.md#L234), [266](../docs/REMATCH.md#L266), [282](../docs/REMATCH.md#L282), [295](../docs/REMATCH.md#L295) |
| `traffic_lane_movie.cpp` | 48 | 3,148 | 1 | 1 | 1 | 0 | [75](../docs/REMATCH.md#L75), [235](../docs/REMATCH.md#L235), [238](../docs/REMATCH.md#L238), [266](../docs/REMATCH.md#L266), [287](../docs/REMATCH.md#L287), [300](../docs/REMATCH.md#L300) |
| `traffic_road_selector.cpp` | 48 | 5,385 | 5 | 0 | 0 | 12 | [95](../docs/REMATCH.md#L95), [206](../docs/REMATCH.md#L206), [231](../docs/REMATCH.md#L231), [236](../docs/REMATCH.md#L236), [250](../docs/REMATCH.md#L250), [253](../docs/REMATCH.md#L253), [259](../docs/REMATCH.md#L259), [261](../docs/REMATCH.md#L261), [282](../docs/REMATCH.md#L282) |
| **network** | 240 | 20,297 | 25 | 7 | 3 | 11 |  |
| `mood_loading_online_error.cpp` | 48 | 4,898 | 6 | 0 | 0 | 11 | [73](../docs/REMATCH.md#L73), [108](../docs/REMATCH.md#L108), [197](../docs/REMATCH.md#L197), [219](../docs/REMATCH.md#L219), [237](../docs/REMATCH.md#L237), [247](../docs/REMATCH.md#L247), [322](../docs/REMATCH.md#L322) |
| `network_event_sno.cpp` | 42 | 3,853 | 3 | 3 | 0 | 0 | [57](../docs/REMATCH.md#L57), [160](../docs/REMATCH.md#L160) |
| `online_session_base.cpp` | 48 | 3,372 | 1 | 2 | 2 | 0 | [99](../docs/REMATCH.md#L99), [260](../docs/REMATCH.md#L260), [269](../docs/REMATCH.md#L269), [281](../docs/REMATCH.md#L281), [320](../docs/REMATCH.md#L320) |
| `orbit_string_online_access.cpp` | 48 | 4,566 | 13 | 1 | 1 | 0 | [86](../docs/REMATCH.md#L86), [130](../docs/REMATCH.md#L130), [152](../docs/REMATCH.md#L152), [163](../docs/REMATCH.md#L163), [186](../docs/REMATCH.md#L186), [313](../docs/REMATCH.md#L313), [320](../docs/REMATCH.md#L320) |
| `sno_snv_managers.cpp` | 50 | 3,531 | 2 | 1 | 0 | 0 | [66](../docs/REMATCH.md#L66), [288](../docs/REMATCH.md#L288), [294](../docs/REMATCH.md#L294) |
| `snv_vehicle.cpp` | 1 | 12 | 0 | 0 | 0 | 0 | [144](../docs/REMATCH.md#L144) |
| `traffic_event_ids.cpp` | 3 | 65 | 0 | 0 | 0 | 0 | [143](../docs/REMATCH.md#L143) |
| **profile** | 99 | 11,705 | 13 | 0 | 0 | 0 |  |
| `input_control_sets.cpp` | 33 | 4,830 | 13 | 0 | 0 | 0 | [103](../docs/REMATCH.md#L103), [106](../docs/REMATCH.md#L106), [246](../docs/REMATCH.md#L246), [256](../docs/REMATCH.md#L256), [296](../docs/REMATCH.md#L296) |
| `profile_ext.cpp` | 42 | 4,519 | 0 | 0 | 0 | 0 | [35](../docs/REMATCH.md#L35), [38](../docs/REMATCH.md#L38), [151](../docs/REMATCH.md#L151), [187](../docs/REMATCH.md#L187), [200](../docs/REMATCH.md#L200), [203](../docs/REMATCH.md#L203), [208](../docs/REMATCH.md#L208), [209](../docs/REMATCH.md#L209), [228](../docs/REMATCH.md#L228), [299](../docs/REMATCH.md#L299) |
| `profile_manager.cpp` | 24 | 2,356 | 0 | 0 | 0 | 0 | [239](../docs/REMATCH.md#L239), [285](../docs/REMATCH.md#L285) |
| **render** | 175 | 16,277 | 10 | 13 | 10 | 21 |  |
| `graphics_manager_core.cpp` | 48 | 3,827 | 4 | 5 | 5 | 0 | [77](../docs/REMATCH.md#L77), [131](../docs/REMATCH.md#L131), [263](../docs/REMATCH.md#L263) |
| `graphics_resource_mgr.cpp` | 41 | 5,302 | 5 | 2 | 4 | 20 | [92](../docs/REMATCH.md#L92), [134](../docs/REMATCH.md#L134), [204](../docs/REMATCH.md#L204), [224](../docs/REMATCH.md#L224), [243](../docs/REMATCH.md#L243) |
| `renderer_math_params.cpp` | 43 | 4,146 | 1 | 6 | 0 | 1 | [68](../docs/REMATCH.md#L68), [131](../docs/REMATCH.md#L131), [316](../docs/REMATCH.md#L316) |
| `scene_render_view.cpp` | 43 | 3,002 | 0 | 0 | 1 | 0 | [76](../docs/REMATCH.md#L76), [126](../docs/REMATCH.md#L126), [251](../docs/REMATCH.md#L251), [271](../docs/REMATCH.md#L271) |
| **replay** | 190 | 15,222 | 2 | 1 | 0 | 1 |  |
| `film_director_ui.cpp` | 42 | 5,067 | 1 | 0 | 0 | 0 | [41](../docs/REMATCH.md#L41), [185](../docs/REMATCH.md#L185), [269](../docs/REMATCH.md#L269) |
| `replay_core.cpp` | 5 | 98 | 0 | 0 | 0 | 0 |  |
| `replay_game_state.cpp` | 41 | 2,334 | 0 | 0 | 0 | 0 | [40](../docs/REMATCH.md#L40), [176](../docs/REMATCH.md#L176), [223](../docs/REMATCH.md#L223), [225](../docs/REMATCH.md#L225), [248](../docs/REMATCH.md#L248) |
| `replay_spooler_snap.cpp` | 35 | 1,103 | 0 | 0 | 0 | 0 | [28](../docs/REMATCH.md#L28), [182](../docs/REMATCH.md#L182) |
| `replay_stream.cpp` | 25 | 2,187 | 0 | 0 | 0 | 0 | [29](../docs/REMATCH.md#L29), [257](../docs/REMATCH.md#L257) |
| `replay_system.cpp` | 19 | 2,171 | 0 | 1 | 0 | 0 | [138](../docs/REMATCH.md#L138), [262](../docs/REMATCH.md#L262) |
| `replay_vehicle.cpp` | 23 | 2,262 | 1 | 0 | 0 | 1 | [104](../docs/REMATCH.md#L104), [105](../docs/REMATCH.md#L105), [164](../docs/REMATCH.md#L164), [248](../docs/REMATCH.md#L248), [259](../docs/REMATCH.md#L259) |
| **scoring** | 138 | 10,725 | 3 | 0 | 0 | 3 |  |
| `flow_states_scoring.cpp` | 45 | 3,775 | 0 | 0 | 0 | 1 | [35](../docs/REMATCH.md#L35), [37](../docs/REMATCH.md#L37), [270](../docs/REMATCH.md#L270), [299](../docs/REMATCH.md#L299) |
| `flow_states_tail.cpp` | 48 | 4,325 | 0 | 0 | 0 | 2 | [51](../docs/REMATCH.md#L51), [184](../docs/REMATCH.md#L184), [267](../docs/REMATCH.md#L267) |
| `player_gameplay.cpp` | 45 | 2,625 | 3 | 0 | 0 | 0 | [42](../docs/REMATCH.md#L42), [227](../docs/REMATCH.md#L227) |
| **ui** | 336 | 25,457 | 11 | 13 | 10 | 5 |  |
| `frontend_singleplayer_hud.cpp` | 48 | 3,124 | 2 | 0 | 1 | 0 | [85](../docs/REMATCH.md#L85), [207](../docs/REMATCH.md#L207), [320](../docs/REMATCH.md#L320) |
| `garage_frontend.cpp` | 48 | 4,259 | 2 | 3 | 2 | 1 | [78](../docs/REMATCH.md#L78), [215](../docs/REMATCH.md#L215), [258](../docs/REMATCH.md#L258), [271](../docs/REMATCH.md#L271) |
| `menu_controller_ops.cpp` | 48 | 4,452 | 2 | 0 | 3 | 0 | [82](../docs/REMATCH.md#L82), [196](../docs/REMATCH.md#L196), [302](../docs/REMATCH.md#L302) |
| `mmdk_menu_controller.cpp` | 48 | 1,945 | 1 | 0 | 2 | 1 | [80](../docs/REMATCH.md#L80) |
| `multiplayer_online_hud.cpp` | 48 | 3,102 | 1 | 9 | 0 | 0 | [96](../docs/REMATCH.md#L96), [264](../docs/REMATCH.md#L264), [281](../docs/REMATCH.md#L281), [302](../docs/REMATCH.md#L302) |
| `singleplayer_hud_online.cpp` | 48 | 4,819 | 2 | 1 | 1 | 0 | [101](../docs/REMATCH.md#L101), [132](../docs/REMATCH.md#L132), [207](../docs/REMATCH.md#L207), [267](../docs/REMATCH.md#L267), [289](../docs/REMATCH.md#L289), [302](../docs/REMATCH.md#L302) |
| `ui_font_dialog.cpp` | 48 | 3,756 | 1 | 0 | 1 | 3 | [60](../docs/REMATCH.md#L60), [129](../docs/REMATCH.md#L129), [233](../docs/REMATCH.md#L233), [254](../docs/REMATCH.md#L254) |
| **vehicle** | 331 | 26,921 | 19 | 2 | 2 | 24 |  |
| `felony_events_lists.cpp` | 27 | 1,160 | 1 | 0 | 0 | 0 | [107](../docs/REMATCH.md#L107), [119](../docs/REMATCH.md#L119), [272](../docs/REMATCH.md#L272) |
| `felony_vehicle_core.cpp` | 5 | 120 | 0 | 0 | 0 | 0 | [272](../docs/REMATCH.md#L272) |
| `game_vehicle_core.cpp` | 34 | 932 | 0 | 0 | 0 | 0 | [117](../docs/REMATCH.md#L117), [161](../docs/REMATCH.md#L161) |
| `game_vehicle_ext.cpp` | 42 | 3,675 | 1 | 0 | 0 | 0 | [43](../docs/REMATCH.md#L43), [142](../docs/REMATCH.md#L142), [148](../docs/REMATCH.md#L148), [177](../docs/REMATCH.md#L177), [264](../docs/REMATCH.md#L264) |
| `game_vehicle_kinematics.cpp` | 48 | 5,472 | 0 | 0 | 1 | 1 | [55](../docs/REMATCH.md#L55), [189](../docs/REMATCH.md#L189), [301](../docs/REMATCH.md#L301) |
| `lane_track_trajectory.cpp` | 43 | 3,807 | 2 | 0 | 1 | 0 | [72](../docs/REMATCH.md#L72), [118](../docs/REMATCH.md#L118), [190](../docs/REMATCH.md#L190), [201](../docs/REMATCH.md#L201), [305](../docs/REMATCH.md#L305) |
| `lane_track_trajectory_entries.cpp` | 2 | 4 | 0 | 0 | 0 | 0 | [179](../docs/REMATCH.md#L179) |
| `player_analysis_felony.cpp` | 45 | 4,297 | 2 | 0 | 0 | 0 | [47](../docs/REMATCH.md#L47), [139](../docs/REMATCH.md#L139), [142](../docs/REMATCH.md#L142), [216](../docs/REMATCH.md#L216), [255](../docs/REMATCH.md#L255) |
| `vehicle_sim_anchor_getters.cpp` | 3 | 34 | 0 | 0 | 0 | 3 | [147](../docs/REMATCH.md#L147) |
| `vehicle_sim_arbiter.cpp` | 41 | 4,281 | 6 | 2 | 0 | 19 | [94](../docs/REMATCH.md#L94), [220](../docs/REMATCH.md#L220) |
| `vehicle_spec_vsct.cpp` | 41 | 3,139 | 7 | 0 | 0 | 1 | [58](../docs/REMATCH.md#L58), [116](../docs/REMATCH.md#L116), [213](../docs/REMATCH.md#L213), [307](../docs/REMATCH.md#L307) |
| **world** | 362 | 30,063 | 19 | 10 | 10 | 27 |  |
| `assist_manager_ctor.cpp` | 1 | 75 | 0 | 0 | 0 | 0 | [149](../docs/REMATCH.md#L149) |
| `atrd_record.cpp` | 1 | 53 | 0 | 0 | 0 | 0 | [150](../docs/REMATCH.md#L150) |
| `chunk_providers_async.cpp` | 47 | 3,718 | 4 | 0 | 0 | 8 | [69](../docs/REMATCH.md#L69), [173](../docs/REMATCH.md#L173), [270](../docs/REMATCH.md#L270) |
| `chunk_providers_audio.cpp` | 42 | 3,397 | 1 | 0 | 0 | 5 | [97](../docs/REMATCH.md#L97), [135](../docs/REMATCH.md#L135), [277](../docs/REMATCH.md#L277), [311](../docs/REMATCH.md#L311) |
| `chunk_providers_prop_bill.cpp` | 45 | 3,942 | 2 | 0 | 0 | 11 | [83](../docs/REMATCH.md#L83), [252](../docs/REMATCH.md#L252), [297](../docs/REMATCH.md#L297), [311](../docs/REMATCH.md#L311) |
| `hinf_prop_system.cpp` | 44 | 4,097 | 2 | 6 | 1 | 0 | [79](../docs/REMATCH.md#L79), [112](../docs/REMATCH.md#L112), [263](../docs/REMATCH.md#L263), [283](../docs/REMATCH.md#L283), [319](../docs/REMATCH.md#L319) |
| `orphanage_assist.cpp` | 42 | 3,573 | 2 | 1 | 0 | 0 | [63](../docs/REMATCH.md#L63), [167](../docs/REMATCH.md#L167) |
| `runtime_prop_fragments.cpp` | 48 | 4,578 | 2 | 0 | 4 | 0 | [90](../docs/REMATCH.md#L90), [136](../docs/REMATCH.md#L136), [249](../docs/REMATCH.md#L249), [262](../docs/REMATCH.md#L262), [283](../docs/REMATCH.md#L283), [297](../docs/REMATCH.md#L297), [317](../docs/REMATCH.md#L317), [319](../docs/REMATCH.md#L319) |
| `skydome_animated_prop.cpp` | 44 | 2,965 | 3 | 0 | 2 | 1 | [102](../docs/REMATCH.md#L102), [162](../docs/REMATCH.md#L162), [172](../docs/REMATCH.md#L172), [221](../docs/REMATCH.md#L221), [284](../docs/REMATCH.md#L284), [321](../docs/REMATCH.md#L321) |
| `speech_chunk_data.cpp` | 2 | 26 | 0 | 0 | 0 | 2 | [145](../docs/REMATCH.md#L145) |
| `world_streaming.cpp` | 46 | 3,639 | 3 | 3 | 3 | 0 | [64](../docs/REMATCH.md#L64), [137](../docs/REMATCH.md#L137), [169](../docs/REMATCH.md#L169), [256](../docs/REMATCH.md#L256), [259](../docs/REMATCH.md#L259), [306](../docs/REMATCH.md#L306), [318](../docs/REMATCH.md#L318) |
| **zap** | 269 | 21,810 | 2 | 0 | 0 | 0 |  |
| `citylock_autopilot.cpp` | 25 | 1,922 | 0 | 0 | 0 | 0 | [120](../docs/REMATCH.md#L120), [241](../docs/REMATCH.md#L241), [325](../docs/REMATCH.md#L325) |
| `player_zap_controller.cpp` | 30 | 836 | 0 | 0 | 0 | 0 | [27](../docs/REMATCH.md#L27), [165](../docs/REMATCH.md#L165), [286](../docs/REMATCH.md#L286), [290](../docs/REMATCH.md#L290) |
| `zap_attack_shield.cpp` | 22 | 1,848 | 0 | 0 | 0 | 0 | [32](../docs/REMATCH.md#L32), [33](../docs/REMATCH.md#L33), [34](../docs/REMATCH.md#L34), [212](../docs/REMATCH.md#L212) |
| `zap_camera_ctrls.cpp` | 20 | 867 | 0 | 0 | 0 | 0 | [31](../docs/REMATCH.md#L31), [140](../docs/REMATCH.md#L140) |
| `zap_core.cpp` | 12 | 364 | 0 | 0 | 0 | 0 | [141](../docs/REMATCH.md#L141) |
| `zap_core_extended.cpp` | 33 | 5,813 | 1 | 0 | 0 | 0 | [53](../docs/REMATCH.md#L53), [113](../docs/REMATCH.md#L113), [298](../docs/REMATCH.md#L298) |
| `zap_events_tasks.cpp` | 25 | 1,095 | 0 | 0 | 0 | 0 | [34](../docs/REMATCH.md#L34), [280](../docs/REMATCH.md#L280) |
| `zap_input_controller.cpp` | 20 | 649 | 0 | 0 | 0 | 0 | [30](../docs/REMATCH.md#L30), [242](../docs/REMATCH.md#L242), [291](../docs/REMATCH.md#L291) |
| `zap_lists_settings.cpp` | 17 | 1,594 | 0 | 0 | 0 | 0 | [141](../docs/REMATCH.md#L141), [156](../docs/REMATCH.md#L156) |
| `zap_selector_spawn.cpp` | 14 | 1,102 | 0 | 0 | 0 | 0 | [121](../docs/REMATCH.md#L121), [153](../docs/REMATCH.md#L153), [230](../docs/REMATCH.md#L230) |
| `zap_state.cpp` | 10 | 772 | 1 | 0 | 0 | 0 | [122](../docs/REMATCH.md#L122), [193](../docs/REMATCH.md#L193) |
| `zap_transition_enter_l0.cpp` | 25 | 4,055 | 0 | 0 | 0 | 0 | [44](../docs/REMATCH.md#L44), [155](../docs/REMATCH.md#L155) |
| `zap_transition_tasks_l5.cpp` | 4 | 160 | 0 | 0 | 0 | 0 | [34](../docs/REMATCH.md#L34) |
| `zap_visual_controller.cpp` | 12 | 733 | 0 | 0 | 0 | 0 | [123](../docs/REMATCH.md#L123), [194](../docs/REMATCH.md#L194) |

## Verification and integration by source file

Outcome counts cover masked-exact functions. External names and collisions may affect several files. The global counts deduplicate names.

| Source | Verified | Unproven | Failed | Unknown | CI | /W3 | LNK2005 | Unresolved |
|---|---:|---:|---:|---:|---|---:|---:|---:|
| `ai/ai_path_manager_stuck.cpp` | 36 | 3 | 2 | 0 | unresolved | 0 | 0 | 21 |
| `ai/ai_vehicle_pathfinder.cpp` | 34 | 7 | 5 | 0 | unresolved | 0 | 0 | 47 |
| `audio/audio_manager.cpp` | 27 | 14 | 4 | 0 | unresolved | 0 | 0 | 29 |
| `audio/audio_subsystems.cpp` | 21 | 27 | 1 | 0 | unresolved | 0 | 0 | 43 |
| `audio/commentary_event_accessors.cpp` | 5 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/commentary_manager_core.cpp` | 38 | 1 | 3 | 0 | unresolved | 0 | 0 | 28 |
| `audio/dialogs_leaderboard_oneshot.cpp` | 34 | 9 | 2 | 0 | unresolved | 0 | 0 | 27 |
| `audio/sim120hz_audio_bridge.cpp` | 39 | 3 | 5 | 0 | unresolved | 0 | 0 | 34 |
| `audio/speech_particle_commentary.cpp` | 26 | 19 | 0 | 0 | unresolved | 1 | 0 | 41 |
| `camera/camera.cpp` | 14 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `camera/camera_controller_scene.cpp` | 33 | 4 | 5 | 0 | unresolved | 0 | 0 | 20 |
| `camera/camera_scene_cross_tu.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `camera/camera_system.cpp` | 18 | 0 | 1 | 0 | unresolved | 0 | 0 | 18 |
| `citylock/citylock_active_barrier.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/citylock_barrier_builder.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/citylock_barriers.cpp` | 39 | 4 | 0 | 0 | unresolved | 0 | 0 | 34 |
| `citylock/route_arrow_array.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/route_arrows_tracking.cpp` | 40 | 2 | 3 | 0 | unresolved | 0 | 0 | 51 |
| `cockpit/cockpit_occupant.cpp` | 39 | 4 | 2 | 0 | unresolved | 0 | 0 | 29 |
| `cockpit/pedestrian_accessories.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `core/calibration_core.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `core/gear_core.cpp` | 12 | 2 | 23 | 0 | unresolved | 0 | 0 | 42 |
| `core/vehicle_shadow_engine_slots.cpp` | 10 | 4 | 34 | 0 | unresolved | 0 | 0 | 47 |
| `cutscene/cutscene_director_audio.cpp` | 35 | 9 | 0 | 0 | unresolved | 0 | 0 | 47 |
| `cutscene/cutscene_track_core.cpp` | 30 | 4 | 10 | 0 | unresolved | 0 | 0 | 14 |
| `cutscene/cutscene_track_types.cpp` | 31 | 4 | 12 | 0 | unresolved | 0 | 0 | 54 |
| `fx/dynamic_light_pool.cpp` | 34 | 7 | 0 | 0 | unresolved | 0 | 0 | 26 |
| `fx/particle_explosions.cpp` | 31 | 9 | 6 | 0 | unresolved | 0 | 0 | 31 |
| `lua/lua_host.cpp` | 39 | 8 | 0 | 0 | unresolved | 3 | 0 | 69 |
| `lua/lua_markers_props.cpp` | 26 | 11 | 11 | 0 | unresolved | 0 | 0 | 104 |
| `lua/lua_modules_felony_shop.cpp` | 19 | 13 | 16 | 0 | unresolved | 0 | 0 | 76 |
| `lua/lua_race_atlas_modules.cpp` | 31 | 0 | 17 | 0 | unresolved | 0 | 0 | 108 |
| `lua/lua_spawn_routes_modules.cpp` | 24 | 3 | 21 | 0 | unresolved | 0 | 0 | 90 |
| `lua/lua_spool_props_modules.cpp` | 21 | 11 | 15 | 0 | unresolved | 1 | 0 | 89 |
| `minimap/minimap_mspace.cpp` | 30 | 12 | 3 | 0 | unresolved | 0 | 0 | 34 |
| `minimap/pip_civilian_traffic.cpp` | 33 | 13 | 2 | 0 | unresolved | 0 | 0 | 35 |
| `minimap/traffic_lane_movie.cpp` | 36 | 10 | 2 | 0 | unresolved | 0 | 0 | 38 |
| `minimap/traffic_road_selector.cpp` | 35 | 11 | 2 | 0 | unresolved | 0 | 0 | 39 |
| `network/mood_loading_online_error.cpp` | 28 | 19 | 1 | 0 | unresolved | 0 | 0 | 38 |
| `network/network_event_sno.cpp` | 24 | 10 | 8 | 0 | unresolved | 0 | 0 | 25 |
| `network/online_session_base.cpp` | 16 | 30 | 2 | 0 | unresolved | 0 | 0 | 53 |
| `network/orbit_string_online_access.cpp` | 22 | 24 | 2 | 0 | unresolved | 0 | 0 | 49 |
| `network/sno_snv_managers.cpp` | 34 | 11 | 5 | 0 | unresolved | 0 | 0 | 43 |
| `network/snv_vehicle.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `network/traffic_event_ids.cpp` | 3 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `profile/input_control_sets.cpp` | 29 | 2 | 2 | 0 | unresolved | 2 | 0 | 28 |
| `profile/profile_ext.cpp` | 30 | 7 | 5 | 0 | unresolved | 2 | 0 | 34 |
| `profile/profile_manager.cpp` | 23 | 0 | 1 | 0 | unresolved | 0 | 0 | 25 |
| `render/graphics_manager_core.cpp` | 39 | 9 | 0 | 0 | unresolved | 0 | 0 | 68 |
| `render/graphics_resource_mgr.cpp` | 27 | 13 | 1 | 0 | unresolved | 0 | 0 | 91 |
| `render/renderer_math_params.cpp` | 37 | 6 | 0 | 0 | unresolved | 0 | 0 | 30 |
| `render/scene_render_view.cpp` | 29 | 3 | 11 | 0 | unresolved | 0 | 0 | 43 |
| `replay/film_director_ui.cpp` | 23 | 17 | 2 | 0 | unresolved | 0 | 0 | 70 |
| `replay/replay_core.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `replay/replay_game_state.cpp` | 33 | 8 | 0 | 0 | unresolved | 0 | 0 | 15 |
| `replay/replay_spooler_snap.cpp` | 31 | 2 | 2 | 0 | unresolved | 0 | 0 | 12 |
| `replay/replay_stream.cpp` | 23 | 0 | 2 | 0 | unresolved | 0 | 0 | 13 |
| `replay/replay_system.cpp` | 17 | 2 | 0 | 0 | unresolved | 0 | 0 | 26 |
| `replay/replay_vehicle.cpp` | 22 | 1 | 0 | 0 | unresolved | 0 | 0 | 12 |
| `scoring/flow_states_scoring.cpp` | 23 | 4 | 18 | 0 | unresolved | 0 | 0 | 53 |
| `scoring/flow_states_tail.cpp` | 24 | 7 | 17 | 0 | unresolved | 0 | 0 | 56 |
| `scoring/player_gameplay.cpp` | 37 | 8 | 0 | 0 | unresolved | 0 | 0 | 36 |
| `ui/frontend_singleplayer_hud.cpp` | 41 | 5 | 2 | 0 | unresolved | 0 | 0 | 63 |
| `ui/garage_frontend.cpp` | 35 | 10 | 3 | 0 | unresolved | 0 | 0 | 56 |
| `ui/menu_controller_ops.cpp` | 25 | 20 | 3 | 0 | unresolved | 0 | 0 | 51 |
| `ui/mmdk_menu_controller.cpp` | 22 | 5 | 21 | 0 | unresolved | 0 | 0 | 105 |
| `ui/multiplayer_online_hud.cpp` | 43 | 3 | 2 | 0 | unresolved | 0 | 0 | 38 |
| `ui/singleplayer_hud_online.cpp` | 37 | 8 | 3 | 0 | unresolved | 0 | 0 | 42 |
| `ui/ui_font_dialog.cpp` | 34 | 13 | 1 | 0 | unresolved | 0 | 0 | 29 |
| `vehicle/felony_events_lists.cpp` | 20 | 0 | 7 | 0 | unresolved | 0 | 0 | 24 |
| `vehicle/felony_vehicle_core.cpp` | 2 | 1 | 2 | 0 | unresolved | 0 | 0 | 8 |
| `vehicle/game_vehicle_core.cpp` | 33 | 1 | 0 | 0 | unresolved | 0 | 0 | 18 |
| `vehicle/game_vehicle_ext.cpp` | 41 | 1 | 0 | 0 | unresolved | 0 | 0 | 44 |
| `vehicle/game_vehicle_kinematics.cpp` | 46 | 2 | 0 | 0 | unresolved | 0 | 0 | 63 |
| `vehicle/lane_track_trajectory.cpp` | 34 | 5 | 4 | 0 | unresolved | 0 | 0 | 47 |
| `vehicle/lane_track_trajectory_entries.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/player_analysis_felony.cpp` | 38 | 4 | 3 | 0 | unresolved | 0 | 0 | 30 |
| `vehicle/vehicle_sim_anchor_getters.cpp` | 3 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/vehicle_sim_arbiter.cpp` | 33 | 7 | 1 | 0 | unresolved | 0 | 0 | 35 |
| `vehicle/vehicle_spec_vsct.cpp` | 37 | 3 | 1 | 0 | unresolved | 0 | 0 | 24 |
| `world/assist_manager_ctor.cpp` | 0 | 1 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/atrd_record.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/chunk_providers_async.cpp` | 31 | 6 | 10 | 0 | unresolved | 0 | 0 | 30 |
| `world/chunk_providers_audio.cpp` | 31 | 4 | 7 | 0 | unresolved | 0 | 0 | 31 |
| `world/chunk_providers_prop_bill.cpp` | 34 | 6 | 5 | 0 | unresolved | 0 | 0 | 24 |
| `world/hinf_prop_system.cpp` | 38 | 4 | 2 | 0 | unresolved | 0 | 0 | 27 |
| `world/orphanage_assist.cpp` | 37 | 2 | 3 | 0 | unresolved | 0 | 0 | 31 |
| `world/runtime_prop_fragments.cpp` | 35 | 12 | 1 | 0 | unresolved | 0 | 0 | 27 |
| `world/skydome_animated_prop.cpp` | 28 | 15 | 1 | 0 | unresolved | 0 | 0 | 40 |
| `world/speech_chunk_data.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/world_streaming.cpp` | 36 | 10 | 0 | 0 | unresolved | 0 | 0 | 45 |
| `zap/citylock_autopilot.cpp` | 22 | 3 | 0 | 0 | unresolved | 0 | 0 | 35 |
| `zap/player_zap_controller.cpp` | 28 | 2 | 0 | 0 | unresolved | 0 | 0 | 5 |
| `zap/zap_attack_shield.cpp` | 10 | 10 | 2 | 0 | unresolved | 0 | 0 | 16 |
| `zap/zap_camera_ctrls.cpp` | 2 | 9 | 9 | 0 | unresolved | 0 | 0 | 19 |
| `zap/zap_core.cpp` | 12 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `zap/zap_core_extended.cpp` | 9 | 23 | 1 | 0 | unresolved | 0 | 0 | 69 |
| `zap/zap_events_tasks.cpp` | 7 | 10 | 8 | 0 | unresolved | 0 | 0 | 31 |
| `zap/zap_input_controller.cpp` | 16 | 2 | 2 | 0 | unresolved | 0 | 0 | 15 |
| `zap/zap_lists_settings.cpp` | 14 | 1 | 2 | 0 | unresolved | 0 | 0 | 11 |
| `zap/zap_selector_spawn.cpp` | 9 | 2 | 3 | 0 | unresolved | 0 | 0 | 20 |
| `zap/zap_state.cpp` | 2 | 8 | 0 | 0 | unresolved | 0 | 0 | 17 |
| `zap/zap_transition_enter_l0.cpp` | 18 | 2 | 5 | 0 | unresolved | 0 | 0 | 61 |
| `zap/zap_transition_tasks_l5.cpp` | 0 | 0 | 4 | 0 | unresolved | 0 | 0 | 10 |
| `zap/zap_visual_controller.cpp` | 10 | 2 | 0 | 0 | unresolved | 0 | 0 | 17 |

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

## Knowledge base

19,191 functions · 9,582 fields · 2,077 globals · 1,661 vtables · 2,597 lua records
