# Driver: San Francisco · PC 1.04 matching progress

Regenerate with `python tools/generate_dashboard.py`. Run `python tools/generate_dashboard.py --validate` to check without writing.
Open [the interactive dashboard](dashboard.html) offline or read [the JSON report](dashboard.json).

- **Indexed code coverage** · 398,408 / 4,117,174 B (9.6767%) across 4,586 indexed functions
- **Matched-span coverage** · 403,447 / 4,117,174 B (9.7991%) with relocations masked
- **Fuzzy coverage** · 9.7991% by weighted span

**4,591 / 18,242 functions** (25.1672%) · 4,591 tracked · 175 landed source files · 20 subsystems · 28 / 28 active bands

0 fuzzy-only functions (0 B). Weighted fuzzy coverage totals 403,447.0 B.

## Span reconciliation

The denominator sums Reflections engine code in the TU atlas within the PE `.text` section. The landing gate compares original spans with relocation fields masked. Remaining counts subtract landed spans and functions from atlas totals.

The AOT index agrees with the atlas in every native band. 233 `SIZE` annotations account for +5,039 B net.

| Component | Bytes |
|---|---:|
| Indexed code | 398,408 |
| Switch-table data (65 tables) | +3,523 |
| Switch-table alignment | +106 |
| Internal alignment gaps | +764 |
| Additional code beyond indexed sizes | +932 |
| Tail exclusions | −401 |
| Unindexed functions (5) | +115 |
| **Matched spans** | **403,447** |

Unindexed entries · `0x0086C500` `0x0086C540` `0x0086C600` `0x0086C670` `0x0088CFB0`
`decomp/src/vehicle/vehicle_spec_vsct.cpp`

## Relocation verification

measured · `40f18dc5` · verifier v4

A failed field takes precedence over an unproven one. Verified functions have neither. The verifier follows each named vtable at its PE address. The dashboard also counts failures from other table names at that address. Shared vtable slots count once. The code-only columns exclude table slots. Review flags can overlap any outcome.

| Outcome | Dashboard functions | Dashboard bytes | Verifier functions | Verifier bytes | Code-only functions | Code-only bytes |
|---|---:|---:|---:|---:|---:|---:|
| verified | 3,874 | 330,791 | 3,874 | 330,791 | 3,965 | 338,558 |
| unproven | 320 | 40,337 | 338 | 42,238 | 397 | 45,358 |
| failed | 397 | 32,319 | 379 | 30,418 | 229 | 19,531 |
| unknown | 0 | 0 | 0 | 0 | 0 | 0 |

**Relocation-verified coverage** · 21.2367% of native functions and 8.0344% by matched span. 1,562 verified functions have no relocation fields. 89 symbols have contradictory bindings (37 in code). 0 failed literal or constant checks.

14,804 observations cover 14,774 COFF fields at 14,596 distinct PE addresses. Several providers can share an address, and one COFF field can appear at several addresses.

| Observations | Verified | Unproven | Failed |
|---|---:|---:|---:|
| Annotated code | 11,843 | 1,237 | 282 |
| Additional slots | 780 | 398 | 264 |
| Total | 12,623 | 1,635 | 546 |

## CI and link readiness

measured · `40f18dc5`

**175 / 175 TUs compiled (100.00%)** · 428 / 428 standalone headers · 9 `/W3` warnings (0 in headers).

**Link probe failed** · 0 LNK2005 symbols (0 strong duplicates, 0 COMDAT mismatches). The probe omits libraries and an entry point. The linker reported 2,111 unresolved externals. COFF identified 2,111 distinct names across 2,893 file/name pairs.

| Unresolved COFF names | Count |
|---|---:|
| Landed VA mismatch | 27 |
| Unmatched native | 1,742 |
| Expected CRT / Win32 / middleware | 286 |
| Synthetic | 56 |


## Regressions

0 regressions in comparable metrics.

## Native bands

| Band | Area | Functions | Left | Func % | Span B | Left | Span % | Mean B |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| TU-01 | Core Bootstrap & Engine Singleton | 87 / 412 | 325 | 21.12% | 7,342 / 48,818 | 41,476 | 15.04% | 84.4 |
| TU-02 | Native AI, Pathfinder & Behaviour Trees | 120 / 1,154 | 1,034 | 10.40% | 13,483 / 405,797 | 392,314 | 3.32% | 112.4 |
| TU-03 | Resource & Spool Chunk Providers | 191 / 576 | 385 | 33.16% | 15,630 / 97,951 | 82,321 | 15.96% | 81.8 |
| TU-04 | GameNetwork Bridge (Kiev Game Layer) | 155 / 1,997 | 1,842 | 7.76% | 12,948 / 313,797 | 300,849 | 4.13% | 83.5 |
| TU-05 | ProfileManager & Save Serialization | 141 / 304 | 163 | 46.38% | 16,348 / 64,342 | 47,994 | 25.41% | 115.9 |
| TU-06 | ParticleSystem, Explosions & Terrain Markers | 53 / 246 | 193 | 21.54% | 4,810 / 103,140 | 98,330 | 4.66% | 90.8 |
| TU-07 | Simulation 120 Hz Core, Audio Bridge & Characters | 104 / 758 | 654 | 13.72% | 8,861 / 137,147 | 128,286 | 6.46% | 85.2 |
| TU-08 | Cockpit, Occupant Pose & In-Car Animation | 50 / 334 | 284 | 14.97% | 5,241 / 112,078 | 106,837 | 4.68% | 104.8 |
| TU-09 | World Streaming, PropSystem, FrameUpdate & Spooler | 205 / 732 | 527 | 28.01% | 16,907 / 143,417 | 126,510 | 11.79% | 82.5 |
| TU-10 | Camera System, Transitions & Shift Render Config | 99 / 702 | 603 | 14.10% | 7,388 / 183,184 | 175,796 | 4.03% | 74.6 |
| TU-11 | Lua Script Host & Engine Bridge | 47 / 50 | 3 | 94.00% | 4,398 / 17,283 | 12,885 | 25.45% | 93.6 |
| TU-13 | Lua Reflection Registrar & API Wrappers | 198 / 1,263 | 1,065 | 15.68% | 23,461 / 207,242 | 183,781 | 11.32% | 118.5 |
| TU-14 | ActiveVehicles, World LOD & Shift Renderer | 54 / 612 | 558 | 8.82% | 5,647 / 196,158 | 190,511 | 2.88% | 104.6 |
| TU-15 | Frontend UI, HUD, Garage/Shop & MmDk Bridge | 422 / 1,342 | 920 | 31.45% | 32,114 / 276,682 | 244,568 | 11.61% | 76.1 |
| TU-16 | OneShotSound, Speech & CommentaryManager | 212 / 315 | 103 | 67.30% | 19,109 / 50,185 | 31,076 | 38.08% | 90.1 |
| TU-17 | Native Replay Engine (Stream v0x25) | 229 / 533 | 304 | 42.96% | 19,855 / 108,045 | 88,190 | 18.38% | 86.7 |
| TU-18 | MinimapManager, PIP & Civilian Traffic | 195 / 350 | 155 | 55.71% | 17,419 / 131,455 | 114,036 | 13.25% | 89.3 |
| TU-19 | ScoringSystem, PlayerGamePlay & Pause/SimTime | 140 / 419 | 279 | 33.41% | 10,768 / 81,422 | 70,654 | 13.22% | 76.9 |
| TU-20 | SNO/SNV Replication, PlayerVehicleMgr & Abilities | 159 / 317 | 158 | 50.16% | 11,718 / 43,754 | 32,036 | 26.78% | 73.7 |
| TU-21 | Shift / Zap Core Subsystem | 273 / 383 | 110 | 71.28% | 23,108 / 99,640 | 76,532 | 23.19% | 84.6 |
| TU-22 | CityLock, RouteArrows, OnlineRace & RadiusCallbacks | 130 / 505 | 375 | 25.74% | 9,383 / 106,266 | 96,883 | 8.83% | 72.2 |
| TU-23 | Felony / Chase / Getaway & World Markers | 208 / 684 | 476 | 30.41% | 19,764 / 162,441 | 142,677 | 12.17% | 95.0 |
| TU-24 | CutsceneDirector, PartyBus UI & EvidenceBoard | 188 / 704 | 516 | 26.70% | 15,684 / 124,444 | 108,760 | 12.60% | 83.4 |
| TU-25 | Audio/Bink/Input Managers & MainLoop FrameScheduler | 146 / 544 | 398 | 26.84% | 10,089 / 76,215 | 66,126 | 13.24% | 69.1 |
| TU-26 | ClassFactory, InputActionMap & Vehicle Physics Core | 191 / 950 | 759 | 20.11% | 18,178 / 338,298 | 320,120 | 5.37% | 95.2 |
| TU-27 | VehicleManager, GameVehicle Core & VehicleSwapMgr | 239 / 770 | 531 | 31.04% | 18,412 / 169,355 | 150,943 | 10.87% | 77.0 |
| TU-28 | Archive/Chunk Streamer, Demo, Atlas & Utilities | 132 / 531 | 399 | 24.86% | 13,142 / 174,574 | 161,432 | 7.53% | 99.6 |
| TU-35 | Low-Level D3D9 Renderer & Graphics Resource Pools | 223 / 755 | 532 | 29.54% | 22,240 / 144,044 | 121,804 | 15.44% | 99.7 |

## Estimated remaining difficulty by native subsystem

Heuristic points = (remaining functions + remaining bytes / 256) × (1 + mean remaining bytes / 512) + 2 per unmatched indexed function ≥ 512 B. Without an index the large-function term is unknown and omitted. Control flow, EH and SIMD complexity are unknown. Atlas bands define the subsystem denominators. Source folders have no measured remaining totals.

