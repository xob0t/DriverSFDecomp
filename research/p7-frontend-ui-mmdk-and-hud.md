# Wave 3 P7 Report: Frontend UI, MenuMaker (`MmDk`), Minimap & HUD

- **Build**: `Driver.exe` PC 1.04 (`IMAGE_BASE = 0x00400000`)
- **Decompiled Slice**: `work/wave3/p7_ui_mmdk.c` (21 decompiled functions + 1 vtable-only entry `0x006C6940` already verified runtime)
- **Structured Findings**: `work/wave3/p7_findings.json`
- **External Upstream References (not duplicated here)**:
  - Font glyph packing (`media/Fonts.fchunk` `"vehicles_font"`), `Install/gui.sp` virtualized garage picture lookup (`UidlManager` / `UidlMap_Insert` `0x00494950`), and HUD badge/plate `CResSprite::Draw2D`/`Draw3D` hooks are documented in `../driversf-forza/research/gui-assets.md`, `../driversf-forza/research/asi.md`, and `../driversf-forza/research/roster-2k.md`.

---

## 1. Verified Function Inventory (22 Targets)

| VA | RVA | Size | Canonical Name | Class | Subsystem | Status | Role |
|---|---|---|---|---|---|---|---|
| `0x00ACBE20` | `0x6CBE20` | 300 | `MmDk_Menu_FindVariable` | `MmDk_Menu` | `ui` | `confirmed-runtime` | Two-table linear lookup returning variable value slot + optional `MmDk_VariableMeta*` |
| `0x0071F5D0` | `0x31F5D0` | 1491 | `MmDkScript_SetObjectARGB` | `MmDkScript` | `ui` | `confirmed-static` | Custom MmDk script callback setting A/R/G/B float channels on a cached page object |
| `0x0071E900` | `0x31E900` | 1566 | `MmDkScript_UpdateScrollPosition` | `MmDkScript` | `ui` | `confirmed-static` | Custom MmDk script callback driving 4-variable marquee text scrolling |
| `0x006CE3E0` | `0x2CE3E0` | 448 | `HudMenuVars_Bind` | `dsf_HudMenuVars` | `hud` | `confirmed-static` | Binds 25 core HUD/Speedo/Minimap/Zap/SplitScreen MmDk variables into `SingleplayerHUD+0x30` |
| `0x006CF790` | `0x2CF790` | 317 | `SingleplayerHUD_BindMinimapSprites` | `dsf_SingleplayerHUD` | `minimap` | `confirmed-static` | Dynamic 1P / 2P split-screen minimap sprite & mask binding on `"Master"` |
| `0x006D16D0` | `0x2D16D0` | 885 | `SingleplayerHUD_UpdateZapVehiclePreview` | `dsf_SingleplayerHUD` | `hud` | `confirmed-static` | 3D `"Dummy_Vehicle"` Shift preview scaling, badge/plate sync & SP/SS visibility |
| `0x006D4660` | `0x2D4660` | 110 | `OnlineHUD_BindMinimapSprites` | `dsf_MultiplayerHUD` | `minimap` | `confirmed-static` | Single-viewport online HUD `"minimap"` / `"minimap_mask"` binding |
| `0x006D5100` | `0x2D5100` | 3583 | `MultiplayerHUD_UpdatePlayerNameplates` | `dsf_MultiplayerHUD` | `hud` | `confirmed-static` | Projects 8 remote player overhead nameplates + offscreen edge indicators & 3D markers |
| `0x006D6850` | `0x2D6850` | 696 | `OnlineHUD_UpdateZapVehiclePreview` | `dsf_MultiplayerHUD` | `hud` | `confirmed-static` | Online HUD 3D `"Dummy_Vehicle"` scaling & `iZapThumbnail` (`0`/`2`/`3`) state machine |
| `0x006DB2A0` | `0x2DB2A0` | 210 | `SplitScreenHUD_BindMinimapSprites` | `dsf_SplitScreenHUD` | `minimap` | `confirmed-static` | Unconditional 2-viewport (`P1`/`P2`) split-screen minimap sprite & mask binding |
| `0x006DBBB0` | `0x2DBBB0` | 650 | `SplitScreenHUD_UpdateZapVehiclePreview` | `dsf_SplitScreenHUD` | `hud` | `confirmed-static` | Split-screen per-player 3D `"Dummy_Vehicle"` scaling & `iSS_p{1,2}_zap_stats_show` |
| `0x006D7F20` | `0x2D7F20` | 2600 | `PauseMapScreen_Update` | `dsf_PauseMapScreen` | `minimap` | `confirmed-static` | Interactive world map camera, icon filter, SDF boundary panning & `"GarageSelect"` rect sync |
| `0x006D8D40` | `0x2D8D40` | 947 | `PauseMapScreen_OnEnter` | `dsf_PauseMapScreen` | `minimap` | `confirmed-static` | Snapshots live minimap viewports, fills `minimapLegendRow1..6`, binds 5 input actions |
| `0x0075A510` | `0x35A510` | 26 | `minimap_SetRoadColour` | `dsf_MinimapManager` | `minimap` | `confirmed-static` | Writes packed road fill color at `viewport+0x1A100` (`manager+idx*0x1A120+0x1A108`) |
| `0x0075A550` | `0x35A550` | 26 | `minimap_SetRoadOutlineColour` | `dsf_MinimapManager` | `minimap` | `confirmed-static` | Writes packed road outline color at `viewport+0x1A104` (`manager+idx*0x1A120+0x1A10C`) |
| `0x0075AF40` | `0x35AF40` | 77 | `minimap_AddHighlightedVehicleModelUID` | `dsf_MinimapManager` | `minimap` | `confirmed-static` | Appends `{ model_uid, flag }` to 64-entry highlight table at `viewport+0x1091C` |
| `0x006C6940` | `0x2C6940` | — | `Garage_FillMakers` | `dsf_Garage` | `ui` | `confirmed-runtime` | Missing function boundary in Ghidra slice (`NO FUNCTION AT 0x006C6940`); vtable slot `+0x124` (`0x00E18B14`), populates maker lists via `MmDk_Element_SetString` (`0x006C6AC8`, `0x006C6AE2`) |
| `0x0070CC20` | `0x30CC20` | 564 | `GarageAbilitiesScreen_OnEnter` | `dsf_GarageAbilitiesScreen` | `ui` | `confirmed-static` | Lazy-binds 3-card Garage Abilities browser, 6 lists & tutorial flag `profileManager+0xB0 & 0x20` |
| `0x0070DA60` | `0x30DA60` | 659 | `GarageChallengesScreen_OnEnter` | `dsf_GarageChallengesScreen` | `ui` | `confirmed-static` | Lazy-binds 20-card Garage Challenges browser, 7 lists, `ChallengePopup` & flag `0x40` |
| `0x007102C0` | `0x3102C0` | 374 | `GarageSelectScreen_PopulateJumpList` | `dsf_GarageSelectScreen` | `ui` | `confirmed-static` | Populates `garages_{new,locked,price,purchased}List` & fires `populateJumpToGarageList` |
| `0x00794BC0` | `0x394BC0` | 891 | `PauseFlow_EnterPauseMenu` | `PauseFlow` | `hud` | `confirmed-static` | Pause menu entry: Lua `MinimapZoomIn`/`isMissionActive`/`getMissionType`, backdrop camera, `PauseMapScreen_OnEnter`, GUI SFX |
| `0x00842C30` | `0x442C30` | 659 | `EvidenceBoard_ProcessInput` | `dsf_EvidenceBoardUI` | `ui` | `confirmed-static` | Investigation Evidence Board controller input, zoom toggle (`HUD_EB_MoveZoom`), cursor nav (`HUD_EB_Cursor`) |

