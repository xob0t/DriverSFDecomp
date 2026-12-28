# TU-15 Complete Closure — Frontend UI, HUDs, Garage, Split-Screen, MmDk Bridge & Text Renderer (`0x006C0000–0x00728000`)

**Coverage:** **1,342 / 1,342 functions (`100.0%`)** across Campaign E Wave E3a (`TU-15_p01..p07`).

## Key Architectural Recoveries
- **Shift/City Render Tail (`0x006C0490–0x006C405F`):** Completes `dsf_SceneRenderCamera`, `dsf_ScreenQuadRenderer`, SPU-ported `dsf_RenderDrawJobBatcher` (`0x4000`-slot lock-free ring), `dsf_CityRenderView` (`stride 0x2EB0` pair), and `SkyCloudsRenderer` (`Engine` slot `0x7F`, SpoolPackage `0xC`).
- **Garage Catalog & Frontend Menu Architecture (`0x006C4060–0x006D4610`):**
  - `dsf_GarageManager` (vtable `0x00E189F0`, which creates & owns `Engine+0x720` `dsf_ChallengeLeaderboardController`, Service `0x1C8`, vtable `0x00E29348`) + `dsf_VehicleInfoRecord` (`0x100` B), `dsf_GarageVehicleGroup` (`0x6C` B), `dsf_GarageChallengeEntry` (`0x40` B).
  - `dsf_FrontendMenuManager` (`0x00E18DC8`), 13-slot `g_MenuDescriptorRegistry`, base `dsf_MenuController` (`0x00E19060`), base `dsf_MenuScreen` (`0x00E26584`), 17/17 `MmDk_ResourceFactory` mappings (`0x006C9700`), and MmDk 28-bit nibble-hierarchical RTTI (`0x006D3FE0`).
  - Concrete menu controllers: `dsf_FrontEndMenuController` (`0x1188` B, ID `5`), `dsf_SingleplayerHUD` (`0x15B0` B, ID `2` — Dares 5-bucket map, Willpower bank 11-bucket map, 3 Unlocks queues), `dsf_OnlineMenuController` (`0xFC` B, ID `1`), `dsf_MultiplayerHUD` (`0x4804` B, ID `0`), `dsf_SplitScreenHUD` (`0x48C8` B, ID `4`), `dsf_PauseMapScreen` (`0x5D74` B, ID `6`), and `dsf_ReplayDirectorHUD`.
- **Online, PC, Garage & Split-Screen Screens (`0x006D4660–0x007140C0`):** All 40+ concrete `dsf_MenuScreen` subclasses — Playlist/LAN/Lobby/Co-op/Friends (`100×0x3E0` B)/Leaderboards/Online Stats (43 career stats)/Vehicle Select/Privacy/Tutorials, PC Video/Controls/Wheel/Profiles/Language/News, Replay Slot Select, Achievements, Split-Screen Co-op/Comp/Pause (`0x00709400` 11-subsystem pause hub), Garage Abilities/Challenges/Vehicles/ItemBrowser (resolving `0x0070F310` statically), and Social Media / Online Pass.
- **MmDk Display/Input/Script Bridges & `dsf_UiTextRenderer` (`0x00714100–0x007272A0`):**
  - `dsf_MmDkDisplay` (`0x16E40` B, 2D/3D quad batchers, 3D vehicle & UI model renderers, texture atlas cache) and `dsf_MenuInput` (`0x2E0` B, 2×43 actions + Win32 mouse/keyboard bridge).
  - `MmDkScript_RegisterCustomFunctions` (`0x007207E0`, 13 native callbacks) and `dsf_GameResFont`/`Mesh2D`/`Mesh3D`/`Sprite`.
  - `dsf_UiTextRenderer` (`0x28A24` B, binding `Engine+0x724` `g_FontManager` & `Engine+0x11C` `g_StringManager`) with UTF-16/ASCII Unicode word-wrapping engines and inline 128-entry 3-frame LRU `dsf_UiTextLayoutCache`.
