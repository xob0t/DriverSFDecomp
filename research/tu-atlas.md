# Campaign B — Full `.text` Translation-Unit (TU) Atlas (`Driver.exe` PC 1.04)

**Target:** `Driver.exe` PC v1.04 (`[0x00401000, 0x00DC9000)`, `10,256,384` bytes / `9.78 MiB`)  
**Coverage:** **100%** of `.text` partitioned into **41 contiguous, non-overlapping MSVC link-order bands** covering all **47,751 `.text` functions** *(note: 1 additional non-`.text` entry exists at `0x00DD6F8C`, bringing Ghidra's export total to `47,752`)*.
**Machine-Readable Source:** [builds/tu-atlas.jsonl](../builds/tu-atlas.jsonl) (validated automatically by [tests/validate_db.py](../tests/validate_db.py)).

---

## 1. Executive Summary — Native Game Engine vs. Middleware Decomp Surface Area

| Category | Bands | Functions | % of `.text` Funcs | Code Bytes | % of Code Bytes | Named Funcs | Named % |
|---|---:|---:|---:|---:|---:|---:|---:|
| **Reflections Native Game Engine** | 28 | **18,242** | 38.2% | 4,117,174 | 49.5% | 18,239 | 99.98% |
| **Third-Party / Middleware (Lua, Quazal, Hermes, OpenSSL, MmDk, Gator, Havok, Wwise, D3DX)** | 10 | **18,745** | 39.3% | 3,343,476 | 40.2% | 123 | 0.66% |
| **MSVC CRT & C++ Standard Library** | 1 | **984** | 2.1% | 185,086 | 2.2% | 100 | 10.16% |
| **Compiler-Generated (EH Unwind Funclets & `.CRT$XCU` Static Ctors)** | 2 | **9,780** | 20.5% | 675,377 | 8.1% | 0 | 0.00% |
| **Total `.text`** | **41** | **47,751** | **100.0%** | **8,321,113** | **100.0%** | **18,462** | **38.66%** |

### Key Architectural Takeaways for Decompilation & Recompilation
- **True Reflections Game-Engine Surface Area:** Only **18,242 functions** (38.2% of `.text` functions, 49.5% of code bytes) belong to Reflections' native game engine! Over **half of all functions in `Driver.exe`** are middleware (18,745), MSVC CRT/STL (984), or compiler-generated EH unwinds & `.CRT$XCU` static initializers (9,780).
- **Named Coverage on Real Game Code:** Our `1,909` verified canonical functions already cover **99.98%** of Reflections' native game-engine functions (`18,239` / `18,242`), plus **2,597** 100%-unwrapped Lua bindings spanning `TU-13`.
- **Sharp Compiler `/GR-` vs `/GR` Link Boundary:** Reflections game TUs (`TU-01..TU-11`, `TU-13..TU-28`, `TU-35`) are linked first without RTTI, followed cleanly by `/GR` middleware blocks (`TU-29..TU-34`: Quazal → Hermes → OpenSSL → MmDk → Gator → `mg`), low-level D3D9 (`TU-35`), Havok (`TU-36`), MSVC CRT (`TU-37`), Wwise (`TU-38`), D3DX/XML (`TU-39`), EH Unwind (`TU-40`), and `.CRT$XCU` static initializers (`TU-41`).
- **Campaign C Band Alignment:**
  - **Band 1 (Clock/Scheduler & Camera):** True 64-bit QPC `FrameScheduler` + `MainLoop` sits in `TU-25` (`0x0085CF60–0x0085E000`), `Simulation_Tick120Hz` in `TU-07` (`0x00538270`), `Engine_FrameUpdate` in `TU-09` (`0x00598870`), and the Camera System in `TU-10` (`0x005AA3C0–0x005ADFE0`).
  - **Band 2 (GameVehicle Core):** Sits cleanly inside `TU-27` (`0x008CD500–0x008DA800`).
  - **Band 3 (Zap / Shift Core):** Sits cleanly inside `TU-21` (`0x007B1000–0x007CE000`).
  - **Band 4 (Native Replay Engine):** Sits cleanly inside `TU-17` (`0x007387D0–0x00757B80`).
  - **Band 5 (Felony / Chase / Getaway Core):** Sits cleanly inside `TU-23` (`0x007F1240–0x0080AE10`).
  - **Band 6 (Profile I/O & AI Behaviour Trees):** Sits cleanly inside `TU-05` (`0x00503B00–0x0050B200`) and `TU-02` (`0x00442900–0x0048A5A0`).

---

## 2. Complete Contiguous `.text` Band Table (`TU-01` – `TU-41`)

| Band | VA Range | Funcs | Code Bytes | Named | Named % | Category | Subsystem / Library |
|---|---|---:|---:|---:|---:|---|---|
| `TU-01` | `0x00401000–0x00410000` | 412 | 48,818 | 412 | 100.0% | `reflections-engine` | **Core Bootstrap & Engine Singleton** — Engine_GetSingleton (0x0040A690), core array/container utilities, startup hooks. |
| `TU-02` | `0x00410000–0x00480000` | 1,154 | 405,797 | 1,154 | 100.0% | `reflections-engine` | **Native AI, Pathfinder & Behaviour Trees** — AIPathfinder states (0x00416E20), AIVehicleController/NavState, ActiveLife Behaviour Tree nodes (0x00442900..0x00480000). |
| `TU-03` | `0x00480000–0x004A0000` | 576 | 97,951 | 576 | 100.0% | `reflections-engine` | **Resource & Spool Chunk Providers** — ATRD/ASRD/GLUT/WORM/PVSR chunk providers, SpeechChunkProvider (CMMS/CMFD @ 0x0048F310), localisation & world resource pools. |
| `TU-04` | `0x004A0000–0x00500000` | 1,997 | 313,797 | 1,997 | 100.0% | `reflections-engine` | **GameNetwork Bridge (Kiev Game Layer)** — Reflections/Kiev game-level networking (s:\dng-code\kiev\game\network), NetworkEventListeners, MatchmakingBandConfig, OnlinePass, Statistics. |
| `TU-05` | `0x00500000–0x00514000` | 304 | 64,342 | 304 | 100.0% | `reflections-engine` | **ProfileManager & Save Serialization** — 0x4CF8-byte ProfileBlob (10x 0x278A106F sentinels, 0x00503B50), LoadProfile, ForceFeedback.ini loader (0x00505660), Progression & Statistics tables. |
| `TU-06` | `0x00514000–0x00534000` | 246 | 103,140 | 246 | 100.0% | `reflections-engine` | **ParticleSystem, Explosions & Terrain Markers** — ParticleSystemManager async pre/post update (0x00522500/0x00523320), Explosion_Init/Stop, TerrainMarker. |
| `TU-07` | `0x00534000–0x00560000` | 758 | 137,147 | 758 | 100.0% | `reflections-engine` | **Simulation 120 Hz Core, Audio Bridge & Characters** — Simulation_Tick120Hz (0x00538270), Engine_BootstrapSubsystems, Sound/Music/Ambience/Siren services, EngineSound, CharacterManager. |
| `TU-08` | `0x00560000–0x00580000` | 334 | 112,078 | 334 | 100.0% | `reflections-engine` | **Cockpit, Occupant Pose & In-Car Animation** — Occupant_BuildBodyPose, InCarArms_UpdatePose, interior/cockpit scene helpers. |
| `TU-09` | `0x00580000–0x005AA000` | 732 | 143,417 | 732 | 100.0% | `reflections-engine` | **World Streaming, PropSystem, FrameUpdate & Spooler** — Engine_FrameUpdate (0x00598870), ShiftSectorVisibility, PropSystem, SpoolSystem, GuiSpooler, TrafficSpooler, VehicleLodSpooler. |
| `TU-10` | `0x005AA000–0x005E4000` | 702 | 183,184 | 702 | 100.0% | `reflections-engine` | **Camera System, Transitions & Shift Render Config** — CameraController_Tick (0x005AC8B0), Camera_Get/SetFov (0x005AA3C0..0x005ADFE0), IntelligentCamera, ShiftRenderConfig/FlagTable. |
| `TU-11` | `0x005E4000–0x005E91C0` | 50 | 17,283 | 50 | 100.0% | `reflections-engine` | **Lua Script Host & Engine Bridge** — CallLuaFunction (0x005E47A0), StepLua, LuaHeap_InitArena, Lua_RegisterAllLibraries (0x005E4C70), DeleteLuaState. |
| `TU-12` | `0x005E91C0–0x00609F70` | 552 | 97,583 | 40 | 7.2% | `middleware` | **Lua 5.1.2 Core VM & Standard Libraries** — Embedded Lua 5.1.2 C API, VM, GC, parser, auxlib (lua_index2adr @ 0x005E91C0 through luaD_protectedparser @ 0x00607730). |
| `TU-13` | `0x00609F70–0x00680000` | 1,263 | 207,242 | 1,263 | 100.0% | `reflections-engine` | **Lua Reflection Registrar & API Wrappers** — LuaReflection_RegisterModule (0x0063EB80), OpenScriptLoader (0x0065A810), and 2,597 native Lua API wrappers across 148 modules. |
| `TU-14` | `0x00680000–0x006C0000` | 612 | 196,158 | 612 | 100.0% | `reflections-engine` | **ActiveVehicles, World LOD & Shift Renderer** — ActiveVehicles, CheckpointTracker, ShiftRenderOwner_RenderFrame (0x006Bxxxx), ImposterManager, Engine LOD thresholds. |
| `TU-15` | `0x006C0000–0x00728000` | 1,342 | 276,682 | 1,342 | 100.0% | `reflections-engine` | **Frontend UI, HUD, Garage/Shop & MmDk Bridge** — HudMenuVars_Bind (0x006CE3E0), SP/Online/SplitScreen HUD, PauseMapScreen, WheelAdvancedMenu, Garage screens, MmDk custom script callbacks. |
| `TU-16` | `0x00728000–0x00738000` | 315 | 50,185 | 314 | 99.7% | `reflections-engine` | **OneShotSound, Speech & CommentaryManager** — OneShotSound (0x0072DA70/0x0072E1E0), CommentaryManager queue/event dispatch (0x00732C80..0x00734190), WwiseMotion helpers. |
| `TU-17` | `0x00738000–0x0075A000` | 533 | 108,045 | 533 | 100.0% | `reflections-engine` | **Native Replay Engine (Stream v0x25)** — Replay::System (0x007393E0..0x0073AE00), ZLib level-7 codec (0x0073F4C0), ReplayMem/FileStream, 29-opcode ReplayVehicleEventClient (0x00755140). |
| `TU-18` | `0x0075A000–0x00780000` | 350 | 131,455 | 350 | 100.0% | `reflections-engine` | **MinimapManager, PIP & Civilian Traffic** — MinimapManager (0x1A120B viewports @ 0x0075A510..0x0075CA50), PIPManager, MovieDraw, CivilianTraffic & road grid cells. |
| `TU-19` | `0x00780000–0x007A0000` | 419 | 81,422 | 419 | 100.0% | `reflections-engine` | **ScoringSystem, PlayerGamePlay & Pause/SimTime** — ScoringSystem (drift/handbrake), PlayerGamePlay (0x007823D0), PlayerCoreStats, PauseFlow_EnterPauseMenu (0x00794BC0), Sim_Get/SetSpeed (0x0079DAA0). |
| `TU-20` | `0x007A0000–0x007B0000` | 317 | 43,754 | 317 | 100.0% | `reflections-engine` | **SNO/SNV Replication, PlayerVehicleMgr & Abilities** — SNOMgr/SNVMgr (0x007A3320..0x007A6AD0), PlayerVehicleMgr (0x007A7650), PlayerControlMgr, AbilityController (Nitro/Ram). |
| `TU-21` | `0x007B0000–0x007D0000` | 383 | 99,640 | 383 | 100.0% | `reflections-engine` | **Shift / Zap Core Subsystem** — ZapShieldZoneMgr (0x007B1090), ZapVehicleListMgr, ZapTimeController, ZapTargetSelector (0x007C28E0/0x007C3390), IZapTransitionTask (0xBE..0xC2), ZapAIPresence. |
| `TU-22` | `0x007D0000–0x007F0000` | 505 | 106,266 | 505 | 100.0% | `reflections-engine` | **CityLock, RouteArrows, OnlineRace & RadiusCallbacks** — CityLockManager (0x007D2180), RouteArrowsManager, OnlineRaceManager (0x007DE8B0), RadiusCallback, HeliCam. |
| `TU-23` | `0x007F0000–0x00820000` | 684 | 162,441 | 684 | 100.0% | `reflections-engine` | **Felony / Chase / Getaway & World Markers** — TrafficFelony, FelonyChase/FelonyGetaway (0x007FF070..0x0080AE10), PatrollingVehicleManager, VehiclePossessor, BillboardManager/WorldMarkers. |
| `TU-24` | `0x00820000–0x00848000` | 704 | 124,444 | 703 | 99.9% | `reflections-engine` | **CutsceneDirector, PartyBus UI & EvidenceBoard** — CutsceneDirector (0x00824210), CutsceneMoodTrack, PartyBusManager UI, EvidenceBoard_ProcessInput (0x00842C30), InteractiveIconsManager. |
| `TU-25` | `0x00848000–0x00860000` | 544 | 76,215 | 543 | 99.8% | `reflections-engine` | **Audio/Bink/Input Managers & MainLoop FrameScheduler** — AudioManager (0x0084A3B0), BinkPlayer (0x0084EFF0), InputMgr (0x00852F10), MainLoop_Run (0x0085CF60), 64-bit QPC FrameScheduler (0x0085D820), Archive I/O. |
| `TU-26` | `0x00860000–0x008C0000` | 950 | 338,298 | 950 | 100.0% | `reflections-engine` | **ClassFactory, InputActionMap & Vehicle Physics Core** — ClassFactory (0x0086A4C0), InputActionMap, PhysicsVehicle/CollisionResponse (0x00873030..0x00886370), DashGauges, VehicleDynamics (0x008B14F0). |
| `TU-27` | `0x008C0000–0x008F0000` | 770 | 169,355 | 770 | 100.0% | `reflections-engine` | **VehicleManager, GameVehicle Core & VehicleSwapMgr** — VehicleManager_Update, GameVehicle core (0x008CE000..0x008D9000), VehicleSwapMgr (0x008DA2F0), DynamicVehicleActor (0x008DE1F0), Vehicle Lights. |
| `TU-28` | `0x008F0000–0x00920000` | 531 | 174,574 | 531 | 100.0% | `reflections-engine` | **Archive/Chunk Streamer, Demo, Atlas & Utilities** — Archive/chunk stream readers, ShiftSecondaryFrame_Render, Demo playback, Atlas ground queries, Traffic_PickWeightedModel. |
| `TU-29` | `0x00920000–0x009C0000` | 4,223 | 607,419 | 6 | 0.1% | `middleware` | **Quazal OSDK 1.3.6 / Rendez-Vous / Net-Z** — Quazal networking & DDL/RMC/PRUDP/Net-Z stack (f:\src\osdk\1.3.6; 498 Quazal::* RTTI classes, _DS_ConnectionInfo @ 0x009231D0). |
| `TU-30` | `0x009C0000–0x00A49000` | 3,926 | 522,336 | 5 | 0.1% | `middleware` | **Ubisoft Kiev Hermes Online Middleware** — Hermes matchmaking, session management, RDV2 tasks & online events (s:\dng-code\kiev\middleware; RDVInterface/SessionBase @ 0x009BD2C0..0x009D3520). |
| `TU-31` | `0x00A49000–0x00AA4000` | 1,364 | 293,638 | 0 | 0.0% | `middleware` | **OpenSSL & OSDK Crypto / TLS** — Embedded OpenSSL crypto/SSL library linked via OSDK 1.3.6 (1,654 f:\src\osdk\1.3.6 crypto/SSL xrefs). |
| `TU-32` | `0x00AA4000–0x00B60000` | 3,447 | 710,549 | 11 | 0.3% | `middleware` | **MenuMaker (MmDk) UI Middleware** — MenuMaker UI runtime, variable/asset/page/object hierarchy (137 MmDk::* RTTI classes, MmDk_Menu_FindVariable @ 0x00ACBE20). |
| `TU-33` | `0x00B60000–0x00B88000` | 906 | 123,950 | 0 | 0.0% | `middleware` | **Os::Gator Online Telemetry & libspeex** — Ubisoft Os::Gator HTTP/SOAP telemetry service (88+ Os::Gator RTTI classes) and libspeex voice codec. |
| `TU-34` | `0x00B88000–0x00BA0000` | 571 | 80,306 | 0 | 0.0% | `middleware` | **Third-Party mg & Protection Wrapper (Excluded)** — Third-party mg::* and protection::* wrapper classes; mapped strictly as an excluded middleware VA boundary. |
| `TU-35` | `0x00BA0000–0x00BC8800` | 755 | 144,044 | 755 | 100.0% | `reflections-engine` | **Low-Level D3D9 Renderer & Graphics Resource Pools** — RenderQueue_Execute, RenderPass_Setup, Renderer_SetNumVSyncs, GraphicsRangePool, ShiftHierarchy_BuildLeafMask. |
| `TU-36` | `0x00BC8800–0x00C24000` | 749 | 334,451 | 8 | 1.1% | `middleware` | **Havok Physics & Collision Middleware** — Havok rigid-body/collision solver and SIMD math core (476 direct callees from PhysicsVehicle/VehicleDynamics 0x0087..0x008E, e.g. 0x00BD14E0). |
| `TU-37` | `0x00C24000–0x00C54000` | 984 | 185,086 | 100 | 10.2% | `runtime-crt` | **MSVC CRT & C++ Standard Library (std::)** — Static MSVC CRT, math, stdio, locale, RTTI/type_info, security cookie, and std::ios_base/_Lockit (477 CRT symbols). |
| `TU-38` | `0x00C54000–0x00CD4000` | 2,499 | 465,775 | 52 | 2.1% | `middleware` | **Audiokinetic Wwise Audio Engine (AK::)** — Wwise SoundEngine, MemoryMgr, MusicEngine, Vorbis/EQ/ToneGen codecs, and Wwise Motion DirectInput/XInput rumble (0x00C54xxx..0x00CD0E50). |
| `TU-39` | `0x00CD4000–0x00D06320` | 508 | 107,469 | 1 | 0.2% | `middleware` | **D3DX9 Shader Runtime, CPUID, Expat XML & Codec Glue** — D3D shader reflection/compiler helpers (0x00CD8E85), CPUID feature probe (0x00CEB8CF), XML parser (0x00CF5AEB), and Win32 codec glue. |
| `TU-40` | `0x00D06320–0x00D0C0C0` | 1,159 | 10,935 | 0 | 0.0% | `compiler-generated` | **MSVC C++ EH Unwind Funclets** — Compiler-generated SEH/C++ exception-handling unwind thunks (1,159 Unwind@00d06320..00d0c0bf functions). |
| `TU-41` | `0x00D0C0C0–0x00DC9000` | 8,621 | 664,442 | 0 | 0.0% | `compiler-generated` | **MSVC .CRT$XCU Static Global Dynamic Initializers** — Compiler-generated _initterm static constructors registering shader parameter constants, UI hashes, localization IDs, and OSDK globals. |
