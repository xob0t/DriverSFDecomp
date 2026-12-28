# Type registry triage

5,910 issues (1,712 errors and 4,198 warnings) in 4,561 candidate groups. 1,236 groups span multiple files.

Groups use the registry's canonical owner when given, otherwise the exact reported type. Code, severity, message, member, offset, reference and recorded differences must agree. A group does not establish a common fix.

Missing assertion groups (`assert.missing`) are spelling-only. Definitions with the same spelling can have different sizes or layouts.

Files count distinct reporting paths and participating sites, excluding comparison references. Each ODR finding counts once. Severity is unchanged.

Up to 2 groups per code are shown, ranked by files and then issues. JSON includes all groups and locations.

Owner layouts compare size, alignment, bases and ordered fields for repeated comparisons. A question mark indicates incomplete evidence. No definition is preferred.

## Errors

| Code | Issues | Groups | Multi-file groups | Issues in multi-file groups |
|---|---:|---:|---:|---:|
| engine.type | 61 | 42 | 11 | 30 |
| field.size | 304 | 253 | 35 | 86 |
| field.type | 883 | 728 | 112 | 267 |
| layout.align | 24 | 18 | 5 | 11 |
| layout.size | 16 | 12 | 3 | 7 |
| odr.interface | 122 | 122 | 122 | 122 |
| odr.layout | 300 | 300 | 300 | 300 |
| odr.typedef | 2 | 2 | 2 | 2 |
| Total | 1712 | 1477 | 590 | 825 |

137 of 166 fully resolved repeated comparison groups have multiple owner layouts.

| Files | Issues | Layouts | Code | Owner | Evidence | Reference | Sample sites |
|---:|---:|---:|---|---|---|---|---|
| 36 | 1 |  | <code>odr.layout</code> | <code>Engine</code> | <code>fields, kind, methods, size</code> |  | <code>decomp/include/audio/Sim120HzAudioBridge.h:544, decomp/include/cockpit/CockpitOccupant.h:107</code> |
| 32 | 1 |  | <code>odr.layout</code> | <code>ServiceSlotRef</code> | <code>fields, methods</code> |  | <code>decomp/include/ai/AIPathManagerStuck.h:44, decomp/include/ai/AIVehiclePathfinder.h:33</code> |
| 12 | 1 |  | <code>odr.interface</code> | <code>SpoolSystem</code> | <code>kind, methods</code> |  | <code>decomp/include/audio/Sim120HzAudioBridge.h:355, decomp/include/citylock/CityLockBarriers.h:91</code> |
| 9 | 1 |  | <code>odr.interface</code> | <code>GamerTagManager</code> | <code>methods</code> |  | <code>decomp/include/lua/LuaMarkersProps.h:346, decomp/include/replay/FilmDirectorUI.h:307</code> |
| 8 | 8 | 8 | <code>engine.type</code> | <code>Engine</code> | <code>m_gamerTagManager at 0x718 type GamerTagManager * vs gamer_tag_manager type gamerTag *</code> | <code>symbols/fields.jsonl:405</code> | <code>decomp/include/lua/LuaMarkersProps.h:104, decomp/include/replay/FilmDirectorUI.h:394</code> |
| 8 | 8 | 1 | <code>field.type</code> | <code>SimClock120Hz</code> | <code>m_frameTickAccumulatorReset at 0x0 type uint32_t vs realtime_interp_alpha type float</code> | <code>types/include/FelonyAndSim.h:34</code> | <code>decomp/include/replay/ReplaySystem.h:14, decomp/include/scoring/PlayerGamePlay.h:101</code> |
| 6 | 6 | 6 | <code>field.type</code> | <code>PlayerZapController</code> | <code>m_settings at 0xB58 type ZapSettings vs levels type dsf_ZapLevelSettings[9]</code> | <code>types/include/ZapController.h:267</code> | <code>decomp/include/zap/PlayerZapController.h:195, decomp/include/zap/ZapCoreExtended.h:1055</code> |
| 5 | 5 | 5 | <code>field.size</code> | <code>PlayerZapController</code> | <code>m_inputController at 0xC4 size 0x44 vs zap_input_controller_vtbl size 0x4</code> | <code>types/include/ZapController.h:239</code> | <code>decomp/include/zap/PlayerZapController.h:182, decomp/include/zap/ZapCoreExtended.h:1040</code> |
| 5 | 5 | 5 | <code>field.size</code> | <code>PlayerZapController</code> | <code>m_settings at 0xB58 size 0x380 vs levels size 0x2F4</code> | <code>types/include/ZapController.h:267</code> | <code>decomp/include/zap/ZapCoreExtended.h:1055, decomp/include/zap/ZapSelectorSpawn.h:140</code> |
| 3 | 3 | 3 | <code>engine.type</code> | <code>Engine</code> | <code>m_minimapManager at 0x760 type MinimapManager * vs minimap_manager type minimap *</code> | <code>symbols/fields.jsonl:422</code> | <code>decomp/include/ui/GarageFrontend.h:259, decomp/include/ui/MultiplayerOnlineHud.h:204</code> |
| 3 | 3 | 3 | <code>layout.align</code> | <code>ProfileManager</code> | <code>align 0x1 vs 0x4</code> | <code>types/include/ReplayAndProfile.h:286</code> | <code>decomp/include/audio/AudioSubsystems.h:195, decomp/include/lua/LuaRaceAtlasModules.h:390</code> |
| 3 | 3 | 2 | <code>layout.size</code> | <code>InputActionMap</code> | <code>size 0x1E5C vs 0x1A54</code> | <code>types/include/PhysicsAndInput.h:220</code> | <code>decomp/include/replay/FilmDirectorUI.h:43, decomp/include/world/HinfPropSystem.h:303</code> |
| 3 | 1 |  | <code>odr.typedef</code> | <code>FixedKeyedMap::Node</code> | <code>target</code> |  | <code>decomp/include/citylock/RouteArrowsTracking.h:313, decomp/include/vehicle/FelonyEventsLists.h:139</code> |
| 2 | 2 | 2 | <code>layout.align</code> | <code>CityLockManager</code> | <code>align 0x8 vs 0x4</code> | <code>types/include/ZapController.h:225</code> | <code>decomp/include/citylock/CityLockBarriers.h:287, decomp/include/zap/CityLockAutoPilot.h:273</code> |
| 2 | 2 | 2 | <code>layout.size</code> | <code>Camera</code> | <code>size 0x4E8 vs 0x208</code> | <code>types/include/CameraAndScheduler.h:114</code> | <code>decomp/include/zap/ZapCoreExtended.h:152, decomp/include/zap/ZapState.h:21</code> |
| 2 | 1 |  | <code>odr.typedef</code> | <code>FixedKeyedMap::Iterator</code> | <code>target</code> |  | <code>decomp/include/citylock/RouteArrowsTracking.h:314, decomp/include/vehicle/PlayerAnalysisFelony.h:294</code> |

