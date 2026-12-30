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

    def test_lua_enums(self):
        units = ["lua/lua_markers_props", "lua/lua_modules_felony_shop",
                 "lua/lua_spool_props_modules", "lua/lua_race_atlas_modules",
                 "lua/lua_spawn_routes_modules"]
        for tag in ("LuaEnumEntry", "ReflectedLuaEnumEntry"):
            self.check_views(units, tag, 8, 4, name=0, value=4)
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
                self.assertEqual([len(args) for args in registers], [2, 2])
                tags = [args[1].type.get_pointee().get_declaration().spelling
                        for args in registers]
                self.assertCountEqual(tags, ["LuaEnumEntry", "ReflectedLuaEnumEntry"])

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
        self.check_views(["ai/ai_path_manager_stuck", "ai/ai_vehicle_pathfinder",
                          "world/orphanage_assist", "world/assist_manager_ctor"],
                         "AIVehicleController", 0x10E8, 4, m_agent=4, m_trackedTargets=0xBC0,
                         m_behaviourSubcontroller=0xC8C, m_drivingParams=0xCA8,
                         m_navState=0xD7C, m_lowLodDriveState=0xF5C,
                         m_gameVehicle=0xF98, m_aiLodLevel=0x10E4)

    def test_city_lock(self):
        units = ["citylock/citylock_barriers", "citylock/citylock_barrier_builder",
                 "citylock/citylock_active_barrier", "core/vehicle_shadow_engine_slots",
                 "zap/citylock_autopilot", "zap/zap_attack_shield", "zap/zap_core_extended"]
        self.check_views(units, "CityLockManager", 0xAC0, 8, m_maskUvTransform=0x18,
                         m_barrierVisualSlots=0x3C, m_activeBarrierList=0xD0,
                         m_shaderFocusPos=0xA38, m_activeMaskTextureId=0xA88,
                         m_closestBoundaryPoint=0xA98)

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


if __name__ == "__main__":
    unittest.main()