---

## 2. MenuMaker (`MmDk`) Page, Object & Variable Bridge

### 2.1 `MmDk_Menu` Core Layout & Two-Table Variable Resolution

`MmDk_Menu_FindVariable` (`0x00ACBE20`) establishes the exact in-memory variable storage of an `MmDk::Menu` instance:

```c
struct MmDk_Menu {
    /* +0x000..+0x013 */ uint8_t                  pad_00[0x14];
    /* +0x014 */         int32_t                  secondary_var_count;
    /* +0x018 */         void                    *secondary_var_values;   // stride 4
    /* +0x01C */         MmDk_VariableMeta       *secondary_var_metas;    // stride 0x14
    /* +0x020 */         void                    *primary_var_values;     // stride 4 (searched first)
    /* +0x024 */         MmDk_VariableMeta       *primary_var_metas;      // stride 0x14
    /* +0x028 */         uint32_t                 primary_var_count;
    /* ... */
    /* +0x280 */         MmDk_ResourceManager    *resource_manager;       // vfunc+0x14(name, 1, -1)->+0x1C = CResSprite*
    /* +0x29C */         MmDk_PropertyChannelTable *property_channel_table; // +0xEC..+0xF8 = ARGB channel IDs
};
```

- **Two-pass lookup**: `MmDk_Menu_FindVariable(this, var_name, out_meta)` scans `primary` (`+0x28` entries) before `secondary` (`+0x14` entries), resolving each metadata entry's name via `FUN_0095b340()` and comparing via `FUN_00b440c0(var_name, entry_name, 0, 0xFFFFFFFF)`.
- **Direct native binding**: Native HUD/Garage controllers call `MmDk_Menu_FindVariable(name, NULL)` once on screen initialization and hold raw `int32_t*` / `float*` pointers into the menu's value-slot array (`+0x18` / `+0x20`). Subsequent per-frame updates mutate `*var_ptr = value` with zero string-lookup overhead.