## Warnings

| Code | Issues | Groups | Multi-file groups | Issues in multi-file groups |
|---|---:|---:|---:|---:|
| assert.missing | 1971 | 1388 | 290 | 873 |
| engine.alias | 5 | 1 | 1 | 5 |
| engine.name | 106 | 63 | 15 | 58 |
| engine.qualifier | 49 | 29 | 13 | 33 |
| engine.refinement | 78 | 52 | 13 | 39 |
| field.name | 708 | 528 | 117 | 297 |
| field.qualifier | 3 | 2 | 1 | 2 |
| field.refinement | 94 | 74 | 16 | 36 |
| field.unmapped | 1078 | 872 | 163 | 369 |
| layout.prefix | 105 | 74 | 16 | 47 |
| odr.incomplete | 1 | 1 | 1 | 1 |
| Total | 4198 | 3084 | 646 | 1760 |

266 of 355 fully resolved repeated comparison groups have multiple owner layouts.

| Files | Issues | Layouts | Code | Owner | Evidence | Reference | Sample sites |
|---:|---:|---:|---|---|---|---|---|
| 32 | 32 |  | <code>assert.missing</code> | <code>ServiceSlotRef</code> | <code>no layout assertion in this header (spelling-only)</code> |  | <code>decomp/include/ai/AIPathManagerStuck.h:44, decomp/include/ai/AIVehiclePathfinder.h:33</code> |
| 28 | 28 |  | <code>assert.missing</code> | <code>Engine</code> | <code>no layout assertion in this header (spelling-only)</code> |  | <code>decomp/include/audio/Sim120HzAudioBridge.h:544, decomp/include/cockpit/CockpitOccupant.h:107</code> |
| 12 | 12 | 11 | <code>engine.name</code> | <code>Engine</code> | <code>m_platformHost at 0x1C overlays command_line_and_platform_host</code> | <code>symbols/fields.jsonl:9</code> | <code>decomp/include/audio/AudioManager.h:155, decomp/include/audio/AudioSubsystems.h:216</code> |
| 12 | 12 | 11 | <code>engine.name</code> | <code>Engine</code> | <code>m_platformHost at 0x1C overlays command_line_and_platform_host</code> | <code>types/include/Engine.h:22</code> | <code>decomp/include/audio/AudioManager.h:155, decomp/include/audio/AudioSubsystems.h:216</code> |
| 8 | 8 | 1 | <code>field.name</code> | <code>SimClock120Hz</code> | <code>m_frameTickAccumulatorReset at 0x0 overlays realtime_interp_alpha</code> | <code>types/include/FelonyAndSim.h:34</code> | <code>decomp/include/replay/ReplaySystem.h:14, decomp/include/scoring/PlayerGamePlay.h:101</code> |
| 7 | 7 | 7 | <code>layout.prefix</code> | <code>Engine</code> | <code>size 0x798 vs 0x800</code> | <code>types/include/Engine.h:14</code> | <code>decomp/include/fx/ParticleExplosions.h:25, decomp/include/lua/LuaSpawnRoutesModules.h:122</code> |
| 6 | 6 | 6 | <code>engine.refinement</code> | <code>Engine</code> | <code>m_shiftRenderOwner at 0x14 type ShiftRenderOwner * vs shift_render_owner type void *</code> | <code>symbols/fields.jsonl:7</code> | <code>decomp/include/lua/LuaHost.h:85, decomp/include/minimap/MinimapMspace.h:178</code> |
| 6 | 6 | 6 | <code>field.name</code> | <code>PlayerZapController</code> | <code>m_settings at 0xB58 overlays levels</code> | <code>types/include/ZapController.h:267</code> | <code>decomp/include/zap/PlayerZapController.h:195, decomp/include/zap/ZapCoreExtended.h:1055</code> |
| 6 | 6 | 6 | <code>field.unmapped</code> | <code>PlayerZapController</code> | <code>m_visualController at 0x454 has no corresponding field</code> | <code>types/include/ZapController.h</code> | <code>decomp/include/zap/PlayerZapController.h:188, decomp/include/zap/ZapCoreExtended.h:1046</code> |
| 6 | 6 | 4 | <code>field.unmapped</code> | <code>PlayerZapState</code> | <code>m_flag2C at 0x2C has no corresponding field</code> | <code>types/include/ZapController.h</code> | <code>decomp/include/zap/ZapCore.h:27, decomp/include/zap/ZapCoreExtended.h:731</code> |
| 6 | 6 | 6 | <code>layout.prefix</code> | <code>Engine</code> | <code>size 0x720 vs 0x800</code> | <code>types/include/Engine.h:14</code> | <code>decomp/include/network/MoodLoadingOnlineError.h:536, decomp/include/network/OnlineSessionBase.h:439</code> |
| 5 | 5 | 5 | <code>engine.alias</code> | <code>Engine</code> | <code>m_propSystem at 0x244 also names prop_lua_watch_manager at 0x1C8</code> | <code>symbols/fields.jsonl:81</code> | <code>decomp/include/ai/AIPathManagerStuck.h:532, decomp/include/lua/LuaMarkersProps.h:100</code> |
| 5 | 5 | 5 | <code>engine.refinement</code> | <code>Engine</code> | <code>m_luaScriptBindingManager at 0x3D4 type LuaScriptBindingManager * vs lua_script_binding_manager type void *</code> | <code>symbols/fields.jsonl:206</code> | <code>decomp/include/lua/LuaMarkersProps.h:102, decomp/include/lua/LuaModulesFelonyShop.h:85</code> |
| 4 | 4 | 4 | <code>engine.qualifier</code> | <code>Engine</code> | <code>m_cameraSystem at 0x348 type CameraSystem *volatile vs camera_system type dsf_CameraSystem *</code> | <code>symbols/fields.jsonl:171</code> | <code>decomp/include/audio/Sim120HzAudioBridge.h:570, decomp/include/camera/CameraControllerScene.h:110</code> |
| 4 | 4 | 4 | <code>field.refinement</code> | <code>MenuController</code> | <code>m_screenListProvider at 0x10 type MenuScreenListProvider * vs screen_list_provider type void *</code> | <code>symbols/fields.jsonl:4268</code> | <code>decomp/include/ui/GarageFrontend.h:532, decomp/include/ui/MenuControllerOps.h:360</code> |
| 3 | 3 | 3 | <code>engine.qualifier</code> | <code>Engine</code> | <code>m_audioManager at 0x50 type AudioManager *volatile vs audio_manager type dsf_AudioManager*</code> | <code>symbols/fields.jsonl:21</code> | <code>decomp/include/audio/AudioSubsystems.h:218, decomp/include/audio/Sim120HzAudioBridge.h:555</code> |
| 3 | 3 | 1 | <code>field.refinement</code> | <code>CutsceneKeyframeStream</code> | <code>m_keyData at 0xC type uint8_t * vs key_data type void *</code> | <code>symbols/fields.jsonl:2003</code> | <code>decomp/include/cutscene/CutsceneDirectorAudio.h:621, decomp/include/cutscene/CutsceneTrackCore.h:261</code> |
| 2 | 2 | 1 | <code>field.qualifier</code> | <code>CutsceneSpanScanner</code> | <code>m_stream at 0x0 type CutsceneKeyframeStream * vs stream type const dsf_CutsceneKeyframeStream *</code> | <code>symbols/fields.jsonl:2052</code> | <code>decomp/include/cutscene/CutsceneDirectorAudio.h:657, decomp/include/cutscene/CutsceneTrackTypes.h:352</code> |
| 2 | 1 |  | <code>odr.incomplete</code> | <code>CutsceneScenePtr</code> | <code>align, size</code> |  | <code>decomp/include/cutscene/CutsceneDirectorAudio.h:111, decomp/include/cutscene/CutsceneTrackTypes.h:120</code> |
| 1 | 1 |  | <code>field.qualifier</code> | <code>WorldMap3DRenderer</code> | <code>m_dedicatedCamera at 0x8E68 type Camera *volatile vs dedicated_camera type dsf_Camera *</code> | <code>symbols/fields.jsonl:9083</code> | <code>decomp/include/minimap/MinimapMspace.h:552</code> |