| Band | Subsystem | Functions left | Bytes left | Mean left (B) | ≥ 512 B | Heuristic points |
|---|---|---:|---:|---:|---:|---:|
| TU-01 | Core Bootstrap & Engine Singleton | 325 | 41,476 | 127.62 | 6 | 620.41 |
| TU-02 | Native AI, Pathfinder & Behaviour Trees | 1,034 | 392,314 | 379.41 | 187 | 4,842.35 |
| TU-03 | Resource & Spool Chunk Providers | 385 | 82,321 | 213.82 | 31 | 1,063.64 |
| TU-04 | GameNetwork Bridge (Kiev Game Layer) | 1,842 | 300,849 | 163.33 | 82 | 4,143.67 |
| TU-05 | ProfileManager & Save Serialization | 163 | 47,994 | 294.44 | 21 | 594.03 |
| TU-06 | ParticleSystem, Explosions & Terrain Markers | 193 | 98,330 | 509.48 | 52 | 1,255.36 |
| TU-07 | Simulation 120 Hz Core, Audio Bridge & Characters | 654 | 128,286 | 196.16 | 38 | 1,673.66 |
| TU-08 | Cockpit, Occupant Pose & In-Car Animation | 284 | 106,837 | 376.19 | 54 | 1,324.63 |
| TU-09 | World Streaming, PropSystem, FrameUpdate & Spooler | 527 | 126,510 | 240.06 | 59 | 1,617.97 |
| TU-10 | Camera System, Transitions & Shift Render Config | 603 | 175,796 | 291.54 | 95 | 2,214.07 |
| TU-11 | Lua Script Host & Engine Bridge | 3 | 12,885 | 4295.00 | 3 | 506.72 |
| TU-13 | Lua Reflection Registrar & API Wrappers | 1,065 | 183,781 | 172.56 | 43 | 2,469.80 |
| TU-14 | ActiveVehicles, World LOD & Shift Renderer | 558 | 190,511 | 341.42 | 78 | 2,326.52 |
| TU-15 | Frontend UI, HUD, Garage/Shop & MmDk Bridge | 920 | 244,568 | 265.83 | 120 | 3,089.04 |
| TU-16 | OneShotSound, Speech & CommentaryManager | 103 | 31,076 | 301.71 | 17 | 390.62 |
| TU-17 | Native Replay Engine (Stream v0x25) | 304 | 88,190 | 290.10 | 43 | 1,101.93 |
| TU-18 | MinimapManager, PIP & Civilian Traffic | 155 | 114,036 | 735.72 | 66 | 1,595.27 |
| TU-19 | ScoringSystem, PlayerGamePlay & Pause/SimTime | 279 | 70,654 | 253.24 | 29 | 887.50 |
| TU-20 | SNO/SNV Replication, PlayerVehicleMgr & Abilities | 158 | 32,036 | 202.76 | 16 | 427.27 |
| TU-21 | Shift / Zap Core Subsystem | 110 | 76,532 | 695.75 | 54 | 1,072.67 |
| TU-22 | CityLock, RouteArrows, OnlineRace & RadiusCallbacks | 375 | 96,883 | 258.35 | 52 | 1,237.64 |
| TU-23 | Felony / Chase / Getaway & World Markers | 476 | 142,677 | 299.74 | 66 | 1,770.28 |
| TU-24 | CutsceneDirector, PartyBus UI & EvidenceBoard | 516 | 108,760 | 210.78 | 50 | 1,428.16 |
| TU-25 | Audio/Bink/Input Managers & MainLoop FrameScheduler | 398 | 66,126 | 166.15 | 31 | 931.28 |
| TU-26 | ClassFactory, InputActionMap & Vehicle Physics Core | 759 | 320,120 | 421.77 | 148 | 3,960.79 |
| TU-27 | VehicleManager, GameVehicle Core & VehicleSwapMgr | 531 | 150,943 | 284.26 | 65 | 1,872.79 |
| TU-28 | Archive/Chunk Streamer, Demo, Atlas & Utilities | 399 | 161,432 | 404.59 | 85 | 2,013.20 |
| TU-35 | Low-Level D3D9 Renderer & Graphics Resource Pools | 532 | 121,804 | 228.95 | 60 | 1,578.46 |

## Largest matches and next clusters

Candidate windows span 4 KiB and exclude tracked VAs. Indexed windows rank by the number of functions up to 256 B, then total bytes. With symbols alone they rank by entry count. These are leads for review.

| Band | Largest landed functions | Candidates by address window |
|---|---|---|
| TU-01 | `Quat_Multiply` (411 B)<br>`Mat4_TransformVec4` (346 B)<br>`Mat4_SetIdentity` (217 B) | `0x00406250–0x00406F90` · 40 funcs · `GearFormat_UInt32ToCStr`<br>`0x00407060–0x00407FE0` · 41 funcs · `Gear_StrChr` |
| TU-02 | `Mat4_FromQuatAndTranslation` (1345 B)<br>`Mat4_TransposeUpper3x3` (280 B)<br>`AIRoadCorridorBoundaryTemp_ZeroInit` (268 B) | `0x00468080–0x00468FE0` · 45 funcs · `AIBTSequence_GetName`<br>`0x00469000–0x00469F80` · 30 funcs · `ActiveLifeBehaviour_OnComplete` |
| TU-03 | `PropLuaWatchManager_RemoveWatchByCallbackAndHandle` (244 B)<br>`PropLuaWatchManager_RemoveWatchByCallbackAndContext` (234 B)<br>`SpeechChunkProvider_LoadBank` (216 B) | `0x00493120–0x00493FF0` · 42 funcs · `NetVehicleHistoryMap_EqualRange`<br>`0x004980F0–0x00498FC0` · 31 funcs · `FrontEndSplashController_Create` |
| TU-04 | `OnlineError_GetBodyStringId` (300 B)<br>`OnlineSessionBaseManager_FinishCancelMatchmaking` (248 B)<br>`OnlineAccessDialog_OpenConnectingAscii` (244 B) | `0x004AE000–0x004AEDF0` · 51 funcs · `HermesVectorU32_PushBackThunk`<br>`0x004EC080–0x004ECE90` · 49 funcs · `OnlinePlayerManagerBase_Construct` |
| TU-05 | `InputControlSet_RemapKeyGlyph_French` (322 B)<br>`InputControlSet_LocalizeKeyEntry` (308 B)<br>`Std_AdjustHeap_DynamicLightEntry` (260 B) | `0x00509160–0x00509E80` · 27 funcs · `ProfileStats_SubBlock0A9C_Init`<br>`0x005071D0–0x00507FE0` · 24 funcs · `PlatformUserService_RegisterListener` |
| TU-06 | `Mat4_SetTransposedScalars` (304 B)<br>`VehicleExplosionManager_UpdateLights` (220 B)<br>`BlastCloudSlot_ApplyDirtyDesc` (215 B) | `0x00530000–0x00530F50` · 18 funcs · `SkidmarkPriorityPair_QuickSelect`<br>`0x0051E230–0x0051EF90` · 15 funcs · `thunk_BlastCloudManager_Tick120Hz` |
| TU-07 | `SoundAmbienceOverrideService_LoadZoneTable` (216 B)<br>`VehicleShadowManager_SubmitRenderables` (205 B)<br>`SoundAbilityAudioService_OnCameraModeChanged` (187 B) | `0x0053D190–0x0053DFF0` · 37 funcs · `Sound_EnterAudioState`<br>`0x00540060–0x00540F60` · 30 funcs · `WorldAudioZoneService_TriggerPropImpact` |
| TU-08 | `DroppedAccessory_BuildRenderBounds` (335 B)<br>`VehicleOccupant_AddImpactForce` (211 B)<br>`PropFragmentManager_SpawnBallisticFragment` (197 B) | `0x00571010–0x00571FB0` · 37 funcs · `VehicleOccupantUpdateChannel_PrepareActiveSlice`<br>`0x00570110–0x00570F60` · 23 funcs · `CharSchedPoolD8_Alloc` |
| TU-09 | `BallisticPropFragment_Init` (326 B)<br>`ShiftSectorVisibility_DecodeRleNibbleCount` (255 B)<br>`PropFragmentManager_Construct` (226 B) | `0x00599000–0x00599FC0` · 30 funcs · `AsyncSpoolJobManager_ReturnJobToIdle`<br>`0x0059A0E0–0x0059AFA0` · 29 funcs · `ShiftGridTaskQueue_Remove` |
| TU-10 | `Vec4HistoryBuffer5_ComputeMeanDelta` (423 B)<br>`DriverEyeCamera_ClampEyeOffset` (272 B)<br>`CameraController_RegisterOrReplaceCamera` (210 B) | `0x005C6030–0x005C6F50` · 35 funcs · `ICamFlyToState_Reset`<br>`0x005DF030–0x005DFFF0` · 28 funcs · `PostProcessOverrideMap_AllocNode` |
| TU-11 | `Lua_GetMatrixFieldFromStackKey` (217 B)<br>`Lua_GetMatrixFieldTransposedFromStackKey` (217 B)<br>`Lua_SetMatrixAtIndex` (204 B) | `0x005E47A0–0x005E4C70` · 2 funcs · `CallLuaFunction`<br>`0x005E69C0–0x005E69C0` · 1 funcs · `Lua_UnregisterAllLibraries` |
| TU-13 | `LuaProp_Marker_SetAnimationType` (268 B)<br>`LuaWrap_Marker_AttachVehicle` (256 B)<br>`LuaProp_Marker_SetGameVehicle` (256 B) | `0x00620040–0x00620FB0` · 34 funcs · `LuaWrap_particleSystem_Get_particleSizeVariance`<br>`0x00621030–0x00621FA0` · 34 funcs · `LuaWrap_particleSystem_Get_restLength` |
| TU-14 | `Lua_Garages_SetRewards` (214 B)<br>`Lua_FelonyVehicleSpawnManager_AddModelType` (192 B)<br>`FelonyChaseSettings_ParseLuaTable` (185 B) | `0x0068D0B0–0x0068DFC0` · 26 funcs · `ActiveVehicles_OnRemoteVehiclesReceived`<br>`0x006B23D0–0x006B2F70` · 24 funcs · `ImposterCard_Dtor` |
| TU-15 | `MultiplayerHUD_ResetState` (413 B)<br>`SplitScreenHUD_Reset` (349 B)<br>`MmDkQuadBatch2D_AppendQuad` (296 B) | `0x0071A150–0x0071AAE0` · 37 funcs · `InputActionMap_IsActionJustPressed`<br>`0x006FA070–0x006FAFC0` · 23 funcs · `OnlineTutorialsScreen_SetHeaderIcon` |
| TU-16 | `CommentaryManager_Ctor` (889 B)<br>`UiQuad_Transform2DVertices` (557 B)<br>`UiTextureAtlasHashMap_FindOrInsert` (274 B) | `0x00736080–0x00736F40` · 29 funcs · `CharacterOccupantModelMgr_RecordRecentVoiceId`<br>`0x00737080–0x00737FA0` · 10 funcs · `Comdat_GetFloatAtOffset04` |
| TU-17 | `ReplayDirectorTrack_SerializeCustomShots` (374 B)<br>`ReplayDirectorTrack_GetShotResizeBounds` (315 B)<br>`ReplayUI_ShowWideDialog3` (308 B) | `0x00753130–0x00753FC0` · 19 funcs · `ReplayPropEventClient_RecordAttachRuntimeProp`<br>`0x00751020–0x00751FF0` · 19 funcs · `ReplayMultiplayerClient_RecordPlayerVehicleChange` |
| TU-18 | `TrafficVehiclePool_InitDirtDamageTable` (816 B)<br>`GridCellPair_MedianOf3ByDistSq` (303 B)<br>`RoadDirPair_IntroSort` (257 B) | `0x0077B2E0–0x0077BF40` · 22 funcs · `TrafficVehiclePool_ClearAll`<br>`0x0077A160–0x0077ADA0` · 13 funcs · `CivilianTrafficManager_IsLaneTrackStopped` |
| TU-19 | `StuntManeuverScoring_Construct` (219 B)<br>`EvidenceBoardFlowState_BeginLoadBoard` (216 B)<br>`PlayerGamePlay_OnPlayerLeft` (212 B) | `0x0078B1C0–0x0078BFC0` · 47 funcs · `OvertakingVehicleList_PushBack`<br>`0x007870E0–0x00787DC0` · 35 funcs · `OnlinePlayerManagerBase_ScalarDeletingDestructor_007870E0` |
| TU-20 | `ZapAutoPilot_Reset` (356 B)<br>`ZapAutoPilot_UpdateFollowedVehicleLookAhead` (322 B)<br>`AbilityPhysicsSnapshot_Reset` (315 B) | `0x007AD2E0–0x007AD860` · 22 funcs · `ZapEventDispatcher_Construct`<br>`0x007A5690–0x007A5FF0` · 21 funcs · `SNVMgr_NotifyCollisionEvent` |
| TU-21 | `ZapSpawn_ComputeClosestApproachDistSq` (525 B)<br>`LineSegmentQuery_Init` (380 B)<br>`PlayerZapTransition_Dispatch` (320 B) | `0x007C12E0–0x007C1F40` · 5 funcs · `PlayerZapTransition_CreateSimpleEnterLevel0Task`<br>`0x007B0090–0x007B09C0` · 4 funcs · `ZapAutoPilot_ResolveDirectionToTargetVehicle` |
| TU-22 | `GameplayTracking_InitEventNameMap` (839 B)<br>`GameplayTrackingZapStats_ResetMissionCounters` (216 B)<br>`CityLockManager_ShutdownActiveBarriers` (199 B) | `0x007DF2F0–0x007DFE20` · 22 funcs · `OnlineRaceManager_PlayerCrossedFinishLine`<br>`0x007E43D0–0x007E4FD0` · 20 funcs · `VehicleTransformTrail_CopyFrom` |
| TU-23 | `MinimapMarker_CopyConstruct` (593 B)<br>`WorldMarker_ConstructAtPos` (578 B)<br>`TargetMarker_ConstructAtPos` (558 B) | `0x007F6060–0x007F6C40` · 25 funcs · `DrivingInAnAlleyTracker_GetMetricId`<br>`0x0081E080–0x0081EF30` · 24 funcs · `PauseMenuInputController_TriggerFlowAction10` |
| TU-24 | `IconEntry_MedianOfThree` (276 B)<br>`CutsceneMovieTrack_OpenMovie` (244 B)<br>`CutsceneDirector_RegisterLoadedScene` (243 B) | `0x00831170–0x00831F30` · 44 funcs · `CutsceneCoronaTrack_ScalarDeletingDtor`<br>`0x00835080–0x00835FA0` · 31 funcs · `OnlineSimpleConfirmDialogClient_Ctor` |
| TU-25 | `LzDict12_DecompressChunk` (481 B)<br>`ByteSwap_StructByFormat` (373 B)<br>`BinkPlayer_GetRenderFrameInfo` (251 B) | `0x0084E010–0x0084EFF0` · 42 funcs · `WwiseFileLayer_InitHook_Noop`<br>`0x0085A190–0x0085AF90` · 36 funcs · `FilePaths_SetRootDir` |
| TU-26 | `VehicleCollisionConfigMgr_SetPrimaryRoleMultipliers` (566 B)<br>`VehicleDeformablePart_GetHingeAngleLimits` (525 B)<br>`VehicleDeformablePart_GetHingePhysicsParams` (498 B) | `0x0086B0A0–0x0086BFA0` · 32 funcs · `VehicleDynamicsSnapshot_GetPosition`<br>`0x008620A0–0x00862F90` · 31 funcs · `InputAxisBinding_InitSteering` |
| TU-27 | `DynamicVehicleTrajectoryInput_Reset` (442 B)<br>`GameVehicle_BuildRenderBoundingBoxMatrix` (424 B)<br>`TowedRenderBounds_BuildBoundingCube` (412 B) | `0x008CE040–0x008CEF70` · 44 funcs · `GameVehicle_EndClosePanelsForSimDemotion`<br>`0x008CD090–0x008CDFE0` · 37 funcs · `ProximityVehicleFocusTracker_UpdateFocusPos` |
| TU-28 | `VehicleTrajectoryBuffer_ComputeLinearAccelAtIndex` (656 B)<br>`ZLib_TreesGenBitlen` (531 B)<br>`ZLib_LongestMatch` (344 B) | `0x00907010–0x00907DE0` · 27 funcs · `RoadSegment_GetLanesBegin`<br>`0x00909030–0x00909F40` · 23 funcs · `RoadSegment_GetLateralOffsetAtDistance_00909160` |
| TU-35 | `Quat_PackSmallestThree32` (460 B)<br>`DDS_CalcTotalFileSize` (440 B)<br>`FastMath_Exp` (352 B) | `0x00BB8070–0x00BB8FF0` · 37 funcs · `GpuQueryTracker_Construct`<br>`0x00BAF020–0x00BAFEB0` · 27 funcs · `FrameArena_SetOverride` |