### 2.2 Custom `MmDk` Script Callback Architecture (`0x007207E0` Registrar)

`FUN_007207e0` registers Driver:SF's native MenuMaker expression extensions (`GetSystemDate`, `GetSystemTime`, `GetDisplayWidth`, `GetDisplayHeight`, `UpdateScrollPosition`, `GetProjectionZ`, `MoveObjectToMouse`, `SetObjectARGB`, `ScrollTextObject`, `PlaySoundEvent`, etc.). Both decompiled callbacks (`MmDkScript_SetObjectARGB` @ `0x0071F5D0` and `MmDkScript_UpdateScrollPosition` @ `0x0071E900`) share an identical calling ABI:

- **Signature**: `ret __cdecl Callback(MmDk_ScriptCallCtx *ctx, void *expr_state, MmDk_ScriptArg *arg_stack_top, int32_t arg_count)`
- **Argument unpacking**: `arg_stack_top` points past the last 16-byte `MmDk_ScriptArg`; argument `k` (`0 <= k < arg_count`) sits at negative index `(k - arg_count)`. Typed extractors:
  - `0x00AF5A80`: `MmDk::Boolean`
  - `0x00AF5970`: `MmDk::Asset_*` (`MmDk_AssetCache*`)
  - `0x00AF5B10`: `MmDk::Float`
- **Asset cache descriptors (`MmDk_AssetCache`, 16 bytes)**:
  - `+0x00`: `asset_kind_or_id` (init `-1`, tagged by `0x00AF1B80`: `0` = `Asset_Page`, `5` = `Asset_Object`, `0x12` = `Asset_VariableData`)
  - `+0x04`: `cached_ptr` (resolved object or variable `float*` slot)
  - `+0x0C`: `asset_name` (`const char *`, passed directly to `MmDk_Menu_FindVariable` when `0x00AF1090` reports cache miss)
- **Channel mutation (`SetObjectARGB`)**: When `bCondition != 0`, resolves `pPageCache` (`0x0071E090`) and `pObjectCache` (`0x00AF1530`), then for each of `fA, fR, fG, fB >= 0.0f` invokes `FUN_00ab25c0(channel_id, &val, 0, 0, 0)` using channel IDs from `menu->property_channel_table` (`menu+0x29C`) at `+0xEC` (A), `+0xF0` (R), `+0xF4` (G), `+0xF8` (B).
- **Marquee scrolling (`UpdateScrollPosition`)**: Guards on frame delta (`0x00B24440`), lazily binds 4 `float*` variables (`pScrollPosCache`, `pScrollPosMaxCache`, `pScrollStateCache`, `pScrollWaitCache`), and steps a 2-state wait/scroll loop (`pos += 1.0f` until `pos > posMax`, resetting `posMax = 0.0f` every tick for layout re-measurement).

---

## 3. Minimap Rendering, Split-Screen Binding & Pause World Map Pipeline

### 3.1 `dsf_MinimapManager` (`Engine+0x760`) Dual-Viewport Layout

Cross-correlating `minimap_SetRoadColour` (`0x0075A510`), `minimap_SetRoadOutlineColour` (`0x0075A550`), `minimap_AddHighlightedVehicleModelUID` (`0x0075AF40`), `PauseMapScreen_Update` (`0x006D7F20`), and `PauseMapScreen_OnEnter` (`0x006D8D40`) recovers the exact dual-viewport structure of `Engine->minimap_manager`:

