# Pass 514 — Zero Failed Relocations Repo-Wide & 65 Render / RoadAtlas / Vehicle Matches

## Summary

Pass 514 lands **Track B Wave 3** (`build/spike/000F182C`, burning down all remaining **54 -> 0** failed relocations and **43 -> 0** relocation binding conflicts repo-wide — making `tools/verify_relocs.py` exit `0` across all 176 translation units for the first time) together with **+65 byte-exact PC 1.04 engine functions** across **TU-35 D3D9/Renderer (`+21`)**, **TU-28 ZLib/SafePrintf/RoadAtlas/RoadSegment/RoadLane (`+22`)**, and **TU-27 GameVehicle/DynamicVehicleActor/VehicleManager (`+22`)**.

| Metric | Pass 513 (`01ce44e`) | Pass 514 | Delta |
| --- | ---: | ---: | ---: |
| Matched functions (`progress/matches.json`) | 6,494 / 18,242 (35.60%) | **6,559 / 18,242 (35.96%)** | **+65** |
| Matched native bytes | 502,781 / 4,117,174 (12.2118%) | **505,284 / 4,117,174 (12.2726%)** | **+2,503 B** |
| Relocation-verified functions (`verify_relocs.py`) | 5,989 | **6,155** | **+166** |
| Relocation-unproven functions | 451 | **404** | **-47** |
| Relocation-failed functions | 54 | **0** | **-54 (-100%)** |
| Relocation binding conflicts | 43 | **0** | **-43 (-100%)** |
| Standalone headers (`ci_compile_link_diag.py`) | 550 / 550 | **554 / 554** | **+4 new, 0 fail** |
| Duplicate COFF symbols / `matched_va_mismatch` | 0 / 0 | **0 / 0** | **0** |
| Confirmed ABI conflicts (`audit_abi_signatures.py`) | 5 | **4** | **-1** |
| Type registry errors / unchecked headers | 1,225 / 0 | **1,224 / 0** | **-1 / 0** |
| UB audit (`CRITICAL` / `HIGH` / `MEDIUM` / parse errors) | 0 / 0 / 83 / 0 | **0 / 0 / 83 / 0** | **0** |

## Track B — Wave 3 Relocation Hardening (`54 -> 0` Failed, `43 -> 0` Binding Conflicts)

- **Cleared all 17 remaining failing TUs to `0` failed relocations** (`verify_relocs.py` exit `0` across all 176 TUs and 6,559 functions):
  - Aligned global, vtable, virtual-slot, and external callee signatures across `particle_explosions.cpp`, `mood_loading_online_error.cpp`, `mmdk_menu_controller.cpp`, `vehicle_spec_vsct.cpp`, `traffic_road_selector.cpp`, `world_streaming.cpp`, `singleplayer_hud_online.cpp`, `multiplayer_online_hud.cpp`, and 22 additional headers.
  - Replaced `InputControlSetManagerProxy` in `WorldStreaming.h` with canonical `InputControlSetManager` (`g_InputControlSetManagerA`), removing 1 confirmed ABI conflict (`5 -> 4`) and 1 unresolved external.
  - Preserved `0` COFF duplicate symbols by removing the compiler-materialized `TrafficLaneTrack::TrafficLaneTrack()` COMDAT in `TrafficRoadLaneTrack.h` and using an explicit countdown loop `for (int32_t i = 4; i >= 0; --i)` in `TrafficRoad::TrafficRoad()` (`0x00773DC0`).
- **Four new canonical shared headers (`+4` headers, all with `DSF_LAYOUT_ASSERT`, `unchecked: []`):**
  - `decomp/include/render/RenderViewTable.h` (shared by `RendererMathParams.h` and `GraphicsResourceMgr.h`)
  - `decomp/include/render/RenderQueueManager.h` (shared by `GraphicsManagerCore.h` and `GraphicsResourceMgr.h`)
  - `decomp/include/vehicle/VehicleSimAnchorHandle.h` (shared by `VehicleSimArbiter.h` and `VehicleManagerLeaves.h`)
  - `decomp/include/vehicle/VehicleDeletionCallbackMap.h` (shared by `GameVehicleKinematics.h` and `VehicleManagerLeaves.h`)
- **Additional ODR / field-ledger alignments:**
  - Extended `decomp/include/render/D3D9Profiler.h` (`RenderQueueProfiler::GetInstance`, `ResetFrame`) instead of duplicating `RenderQueueProfiler`.
  - Inherited `TrafficLaneConnector` from `JunctionLaneBezier` (`RoadLinkFields.h`), matching `symbols/fields.jsonl` offsets (`+0x00` `words[2]`, `+0x08` `delta_xyz[3]`, `+0x0E` `endpoint_flags`) with zero `reinterpret_cast`.
  - Updated `symbols/fields.jsonl` `dsf_Shader.pVertexDecl` (`0x198`) to canonical `dsf_D3D9VertexDeclaration *`.

## Track A — +65 Byte-Exact PC 1.04 Engine Functions

