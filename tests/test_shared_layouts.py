"""Check the x86 member offsets that VC9 verifies on non-standard-layout types."""
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from audit_ub_false_positives import Audit, K, RECORDS


class SharedLayoutTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        # Audit loads the reference headers and field ledger. Each TU still
        # gets its own parse, and the cache below expires after each test.
        cls.audit = Audit(ROOT, None, {}, {})
        cls.addClassCleanup(cls.audit.input_digest)
        if cls.audit.errors:
            raise AssertionError(cls.audit.errors)

    def setUp(self):
        self.units = {}

    def check_views(self, units, record_name, size, alignment, **offsets):
        for unit in units:
            with self.subTest(unit=unit, record=record_name):
                if unit not in self.units:
                    before = self.audit.errors.copy()
                    parsed = self.audit.parse(ROOT / "decomp/src" / (unit + ".cpp"))
                    self.assertEqual(self.audit.errors, before, self.audit.errors - before)
                    self.units[unit] = parsed
                tu = self.units[unit]
                records = [c for c in tu.cursor.get_children()
                           if c.spelling == record_name and c.is_definition()
                           and (c.kind in RECORDS or c.kind == K.TYPEDEF_DECL)]
                self.assertEqual(len(records), 1)
                record = records[0].type.get_canonical()
                self.assertEqual(record.get_size(), size)
                self.assertEqual(record.get_align(), alignment)
                for member, offset in offsets.items():
                    self.assertEqual(record.get_offset(member), offset * 8, member)

    def test_service_directory_and_replay_memory(self):
        clients = ["core/main_flow_services", "replay/replay_memory"]
        self.check_views(clients + ["core/engine_singleton"], "Engine", 0x7EC, 4,
                         m_serviceSlots=0)
        self.check_views(clients, "ReplayMemoryManager", 0xC6008, 4,
                         m_streamRingBuffer=0, m_zlibScratchBuffer=0x80000,
                         m_dynamicSaveBuffer=0xC6000, m_allocFlags=0xC6004)
        self.check_views(clients, "ReplayMemoryAllocFlags", 4, 1,
                         m_fullStream=0, m_halfBuf0=1, m_halfBuf1=2, m_zlibScratch=3)
        self.check_views(["cockpit/pedestrian_replay"], "CharacterManagerSubobj",
                         0x22430, 4, m_replayPedestrianClient=0x22424)

    def test_render_queue_holder(self):
        clients = ["render/queue_arena", "render/queue_filter",
                   "render/d3d9_recycle_pool_ops", "render/graphics_manager_core"]
        self.check_views(clients, "RenderQueueHolder", 8, 4, manager=0, aux_object=4)
        self.check_views(clients, "RenderQueueManager", 0x130158, 4,
                         consumer_queue=8, sequence_counter=0x130150)

    def test_profile_and_ability_settings(self):
        profile = "lua/lua_race_atlas_modules"
        abilities = "lua/lua_ability_settings"
        self.check_views([profile, abilities], "Engine", 0x6B0, 4,
                         m_profileManager=0x36C, m_playerController=0x688,
                         m_raceManager=0x6A8)
        self.check_views([profile, abilities], "ProfileStatisticsData", 0x2C60, 4,
                         distanceTravelledSP=0x4D0, numZaps=0xA70, totalNumDrifts=0x10C0,
                         totalDriftDistance=0x10C4, numUniqueSwapModel=0x138C,
                         completedDares=0x2B20)
        self.check_views(["zap/ability_leaves", abilities], "RamAbility", 0x148, 4,
                         m_minimumCharge=0x4C, m_cameraMaxZoomOutDistance=0x68,
                         m_chargeAcceleration=0x84, m_embeddedSnapshot=0x8C)

    def test_progression_flag_tables(self):
        units = ["profile/profile_manager", "lua/lua_race_atlas_modules"]
        self.check_views(units, "ProfileProgressionEntry", 8, 4, id=0, flags=4)
        self.check_views(units, "ProfileProgression", 0x1A58, 4,
                         vehicles=0x38, garages=0x9B8, abilities=0xA08,
                         missions=0xAF8, dares=0x1098, challenges=0x1318,
                         collectables=0x1638)

    def test_camera_and_player_lua_services(self):
        cameras = ["camera/camera_system", "lua/lua_camera_player"]
        self.check_views(cameras, "Engine", 0x6CC, 4, m_cameraSystem=0x348,
                         m_cameraSceneManager=0x350, m_playerVehicleMgr=0x684,
                         m_heliCamManager=0x6C8)
        self.check_views(["core/vehicle_shadow_engine_slots", "lua/lua_camera_player"],
                         "HeliCam", 0x2908, 4, scan_rate_per_tick=0x2898,
                         cursor_friction=0x28C0, cursor_accel_scale=0x28C4,
                         scan_locked_out=0x2905)
        self.check_views(["scoring/player_gameplay", "lua/lua_player_vehicles"],
                         "Engine", 0x740, 4, m_activeVehiclesManager=0x150,
                         m_interestingVehicleManager=0x6D8, m_playerGamePlayManager=0x73C)

    def test_traffic_and_prop_storage(self):
        traffic = ["minimap/pip_civilian_traffic", "lua/lua_civilian_traffic"]
        self.check_views(traffic, "Engine", 0x798, 4, m_trafficSpooler=0x214,
                         m_trafficManager=0x758, m_gameVehicleManager=0x794)
        self.check_views(traffic, "CivilianTrafficManager", 0x5CA9F4, 4,
                         m_trafficAbandoned=0x5CA854, m_vehicleModelOverride=0x5CA9F0)
        self.check_views(["audio/sim120hz_audio_bridge", "lua/lua_markers_props",
                          "lua/lua_spool_props_modules"], "RuntimeProp", 0x1B0, 4,
                         m_listLinks=0, m_generation=0x194)

    def test_singleton_registry_and_engine_storage(self):
        core = "core/engine_singleton"
        self.check_views([core, "scoring/flow_states_scoring", "world/chunk_spool_pool"],
                         "SingletonDestructorNode", 8, 4, m_fn=0, m_next=4)
        self.check_views([core], "Engine", 0x7EC, 4, m_serviceSlots=0)
        self.check_views(["profile/input_control_sets", "replay/replay_stream"],
                         "Engine", 0x20, 4, m_platformHost=0x1C)

    def test_minimap_tracking_and_vehicle_effects(self):
        self.check_views(["lua/lua_vehicle_fx"], "VehicleFXConfig", 0x54, 4,
                         burnoutMainTempThreshold=0x1C, collisionImpulseFragmentSmall=0x30,
                         landingImpactSpeedThreshold=0x48, landingVelocityCoef=0x4C,
                         landingTimeout=0x50)
        self.check_views(["lua/lua_game_tracking", "lua/lua_race_atlas_modules"],
                         "Engine", 0x6B0, 4, m_gameTrackingManager=0x634,
                         m_playerController=0x688)
        self.check_views(["lua/lua_minimap_settings", "minimap/minimap_mspace"],
                         "Engine", 0x768, 4, m_minimapManager=0x760,
                         m_minimapMarkerManager=0x764)

    def test_lua_enums(self):
        units = ["lua/lua_markers_props", "lua/lua_modules_felony_shop",
                 "lua/lua_spool_props_modules", "lua/lua_race_atlas_modules",
                 "lua/lua_spawn_routes_modules"]
        units.append("lua/lua_registry")
        self.check_views(units, "LuaEnumEntry", 8, 4, name=0, value=4)
        self.check_views(units, "LuaEnumTable", 8, 4, m_forwardRef=0, m_reverseRef=4)
        for unit in units:
            with self.subTest(unit=unit):
                table, = (c for c in self.units[unit].cursor.get_children()
                          if c.spelling == "LuaEnumTable" and c.is_definition()
                          and c.kind in RECORDS)
                fields = [f.type.get_canonical().spelling for f in table.type.get_fields()]
                self.assertEqual(fields, ["int", "int"])
                registers = [list(c.get_arguments()) for c in table.get_children()
                             if c.kind == K.CXX_METHOD and c.spelling == "Register"]
                self.assertEqual([len(args) for args in registers], [2])
                tags = [args[1].type.get_pointee().get_declaration().spelling
                        for args in registers]
                self.assertEqual(tags, ["LuaEnumEntry"])
                builder, = (c for c in table.get_children()
                            if c.kind == K.CXX_METHOD and c.spelling == "BuildDirection")
                state, entries, reverse = builder.get_arguments()
                self.assertEqual(state.type.get_pointee().get_declaration().spelling, "lua_State")
                self.assertEqual(entries.type.get_pointee().get_declaration().spelling, "LuaEnumEntry")
                self.assertTrue(entries.type.get_pointee().is_const_qualified())
                self.assertEqual(reverse.type.spelling, "bool")

    def test_lua_controller_and_state_tables(self):
        self.check_views(["lua/lua_controller_manager", "lua/lua_host"],
                         "LuaControllerManager", 0x35AC0, 4, camera_action_maps=8,
                         menu_action_maps=0x10, pad_state_maps=0x18, active_state_stacks=0x359D8)
        self.check_views(["lua/lua_controller_manager"],
                         "LuaInputStateMap", 0x1ACE0, 4, buckets=0x1ACAC, all_entries_head=0x1ACD8)
        self.check_views(["lua/lua_controller_manager"],
                         "LuaInputStateStack", 0x74, 4, nodes=0xC, sentinel=0x6C)

    def test_camera_and_vehicle_snapshot(self):
        self.check_views(["camera/camera"], "ICamShot", 0x2D8, 4, m_flytoState=0x240)
        self.check_views(["common/core_utils_leaves", "vehicle/vehicle_manager_batch3"],
                         "VehicleDynamicsSnapshot", 0x84, 4, m_rotation3x4=0x10,
                         m_angularVelocity=0x50, m_validMask=0x80)

    def test_wheel_frame_and_driving_maps(self):
        self.check_views(["vehicle/vehicle_small_leaves"],
                         "VehicleWheel", 0x164, 4, m_contactFrame=0x44,
                         m_microSlipDisplacement=0x118, m_isDriven=0x15D)
        self.check_views(["vehicle/player_analysis_felony", "vehicle/driving_scores"],
                         "SafeDrivingTracker", 0xB0, 4, m_scores=0, m_timers=0x58)
        self.check_views(["world/junction_signal_timing", "minimap/traffic_lane_reset"],
                         "RoadJunctionArm", 0x40, 4, signal_time_offset=0x30,
                         packed_road_end_ref=0x34)

    def test_online_slot_and_flow_owner(self):
        self.check_views(["network/network_event_sno"], "NetworkClock", 0x20, 4,
                         m_pendingSlew=0x10, m_maxSlew=0x14, m_syncMode=0x1C)
        self.check_views(["world/orphanage_assist"],
                         "OnlineOrphanEntry", 0x78, 4, m_splineInfo=0x60, m_snv=0x20)
        self.check_views(["scoring/flow_states_scoring", "scoring/flow_states_tail"],
                         "FlowStateBehaviourBase", 8, 4, m_flowOwner=4)
        self.check_views(["world/world_streaming", "common/input_factory_leaves"],
                         "InputControlMap", 0x1414, 4, m_descTable=8, m_slots=0x10)

    def test_file_service_queue_and_streaming(self):
        units = ["core/file_layer_io", "core/file_service_queue"]
        self.check_views(units, "FileServiceLink", 8, 4, prev=0, next=4)
        self.check_views(units, "FileServiceNode", 12, 4, file=8)
        self.check_views(units, "FilesystemIOService", 0x2198, 4,
                         m_freeNodes=0x2000, m_freeCount=0x2004, m_usedCount=0x2008,
                         m_sentinel=0x218C, m_active=0x2194, m_hasPending=0x2195)
        self.check_views(["world/chunk_reader_lifetime", "world/scene_chunk_requests"],
                         "ChunkReader", 0x5618, 4, m_sourceMode=4, m_parentReader=0x5604)
        units = ["world/terrain_job_shutdown", "world/world_small_leaves"]
        self.check_views(units, "ShiftGridJobVector", 12, 4, data=0, capacity=4, count=8)
        self.check_views(units, "ShiftTerrainManager", 0x16620, 4,
                         low_detail_job=0x165E8, detailed_jobs=0x165F8,
                         m_shutdownRequested=0x1661E)

    def test_cutscene_vehicle_selection(self):
        self.check_views(["cutscene/vehicle_track_control"], "CutsceneVehicleTrack", 0x120, 4,
                         m_modelId=0xC8, m_isPlayer=0xEC, m_matchOnly=0xF4)
        self.check_views(["cutscene/vehicle_track_control"], "CutsceneSavedVehicleSnapshot",
                         0xBC, 4, m_modelId=0, m_sub20=0x20, m_deformSnapshot=0x4C)

    def test_creator_tables(self):
        units = ["common/object_pool_factory", "common/core_utils_leaves",
                 "common/input_factory_leaves"]
        self.check_views(units, "ClassCreatorTable", 0x448, 4, entries=0)
        self.check_views(units, "ServiceCreatorTable", 0x7EC, 4, entries=0)
        self.check_views(units, "ObjectPoolSpecTable", 0xC04, 4, m_entries=0, m_count=0xC00)

    def test_vehicle_track_and_quad_storage(self):
        track = ["cutscene/vehicle_track_control"]
        self.check_views(track, "MutableVehicleDynamicsHandle", 4, 4, ptr=0)
        self.check_views(track, "VehicleHandle", 4, 4, ptr=0)
        self.check_views(track, "CutsceneVehicleTrack", 0x120, 4, m_vehicleSpawned=0x109,
                         m_gameVehicle=0x114, m_externalVehicle=0x11C)
        self.check_views(["minimap/quad_batcher"], "QuadBatcher", 0x88, 8,
                         m_vertexBufferCount=8, m_quads=0x18, m_quadCount=0x78,
                         m_dirty=0x80, m_primsPerQuad=0x84)
        self.check_views(["vehicle/towing_interface"], "TowingLink", 0x78, 4,
                         m_kinematicsIface=0x58, m_isCoupled=0x75)

    def test_lua_registration(self):
        tables = ["lua/lua_markers_props", "lua/lua_modules_felony_shop",
                  "lua/lua_spool_props_modules"]
        units = tables + ["lua/lua_race_atlas_modules", "lua/lua_spawn_routes_modules"]
        self.check_views(units, "ReflectedLuaEntry", 16, 4, name=0, func=4,
                         upvalueKeys=8, docstring=12)
        self.check_views(tables, "LuaFunctionTable", 4, 4, m_tableRef=0)
        for unit in tables:
            with self.subTest(unit=unit):
                record, = (c for c in self.units[unit].cursor.get_children()
                           if c.spelling == "LuaFunctionTable" and c.is_definition()
                           and c.kind in RECORDS)
                field, = record.type.get_fields()
                self.assertEqual(field.type.get_canonical().spelling, "int")

    def test_profile_buffers(self):
        # The parser models VC9 STL widths. The live VC9 build checks both buffers too.
        self.check_views(["profile/profile_ext", "audio/audio_subsystems", "scoring/flow_states_scoring"],
                         "ProfileManager", 0x9BF8, 8, m_activeBlob=0xA4, m_stagingBlob=0x4D9C)

    def test_vehicle_kinematics(self):
        self.check_views(["vehicle/game_vehicle_kinematics"], "GameVehicle", 0x5F4, 4,
                         m_controlProxyMode2=0x550, m_spatialRoadProxy=0x578)

    def test_gameplay_tracking(self):
        units = ["citylock/route_arrow_array", "citylock/route_arrows_tracking",
                 "core/vehicle_shadow_engine_slots", "network/online_session_base"]
        self.check_views(units, "GameplayTracking", 0x2328, 8, m_eventNameMap=0x2254,
                         m_isEnabled=0x231C, m_sessionSeedQpc=0x2320)

    def test_camera_managers(self):
        units = ["camera/camera", "camera/camera_controller_scene",
                 "camera/camera_scene_cross_tu", "camera/camera_system"]
        self.check_views(units + ["cutscene/cutscene_director_audio"], "CameraSceneManager",
                         0x21E0, 4, m_outputState=0x16C, m_splineNodes=0x254,
                         m_lastAudioListenerMatrix=0x2198)
        self.check_views(units + ["zap/zap_transition_enter_l0"], "CameraController",
                         0xCC, 4, m_cameraMap=0x08, m_luaSimUpdateEnabled=0xC8)

    def test_cutscene_maps(self):
        units = ["cutscene/cutscene_director_audio", "lua/lua_spawn_routes_modules",
                 "scoring/flow_states_tail"]
        self.check_views(units, "CutsceneMapEntry", 16, 4, key=8, callbackRef=12, scenePtr=12)
        self.check_views(units, "KeyedMap16_64_Int", 0x414, 4, nodes=0x0C, sentinel=0x40C)
        self.check_views(units, "CutsceneDirector", 0xB48, 4, m_activeScene=0,
                         m_onCompleteLuaCbRef=8, m_hiddenVehicleCount=0x1E4,
                         m_preloadCallbackMap=0x2EC, m_loadedCutsceneMap=0x704,
                         m_preloadedBinBuffer=0xB1C, m_requestedCutsceneId=0xB2C,
                         m_isPausedForCameraScene=0xB46)

    def test_camera_system(self):
        units = ["camera/camera", "camera/camera_controller_scene", "camera/camera_scene_cross_tu",
                 "camera/camera_system", "minimap/minimap_mspace", "audio/sim120hz_audio_bridge",
                 "zap/zap_core_extended"]
        self.check_views(units, "CameraSystem", 8, 4, m_isSuspended=4)

    def test_prop_fragments(self):
        self.check_views(["world/runtime_prop_fragments", "ai/ai_path_manager_stuck"],
                         "PropFragmentManager", 0x5020, 8, m_frameCounter=0x14,
                         m_dynamicFragmentPool=0x18, m_particleDebrisPool=0x1D30,
                         m_fadingDebrisPool=0x42C8, m_vehiclePartFragmentPool=0x4A60,
                         m_activeImpactCarrierBody=0x5018, m_suppressVehicleUnregister=0x501C)

    def test_world_sectors(self):
        units = ["lua/lua_markers_props", "lua/lua_spool_props_modules",
                 "world/runtime_prop_fragments", "world/world_streaming"]
        self.check_views(units, "StagingSectorDesc", 0x18, 4, m_sectorId=0)
        self.check_views(units, "SceneResourceHeaderBase", 0x20, 4, m_desc=4)
        self.check_views(units, "SceneResource", 0x2C2C, 4, m_physics=0x20, m_callbackPalette=0x22C)
        self.check_views(units, "WorldSectorPoolNode", 0x2C34, 4, m_value=8)
        self.check_views(units, "WorldSectorPoolList", 0x347F0, 4,
                         m_sentinelPrev=0x347E8, m_sentinelNext=0x347EC)
        self.check_views(units, "WorldSectorPool", 0x34814, 4, m_sectorList=4,
                         m_mruStaticInstanceSector=0x34810)

    def test_atrd_grid(self):
        chunks = ["world/atrd_record", "world/chunk_providers_async"]
        scoring = ["scoring/flow_states_scoring"]
        self.check_views(chunks + scoring, "DynamicAtrdSpatialGrid", 0x9154, 4,
                         m_cellBuckets=0x8CB4, m_nextInstanceId=0x90B8, m_typeHandlers=0x90BC,
                         m_defaultHandler0=0x9108, m_defaultHandler18=0x9150)
        self.check_views(chunks, "ShiftAsrdAtrdOwner", 0x91F4, 4, m_dynamicAtrdGrid=0xA0)
        self.check_views(scoring, "ShiftAsrdAtrdOwner", 0x91F4, 4, m_grid=0xA0)

    def test_prop_proxy(self):
        self.check_views(["world/hinf_prop_system", "world/runtime_prop_fragments"],
                         "RuntimeProp", 0x1B0, 4, m_propTypeProxy=0xC8)

    def test_animated_props(self):
        self.check_views(["world/world_streaming", "world/skydome_animated_prop"],
                         "AnimatedPropManager", 0x19E0, 4, m_instances=4,
                         m_freeListSentinel=0x19CC, m_activeListSentinel=0x19D4,
                         m_halfRateAccumulator=0x19DC)

    def test_menu_screen(self):
        self.check_views(["ui/menu_controller_ops", "ui/mmdk_menu_controller", "ui/multiplayer_online_hud"],
                         "MenuScreen", 0x10, 4, m_menuController=4, m_mmdkPage=8, m_pageName=12)

    def test_loading_screen(self):
        self.check_views(["network/mood_loading_online_error", "network/online_session_base",
                          "replay/film_director_ui", "scoring/flow_states_tail"],
                         "LoadingScreenManager", 0x14, 4, m_loadingStatus=4, m_fchunkRequest=8,
                         m_isActive=12, m_menuLoadingFlagSet=13, m_iLoadingVarPtr=16)

    def test_zap_camera(self):
        self.check_views(["zap/zap_camera_ctrls", "zap/zap_selector_spawn"],
                         "ZapCamera", 0x4FC, 4, m_orbitRadius=0x4BC, m_orbitYawRad=0x4C0,
                         m_height=0x4C4, m_lowLevelFlagA=0x4E5, m_lowLevelFlagB=0x4E6,
                         m_preserveSlantDist=0x4E7)

    def test_ai_vehicle_controller(self):
        # The allocation continues beyond the supplied controller prefix.
        units = ["ai/ai_path_manager_stuck", "ai/ai_vehicle_pathfinder",
                 "world/orphanage_assist", "world/assist_manager_ctor"]
        # 0x0040D4E0 tests the contact flag and the driving flag at 0xCA8 + 0x2F.
        self.check_views(units, "AIDrivingParams", 0xD4, 4, m_forceHighLodAI=0x2F)
        self.check_views(units, "AIVehicleController", 0x10FC, 4,
                         m_agent=4, m_trackedTargets=0xBC0,
                         m_behaviourSubcontroller=0xC8C, m_drivingParams=0xCA8,
                         m_navState=0xD7C, m_lowLodDriveState=0xF5C,
                         m_gameVehicle=0xF98, m_aiLodLevel=0x10E4,
                         m_fakeDamageContactFlag=0x10F8)

    def test_particle_stop_callback(self):
        units = ["audio/audio_subsystems", "audio/speech_particle_commentary"]
        self.check_views(units, "AudioEmitterCallbackPayload", 8, 4, type=0, info=4)

    def test_city_lock(self):
        units = ["citylock/citylock_barriers", "citylock/citylock_barrier_builder",
                 "citylock/citylock_active_barrier", "core/vehicle_shadow_engine_slots",
                 "zap/citylock_autopilot", "zap/zap_attack_shield", "zap/zap_core_extended"]
        self.check_views(units, "CityLockManager", 0xAC0, 8, m_maskUvTransform=0x18,
                         m_barrierVisualSlots=0x3C, m_activeBarrierList=0xD0,
                         m_shaderFocusPos=0xA38, m_activeMaskTextureId=0xA88,
                         m_closestBoundaryPoint=0xA98)

    def test_traffic_spline_receivers(self):
        units = ["ai/ai_small_leaves"]
        self.check_views(units, "TrafficSplineSample", 0x24, 4,
                         m_track=0, m_iter=4, m_refPos=0x14)
        self.check_views(units, "TrafficSplineTarget", 0xAC, 4,
                         m_vftable=0, m_cache=4, m_iter=0x28, m_transform=0x38,
                         m_velocity=0x78, m_currentRoadId=0x88, m_nextRoadId=0x8A,
                         m_track=0x8C, m_dist=0x94, m_speed=0x98, m_updated=0xA8)

    def test_traffic_lane_iterators(self):
        units = ["ai/ai_vehicle_traffic_leaves"]
        self.check_views(units, "TrafficSlotIterator", 4, 4, m_node=0)
        self.check_views(units, "TrafficActiveVehicleList50", 0x26C, 4,
                         m_nodes=0xC, m_sentinel=0x264)
        self.check_views(units, "TrafficLaneTrack", 0x7FC, 4, m_tailSlot=0x4C4,
                         m_activeVehicles=0x4C8, m_firstVehicleId=0x7F4,
                         m_activeVehicleIdCount=0x7F8)
        self.check_views(["minimap/traffic_lane_movie"], "TrafficLaneTrack", 0x16C, 4,
                         m_startLanePtr=0x164, m_field168=0x168)

    def test_collision_threshold(self):
        units = ["replay/replay_gameplay_leaves", "citylock/route_arrows_tracking",
                 "core/vehicle_shadow_engine_slots"]
        self.check_views(units, "GameplayDrivingTracker", 0x1D84, 4,
                         m_lastCollidedVehicle=0x1CDC, m_seriousCollisionDeltaVThreshold=0x1CE8)

    def test_effect_and_siren_collections(self):
        self.check_views(["camera/camera"], "CameraEffectSystem", 0x230, 4, m_listeners=0x21C)
        units = ["vehicle/game_vehicle_ext", "ai/ai_vehicle_traffic_leaves"]
        self.check_views(units, "VehicleSirenAudioEntry", 0x18, 4, vehicle=4, distanceSq=0x10)
        self.check_views(units, "VehicleSirenEntries", 0x124, 4, entries=0, count=0x120)
        self.check_views(units, "VehicleSirenAudioService", 0x128, 4, m_initialized=0, m_active=4)

    def test_movie_player(self):
        self.check_views(["minimap/traffic_lane_movie", "minimap/pip_civilian_traffic",
                          "audio/commentary_manager_core", "audio/commentary_event_accessors"],
                         "MoviePlayer", 0xB8, 8, m_quadBatcher=0x08, m_binkPlayer=0x90,
                         m_currentFrame=0xA0, m_playParam=0xA4, m_isOpen=0xA8,
                         m_pendingPlay=0xA9, m_isPlaying=0xAA, m_loopFlag=0xAB,
                         m_completedNaturally=0xAC, m_hasSubtitles=0xAD,
                         m_subtitleStarted=0xAE, m_isPaused=0xAF, m_fieldB0=0xB0)

    def test_lua_vector(self):
        units = ["lua/lua_host", "lua/lua_markers_props", "lua/lua_race_atlas_modules",
                 "lua/lua_spawn_routes_modules", "lua/lua_spool_props_modules"]
        self.check_views(units, "LuaVec4f", 16, 4, x=0, y=4, z=8, w=12)
        expected = ROOT / "decomp/include/lua/LuaVec4f.h"
        for unit in units:
            with self.subTest(unit=unit):
                record, = (c for c in self.units[unit].cursor.get_children()
                           if c.spelling == "LuaVec4f" and c.is_definition())
                self.assertEqual(Path(record.location.file.name).resolve(), expected)

    def test_zap_visual(self):
        units = ["zap/zap_visual_controller", "zap/zap_state", "zap/zap_events_tasks",
                 "zap/zap_transition_enter_l0", "zap/zap_core_extended", "zap/player_zap_controller"]
        self.check_views(units, "ZapVisualController", 0xF0, 4, m_clipPlaneCtrl=0x18,
                         m_primarySelectionColour=0x3C, m_secondarySelectionColour=0x4C,
                         m_gamerTagHudEnabled=0xC8, m_targetBlockedFlag=0xCC, m_shiftRenderEffect=0xD4)
        self.check_views(["zap/zap_visual_controller", "zap/zap_state"],
                         "PlayerZapController", 0xEE4, 4, m_visualController=0x454)
        self.check_views(["zap/zap_events_tasks"], "PlayerZapController", 0xEE4, 4,
                         m_cameraMovementCtrl=0x3CC, m_visualController=0x454)

    def test_character_lifecycle_and_road_spatial(self):
        self.check_views(["cutscene/cutscene_track_types", "common/core_flow_cutscene_leaves"],
                         "AnimClipHandle", 4, 4, m_clip=0)
        self.check_views(["common/chunk_str_math_leaves", "minimap/traffic_road_selector"],
                         "RoadAtlas", 0x20, 4, m_roads=4)
        self.check_views(["common/chunk_str_math_leaves", "minimap/traffic_road_selector"],
                         "TrafficSettingsTable", 0x130, 4,
                         m_spatialRoads=0x54, m_laneSpeedLimits=0x84, m_lanes=0x8C,
                         m_spatialJunctions=0xFC, m_trafficModelIds=0x124,
                         m_zoneSettings=0x12C)
        self.check_views(["common/chunk_str_math_leaves"], "RoadJunction", 8, 2)
        self.check_views(["world/world_small_leaves"], "SceneModelType1", 0x544, 4,
                         state=4, buffer=0x540)
        self.check_views(["world/world_small_leaves"], "SceneModelType2", 0x570, 4,
                         buffer=0x20, state=0x544, mdxnLoaded=0x56A, softReleasePending=0x56D)

    def test_pass512_ui_cutscene_network_and_hardening(self):
        self.check_views(["render/graphics_manager_core"], "RenderStateHashNode", 0x10, 4,
                         m_paramId=0x08, m_value=0x0C)
        self.check_views(["render/graphics_manager_core"], "RenderStateHashTable", 0x26C, 4,
                         m_buckets=0x1EC, m_head=0x268)
        self.check_views(["citylock/citylock_active_barrier"], "CityLockRoadMask", 0x08, 4,
                         m_bitsOffset=0x04)
        self.check_views(["ui/ui_screens_leaves"], "OptionValueList", 0x6C, 4, m_count=0x68)
        self.check_views(["cutscene/cutscene_track_core"], "CutsceneScene", 0xF00, 4,
                         m_requestedVehicleLods=0xAF8, m_activeCharUpgrades=0xB54,
                         m_spoolCentreTrackUids=0xB9C)
        self.check_views(["network/network_small_leaves"], "PartySessionService", 0x5B4, 4,
                         m_hermesSessionBase=0x47C, m_memberDirtyFlag4D0=0x4D0,
                         m_memberDirtyFlag519=0x519, m_invitations=0x5A8)
        self.check_views(["camera/camera"], "CameraEffectRam", 0xB0, 4,
                         m_ramPhase=0x64, m_chargeRatio=0x70, m_impactStrength=0x74)
        self.check_views(["camera/camera"], "CameraEffectPullBack", 0x10, 4,
                         m_pullbackDistance=0x04, m_behaviourScale=0x08)

    def test_pass513_reloc_hardening_and_engine_batch(self):
        self.check_views(["replay/replay_spooler_snap", "replay/replay_system"],
                         "ReplayTrafficSpoolerProxy", 0x270, 4,
                         m_field_04=0x04, m_restoreState=0x08, m_pendingSnapshot=0x0C)
        self.check_views(["network/snv_mgr_leaves", "network/sno_snv_managers",
                          "core/vehicle_shadow_engine_slots"],
                         "SNVEventSyncComponentMgr", 0xC14, 4)
        self.check_views(["network/snv_mgr_leaves", "network/sno_snv_managers"],
                         "SNVDamageEventComponent", 0x28, 4,
                         m_lastSendTimeMs=0x18, m_pendingDamageDelta=0x1C,
                         m_lastAttackerSnvId=0x20, m_gameVehicle=0x24)
        self.check_views(["render/render_small_leaves", "render/graphics_manager_core"],
                         "RenderViewport", 0x128, 4,
                         m_renderCallback=0x04, context=0x08, external_camera=0x124)
        self.check_views(["network/party_bus_manager", "ui/singleplayer_hud_online",
                          "ui/multiplayer_online_hud"],
                         "ColorRGBA", 4, 1, r=0, g=1, b=2, a=3)
        self.check_views(["profile/profile_ext"], "ProfileSection6", 0x404, 4, m_count=0x400)
        self.check_views(["profile/profile_ext"], "ProfileStatistics", 0x2C60, 4,
                         distance_travelled_sp=0x4D0, num_zaps=0xA70,
                         willpower_totals=0x1398, challenge_times=0x15B8,
                         achievements=0x2990)
        self.check_views(["world/world_small_leaves"], "GuiSpooler", 0x273C, 4,
                         m_requestQueue=0x2278, m_loadedList=0x240C, m_releaseQueue=0x25A0)

    def test_pass514_zero_failed_relocs_and_engine_batch(self):
        self.check_views(["render/renderer_math_params", "render/d3d9_recycle_pool_ops",
                          "render/graphics_resource_mgr"],
                         "RenderViewTable", 1, 1)
        self.check_views(["render/graphics_manager_core", "render/d3d9_recycle_pool_ops",
                          "render/graphics_resource_mgr"],
                         "RenderQueueManager", 0x130158, 4,
                         producer_queue=0x04, queue_ptrs=0x130148, sequence_counter=0x130150)
        self.check_views(["render/d3d9_profiler", "render/d3d9_recycle_pool_ops"],
                         "RenderQueueProfiler", 0x87A4, 4,
                         free_head=0x00, active_count=0x08, buckets=0x8710)
        self.check_views(["render/d3d9_texture_and_vertex_decl"],
                         "D3D9VertexDeclaration", 0x110, 4,
                         element_descs=0x04, element_count=0x104,
                         vertex_stride=0x108, d3d_decl=0x10C)
        self.check_views(["render/d3d9_texture_and_vertex_decl"],
                         "Shader", 0x19C, 4, pVertexDecl=0x198)
        self.check_views(["minimap/traffic_lane_reset", "minimap/traffic_lane_movie"],
                         "JunctionLaneBezier", 0x10, 4,
                         delta_xyz=0x08, endpoint_flags=0x0E)
        self.check_views(["minimap/traffic_lane_reset", "minimap/traffic_lane_movie"],
                         "TrafficLaneConnector", 0x18, 4,
                         m_length=0x10, m_srcLaneIndex=0x14, m_dstLaneIndex=0x16)
        self.check_views(["vehicle/vehicle_sim_arbiter", "vehicle/vehicle_manager_leaves"],
                         "VehicleSimAnchorHandle", 4, 4, m_ptr=0)
        self.check_views(["vehicle/game_vehicle_kinematics", "vehicle/vehicle_manager_leaves"],
                         "VehicleDeletionCallbackMap", 0x2BDC, 4,
                         freeHead=0x00, entries=0x0C, sentinel=0x2BCC, m_isDispatching=0x2BD8)
        self.check_views(["vehicle/vehicle_manager_leaves"], "VehicleWheelContact", 0xA0, 4,
                         m_wheelHubWorldPos=0x0C, m_surfaceBasisMat=0x44, m_hasContact=0x9D)
        self.check_views(["ui/singleplayer_hud_online", "ui/multiplayer_online_hud"],
                         "OnlineMenuController", 0xFC, 4,
                         m_voiceChatSlots=0x30, m_playerIconSprites=0xC0,
                         m_selectedPlayerIdx=0xF5)

    def test_pass515_zero_abi_lua_core_and_file_layer(self):
        self.check_views(["lua/lua_markers_props", "lua/lua_race_atlas_modules",
                          "vehicle/game_vehicle_ext", "cutscene/cutscene_track_types"],
                         "EngineServiceHandle", 4, 4, m_ptr=0)
        self.check_views(["common/chunk_str_math_leaves", "world/chunk_providers_prop_bill"],
                         "ChunkReader", 0x5618, 4)
        self.check_views(["cockpit/cockpit_occupant", "core/vehicle_shadow_engine_slots",
                          "world/hinf_prop_system"],
                         "ShiftRequestManager", 0x40, 1)
        self.check_views(["audio/dialogs_leaderboard_oneshot", "profile/profile_manager",
                          "replay/film_director_ui", "ui/ui_font_dialog"],
                         "StringManager", 0x2C, 4, m_primary=0x14, m_secondary=0x20)
        self.check_views(["minimap/minimap_marker_manager", "render/renderer_math_params"],
                         "Vec2f", 8, 4, x=0, y=4)
        self.check_views(["cutscene/cutscene_director_audio", "cutscene/cutscene_track_core",
                          "replay/replay_spooler_snap"],
                         "Quatf", 0x10, 4, x=0, y=4, z=8, w=12)
        self.check_views(["core/file_layer_io", "core/file_service_queue"], "Win32AsyncFile", 0x3C, 4,
                         m_overlapped=0x0C, m_hFile=0x24, m_alignedFileSize=0x28,
                         m_isOpen=0x38, m_isBusy=0x39)
        self.check_views(["core/file_layer_io"], "FileLayerSlotTable", 0xA4, 4,
                         m_slots=0)
        self.check_views(["core/file_layer_io", "audio/audio_manager"],
                         "CAkFilePackage", 0x30, 4)

    def test_pass516_wave5_chunk_factory_and_vehicle_batch(self):
        self.check_views(["core/file_layer_io", "common/vcall_two_hop_leaves",
                          "world/chunk_spool_pool"],
                         "CriticalSection", 0x18, 4, m_lockCount=4, m_spinCount=0x14)
        self.check_views(["world/chunk_spool_pool", "common/input_factory_leaves"],
                         "ObjectPoolSlot", 0x18, 4,
                         m_buffer=0, m_freeCount=8, m_elemSize=0x0C,
                         m_capacity=0x10, m_activeCount=0x14)
        self.check_views(["world/chunk_spool_pool", "common/chunk_str_math_leaves",
                          "world/chunk_providers_prop_bill"],
                         "ChunkReader", 0x5618, 4,
                         m_fileHandle=0x5600, m_parentReader=0x5604, m_openSucceeded=0x5615)
        self.check_views(["world/chunk_spool_pool", "common/input_factory_leaves",
                          "vehicle/player_analysis_felony"],
                         "VehicleSpecManager", 0x6A0, 4, m_specMap=0x254)
        self.check_views(["vehicle/vehicle_manager_batch3", "vehicle/game_vehicle_ext"],
                         "VehicleRenderDamageComponent", 0xA0, 8,
                         m_attachedPartMask=0, m_zoneDamage=0x18, m_variantIndex=0x99)
        self.check_views(["vehicle/vehicle_manager_batch3", "vehicle/vehicle_manager_leaves"],
                         "VehicleDeletionCallbackNode", 0x14, 4,
                         callback_type=0, lua_ref=4, prev=0x10)
        self.check_views(["zap/zap_core", "zap/zap_state", "zap/zap_core_extended",
                          "zap/zap_transition_enter_l0"],
                         "ZapLevel", 4, 4)
        self.check_views(["replay/replay_system", "replay/replay_stream",
                          "replay/replay_core"],
                         "ReplayStreamHeader", 0x7FF8, 4)

    def test_camera_and_prop_outputs(self):
        self.check_views(["camera/camera_controller_scene", "camera/camera_scene_cross_tu",
                          "world/world_cutscene_fx_1hop"],
                         "CameraSceneOutput", 0x9C, 4, m_worldMatrix=4,
                         m_prevWorldMatrix=0x44, m_upVector=0x84, m_behaviourType=0x94)
        self.check_views(["world/runtime_prop_fragments", "world/skydome_animated_prop"],
                         "RenderBoundsBox", 0x40, 4, m_origin=0, m_axisExtents=0x10)

    def test_character_slice_layouts(self):
        units = ["cockpit/character_update_slices", "cockpit/cockpit_occupant"]
        self.check_views(units, "PedestrianUpdateSlot", 0xA4, 4,
                         m_lookAtTarget=0x40, randomSample=0x80, m_hasLookAt=0x9C)
        for channel, size, active in (("InCarArms", 0x440, 0x438),
                                      ("VehicleOccupant", 0x10340, 0x10338),
                                      ("OutdoorChar", 0x12980, 0x12978),
                                      ("CirclingRaven", 0x13280, 0x13278),
                                      ("CutsceneChar", 0x4AC0, 0x4AB8)):
            self.check_views(units[:1], channel + "UpdateChannel", size, 4,
                             m_slices=0x10, m_activeSlice=active)

    def test_stunt_thresholds_and_vehicle_handles(self):
        units = ["scoring/flow_states_scoring", "scoring/stunt_callbacks"]
        self.check_views(units, "ScoringDistanceCallbacks", 0x40, 4, data=0, count=0x3C)
        self.check_views(units, "DriftScoring", 0xA8, 4,
                         drift_callbacks=0x1C, primary_tag_handle=0x5C)
        self.check_views(units, "JumpScoring", 0x78, 4,
                         distance_callbacks=0x24, primary_tag_handle=0x64)
        for handle in ("TrailComponentAllocHandle", "PulseOverlayHandle", "RenderDamageHandle"):
            self.check_views(["vehicle/vehicle_pool_allocations", "vehicle/game_vehicle_ext",
                              "vehicle/game_vehicle_kinematics"], handle, 4, 4, ptr=0)
        self.check_views(["vehicle/vehicle_deletion_listeners", "vehicle/game_vehicle_kinematics"],
                         "VehicleDeletionCallbackMap", 0x2BDC, 4, sentinel=0x2BCC, m_isDispatching=0x2BD8)

    def test_replay_and_prop_shared_records(self):
        self.check_views(["replay/replay_director_leaves", "replay/replay_gameplay_leaves"],
                         "ReplayDirectorTrackMetadata", 0x3408, 4,
                         m_customShots=8, m_recordedTimes50Hz=0x1408,
                         m_recordedCamModes=0x2408, m_recordedExtras=0x2C08)
        units = ["world/runtime_prop_fragments", "world/hinf_prop_system"]
        self.check_views(units, "RuntimePropRenderSubmission", 0x50, 4,
                         m_bounds=0, m_flags=0x40, m_prop=0x44)
        self.check_views(units, "PropTypeRecord", 0x70, 8,
                         m_uid64=0x40, m_firstChildIndex=0x66, m_childCount=0x68)

    def test_adapter_and_grid_records(self):
        self.check_views(["render/d3d9_adapter_device", "render/d3d9_adapter_info",
                          "render/d3d9_state_and_display_modes"],
                         "D3D9AdapterInfo", 0x488, 4,
                         identifier=0xC, modes_first=0x464, supportedFormatsVec=0x470)
        self.check_views(["world/pedestrian_grid", "world/world_small_leaves"],
                         "PedestrianZoneGrid", 0x10120, 4, pending_road_edges=0xF204,
                         sidewalk_chain_liveness=0xFF84, grid_counters_and_area=0x10108)
        self.check_views(["render/terrain_marker_update"], "TerrainMarkerSlot", 0x1068, 8,
                         m_renderMeshHandle=0x1040, m_spawnWorldMarker=0x1060)

    def test_provider_pools_and_overtaking(self):
        units = ["world/resource_provider_pools", "world/provider_listeners"]
        self.check_views(units, "UidlManager", 0x150, 4, m_tables=0x10,
                         m_tableCount=0xE0, m_freeList=0xE4)
        self.check_views(units, "ModlProvider", 0x774, 4,
                         m_wrappers=0x10, m_freeList=0x4FC)
        self.check_views(units, "AdvtResourcePool", 0xB24, 4,
                         m_wrappers=0x10, m_freeList=0xAC4, m_cameraPos=0xB14)
        self.check_views(["scoring/jump_and_overtaking", "scoring/stunt_callbacks",
                          "scoring/scoring_system_lua"],
                         "TrafficOvertakingScoring", 0x66C, 4,
                         vftable=0, update_tick_countdown=4, max_distance_to_trigger=0xC,
                         min_distance_to_reset=0x10, min_speed_for_oncoming_trigger=0x14,
                         trigger_offset_multiplier=0x18, flash_graphics_on=0x1C,
                         enabled=0x1D, player_vehicles=0x664)

    def test_replay_sound_and_online_screens(self):
        self.check_views(["replay/replay_system", "fx/particle_explosions"],
                         "ReplaySoundReplace", 12, 4, source=0, replacementA=4, replacementB=8)
        units = ["ui/ui_screens_leaves"]
        self.check_views(units, "ChallengeRewardsScreen", 0x38, 4,
                         m_abilityRewardsSprite=0x14, m_challengeRewardsSprite=0x18,
                         m_rewardsPopupVar=0x1C, m_leaderboardTimeline=0x20, m_loadState=0x24)
        self.check_views(units, "MultiQuickOptionsMenu", 0x40, 4,
                         m_savedVolumes=0x14, m_workingVolumes=0x24, m_vibrationA=0x34)

    def test_particle_pool_and_descriptor(self):
        lua = ["lua/lua_particle_getters", "lua/lua_particle_pool"]
        self.check_views(lua, "LuaParticleSystemPool", 0x310, 8,
                         reset_callback=8, active_handles=0xC, effect_uids=0x110)
        self.check_views(lua + ["fx/particle_explosions"], "ParticleSystemDesc", 0x490, 8,
                         particle_mass=0x100, global_wind_factor=0x124,
                         double_density_dt=0x1E0, breakout_force=0x254, render=0x2A0)

    def test_viewport_camera_dispatch(self):
        viewport = ["render/viewport_camera"]
        self.check_views(viewport, "RenderViewport", 0x128, 4,
                         active=0x120, external_camera=0x124)
        self.check_views(viewport + ["render/scene_render_view"], "SceneRenderCamera", 0x114, 4,
                         m_worldMatrix=0xC0, m_fovXRad=0x108, m_scaleNearByFov=0x111)
        self.check_views(viewport + ["camera/camera_controller_scene"], "Camera", 0x208, 4,
                         m_renderMatrix=0xC8, m_fovScaleNearZ=0x205)

    def test_replay_vehicle_effect_and_profile_usage(self):
        replay = ["replay/replay_vehicle", "replay/replay_vehicle_leaves", "replay/replay_spooler_snap"]
        self.check_views(replay, "ReplayVehicleEffect", 0x24, 4, m_param=0x1C, m_flag20=0x20)
        self.check_views(["profile/profile_ext", "profile/profile_usage"], "ProfileStatistics",
                         0x2C60, 4, unlocked_ability_keys=0x13B0,
                         activity_entries_40=0x2558, challenge_entries_50=0x2738)


    def test_particle_properties(self):
        lua = ["lua/lua_particle_pool", "lua/lua_particle_flags",
               "lua/lua_particle_vectors", "lua/lua_particle_setters",
               "lua/lua_particle_getters"]
        self.check_views(lua, "LuaParticleSystemPool", 0x310, 8,
                         active_handles=0xC, effect_uids=0x110)
        self.check_views(lua, "ParticleSystemDesc", 0x490, 8,
                         emission_velocity=0, double_density_dt=0x1E0,
                         enable_viscosity=0x258, render=0x2A0, enable_collisions=0x474)
        self.check_views(lua + ["fx/particle_explosions"], "ParticleRenderDesc", 0x1D0, 8,
                         color=0, color_variance=0x40, color_time=0x80,
                         rotation_variance=0xB0, scale_x=0xD0, scale_y=0x100,
                         animation_frame=0x130, animation_frame_time=0x150,
                         blend_func=0x198, src_blend=0x19C, dest_blend=0x1A0,
                         animation_random_start=0x1B4, shadow_factor=0x1C4)

    def test_low_level_ai_queues(self):
        units = ["ai/ai_path_manager_stuck", "ai/ai_vehicle_pathfinder"]
        self.check_views(units, "LowLevelAIPathManager", 0x618E0, 4,
                         m_pendingTasks=4, m_pendingTaskCount=0x64,
                         m_nextRequestId=0x68, m_activeTasks=0x6C)
        self.check_views(units, "LowLevelAIDynamicManager", 0x74, 4,
                         m_activeRequests=4, m_activeCount=0x64,
                         m_lastUpdated=0x68, m_asyncHandle=0x70)

    def test_cell_iterators_and_menu_screen_provider(self):
        grid = ["minimap/traffic_road_selector", "common/misc_high_fanin_leaves"]
        self.check_views(grid, "GridCellPair", 8, 4, x=0, y=4)
        self.check_views(grid, "GridCellPairIter", 4, 4, m_ptr=0)
        self.check_views(grid, "GridCellDistSqPred", 8, 4, cx=0, cy=4)
        menus = ["ui/frontend_singleplayer_hud", "ui/garage_frontend", "ui/menu_controller_ops",
                 "ui/mmdk_menu_controller", "ui/multiplayer_online_hud", "ui/singleplayer_hud_online"]
        self.check_views(menus, "MenuScreenListProvider", 4, 4)

    def test_lua_module_name_storage(self):
        self.check_views(["lua/lua_module_name", "lua/lua_spawn_routes_modules",
                          "lua/lua_markers_props"], "LuaReflectionModuleBase", 0x44, 4,
                         m_moduleName=4, m_methodsTable=0x28, m_isBound=0x40)



if __name__ == "__main__":
    unittest.main()