```c
struct dsf_MinimapHighlightEntry { // size 0x08
    uint32_t model_uid;            // +0x00
    bool8_t  flag;                 // +0x04
    uint8_t  pad_05[3];
};

struct dsf_MinimapViewport {       // stride 0x1A120 (106,784 bytes)
    /* +0x00000..+0x1091B */ uint8_t                   pad_00[0x1091C];
    /* +0x1091C */           dsf_MinimapHighlightEntry highlighted_vehicle_models[64]; // 0x200 bytes
    /* +0x10B1C */           uint32_t                  highlighted_vehicle_count;      // max 0x40
    /* ... */
    /* +0x19F50 */           float                     camera_transform_matrix[16];    // 4x4 matrix
    /* +0x19FB8 */           float                     camera_param_height;
    /* +0x19FC4 */           float                     camera_param_distance_behind;
    /* +0x19FD0 */           float                     camera_param_pitch;
    /* +0x19FE8 */           float                     viewport_rect_params[4];        // w, h, x, y (+0x19FFC/+0x1A00C/+0x1A010)
    /* ... */
    /* +0x1A100 */           uint32_t                  road_colour;                    // SetRoadColour
    /* +0x1A104 */           uint32_t                  road_outline_colour;            // SetRoadOutlineColour
};

struct dsf_MinimapManager {        // Engine+0x760
    /* +0x00000 */           uint8_t             header[8];
    /* +0x00008 */           dsf_MinimapViewport viewports[2];         // P1 (+0x08), P2 (+0x1A128), end 0x34248
    /* +0x34248 */           uint8_t             pad_34248[0x0C];
    /* +0x34254 */           int32_t             active_viewport_count; // 1 in SP/Online, 2 in SplitScreen
};
```

### 3.2 HUD Controller Hierarchy & Split-Screen Minimap Binding

All three in-game HUD controllers bind the `"Master"` MmDk page and map minimap render targets to MmDk sprite resources (`menu->resource_manager->vfunc[+0x14](name, 1, -1)->+0x1C`) and mask objects (`MmDk_Page_FindObject`):

| HUD Controller | Binder VA | Mode | Resource Name | Page Object | Mask Object | Slot Storage |
|---|---|---|---|---|---|---|
| `dsf_SingleplayerHUD` | `0x006CF790` | 1P (`localPlayerCount == 1`) | `"minimap"` | `"minimap"` | `"minimap_mask"` | `this+0x100` (stride `0x18`, guard `this+0x12C`) |
| `dsf_SingleplayerHUD` | `0x006CF790` | 2P SS (`localPlayerCount == 2`) | `"minimap_sprite_player_1"` / `"_2"` | `"SS_minimap_P1"` / `"Spr.minimap_2"` | `"minimap_mask_P1"` / `"_P2"` | `this+0x100[0..1]` |
| `dsf_MultiplayerHUD` (Online) | `0x006D4660` | Online 1P | `"minimap"` | `"minimap"` | `"minimap_mask"` | `this+0x4798` / `+0x47A0` / `+0x47A4` |
| `dsf_SplitScreenHUD` (derived) | `0x006DB2A0` | Split-Screen 2P | `"minimap_sprite_player_1"` / `"_2"` | `"SS_minimap_P1"` / `"Spr.minimap_2"` | `"minimap_mask_P1"` / `"_P2"` | `this+0x4848[0..1]` (stride `0x18`) |

### 3.3 Pause World Map, Legend Rows & GarageSelect Viewport Sync

1. **Entering Pause Menu (`PauseFlow_EnterPauseMenu` @ `0x00794BC0`)**:
   - Registers menu callback `0x00DD6F8C` on screen `6`, calls Lua `MinimapZoomIn()`, configures a 3D pause backdrop camera (`FOV = 1.308f`, aspect `4/3` or `16/9`, near `0.05f`, far `1000.0f`) positioned from `Engine+0x0EC+0x1D8`, and switches the active MenuController state (`Engine+0x718->vfunc[+0x30](6)`).
   - Calls Lua `isMissionActive()` and `getMissionType()` (`"mission"` -> `1`, `"activity"` -> `2`, `"challenge"` -> `3`, else `0`) into global **`g_PauseMissionType`** (`0x01435E9C`), updates `"Pause"` screen MmDk variables `"inMission"` and `"prevPageMenuIndex" = 2` via `Engine+0x718->vfunc[+0x21C]`, enters `PauseMapScreen_OnEnter`, and plays `"HUD_PauseMenu_Enter_Play"`.