- **TU-35 D3D9 / Renderer (+21, from `000F182B`; `0x00BB97B0` deferred due to AOT index split at +31):**
  - `renderer_math_params.cpp` (+2): `FrameArena_Shutdown` (`0x00BAEF60`), `GraphicsRangePool::~GraphicsRangePool` (`0x00BB4730`).
  - `d3d9_recycle_pool_ops.cpp` (+16): `D3D9Device::GetDisplayModeCount` (`0x00BB01C0`), `RenderView::BindRenderPass` (`0x00BB41E0`), `RenderQueueHolder::PushFlushMarker`/`BeginFrame` (`0x00BB6490`, `0x00BB64B0`), `GpuQueryTracker::EndQuery` (`0x00BB7FC0`), `RenderQueueFacade::PushFlushMarker`/`ResetDeviceState`/`EnsureStatsAndPresent`/`ResetFrameBanks` (`0x00BB8260`, `0x00BB82B0`, `0x00BB82E0`, `0x00BB8300`), `MdxnWrapperBase::ScalarDeletingDtor` (`0x00BB9760`), `DrspJob::PollStatus` (`0x00BBBBF0`), `RenderQueueFilter_SignalConsumer`/`WaitForOutput` (`0x00BBBF70`, `0x00BBBF90`), `DefaultRenderStates::ResetAll` (`0x00BBC940`), `DefaultRenderStates_Shutdown` (`0x00BBC960`), `MaterialResource::ScalarDeletingDtor` (`0x00BC5400`).
  - `render_small_leaves.cpp` (+1): `SubmodelGeometryFull::IsComplete` (`0x00BB8A50`).
  - `d3d9_texture_and_vertex_decl.cpp` (+2): `D3D9VertexDeclaration::ScalarDeletingDtor` (`0x00BBFB50`), `Shader::SetVertexDeclaration` (`0x00BC29B0`).
- **TU-28 ZLib / SafePrintf / RoadAtlas / RoadSegment / RoadLane (+22, from `000F1838`):**
  - `zlib_core_leaves.cpp` (+1): `ZLib_FlushPending` (`0x008FD7E0`).
  - `chunk_rng_str_leaves.cpp` (+3): `Game_Snprintf` (`0x00903E90`), `Game_Vsnprintf` (`0x00903F20`), `Game_Snwprintf` (`0x00903F60`).
  - `traffic_lane_reset.cpp` (+18): `RoadAtlas::FindClosestConnectedRoad` (`0x009066E0`), `RoadSegment::GetEndpointMatrix`/`GetEndpointPosition`/`GetEndpointEdgeOffset`/`GetEndpointCurbOffset`/`GetTransformAtDistanceAndLateral` (`0x009070C0..0x00908360`), `RoadOffsetCurve::EvaluateEndpointPosition` (`0x0090C280`), `RoadLane::GetSpeedLimitForZone` (`0x0090D9C0`), `TrafficLaneConnector::EvaluatePosition`/`EvaluateEndpointPosition`/`ProjectPointToDistance` (`0x0090E410..0x0090E4B0`), `RoadSplineSpan::UpdateSubsegmentCache`/`EvaluateMatrixAtDistance`/`EvaluatePositionAtDistanceCached`/`EvaluatePositionAtDistance` (`0x00911510..0x00911980`), `TrafficZoneProfile::GetSettingsForZone` (`0x00916510`), `TrafficRngRange::SampleFloat`/`RollProbability` (`0x00916770`, `0x009167B0`).
- **TU-27 GameVehicle / DynamicVehicleActor / VehicleManager (+22, from `000F182A`):**
  - `game_vehicle_ext.cpp` (+5): `GameVehicle::EndClosePanelsForSimDemotion` (`0x008CE040`), `GetWheelsOnMovingBodyCount` (`0x008CE560`), `GetWheelSurfaceTypes` (`0x008CE590`), `GetDamage` (`0x008CE810`), `SetupInCarArms` (`0x008CEA40`).
  - `game_vehicle_core.cpp` (+5): `DynamicVehicleActor::SetDamage`/`GetAngularVelocity`/`GetRawLinearAcceleration`/`GetLinearAcceleration` (`0x008DB310..0x008DB370`), `VehicleAlertFxComponent::~VehicleAlertFxComponent` (`0x008E9780`).
  - `vehicle_manager_leaves.cpp` (+12): `VehicleWheelContact::CopyThunk` (`0x008C1B70`), `VehicleDeletionCallbackMap::InitPool` (`0x008C48E0`), `VehicleDeletionCallbackNode_DestroyByPtr` (`0x008C4F00`), `GameVehicleManager::FindVehicleSimAnchor`/`DispatchDeletionListeners` (`0x008C4F80`, `0x008C5160`), `TrackedNearbyVehicleSet::~TrackedNearbyVehicleSet` (`0x008CCDF0`), `VehicleActorPool_Init`/`Shutdown` (`0x008DADD0`, `0x008DADF0`), `VehicleLightSlot::Configure`/`Reset` (`0x008E6720`, `0x008E6740`), `TrailerPathPoolMgr::CreatePools`/`DestroyPools` (`0x008ED3B0`, `0x008ED3D0`).
