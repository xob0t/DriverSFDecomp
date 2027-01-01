# Pass 519 native functions and shared storage

The PC 1.04 landing gate matched 6,763 functions and 517,824 bytes. All 90 additions are in Reflections engine bands. Each of their 148 relocation sites verified independently. The service creator table evidence also promotes 0x0086A4C0, bringing the totals to 6,380 verified functions, 383 unproven and zero failed.

## Code and layouts

Replay serialization and playback now share one 0x3408-byte track metadata layout. The 128 shots start at +8, each 0x28 bytes. The recorded time, camera mode and extra arrays follow at +0x1408, +0x2408 and +0x2C08. The two prop consumers share the 0x70-byte type record and the 0x50-byte render submission. Cross-unit tests check those offsets and the adapter identifier and pedestrian grid. The Shift grid cell uses the two dispatch slots documented at 0x00DE4A80.

| Translation unit | New functions |
| --- | ---: |
| `decomp/src/ai/ai_dynamic_planner.cpp` | 2 |
| `decomp/src/ai/ai_road_routing.cpp` | 2 |
| `decomp/src/ai/ai_shuffle.cpp` | 1 |
| `decomp/src/ai/ai_spline_target.cpp` | 1 |
| `decomp/src/audio/world_audio_management.cpp` | 9 |
| `decomp/src/citylock/road_spawn_finder.cpp` | 4 |
| `decomp/src/common/road_geometry.cpp` | 9 |
| `decomp/src/render/d3d9_adapter_device.cpp` | 11 |
| `decomp/src/render/d3d9_adapter_info.cpp` | 1 |
| `decomp/src/render/screen_quad_tint.cpp` | 1 |
| `decomp/src/render/skidmark_ribbon_pool.cpp` | 4 |
| `decomp/src/render/terrain_marker_update.cpp` | 2 |
| `decomp/src/replay/replay_director_leaves.cpp` | 5 |
| `decomp/src/replay/replay_stream.cpp` | 1 |
| `decomp/src/replay/replay_system.cpp` | 4 |
| `decomp/src/ui/menu_background_movie_update.cpp` | 1 |
| `decomp/src/ui/replay_director_controls.cpp` | 4 |
| `decomp/src/vehicle/felony_spawn_manager.cpp` | 2 |
| `decomp/src/vehicle/vehicle_body_dynamics.cpp` | 5 |
| `decomp/src/vehicle/vehicle_component_helpers.cpp` | 4 |
| `decomp/src/vehicle/vehicle_control_queries.cpp` | 3 |
| `decomp/src/vehicle/vehicle_trail_transform.cpp` | 2 |
| `decomp/src/world/pedestrian_grid.cpp` | 7 |
| `decomp/src/world/sector_grid.cpp` | 5 |

## Storage evidence

Each address is in the zero-filled part of the PC data section. The global ledger identifies the storage. Both isolated and live COFF checks required one external definition in a non-COMDAT BSS section with room for the declared object before the next symbol or section end. The translation units are chosen owners for this reconstruction. Original object ownership remains unknown.

The camera registry includes its adjacent count at +0x200. The world overlay vector includes the three-component view at +4. The terrain wall-body loop uses the address one past the two pointers at 0x00585600. The 33 module alias pointers are static members of the native engine bindings.