2. **State Snapshot & Legend Population (`PauseMapScreen_OnEnter` @ `0x006D8D40`)**:
   - Snapshots up to 2 live `dsf_MinimapViewport` structs into `this+0x56B0` (`dsf_SavedMinimapViewport[2]`, `0x70` bytes each, count at `this+0x5790`: index, 3 camera params, FOV, 4x4 matrix, 7 rect params) so live HUD minimaps can be restored on exit.
   - Calls `FUN_0075be30()` to compute active map legend entries and pushes `"minimapLegendRow1"`..`"minimapLegendRow6"` to the MmDk screen.
   - Binds 5 input actions (`0x1B, 0x1C, 0x1D, 0x1E, 0x12`) from `Engine+0x2C4->vfunc[+0x3C]` into `this+0x57D8..+0x57FC`, seeds `cursor_world_pos` (`+0x5D58`) to `player_position(0)`, and sets initial `current_fov = 1.308f` (`+0x5800`).
3. **Interactive Panning, Icon Filtering & GarageSelect Sync (`PauseMapScreen_Update` @ `0x006D7F20`)**:
   - Computes normalized zoom `t = (cam_zoom_distance - 1250.0f) * 0.00016f` (`1250.0f` zoomed-in -> `0.0`, `7500.0f` overview -> `1.0`).
   - Selects map icon filter mode: `5` if `this+0x5D6F == 1`; `6` if `g_PauseMissionType` is `1..3` or `Chase_IsAChaseActive()` / `Getaway_IsAGetawayActive()`; otherwise `**(uint32_t**)(this+0x56A8)`. Passes mode + `t` to icon/legend renderers (`0x008175E0`, `0x00817A70`).
   - In zoomed mode (`**(int**)(this+0x56A0) != 0`), pans `cursor_world_pos` at `75.0f` units/tick, testing city boundary SDF (`0x007D1560`) with a `200.0f` soft tangential slide-back margin, and lerps `cam_target_pos` (`+0x5D48`) at `0.1/frame` (`0.05/frame` in overview), `cam_zoom_distance` toward `1250.0f` (`7500.0f` overview), and `current_fov` toward `0.327f` (`1.308f` overview).
   - Applies fixed top-down camera (`height = 7500.0f`, `distance_behind = 1.0f`, `pitch = 1.57f`, `FOV = current_fov`) to all active viewports.
   - When `is_garage_select_mode` (`+0x5D6E`) is set, reads `"GarageSelect"` -> `"minimap_Garage"` normalized bounds via `0x006CB620`, scales by `1280 x 720`, and applies the viewport rect via `0x0075A8B0`.

---

## 4. HUD, Shift Preview, Garage/Shop & Evidence Board Callbacks

### 4.1 25-Variable HUD Binding & 3D Shift Vehicle Preview (`Dummy_Vehicle`)

- `HudMenuVars_Bind` (`0x006CE3E0`) binds 25 MmDk script variables into `dsf_HudMenuVars` (`dsf_SingleplayerHUD+0x30`), covering speedometers (`iCarSpeed`, `iCarSpeed_p2`, `iSpeedometer_Km`), damage (`iCar_Damage`), minimap visibility (`L_iMinimap_Display`, `L_iMinimap_SS_Display`), Dare/PIP/Willpower (`iDare_Accept`, `iShowPIP`, `iShowPreviewPIP`, `iWillpower_Reward`, `L_Dare_Complete_Playing`, `iCredits_Bank`, `iCredits_Bank_Flash`), Shift/Zap UI (`iZapThumbnail`, `L_iZapThumbnail`, `iSS_p{1,2}_zap_stats_show`, `iZap_Reticule`, `iZap_Blocked`, `iSS_p{1,2}_zap_blocked`, `iSS_p{1,2}_zap_cursor`, `iGoogleMap_Display`), and `PC_OfflineMode`.
- All three Shift preview updaters (`0x006D16D0` SP/SS, `0x006D6850` Online, `0x006DBBB0` SplitScreen) share identical vehicle-bounding normalization when `GameVehicle+0x5AC` (`model_id`) changes:
  ```c
  float scale = (spec->preview_scale_extent_a > 0.0f) ? (0.4f / spec->preview_scale_extent_a) : 1.0f;
  if (spec->preview_scale_extent_b > 0.0f && scale * spec->preview_scale_extent_b > 1.0f)
      scale = 1.0f / spec->preview_scale_extent_b;
  float pct = scale * 100.0f; // written to MmDk channels 0x22, 0x23, 0x24 of Dummy_Vehicle
  ```
  Each then calls its HUD badge/plate text refresher (`0x006CFB30` SP, `0x006D4E00` Online, `0x006DBA30` SplitScreen — the exact sites hooked by `driversf-forza` `mod_hud.cpp` for custom vehicle badges/plates; see `../driversf-forza/research/asi.md#hud-badges-and-plates`).