## Subsystems and translation units

Counts show `SIZE` annotations and C++ token occurrences in source files. Log references point to lines in [REMATCH.md](../docs/REMATCH.md).

| Subsystem / source | Functions | Bytes | SIZE | volatile | _ReadWriteBarrier | noinline | Log |
|---|---:|---:|---:|---:|---:|---:|---|
| **ai** | 122 | 12,447 | 3 | 7 | 8 | 0 |  |
| `ai_path_manager_stuck.cpp` | 44 | 4,134 | 2 | 3 | 0 | 0 | [91](../docs/REMATCH.md#L91), [110](../docs/REMATCH.md#L110), [191](../docs/REMATCH.md#L191), [222](../docs/REMATCH.md#L222), [265](../docs/REMATCH.md#L265), [275](../docs/REMATCH.md#L275) |
| `ai_small_leaves.cpp` | 28 | 3,627 | 1 | 0 | 3 | 0 | [379](../docs/REMATCH.md#L379), [381](../docs/REMATCH.md#L381), [405](../docs/REMATCH.md#L405) |
| `ai_vehicle_pathfinder.cpp` | 46 | 4,131 | 0 | 4 | 5 | 0 | [71](../docs/REMATCH.md#L71), [127](../docs/REMATCH.md#L127), [188](../docs/REMATCH.md#L188), [204](../docs/REMATCH.md#L204), [229](../docs/REMATCH.md#L229), [253](../docs/REMATCH.md#L253), [275](../docs/REMATCH.md#L275), [276](../docs/REMATCH.md#L276), [292](../docs/REMATCH.md#L292), [324](../docs/REMATCH.md#L324) |
| `ai_vehicle_traffic_leaves.cpp` | 4 | 555 | 0 | 0 | 0 | 0 | [347](../docs/REMATCH.md#L347) |
| **audio** | 299 | 24,481 | 15 | 3 | 4 | 1 |  |
| `audio_manager.cpp` | 49 | 3,366 | 1 | 0 | 0 | 0 | [35](../docs/REMATCH.md#L35), [124](../docs/REMATCH.md#L124), [198](../docs/REMATCH.md#L198), [245](../docs/REMATCH.md#L245) |
| `audio_small_leaves.cpp` | 8 | 225 | 0 | 0 | 0 | 0 |  |
| `audio_subsystems.cpp` | 49 | 3,649 | 2 | 2 | 0 | 1 | [45](../docs/REMATCH.md#L45), [180](../docs/REMATCH.md#L180), [199](../docs/REMATCH.md#L199), [299](../docs/REMATCH.md#L299) |
| `commentary_event_accessors.cpp` | 5 | 103 | 0 | 0 | 0 | 0 | [157](../docs/REMATCH.md#L157), [202](../docs/REMATCH.md#L202) |
| `commentary_liab_leaves.cpp` | 6 | 645 | 0 | 0 | 0 | 0 | [337](../docs/REMATCH.md#L337) |
| `commentary_manager_core.cpp` | 42 | 3,439 | 3 | 1 | 0 | 0 | [93](../docs/REMATCH.md#L93), [218](../docs/REMATCH.md#L218), [261](../docs/REMATCH.md#L261), [273](../docs/REMATCH.md#L273), [295](../docs/REMATCH.md#L295), [300](../docs/REMATCH.md#L300) |
| `dialogs_leaderboard_oneshot.cpp` | 45 | 4,369 | 5 | 0 | 2 | 0 | [74](../docs/REMATCH.md#L74), [129](../docs/REMATCH.md#L129), [232](../docs/REMATCH.md#L232), [253](../docs/REMATCH.md#L253), [312](../docs/REMATCH.md#L312) |
| `particle_sound_median.cpp` | 1 | 273 | 0 | 0 | 0 | 0 | [336](../docs/REMATCH.md#L336) |
| `sim120hz_audio_bridge.cpp` | 47 | 3,663 | 2 | 0 | 0 | 0 | [67](../docs/REMATCH.md#L67), [211](../docs/REMATCH.md#L211), [268](../docs/REMATCH.md#L268), [303](../docs/REMATCH.md#L303) |
| `speech_particle_commentary.cpp` | 47 | 4,749 | 2 | 0 | 2 | 0 | [84](../docs/REMATCH.md#L84), [195](../docs/REMATCH.md#L195), [205](../docs/REMATCH.md#L205), [217](../docs/REMATCH.md#L217), [273](../docs/REMATCH.md#L273), [278](../docs/REMATCH.md#L278), [407](../docs/REMATCH.md#L407), [411](../docs/REMATCH.md#L411) |
| **camera** | 91 | 6,632 | 2 | 0 | 0 | 0 |  |
| `camera.cpp` | 28 | 2,159 | 1 | 0 | 0 | 0 | [62](../docs/REMATCH.md#L62) |
| `camera_controller_scene.cpp` | 42 | 2,669 | 1 | 0 | 0 | 0 | [48](../docs/REMATCH.md#L48), [309](../docs/REMATCH.md#L309) |
| `camera_scene_cross_tu.cpp` | 2 | 176 | 0 | 0 | 0 | 0 | [48](../docs/REMATCH.md#L48) |
| `camera_system.cpp` | 19 | 1,628 | 0 | 0 | 0 | 0 | [62](../docs/REMATCH.md#L62), [314](../docs/REMATCH.md#L314) |
| **citylock** | 107 | 9,626 | 5 | 3 | 1 | 1 |  |
| `citylock_active_barrier.cpp` | 1 | 17 | 0 | 0 | 0 | 0 | [178](../docs/REMATCH.md#L178) |
| `citylock_barrier_builder.cpp` | 1 | 38 | 0 | 0 | 0 | 0 | [166](../docs/REMATCH.md#L166) |
| `citylock_barriers.cpp` | 57 | 5,426 | 2 | 0 | 1 | 1 | [39](../docs/REMATCH.md#L39), [226](../docs/REMATCH.md#L226), [279](../docs/REMATCH.md#L279), [315](../docs/REMATCH.md#L315), [404](../docs/REMATCH.md#L404) |
| `route_arrow_array.cpp` | 2 | 182 | 0 | 0 | 0 | 0 | [146](../docs/REMATCH.md#L146) |
| `route_arrows_tracking.cpp` | 46 | 3,963 | 3 | 3 | 0 | 0 | [46](../docs/REMATCH.md#L46), [205](../docs/REMATCH.md#L205), [308](../docs/REMATCH.md#L308), [399](../docs/REMATCH.md#L399) |
| **cockpit** | 49 | 5,215 | 8 | 0 | 0 | 0 |  |
| `cockpit_occupant.cpp` | 47 | 5,213 | 8 | 0 | 0 | 0 | [49](../docs/REMATCH.md#L49), [168](../docs/REMATCH.md#L168), [170](../docs/REMATCH.md#L170), [422](../docs/REMATCH.md#L422), [433](../docs/REMATCH.md#L433) |
| `pedestrian_accessories.cpp` | 2 | 2 | 0 | 0 | 0 | 0 | [183](../docs/REMATCH.md#L183) |
| **common** | 199 | 18,039 | 14 | 3 | 2 | 11 |  |
| `chunk_rng_str_leaves.cpp` | 14 | 805 | 1 | 1 | 0 | 0 | [348](../docs/REMATCH.md#L348) |
| `chunk_str_math_leaves.cpp` | 18 | 1,815 | 2 | 2 | 2 | 0 | [338](../docs/REMATCH.md#L338) |
| `core_flow_cutscene_leaves.cpp` | 6 | 375 | 1 | 0 | 0 | 0 | [349](../docs/REMATCH.md#L349) |
| `core_math_1hop.cpp` | 4 | 439 | 1 | 0 | 0 | 0 | [364](../docs/REMATCH.md#L364) |
| `core_math_band_leaves.cpp` | 36 | 3,218 | 0 | 0 | 0 | 0 | [365](../docs/REMATCH.md#L365) |
| `core_math_leaves.cpp` | 10 | 2,867 | 0 | 0 | 0 | 0 | [327](../docs/REMATCH.md#L327), [392](../docs/REMATCH.md#L392), [420](../docs/REMATCH.md#L420) |
| `core_utils_leaves.cpp` | 29 | 1,799 | 3 | 0 | 0 | 0 | [339](../docs/REMATCH.md#L339) |
| `lua_cb_race_infra_leaves.cpp` | 21 | 1,451 | 2 | 0 | 0 | 0 | [350](../docs/REMATCH.md#L350), [437](../docs/REMATCH.md#L437) |
| `mat4_identity_leaf.cpp` | 1 | 115 | 0 | 0 | 0 | 0 | [366](../docs/REMATCH.md#L366) |
| `misc_high_fanin_leaves.cpp` | 19 | 1,916 | 2 | 0 | 0 | 0 | [351](../docs/REMATCH.md#L351), [406](../docs/REMATCH.md#L406) |
| `non_icf_stubs_leaves.cpp` | 13 | 17 | 0 | 0 | 0 | 0 |  |
| `vcall_two_hop_leaves.cpp` | 11 | 382 | 1 | 0 | 0 | 0 | [367](../docs/REMATCH.md#L367) |
| `zlib_core_leaves.cpp` | 17 | 2,840 | 1 | 0 | 0 | 11 | [340](../docs/REMATCH.md#L340) |
| **core** | 137 | 9,700 | 4 | 0 | 1 | 13 |  |
| `calibration_core.cpp` | 4 | 276 | 0 | 0 | 0 | 0 | [285](../docs/REMATCH.md#L285) |
| `core_input_scheduler_leaves.cpp` | 30 | 1,817 | 0 | 0 | 0 | 0 | [352](../docs/REMATCH.md#L352), [426](../docs/REMATCH.md#L426) |
| `engine_service_trivial_dtors.cpp` | 13 | 17 | 0 | 0 | 0 | 0 | [421](../docs/REMATCH.md#L421) |
| `gear_core.cpp` | 38 | 2,282 | 0 | 0 | 0 | 11 | [59](../docs/REMATCH.md#L59), [109](../docs/REMATCH.md#L109), [410](../docs/REMATCH.md#L410) |
| `vehicle_shadow_engine_slots.cpp` | 52 | 5,308 | 4 | 0 | 1 | 2 | [56](../docs/REMATCH.md#L56), [174](../docs/REMATCH.md#L174), [181](../docs/REMATCH.md#L181), [304](../docs/REMATCH.md#L304), [384](../docs/REMATCH.md#L384) |
| **cutscene** | 139 | 12,209 | 8 | 1 | 5 | 14 |  |
| `cutscene_director_audio.cpp` | 44 | 4,433 | 4 | 1 | 1 | 7 | [88](../docs/REMATCH.md#L88), [115](../docs/REMATCH.md#L115), [240](../docs/REMATCH.md#L240), [303](../docs/REMATCH.md#L303), [310](../docs/REMATCH.md#L310) |
| `cutscene_track_core.cpp` | 45 | 3,140 | 2 | 0 | 1 | 3 | [65](../docs/REMATCH.md#L65), [114](../docs/REMATCH.md#L114), [425](../docs/REMATCH.md#L425) |
| `cutscene_track_types.cpp` | 50 | 4,636 | 2 | 0 | 3 | 4 | [98](../docs/REMATCH.md#L98), [133](../docs/REMATCH.md#L133), [274](../docs/REMATCH.md#L274), [293](../docs/REMATCH.md#L293) |
| **fx** | 95 | 9,273 | 1 | 0 | 1 | 18 |  |
| `dynamic_light_pool.cpp` | 41 | 4,562 | 1 | 0 | 0 | 18 | [52](../docs/REMATCH.md#L52), [154](../docs/REMATCH.md#L154) |
| `particle_explosions.cpp` | 46 | 4,419 | 0 | 0 | 1 | 0 | [50](../docs/REMATCH.md#L50), [111](../docs/REMATCH.md#L111), [128](../docs/REMATCH.md#L128), [158](../docs/REMATCH.md#L158), [175](../docs/REMATCH.md#L175), [210](../docs/REMATCH.md#L210) |
| `shift_input_particle_leaves.cpp` | 8 | 292 | 0 | 0 | 0 | 0 | [353](../docs/REMATCH.md#L353) |
| **lua** | 286 | 32,818 | 4 | 1 | 3 | 4 |  |
| `lua_host.cpp` | 47 | 4,398 | 0 | 0 | 0 | 1 | [36](../docs/REMATCH.md#L36), [171](../docs/REMATCH.md#L171) |
| `lua_markers_props.cpp` | 48 | 5,722 | 4 | 1 | 0 | 2 | [70](../docs/REMATCH.md#L70), [125](../docs/REMATCH.md#L125), [159](../docs/REMATCH.md#L159) |
| `lua_modules_felony_shop.cpp` | 48 | 5,331 | 0 | 0 | 0 | 1 | [54](../docs/REMATCH.md#L54), [125](../docs/REMATCH.md#L125) |
| `lua_race_atlas_modules.cpp` | 48 | 6,587 | 0 | 0 | 0 | 0 | [100](../docs/REMATCH.md#L100) |
| `lua_spawn_routes_modules.cpp` | 48 | 5,208 | 0 | 0 | 3 | 0 | [89](../docs/REMATCH.md#L89) |
| `lua_spool_props_modules.cpp` | 47 | 5,572 | 0 | 0 | 0 | 0 | [81](../docs/REMATCH.md#L81) |
| **minimap** | 294 | 27,320 | 14 | 4 | 1 | 15 |  |
| `minimap_citylock_zap_small_leaves.cpp` | 12 | 796 | 0 | 0 | 0 | 0 | [354](../docs/REMATCH.md#L354) |
| `minimap_marker_manager.cpp` | 86 | 9,188 | 2 | 2 | 0 | 0 | [326](../docs/REMATCH.md#L326) |
| `minimap_mspace.cpp` | 45 | 3,185 | 1 | 1 | 0 | 2 | [61](../docs/REMATCH.md#L61), [148](../docs/REMATCH.md#L148), [244](../docs/REMATCH.md#L244) |
| `pip_civilian_traffic.cpp` | 50 | 5,226 | 5 | 0 | 0 | 0 | [87](../docs/REMATCH.md#L87), [192](../docs/REMATCH.md#L192), [214](../docs/REMATCH.md#L214), [234](../docs/REMATCH.md#L234), [266](../docs/REMATCH.md#L266), [282](../docs/REMATCH.md#L282), [295](../docs/REMATCH.md#L295), [433](../docs/REMATCH.md#L433) |
| `traffic_lane_movie.cpp` | 53 | 3,540 | 1 | 1 | 1 | 1 | [75](../docs/REMATCH.md#L75), [235](../docs/REMATCH.md#L235), [238](../docs/REMATCH.md#L238), [266](../docs/REMATCH.md#L266), [287](../docs/REMATCH.md#L287), [300](../docs/REMATCH.md#L300), [408](../docs/REMATCH.md#L408) |
| `traffic_road_selector.cpp` | 48 | 5,385 | 5 | 0 | 0 | 12 | [95](../docs/REMATCH.md#L95), [206](../docs/REMATCH.md#L206), [231](../docs/REMATCH.md#L231), [236](../docs/REMATCH.md#L236), [250](../docs/REMATCH.md#L250), [253](../docs/REMATCH.md#L253), [259](../docs/REMATCH.md#L259), [261](../docs/REMATCH.md#L261), [282](../docs/REMATCH.md#L282) |
| **network** | 270 | 22,328 | 29 | 8 | 3 | 11 |  |
| `async_net_ui_replay_1hop.cpp` | 6 | 392 | 0 | 0 | 0 | 0 | [368](../docs/REMATCH.md#L368) |
| `mood_loading_online_error.cpp` | 48 | 4,898 | 6 | 0 | 0 | 11 | [73](../docs/REMATCH.md#L73), [108](../docs/REMATCH.md#L108), [197](../docs/REMATCH.md#L197), [219](../docs/REMATCH.md#L219), [237](../docs/REMATCH.md#L237), [247](../docs/REMATCH.md#L247), [322](../docs/REMATCH.md#L322) |
| `network_event_sno.cpp` | 42 | 3,853 | 3 | 3 | 0 | 0 | [57](../docs/REMATCH.md#L57), [160](../docs/REMATCH.md#L160) |
| `network_small_leaves.cpp` | 5 | 111 | 0 | 0 | 0 | 0 | [355](../docs/REMATCH.md#L355) |
| `online_session_base.cpp` | 48 | 3,372 | 1 | 2 | 2 | 0 | [99](../docs/REMATCH.md#L99), [260](../docs/REMATCH.md#L260), [269](../docs/REMATCH.md#L269), [281](../docs/REMATCH.md#L281), [320](../docs/REMATCH.md#L320) |
| `orbit_string_online_access.cpp` | 49 | 4,712 | 13 | 1 | 1 | 0 | [86](../docs/REMATCH.md#L86), [130](../docs/REMATCH.md#L130), [152](../docs/REMATCH.md#L152), [163](../docs/REMATCH.md#L163), [186](../docs/REMATCH.md#L186), [313](../docs/REMATCH.md#L313), [320](../docs/REMATCH.md#L320) |
| `party_bus_manager.cpp` | 13 | 731 | 2 | 0 | 0 | 0 | [393](../docs/REMATCH.md#L393) |
| `sno_snv_managers.cpp` | 50 | 3,531 | 2 | 2 | 0 | 0 | [66](../docs/REMATCH.md#L66), [288](../docs/REMATCH.md#L288), [294](../docs/REMATCH.md#L294) |
| `snv_mgr_leaves.cpp` | 5 | 651 | 2 | 0 | 0 | 0 | [369](../docs/REMATCH.md#L369) |
| `snv_vehicle.cpp` | 1 | 12 | 0 | 0 | 0 | 0 | [144](../docs/REMATCH.md#L144) |
| `traffic_event_ids.cpp` | 3 | 65 | 0 | 0 | 0 | 0 | [143](../docs/REMATCH.md#L143) |
| **profile** | 106 | 12,219 | 13 | 0 | 0 | 0 |  |
| `input_control_sets.cpp` | 33 | 4,830 | 13 | 0 | 0 | 0 | [103](../docs/REMATCH.md#L103), [106](../docs/REMATCH.md#L106), [246](../docs/REMATCH.md#L246), [256](../docs/REMATCH.md#L256), [296](../docs/REMATCH.md#L296) |
| `profile_device_task.cpp` | 1 | 43 | 0 | 0 | 0 | 0 | [394](../docs/REMATCH.md#L394) |
| `profile_ext.cpp` | 42 | 4,519 | 0 | 0 | 0 | 0 | [35](../docs/REMATCH.md#L35), [38](../docs/REMATCH.md#L38), [151](../docs/REMATCH.md#L151), [187](../docs/REMATCH.md#L187), [200](../docs/REMATCH.md#L200), [203](../docs/REMATCH.md#L203), [208](../docs/REMATCH.md#L208), [209](../docs/REMATCH.md#L209), [228](../docs/REMATCH.md#L228), [299](../docs/REMATCH.md#L299) |
| `profile_manager.cpp` | 25 | 2,440 | 0 | 0 | 0 | 0 | [239](../docs/REMATCH.md#L239), [285](../docs/REMATCH.md#L285) |
| `profile_task_leaves.cpp` | 5 | 387 | 0 | 0 | 0 | 0 | [395](../docs/REMATCH.md#L395) |
| **render** | 265 | 25,264 | 22 | 15 | 6 | 21 |  |
| `d3d9_primitive_type.cpp` | 1 | 76 | 1 | 0 | 0 | 0 | [409](../docs/REMATCH.md#L409) |
| `d3d9_profiler.cpp` | 4 | 460 | 1 | 0 | 0 | 0 | [388](../docs/REMATCH.md#L388) |
| `d3d9_recycle_pool_ops.cpp` | 4 | 878 | 2 | 0 | 0 | 0 | [397](../docs/REMATCH.md#L397) |
| `d3d9_state_and_display_modes.cpp` | 17 | 923 | 0 | 0 | 0 | 0 | [396](../docs/REMATCH.md#L396) |
| `d3d9_texture_and_vertex_decl.cpp` | 5 | 1,022 | 0 | 0 | 0 | 0 | [398](../docs/REMATCH.md#L398) |
| `graphics_manager_core.cpp` | 60 | 4,783 | 5 | 4 | 3 | 0 | [77](../docs/REMATCH.md#L77), [131](../docs/REMATCH.md#L131), [263](../docs/REMATCH.md#L263) |
| `graphics_resource_mgr.cpp` | 44 | 5,520 | 5 | 2 | 2 | 20 | [92](../docs/REMATCH.md#L92), [134](../docs/REMATCH.md#L134), [204](../docs/REMATCH.md#L204), [224](../docs/REMATCH.md#L224), [243](../docs/REMATCH.md#L243), [413](../docs/REMATCH.md#L413) |
| `render_d3d_leaves.cpp` | 18 | 895 | 1 | 0 | 0 | 0 | [356](../docs/REMATCH.md#L356), [419](../docs/REMATCH.md#L419) |
| `render_small_leaves.cpp` | 15 | 1,222 | 5 | 3 | 0 | 0 | [380](../docs/REMATCH.md#L380) |
| `renderer_math_params.cpp` | 54 | 6,483 | 2 | 6 | 0 | 1 | [68](../docs/REMATCH.md#L68), [131](../docs/REMATCH.md#L131), [316](../docs/REMATCH.md#L316) |
| `scene_render_view.cpp` | 43 | 3,002 | 0 | 0 | 1 | 0 | [76](../docs/REMATCH.md#L76), [126](../docs/REMATCH.md#L126), [251](../docs/REMATCH.md#L251), [271](../docs/REMATCH.md#L271) |
| **replay** | 261 | 21,262 | 11 | 1 | 4 | 1 |  |
| `film_director_ui.cpp` | 42 | 5,067 | 1 | 0 | 0 | 0 | [41](../docs/REMATCH.md#L41), [185](../docs/REMATCH.md#L185), [269](../docs/REMATCH.md#L269) |
| `replay_core.cpp` | 5 | 98 | 0 | 0 | 0 | 0 |  |
| `replay_director_leaves.cpp` | 17 | 1,541 | 2 | 0 | 3 | 0 | [341](../docs/REMATCH.md#L341), [414](../docs/REMATCH.md#L414) |
| `replay_game_state.cpp` | 42 | 2,707 | 1 | 0 | 0 | 0 | [40](../docs/REMATCH.md#L40), [176](../docs/REMATCH.md#L176), [223](../docs/REMATCH.md#L223), [225](../docs/REMATCH.md#L225), [248](../docs/REMATCH.md#L248), [418](../docs/REMATCH.md#L418) |
| `replay_gameplay_leaves.cpp` | 33 | 1,855 | 2 | 0 | 0 | 0 | [357](../docs/REMATCH.md#L357), [430](../docs/REMATCH.md#L430) |
| `replay_spooler_snap.cpp` | 35 | 1,103 | 0 | 0 | 0 | 0 | [28](../docs/REMATCH.md#L28), [182](../docs/REMATCH.md#L182) |
| `replay_stream.cpp` | 26 | 2,422 | 0 | 0 | 0 | 0 | [29](../docs/REMATCH.md#L29), [257](../docs/REMATCH.md#L257), [416](../docs/REMATCH.md#L416) |
| `replay_system.cpp` | 19 | 2,171 | 0 | 1 | 0 | 0 | [138](../docs/REMATCH.md#L138), [262](../docs/REMATCH.md#L262) |
| `replay_system_leaves.cpp` | 6 | 291 | 1 | 0 | 1 | 0 | [342](../docs/REMATCH.md#L342) |
| `replay_ui_player_leaves.cpp` | 7 | 808 | 3 | 0 | 0 | 0 | [343](../docs/REMATCH.md#L343) |
| `replay_vehicle.cpp` | 24 | 2,326 | 1 | 0 | 0 | 1 | [104](../docs/REMATCH.md#L104), [105](../docs/REMATCH.md#L105), [164](../docs/REMATCH.md#L164), [248](../docs/REMATCH.md#L248), [259](../docs/REMATCH.md#L259), [415](../docs/REMATCH.md#L415) |
| `replay_vehicle_leaves.cpp` | 5 | 873 | 0 | 0 | 0 | 0 | [344](../docs/REMATCH.md#L344) |
| **scoring** | 142 | 10,888 | 3 | 0 | 0 | 3 |  |
| `flow_states_scoring.cpp` | 45 | 3,775 | 0 | 0 | 0 | 1 | [35](../docs/REMATCH.md#L35), [37](../docs/REMATCH.md#L37), [270](../docs/REMATCH.md#L270), [299](../docs/REMATCH.md#L299) |
| `flow_states_tail.cpp` | 50 | 4,433 | 0 | 0 | 0 | 2 | [51](../docs/REMATCH.md#L51), [184](../docs/REMATCH.md#L184), [267](../docs/REMATCH.md#L267), [417](../docs/REMATCH.md#L417) |
| `player_gameplay.cpp` | 45 | 2,625 | 3 | 0 | 0 | 0 | [42](../docs/REMATCH.md#L42), [227](../docs/REMATCH.md#L227) |
| `scoring_profile_replay_small_leaves.cpp` | 2 | 55 | 0 | 0 | 0 | 0 | [358](../docs/REMATCH.md#L358) |
| **ui** | 428 | 33,937 | 16 | 13 | 10 | 5 |  |
| `frontend_singleplayer_hud.cpp` | 48 | 3,124 | 2 | 0 | 1 | 0 | [85](../docs/REMATCH.md#L85), [207](../docs/REMATCH.md#L207), [320](../docs/REMATCH.md#L320) |
| `garage_frontend.cpp` | 48 | 4,259 | 2 | 3 | 2 | 1 | [78](../docs/REMATCH.md#L78), [215](../docs/REMATCH.md#L215), [258](../docs/REMATCH.md#L258), [271](../docs/REMATCH.md#L271) |
| `menu_controller_ops.cpp` | 48 | 4,452 | 2 | 0 | 3 | 0 | [82](../docs/REMATCH.md#L82), [196](../docs/REMATCH.md#L196), [302](../docs/REMATCH.md#L302) |
| `mmdk_math.cpp` | 28 | 2,032 | 0 | 0 | 0 | 0 | [359](../docs/REMATCH.md#L359) |
| `mmdk_menu_controller.cpp` | 48 | 1,945 | 1 | 0 | 2 | 1 | [80](../docs/REMATCH.md#L80) |
| `mmdk_ui_helpers.cpp` | 13 | 618 | 1 | 0 | 0 | 0 | [360](../docs/REMATCH.md#L360) |
| `multiplayer_online_hud.cpp` | 51 | 3,189 | 1 | 9 | 0 | 0 | [96](../docs/REMATCH.md#L96), [264](../docs/REMATCH.md#L264), [281](../docs/REMATCH.md#L281), [302](../docs/REMATCH.md#L302) |
| `singleplayer_hud_online.cpp` | 48 | 4,819 | 2 | 1 | 1 | 0 | [101](../docs/REMATCH.md#L101), [132](../docs/REMATCH.md#L132), [207](../docs/REMATCH.md#L207), [267](../docs/REMATCH.md#L267), [289](../docs/REMATCH.md#L289), [302](../docs/REMATCH.md#L302) |
| `ui_font_dialog.cpp` | 48 | 3,756 | 1 | 0 | 1 | 3 | [60](../docs/REMATCH.md#L60), [129](../docs/REMATCH.md#L129), [233](../docs/REMATCH.md#L233), [254](../docs/REMATCH.md#L254) |
| `ui_hud_leaves.cpp` | 19 | 1,856 | 1 | 0 | 0 | 0 | [345](../docs/REMATCH.md#L345) |
| `ui_hud_leaves_w8b.cpp` | 4 | 202 | 0 | 0 | 0 | 0 |  |
| `ui_screens_leaves.cpp` | 12 | 1,451 | 3 | 0 | 0 | 0 | [346](../docs/REMATCH.md#L346) |
| `ui_text_and_atlas.cpp` | 13 | 2,234 | 0 | 0 | 0 | 0 | [361](../docs/REMATCH.md#L361) |
| **vehicle** | 592 | 51,494 | 39 | 10 | 5 | 27 |  |
| `dynamic_vehicle_actor_leaves_p2.cpp` | 16 | 1,841 | 0 | 0 | 2 | 0 | [335](../docs/REMATCH.md#L335), [428](../docs/REMATCH.md#L428), [429](../docs/REMATCH.md#L429) |
| `felony_events_lists.cpp` | 30 | 1,725 | 2 | 0 | 0 | 0 | [107](../docs/REMATCH.md#L107), [119](../docs/REMATCH.md#L119), [272](../docs/REMATCH.md#L272) |
| `felony_vehicle_core.cpp` | 6 | 138 | 0 | 0 | 0 | 0 | [272](../docs/REMATCH.md#L272), [432](../docs/REMATCH.md#L432) |
| `game_vehicle_core.cpp` | 36 | 996 | 0 | 0 | 0 | 1 | [117](../docs/REMATCH.md#L117), [161](../docs/REMATCH.md#L161), [438](../docs/REMATCH.md#L438) |
| `game_vehicle_ext.cpp` | 53 | 4,417 | 2 | 0 | 0 | 0 | [43](../docs/REMATCH.md#L43), [142](../docs/REMATCH.md#L142), [148](../docs/REMATCH.md#L148), [177](../docs/REMATCH.md#L177), [264](../docs/REMATCH.md#L264), [387](../docs/REMATCH.md#L387) |
| `game_vehicle_kinematics.cpp` | 51 | 5,621 | 1 | 0 | 1 | 1 | [55](../docs/REMATCH.md#L55), [189](../docs/REMATCH.md#L189), [301](../docs/REMATCH.md#L301), [436](../docs/REMATCH.md#L436) |
| `game_vehicle_leaves.cpp` | 10 | 219 | 0 | 0 | 0 | 0 |  |
| `game_vehicle_leaves_p2.cpp` | 25 | 1,800 | 0 | 0 | 0 | 0 | [333](../docs/REMATCH.md#L333), [428](../docs/REMATCH.md#L428), [429](../docs/REMATCH.md#L429) |
| `lane_track_trajectory.cpp` | 44 | 4,463 | 2 | 0 | 1 | 0 | [72](../docs/REMATCH.md#L72), [118](../docs/REMATCH.md#L118), [190](../docs/REMATCH.md#L190), [201](../docs/REMATCH.md#L201), [305](../docs/REMATCH.md#L305) |
| `lane_track_trajectory_entries.cpp` | 2 | 4 | 0 | 0 | 0 | 0 | [179](../docs/REMATCH.md#L179) |
| `player_analysis_felony.cpp` | 47 | 4,622 | 2 | 0 | 0 | 0 | [47](../docs/REMATCH.md#L47), [139](../docs/REMATCH.md#L139), [142](../docs/REMATCH.md#L142), [216](../docs/REMATCH.md#L216), [255](../docs/REMATCH.md#L255), [385](../docs/REMATCH.md#L385) |
| `traffic_spooler_leaves.cpp` | 13 | 845 | 2 | 0 | 0 | 0 | [328](../docs/REMATCH.md#L328) |
| `vehicle_1hop.cpp` | 13 | 1,105 | 1 | 5 | 0 | 0 | [370](../docs/REMATCH.md#L370), [386](../docs/REMATCH.md#L386) |
| `vehicle_actors_leaves.cpp` | 25 | 1,344 | 1 | 0 | 0 | 0 | [329](../docs/REMATCH.md#L329), [400](../docs/REMATCH.md#L400) |
| `vehicle_containers_leaves.cpp` | 15 | 2,210 | 4 | 0 | 0 | 0 | [331](../docs/REMATCH.md#L331), [391](../docs/REMATCH.md#L391) |
| `vehicle_manager_leaves.cpp` | 10 | 763 | 1 | 0 | 1 | 0 | [330](../docs/REMATCH.md#L330), [401](../docs/REMATCH.md#L401) |
| `vehicle_pool_route_leaves.cpp` | 9 | 758 | 0 | 0 | 0 | 0 | [362](../docs/REMATCH.md#L362) |
| `vehicle_sim_anchor_getters.cpp` | 3 | 34 | 0 | 0 | 0 | 3 | [147](../docs/REMATCH.md#L147) |
| `vehicle_sim_arbiter.cpp` | 41 | 4,281 | 6 | 5 | 0 | 19 | [94](../docs/REMATCH.md#L94), [220](../docs/REMATCH.md#L220) |
| `vehicle_small_leaves.cpp` | 47 | 4,612 | 0 | 0 | 0 | 2 | [382](../docs/REMATCH.md#L382), [403](../docs/REMATCH.md#L403), [438](../docs/REMATCH.md#L438) |
| `vehicle_spatial_grid_leaves.cpp` | 30 | 3,705 | 5 | 0 | 0 | 0 | [332](../docs/REMATCH.md#L332), [389](../docs/REMATCH.md#L389) |
| `vehicle_spec_vsct.cpp` | 50 | 4,712 | 9 | 0 | 0 | 1 | [58](../docs/REMATCH.md#L58), [116](../docs/REMATCH.md#L116), [213](../docs/REMATCH.md#L213), [307](../docs/REMATCH.md#L307), [383](../docs/REMATCH.md#L383), [402](../docs/REMATCH.md#L402) |
| `vehicle_swap_leaves.cpp` | 16 | 1,279 | 1 | 0 | 0 | 0 | [334](../docs/REMATCH.md#L334), [390](../docs/REMATCH.md#L390), [432](../docs/REMATCH.md#L432), [435](../docs/REMATCH.md#L435) |
| **world** | 376 | 31,163 | 19 | 11 | 10 | 27 |  |
| `assist_manager_ctor.cpp` | 1 | 75 | 0 | 0 | 0 | 0 | [149](../docs/REMATCH.md#L149) |
| `atrd_record.cpp` | 1 | 53 | 0 | 0 | 0 | 0 | [150](../docs/REMATCH.md#L150) |
| `chunk_providers_async.cpp` | 47 | 3,718 | 4 | 0 | 0 | 8 | [69](../docs/REMATCH.md#L69), [173](../docs/REMATCH.md#L173), [270](../docs/REMATCH.md#L270) |
| `chunk_providers_audio.cpp` | 42 | 3,397 | 1 | 0 | 0 | 5 | [97](../docs/REMATCH.md#L97), [135](../docs/REMATCH.md#L135), [277](../docs/REMATCH.md#L277), [311](../docs/REMATCH.md#L311) |
| `chunk_providers_prop_bill.cpp` | 45 | 3,942 | 2 | 0 | 0 | 11 | [83](../docs/REMATCH.md#L83), [252](../docs/REMATCH.md#L252), [297](../docs/REMATCH.md#L297), [311](../docs/REMATCH.md#L311) |
| `hinf_prop_system.cpp` | 44 | 4,097 | 2 | 6 | 1 | 0 | [79](../docs/REMATCH.md#L79), [112](../docs/REMATCH.md#L112), [263](../docs/REMATCH.md#L263), [283](../docs/REMATCH.md#L283), [319](../docs/REMATCH.md#L319) |
| `orphanage_assist.cpp` | 42 | 3,573 | 2 | 1 | 0 | 0 | [63](../docs/REMATCH.md#L63), [167](../docs/REMATCH.md#L167) |
| `runtime_prop_fragments.cpp` | 48 | 4,578 | 2 | 0 | 4 | 0 | [90](../docs/REMATCH.md#L90), [136](../docs/REMATCH.md#L136), [249](../docs/REMATCH.md#L249), [262](../docs/REMATCH.md#L262), [283](../docs/REMATCH.md#L283), [297](../docs/REMATCH.md#L297), [317](../docs/REMATCH.md#L317), [319](../docs/REMATCH.md#L319) |
| `skydome_animated_prop.cpp` | 46 | 3,044 | 3 | 0 | 2 | 1 | [102](../docs/REMATCH.md#L102), [162](../docs/REMATCH.md#L162), [172](../docs/REMATCH.md#L172), [221](../docs/REMATCH.md#L221), [284](../docs/REMATCH.md#L284), [321](../docs/REMATCH.md#L321), [434](../docs/REMATCH.md#L434) |
| `speech_chunk_data.cpp` | 2 | 26 | 0 | 0 | 0 | 2 | [145](../docs/REMATCH.md#L145) |
| `spool_package_capacity.cpp` | 2 | 62 | 0 | 0 | 0 | 0 | [424](../docs/REMATCH.md#L424), [427](../docs/REMATCH.md#L427) |
| `world_cutscene_fx_1hop.cpp` | 2 | 490 | 0 | 1 | 0 | 0 | [371](../docs/REMATCH.md#L371) |
| `world_small_leaves.cpp` | 7 | 214 | 0 | 0 | 0 | 0 | [363](../docs/REMATCH.md#L363), [423](../docs/REMATCH.md#L423), [427](../docs/REMATCH.md#L427) |
| `world_streaming.cpp` | 47 | 3,894 | 3 | 3 | 3 | 0 | [64](../docs/REMATCH.md#L64), [137](../docs/REMATCH.md#L137), [169](../docs/REMATCH.md#L169), [256](../docs/REMATCH.md#L256), [259](../docs/REMATCH.md#L259), [306](../docs/REMATCH.md#L306), [318](../docs/REMATCH.md#L318), [412](../docs/REMATCH.md#L412) |
| **zap** | 333 | 27,132 | 3 | 7 | 0 | 1 |  |
| `ability_leaves.cpp` | 3 | 502 | 0 | 1 | 0 | 0 | [372](../docs/REMATCH.md#L372) |
| `citylock_autopilot.cpp` | 25 | 1,922 | 0 | 0 | 0 | 0 | [120](../docs/REMATCH.md#L120), [241](../docs/REMATCH.md#L241), [325](../docs/REMATCH.md#L325) |
| `ghost_car_leaves.cpp` | 5 | 638 | 0 | 0 | 0 | 0 | [373](../docs/REMATCH.md#L373) |
| `player_vehicle_mgr_leaves.cpp` | 7 | 390 | 0 | 0 | 0 | 0 | [374](../docs/REMATCH.md#L374) |
| `player_zap_controller.cpp` | 30 | 836 | 0 | 0 | 0 | 0 | [27](../docs/REMATCH.md#L27), [165](../docs/REMATCH.md#L165), [286](../docs/REMATCH.md#L286), [290](../docs/REMATCH.md#L290) |
| `zap_attack_shield.cpp` | 22 | 1,848 | 0 | 0 | 0 | 0 | [32](../docs/REMATCH.md#L32), [33](../docs/REMATCH.md#L33), [34](../docs/REMATCH.md#L34), [212](../docs/REMATCH.md#L212) |
| `zap_camera_ctrls.cpp` | 23 | 1,070 | 0 | 0 | 0 | 0 | [31](../docs/REMATCH.md#L31), [140](../docs/REMATCH.md#L140) |
| `zap_controller_band_leaves.cpp` | 25 | 826 | 0 | 0 | 0 | 0 | [375](../docs/REMATCH.md#L375) |
| `zap_core.cpp` | 12 | 364 | 0 | 0 | 0 | 0 | [141](../docs/REMATCH.md#L141) |
| `zap_core_extended.cpp` | 33 | 5,813 | 1 | 0 | 0 | 0 | [53](../docs/REMATCH.md#L53), [113](../docs/REMATCH.md#L113), [298](../docs/REMATCH.md#L298) |
| `zap_events_tasks.cpp` | 25 | 1,095 | 0 | 0 | 0 | 0 | [34](../docs/REMATCH.md#L34), [280](../docs/REMATCH.md#L280) |
| `zap_facade_leaves.cpp` | 10 | 307 | 0 | 0 | 0 | 0 | [376](../docs/REMATCH.md#L376) |
| `zap_gameplay_1hop.cpp` | 7 | 1,158 | 1 | 5 | 0 | 1 | [377](../docs/REMATCH.md#L377), [431](../docs/REMATCH.md#L431) |
| `zap_input_controller.cpp` | 20 | 649 | 0 | 0 | 0 | 0 | [30](../docs/REMATCH.md#L30), [242](../docs/REMATCH.md#L242), [291](../docs/REMATCH.md#L291) |
| `zap_lists_settings.cpp` | 17 | 1,594 | 0 | 0 | 0 | 0 | [141](../docs/REMATCH.md#L141), [156](../docs/REMATCH.md#L156) |
| `zap_math_settings_leaves.cpp` | 4 | 1,298 | 0 | 1 | 0 | 0 | [378](../docs/REMATCH.md#L378) |
| `zap_selector_spawn.cpp` | 14 | 1,102 | 0 | 0 | 0 | 0 | [121](../docs/REMATCH.md#L121), [153](../docs/REMATCH.md#L153), [230](../docs/REMATCH.md#L230) |
| `zap_state.cpp` | 10 | 772 | 1 | 0 | 0 | 0 | [122](../docs/REMATCH.md#L122), [193](../docs/REMATCH.md#L193) |
| `zap_transition_enter_l0.cpp` | 25 | 4,055 | 0 | 0 | 0 | 0 | [44](../docs/REMATCH.md#L44), [155](../docs/REMATCH.md#L155) |
| `zap_transition_tasks_l5.cpp` | 4 | 160 | 0 | 0 | 0 | 0 | [34](../docs/REMATCH.md#L34) |
| `zap_visual_controller.cpp` | 12 | 733 | 0 | 0 | 0 | 0 | [123](../docs/REMATCH.md#L123), [194](../docs/REMATCH.md#L194) |

## Verification and integration by source file

Outcome counts cover masked-exact functions. External names and collisions may affect several files. The global counts deduplicate names.

| Source | Verified | Unproven | Failed | Unknown | CI | /W3 | LNK2005 | Unresolved |
|---|---:|---:|---:|---:|---|---:|---:|---:|
| `ai/ai_path_manager_stuck.cpp` | 39 | 3 | 2 | 0 | unresolved | 0 | 0 | 16 |
| `ai/ai_small_leaves.cpp` | 28 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ai/ai_vehicle_pathfinder.cpp` | 41 | 0 | 5 | 0 | unresolved | 0 | 0 | 43 |
| `ai/ai_vehicle_traffic_leaves.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `audio/audio_manager.cpp` | 45 | 0 | 4 | 0 | unresolved | 0 | 0 | 25 |
| `audio/audio_small_leaves.cpp` | 8 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `audio/audio_subsystems.cpp` | 48 | 0 | 1 | 0 | unresolved | 0 | 0 | 38 |
| `audio/commentary_event_accessors.cpp` | 5 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/commentary_liab_leaves.cpp` | 6 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/commentary_manager_core.cpp` | 38 | 1 | 3 | 0 | unresolved | 0 | 0 | 16 |
| `audio/dialogs_leaderboard_oneshot.cpp` | 39 | 4 | 2 | 0 | unresolved | 0 | 0 | 23 |
| `audio/particle_sound_median.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/sim120hz_audio_bridge.cpp` | 41 | 1 | 5 | 0 | unresolved | 0 | 0 | 25 |
| `audio/speech_particle_commentary.cpp` | 42 | 5 | 0 | 0 | unresolved | 1 | 0 | 31 |
| `camera/camera.cpp` | 28 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `camera/camera_controller_scene.cpp` | 36 | 1 | 5 | 0 | unresolved | 0 | 0 | 17 |
| `camera/camera_scene_cross_tu.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `camera/camera_system.cpp` | 18 | 0 | 1 | 0 | unresolved | 0 | 0 | 17 |
| `citylock/citylock_active_barrier.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/citylock_barrier_builder.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/citylock_barriers.cpp` | 57 | 0 | 0 | 0 | unresolved | 0 | 0 | 32 |
| `citylock/route_arrow_array.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/route_arrows_tracking.cpp` | 44 | 0 | 2 | 0 | unresolved | 0 | 0 | 25 |
| `cockpit/cockpit_occupant.cpp` | 44 | 1 | 2 | 0 | unresolved | 0 | 0 | 24 |
| `cockpit/pedestrian_accessories.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `common/chunk_rng_str_leaves.cpp` | 14 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/chunk_str_math_leaves.cpp` | 18 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/core_flow_cutscene_leaves.cpp` | 6 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `common/core_math_1hop.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `common/core_math_band_leaves.cpp` | 36 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/core_math_leaves.cpp` | 10 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/core_utils_leaves.cpp` | 29 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/lua_cb_race_infra_leaves.cpp` | 21 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/mat4_identity_leaf.cpp` | 1 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/misc_high_fanin_leaves.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/non_icf_stubs_leaves.cpp` | 13 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `common/vcall_two_hop_leaves.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `common/zlib_core_leaves.cpp` | 17 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `core/calibration_core.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `core/core_input_scheduler_leaves.cpp` | 30 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `core/engine_service_trivial_dtors.cpp` | 13 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `core/gear_core.cpp` | 13 | 2 | 23 | 0 | unresolved | 0 | 0 | 39 |
| `core/vehicle_shadow_engine_slots.cpp` | 17 | 1 | 34 | 0 | unresolved | 0 | 0 | 28 |
| `cutscene/cutscene_director_audio.cpp` | 41 | 3 | 0 | 0 | unresolved | 0 | 0 | 44 |
| `cutscene/cutscene_track_core.cpp` | 34 | 1 | 10 | 0 | unresolved | 0 | 0 | 13 |
| `cutscene/cutscene_track_types.cpp` | 36 | 2 | 12 | 0 | unresolved | 0 | 0 | 47 |
| `fx/dynamic_light_pool.cpp` | 39 | 2 | 0 | 0 | unresolved | 0 | 0 | 25 |
| `fx/particle_explosions.cpp` | 41 | 2 | 3 | 0 | unresolved | 0 | 0 | 27 |
| `fx/shift_input_particle_leaves.cpp` | 8 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `lua/lua_host.cpp` | 44 | 3 | 0 | 0 | unresolved | 3 | 0 | 62 |
| `lua/lua_markers_props.cpp` | 30 | 7 | 11 | 0 | unresolved | 0 | 0 | 72 |
| `lua/lua_modules_felony_shop.cpp` | 22 | 10 | 16 | 0 | unresolved | 0 | 0 | 71 |
| `lua/lua_race_atlas_modules.cpp` | 31 | 0 | 17 | 0 | unresolved | 0 | 0 | 94 |
| `lua/lua_spawn_routes_modules.cpp` | 26 | 1 | 21 | 0 | unresolved | 0 | 0 | 85 |
| `lua/lua_spool_props_modules.cpp` | 23 | 9 | 15 | 0 | unresolved | 1 | 0 | 81 |
| `minimap/minimap_citylock_zap_small_leaves.cpp` | 12 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `minimap/minimap_marker_manager.cpp` | 86 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `minimap/minimap_mspace.cpp` | 30 | 12 | 3 | 0 | unresolved | 0 | 0 | 30 |
| `minimap/pip_civilian_traffic.cpp` | 39 | 9 | 2 | 0 | unresolved | 0 | 0 | 24 |
| `minimap/traffic_lane_movie.cpp` | 44 | 7 | 2 | 0 | unresolved | 0 | 0 | 33 |
| `minimap/traffic_road_selector.cpp` | 39 | 7 | 2 | 0 | unresolved | 0 | 0 | 32 |
| `network/async_net_ui_replay_1hop.cpp` | 6 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `network/mood_loading_online_error.cpp` | 30 | 17 | 1 | 0 | unresolved | 0 | 0 | 35 |
| `network/network_event_sno.cpp` | 25 | 9 | 8 | 0 | unresolved | 0 | 0 | 19 |
| `network/network_small_leaves.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `network/online_session_base.cpp` | 17 | 29 | 2 | 0 | unresolved | 0 | 0 | 43 |
| `network/orbit_string_online_access.cpp` | 27 | 20 | 2 | 0 | unresolved | 0 | 0 | 45 |
| `network/party_bus_manager.cpp` | 13 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `network/sno_snv_managers.cpp` | 36 | 9 | 5 | 0 | unresolved | 0 | 0 | 29 |
| `network/snv_mgr_leaves.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `network/snv_vehicle.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `network/traffic_event_ids.cpp` | 3 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `profile/input_control_sets.cpp` | 29 | 2 | 2 | 0 | unresolved | 2 | 0 | 27 |
| `profile/profile_device_task.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `profile/profile_ext.cpp` | 37 | 0 | 5 | 0 | unresolved | 2 | 0 | 31 |
| `profile/profile_manager.cpp` | 24 | 0 | 1 | 0 | unresolved | 0 | 0 | 23 |
| `profile/profile_task_leaves.cpp` | 5 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_primitive_type.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_profiler.cpp` | 4 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_recycle_pool_ops.cpp` | 4 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_state_and_display_modes.cpp` | 17 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_texture_and_vertex_decl.cpp` | 5 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/graphics_manager_core.cpp` | 58 | 2 | 0 | 0 | unresolved | 0 | 0 | 56 |
| `render/graphics_resource_mgr.cpp` | 35 | 8 | 1 | 0 | unresolved | 0 | 0 | 74 |
| `render/render_d3d_leaves.cpp` | 18 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/render_small_leaves.cpp` | 15 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `render/renderer_math_params.cpp` | 53 | 1 | 0 | 0 | unresolved | 0 | 0 | 25 |
| `render/scene_render_view.cpp` | 34 | 0 | 9 | 0 | unresolved | 0 | 0 | 39 |
| `replay/film_director_ui.cpp` | 32 | 8 | 2 | 0 | unresolved | 0 | 0 | 53 |
| `replay/replay_core.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `replay/replay_director_leaves.cpp` | 17 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `replay/replay_game_state.cpp` | 41 | 1 | 0 | 0 | unresolved | 0 | 0 | 12 |
| `replay/replay_gameplay_leaves.cpp` | 33 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `replay/replay_spooler_snap.cpp` | 33 | 0 | 2 | 0 | unresolved | 0 | 0 | 9 |
| `replay/replay_stream.cpp` | 24 | 0 | 2 | 0 | unresolved | 0 | 0 | 11 |
| `replay/replay_system.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 22 |
| `replay/replay_system_leaves.cpp` | 6 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `replay/replay_ui_player_leaves.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `replay/replay_vehicle.cpp` | 24 | 0 | 0 | 0 | unresolved | 0 | 0 | 9 |
| `replay/replay_vehicle_leaves.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `scoring/flow_states_scoring.cpp` | 25 | 2 | 18 | 0 | unresolved | 0 | 0 | 45 |
| `scoring/flow_states_tail.cpp` | 29 | 4 | 17 | 0 | unresolved | 0 | 0 | 43 |
| `scoring/player_gameplay.cpp` | 42 | 3 | 0 | 0 | unresolved | 0 | 0 | 35 |
| `scoring/scoring_profile_replay_small_leaves.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `ui/frontend_singleplayer_hud.cpp` | 44 | 2 | 2 | 0 | unresolved | 0 | 0 | 48 |
| `ui/garage_frontend.cpp` | 40 | 5 | 3 | 0 | unresolved | 0 | 0 | 48 |
| `ui/menu_controller_ops.cpp` | 44 | 1 | 3 | 0 | unresolved | 0 | 0 | 37 |
| `ui/mmdk_math.cpp` | 28 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/mmdk_menu_controller.cpp` | 25 | 2 | 21 | 0 | unresolved | 0 | 0 | 69 |
| `ui/mmdk_ui_helpers.cpp` | 13 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/multiplayer_online_hud.cpp` | 50 | 0 | 1 | 0 | unresolved | 0 | 0 | 23 |
| `ui/singleplayer_hud_online.cpp` | 42 | 3 | 3 | 0 | unresolved | 0 | 0 | 38 |
| `ui/ui_font_dialog.cpp` | 42 | 5 | 1 | 0 | unresolved | 0 | 0 | 23 |
| `ui/ui_hud_leaves.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/ui_hud_leaves_w8b.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/ui_screens_leaves.cpp` | 12 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/ui_text_and_atlas.cpp` | 13 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/dynamic_vehicle_actor_leaves_p2.cpp` | 16 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/felony_events_lists.cpp` | 23 | 0 | 7 | 0 | unresolved | 0 | 0 | 20 |
| `vehicle/felony_vehicle_core.cpp` | 4 | 0 | 2 | 0 | unresolved | 0 | 0 | 6 |
| `vehicle/game_vehicle_core.cpp` | 36 | 0 | 0 | 0 | unresolved | 0 | 0 | 9 |
| `vehicle/game_vehicle_ext.cpp` | 53 | 0 | 0 | 0 | unresolved | 0 | 0 | 35 |
| `vehicle/game_vehicle_kinematics.cpp` | 50 | 1 | 0 | 0 | unresolved | 0 | 0 | 51 |
| `vehicle/game_vehicle_leaves.cpp` | 10 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/game_vehicle_leaves_p2.cpp` | 25 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `vehicle/lane_track_trajectory.cpp` | 40 | 0 | 4 | 0 | unresolved | 0 | 0 | 36 |
| `vehicle/lane_track_trajectory_entries.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/player_analysis_felony.cpp` | 41 | 3 | 3 | 0 | unresolved | 0 | 0 | 20 |
| `vehicle/traffic_spooler_leaves.cpp` | 13 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/vehicle_1hop.cpp` | 13 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `vehicle/vehicle_actors_leaves.cpp` | 25 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_containers_leaves.cpp` | 15 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_manager_leaves.cpp` | 10 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_pool_route_leaves.cpp` | 9 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_sim_anchor_getters.cpp` | 3 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/vehicle_sim_arbiter.cpp` | 36 | 4 | 1 | 0 | unresolved | 0 | 0 | 29 |
| `vehicle/vehicle_small_leaves.cpp` | 47 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_spatial_grid_leaves.cpp` | 30 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_spec_vsct.cpp` | 47 | 2 | 1 | 0 | unresolved | 0 | 0 | 18 |
| `vehicle/vehicle_swap_leaves.cpp` | 16 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `world/assist_manager_ctor.cpp` | 0 | 1 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/atrd_record.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/chunk_providers_async.cpp` | 36 | 1 | 10 | 0 | unresolved | 0 | 0 | 23 |
| `world/chunk_providers_audio.cpp` | 35 | 0 | 7 | 0 | unresolved | 0 | 0 | 26 |
| `world/chunk_providers_prop_bill.cpp` | 35 | 5 | 5 | 0 | unresolved | 0 | 0 | 20 |
| `world/hinf_prop_system.cpp` | 38 | 4 | 2 | 0 | unresolved | 0 | 0 | 27 |
| `world/orphanage_assist.cpp` | 39 | 0 | 3 | 0 | unresolved | 0 | 0 | 26 |
| `world/runtime_prop_fragments.cpp` | 37 | 10 | 1 | 0 | unresolved | 0 | 0 | 26 |
| `world/skydome_animated_prop.cpp` | 32 | 13 | 1 | 0 | unresolved | 0 | 0 | 34 |
| `world/speech_chunk_data.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/spool_package_capacity.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/world_cutscene_fx_1hop.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `world/world_small_leaves.cpp` | 7 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/world_streaming.cpp` | 39 | 8 | 0 | 0 | unresolved | 0 | 0 | 43 |
| `zap/ability_leaves.cpp` | 3 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/citylock_autopilot.cpp` | 25 | 0 | 0 | 0 | unresolved | 0 | 0 | 25 |
| `zap/ghost_car_leaves.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/player_vehicle_mgr_leaves.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/player_zap_controller.cpp` | 30 | 0 | 0 | 0 | unresolved | 0 | 0 | 5 |
| `zap/zap_attack_shield.cpp` | 10 | 10 | 2 | 0 | unresolved | 0 | 0 | 13 |
| `zap/zap_camera_ctrls.cpp` | 12 | 2 | 9 | 0 | unresolved | 0 | 0 | 19 |
| `zap/zap_controller_band_leaves.cpp` | 25 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_core.cpp` | 12 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `zap/zap_core_extended.cpp` | 12 | 20 | 1 | 0 | unresolved | 0 | 0 | 60 |
| `zap/zap_events_tasks.cpp` | 17 | 0 | 8 | 0 | unresolved | 0 | 0 | 24 |
| `zap/zap_facade_leaves.cpp` | 10 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_gameplay_1hop.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_input_controller.cpp` | 16 | 2 | 2 | 0 | unresolved | 0 | 0 | 12 |
| `zap/zap_lists_settings.cpp` | 15 | 0 | 2 | 0 | unresolved | 0 | 0 | 9 |
| `zap/zap_math_settings_leaves.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_selector_spawn.cpp` | 10 | 1 | 3 | 0 | unresolved | 0 | 0 | 17 |
| `zap/zap_state.cpp` | 6 | 4 | 0 | 0 | unresolved | 0 | 0 | 17 |
| `zap/zap_transition_enter_l0.cpp` | 20 | 0 | 5 | 0 | unresolved | 0 | 0 | 48 |
| `zap/zap_transition_tasks_l5.cpp` | 0 | 0 | 4 | 0 | unresolved | 0 | 0 | 4 |
| `zap/zap_visual_controller.cpp` | 10 | 2 | 0 | 0 | unresolved | 0 | 0 | 15 |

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

## Knowledge base

19,531 functions · 9,730 fields · 2,117 globals · 1,680 vtables · 2,597 lua records