| Ledger name | Address | Bytes | Verified sites |
| --- | --- | ---: | ---: |
| `g_AssertHandlerCallbackSlotPtr` | 0x0118F93C | 4 | 6 |
| `g_TerrainPatchWallBodies` | 0x01223F28 | 8 | 2 |
| `g_ShiftGridActiveJobCount` | 0x012249A8 | 4 | 2 |
| `ZapHighlightLuaModule_s_aliasName` | 0x0123B64C | 4 | 2 |
| `GamerTagLuaModule_s_aliasName` | 0x0123B6E8 | 4 | 2 |
| `MarkerLuaModule_s_aliasName` | 0x0123B824 | 4 | 2 |
| `ScorePromptLuaModule_s_aliasName` | 0x0123B994 | 4 | 2 |
| `PropSystemLuaModule_s_aliasName` | 0x0123BAD4 | 4 | 2 |
| `TransitionsLuaModule_s_aliasName` | 0x0123BC14 | 4 | 2 |
| `PvsDiagnosticsLuaModule_s_aliasName` | 0x0123BDDC | 4 | 2 |
| `AlleyChaserLuaModule_s_aliasName` | 0x0123BF20 | 4 | 2 |
| `BillboardManagerLuaModule_s_aliasName` | 0x0123BFB8 | 4 | 2 |
| `GuiSpoolerLuaModule_s_aliasName` | 0x0123C0D8 | 4 | 2 |
| `LocalisationSpoolerLuaModule_s_aliasName` | 0x0123C174 | 4 | 2 |
| `SpoolSystemLuaModuleBase_s_aliasName` | 0x0123C2C0 | 4 | 2 |
| `TrafficSpoolerLuaModule_s_aliasName` | 0x0123C358 | 4 | 2 |
| `VehicleLodSpoolerLuaModule_s_aliasName` | 0x0123C494 | 4 | 2 |
| `SpawnLuaModuleBase_s_aliasName` | 0x0123C6E8 | 4 | 2 |
| `RouteArrowsManagerLuaModule_s_aliasName` | 0x0123C780 | 4 | 2 |
| `IntelligentCameraLuaModule_s_aliasName` | 0x0123C8C4 | 4 | 2 |
| `ChaseManagerLuaModule_s_aliasName` | 0x0123CA04 | 4 | 2 |
| `OnlineRaceManagerLuaModule_s_aliasName` | 0x0123CB44 | 4 | 2 |
| `RaceManagerLuaModule_s_aliasName` | 0x0123CC8C | 4 | 2 |
| `AtlasLuaModuleBase_s_aliasName` | 0x0123CDEC | 4 | 2 |
| `ProfileSettingsLuaModule_s_aliasName` | 0x0123CE88 | 4 | 2 |
| `DemoLuaModule_s_aliasName` | 0x0123CF2C | 4 | 2 |
| `InterestingVehicleManagerLuaModule_s_aliasName` | 0x0123D06C | 4 | 2 |
| `g_LuaMod_damageFakerVehicleList_Alias` | 0x0123D664 | 4 | 1 |
| `g_LuaMod_AbandonedVehicles_Alias` | 0x0123D7A4 | 4 | 2 |
| `g_LuaMod_PlayerAnalysis_Alias` | 0x0123D9F4 | 4 | 2 |
| `g_LuaMod_Garages_Alias` | 0x0123DB34 | 4 | 2 |
| `g_LuaMod_Shop_Alias` | 0x0123DCF4 | 4 | 2 |
| `g_LuaMod_SplitScreen_Alias` | 0x0123DD90 | 4 | 2 |
| `g_LuaMod_Chase_Alias` | 0x0123DE2C | 4 | 2 |
| `g_LuaMod_FelonyVehicleSpawnManager_Alias` | 0x0123DF74 | 4 | 2 |
| `g_LuaMod_Getaway_Alias` | 0x0123E0B4 | 4 | 2 |
| `g_CityLockDefaultMaskTextureId` | 0x01244D78 | 8 | 4 |
| `g_BootSyncFlagTeardownNode` | 0x01435B98 | 8 | 3 |
| `g_CityLockWorldOverlayParams` | 0x01438844 | 16 | 4 |
| `g_CityLockMinimapOverlayParams` | 0x01438854 | 16 | 4 |
| `g_FileLayerSlotTable` | 0x0143D1C4 | 4 | 14 |
| `g_AsyncSpoolJobManager` | 0x01447498 | 4 | 1 |
| `g_AsyncSpoolInUpdateGuard` | 0x014474A0 | 1 | 3 |
| `g_AsyncSpoolCriticalSection` | 0x014474A4 | 24 | 2 |
| `g_ObjectPoolTableTeardownNode` | 0x0144775C | 8 | 3 |
| `g_ServiceCreatorTable` | 0x01449848 | 4 | 2 |
| `g_DefaultErrorSink` | 0x0144B878 | 4 | 2 |
| `g_RoadJunctionGeomTable` | 0x016DA81C | 4 | 1 |
| `g_DrawListThread_IsIdle` | 0x016ECB25 | 1 | 15 |
| `g_CameraRegistry` | 0x016ED53C | 516 | 6 |
| `g_FrameArenaBuffers` | 0x019B0C9C | 40 | 1 |
| `g_SubmodelOwner` | 0x019BBA74 | 4 | 1 |
| `g_RenderQueueFilter_WaitThreshold` | 0x01D466C4 | 4 | 1 |
| `g_RenderQueueFilter_ConsumerSemaphorePtr` | 0x01D46B28 | 4 | 2 |

The 144 verified storage references include references from newly added code. The diagnostic link resolved 59 previously missing symbols and introduced 37 new dependencies. The remaining 1,698 external names include 1,370 native names, 273 imports or library names and 55 synthetic names. The link remains incomplete.

The chunk close wrapper remains outside this pass because its direct call targets a jump thunk. The resource manager arrays and asynchronous task manager owner still need storage ownership evidence. The unverified pedestrian accessory manager offset and the unsupported vehicle tail boundary were also excluded.