### 4.2 Multiplayer Overhead Player Nameplates (`0x006D5100`)

`MultiplayerHUD_UpdatePlayerNameplates` (`0x006D5100`, shared by `dsf_MultiplayerHUD` and derived `dsf_SplitScreenHUD`) iterates 8 remote player tracking slots in `Engine+0x770` (`dsf_OnlineNameplateSlot`, stride `0x5C`: `world_pos` `+0x00`, `color_rgba` `+0x10`, `player_id` `+0x50` with `0xFF` sentinel, `is_hidden` `+0x56`, `is_active` `+0x58`). For each non-local active player, it projects `world_pos + lerp(world_y_offset_near, far)` through `Engine+0x3B8 + local_player_idx*4 + 0x20`, clamps off-screen markers to `7.5%` L/R/T and `25%` B viewport margins (inverting X when behind camera), applies Zap-level-gated distance fade/scaling (`+0x1B0..+0x1DC`), updates MmDk quad vertex colors (channels `0x8C..0x9B`) only on dirty change, submits 3D markers via `0x00816830`, and toggles widget visibility via `0x00AB3220`.

### 4.3 Garage / Shop Browser Screens (`0x0070CC20`, `0x0070DA60`, `0x007102C0`, `0x006C6940`)

- **Shared Garage Browser Architecture**: Both `GarageAbilitiesScreen_OnEnter` (`0x0070CC20`, 3 cards, `startPageSelected = 1`) and `GarageChallengesScreen_OnEnter` (`0x0070DA60`, 20 cards, `startPageSelected = 4`) use the exact same MmDk card-slot convention (`Header_Sprite_%02u`, `vehicle_title%u`, `vehicle_field_date%u`, `itemState_%u`, `categorySelected`, `itemBrowserIndex`, `item_{price,locked,purchased,new}List`) as the 20-card vehicle browser (`GarageVehiclesScreen_PopulateCarList` `0x007113A0`, see `../driversf-forza/research/asi.md#garage-and-save`).
- **One-time Tutorial Flags (`dsf_ProfileManager+0xB0`)**: Both screens clear `InGarage+0x58 = 0` and test/set bitmask `Engine->profileManager->tutorial_seen_flags` (`+0xB0`, inside `active_blob+0x0C`): bit `0x20` triggers `"ShowGarageAbilitiesTutorial" = 1`; bit `0x40` triggers `"ShowGarageChallengesTutorial" = 1`.
- **Jump-to-Garage List (`0x007102C0`)**: `GarageSelectScreen_PopulateJumpList` sets `startPageSelected = 3` on screen `9`, iterates `1..FUN_007f65c0()` garages querying `FUN_00507e40(id, 0=unlocked | 1=purchased | 2=new)` and price `FUN_007f6780(id)`, fills `garages_{new,locked,price,purchased}List`, and raises `"populateJumpToGarageList" = 1`.
- **`Garage_FillMakers` (`0x006C6940`)**: Absent from Ghidra's decompiled slice (`NO FUNCTION AT 0x006C6940`) because it is dispatched exclusively via vtable slot `+0x124` (`0x00E18B14`). Already `confirmed-runtime` in `symbols/functions.jsonl` (`import:driversf-forza:mod_garage.cpp`); see `../driversf-forza/research/asi.md#maker-groups-past-20-cars` and `../driversf-forza/research/gui-assets.md#maker-list-logos`.

### 4.4 Investigation Evidence Board Input (`0x00842C30`)

`EvidenceBoard_ProcessInput` (`0x00842C30`) implements the controller navigation state machine for the story Evidence Board (`dsf_EvidenceBoardUI`), returning an action enum (`0`=none, `1`=exit/back, `2`=confirm modal, `3`=selection moved, `4`=zoom in, `5`=zoom out, `6`=alternate action). It guards node interaction against the global unlock bit table (`PTR_DAT_00f3511c+0x140`, stride `0x50`, bit 0 at `+0x48`) and plays `"HUD_EB_MoveZoom"` / `"HUD_EB_Cursor"` via `Engine_GetSlot(0x1CA)` (`Engine+0x728` = `one_shot_sound_manager_728`).
