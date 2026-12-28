# Wave 3 P6: Input, DirectInput & Force Feedback Analysis (`pc-1.04`)

**Source slice:** `work/wave3/p6_input.c` (21 functions)  
**Cross-referenced slices:** `work/slices/p1_zap.c` (`0x007A87F0`, `0x007A8200`), `work/wave2/p2_deep.c` (`0x007A88E0`), `work/slices/p4_replay_persist.c` (`0x00505A10`), `work/wave2/p4_deep.c` (`0x005047F0`, `0x005048C0`, `0x00507500`)  
**Structured output:** `work/wave3/p6_findings.json`

---

## Executive Summary

Wave 3 P6 recovers the complete PC input, wheel/DirectInput configuration, Wwise Motion rumble, deadzone tuning, and vehicle driving control handoff pipeline:

1. **Per-Frame Input Polling (`InputMgr::Update`, `0x00852F10`):** Polls double-buffered XInput, DirectInput, mouse, and keyboard sub-devices using `poll_counter & 1`, runs a 5-second throttled hot-plug re-enumeration loop via `Engine+0x1C` (`vtbl+0x24`), and latches active input device mode bytes (`+0x65D`, `+0x65E`) that directly feed `controller.checkControllerStatus` (`0x008502B0`).
2. **VID/PID `ForceFeedback.ini` & Profile Layout (`0x00505660`):** Resolves the connected DirectInput device's 16-bit USB VID/PID via `InputMgr` (`0x008509E0(3)` / `0x00850A20(3)`), opens `Input\0x%04x\0x%04x\ForceFeedback.ini`, and parses 26 `uint16_t` keys (`0x00F04C68` table) directly into `ProfileManager::controller_configs[0]` (`+0xD2..+0xFC` = 22 FFB params; `+0xFE..+0x104` = 4 sensitivity/deadzone settings).
3. **Wwise Motion DirectInput Rumble (`0x00CD0E50`):** RTTI-confirmed `AkRumbleControllerDirectInput::Init` (vtable `0x00EC892C`, under `RumbleMixBus` `0x00EC87F4`) creates the DirectInput force-feedback effect (`0x00CD0C30`) and calls `IDirectInputDevice8::Acquire()` (COM `vtbl+0x1C`), reporting Wwise Monitor diagnostics on failure.
4. **Deadzone Tuning Pipeline (`0x006FE3A0`, `0x006FE420`, `0x00851620`):** The PC Wheel Advanced settings screen pushes/pulls `steeringSensitivity`, `pedalsSensitivity`, `steeringDeadzone`, and `pedalsDeadzone` against `ProfileManager+0xFE..+0x104`. `InputMgr_ApplyDeadzonesFromProfile` (`0x00851620`) scales integer percentages (`0..100`) by `100.0f` into DirectInput's `0..10000` `DIPROP_DEADZONE` range across all DirectInput slots.
5. **ActionMap, AbilityController & Vehicle Control Handoff (`0x00861880..0x008D1D00`):** `player.registerController` creates a `ClassFactory(0x0B)` `InputActionMap` with `DrivingActionProfile` (`ClassFactory 0xF0`), switches `GameVehicle::control_mode` (`+0x554`) to `1` via `0x008D1D00` (allocating the player control proxy at `GameVehicle+0x54C` via `Engine+0x79C`), and attaches the per-player `PlayerAbilityController` (`0x007AA170`). Every 120 Hz tick, `PlayerController::Update` assembles a 23-byte `dsf_VehicleControlInput` packet from actions `0x49`/`0x4C`/`0x4E`/`0x4F`/`0x51` and submits it via `GameVehicle_ApplyControlInput` (`0x008CEC20`).

```mermaid
flowchart LR
    HW["Hardware Devices\nXInput / DirectInput / Mouse / Keyboard"] --> IM["InputMgr::Update (0x00852F10)\nEngine+0x68\ndouble-buf poll + 5s hot-plug"]
    INI["Input\\0xVID\\0xPID\\ForceFeedback.ini"] --> FFB["ProfileManager_LoadForceFeedbackIni\n(0x00505660)"]
    UI["WheelAdvancedMenu\nPush (0x006FE3A0) / Pull (0x006FE420)"] <--> PM["ProfileManager (Engine+0x36C)\n+0xD2..+0xFC: 22x FFB u16\n+0xFE..+0x104: 4x Sens/Deadzone u16"]
    FFB --> PM
    PM -->|"0..100% * 100.0f -> 0..10000"| DZ["InputMgr_ApplyDeadzonesFromProfile\n(0x00851620)"]
    DZ --> IM
    IM --> AM["InputActionMap (ClassFactory 0x0B)\nInit 0x00861880 / Destroy 0x008618D0\nDrivingProfile 0xF0 (0x0088CF70)"]
    AM --> PC["PlayerController::Update (0x007A88E0)\nEngine+0x688"]
    PC -->|"23B VehicleControlInput"| APPLY["GameVehicle_ApplyControlInput\n(0x008CEC20 -> 0x008E4B00)"]
    PC -->|"controlsLocked stop"| IND["SetThrottle/Steer/Brake/Handbrake\n(0x008CEB90..0x008CEBF0)"]
    APPLY --> GV["GameVehicle (+0x554 mode==1)\n+0x54C control_proxy_player\nMode switch: 0x008D1D00"]
    IND --> GV
    PC --> AB["PlayerAbilityController (+0x48, stride 0x26C)\nAttach 0x007AA170 / Detach 0x007AA200"]
    AB --> GV
    WWISE["Wwise Motion RumbleMixBus\n(vtable 0x00EC87F4)"] --> DDI["AkRumbleControllerDirectInput::Init\n(0x00CD0E50, COM Acquire +0x1C)"]
```

---

## Function Index (All 21 Slice Functions)

| VA | RVA | Size | Canonical Name | Calling Conv | Status | Role |
|---|---|---|---|---|---|---|
| `0x00852F10` | `0x452F10` | 734 | `InputMgr::Update` | `__thiscall` | `confirmed-runtime` | Per-frame device poll, 5s hot-plug rescan, active device latch |
| `0x00851620` | `0x451620` | 199 | `InputMgr_ApplyDeadzonesFromProfile` | `__thiscall` | `confirmed-static` | Scales profile deadzones `*100.0f` onto DirectInput slots |
| `0x008502B0` | `0x4502B0` | 60 | `InputMgr_CheckControllerStatus` | `__thiscall` | `confirmed-static` | Returns pad status `5`/`2`/`0` for `controller.checkControllerStatus` |
| `0x00505660` | `0x105660` | 611 | `ProfileManager_LoadForceFeedbackIni` | `__thiscall` | `confirmed-static` | VID/PID INI loader for 22 FFB + 4 tuning `uint16_t` fields |
| `0x00CD0E50` | `0x8D0E50` | 97 | `AkRumbleControllerDirectInput::Init` | `__thiscall` | `confirmed-static` | Wwise Motion DirectInput rumble effect init + `Acquire()` |
| `0x006FE3A0` | `0x2FE3A0` | 124 | `WheelAdvancedMenu_PushDeadzoneSettings` | `__thiscall` | `confirmed-static` | Pushes `ProfileManager+0xFE..+0x104` to UI view (`vtbl+0x18`) |
| `0x006FE420` | `0x2FE420` | 170 | `WheelAdvancedMenu_PullDeadzoneSettings` | `__thiscall` | `confirmed-static` | Pulls UI view (`vtbl+0x20`) back to `ProfileManager+0xFE..+0x104` |
| `0x0060D190` | `0x20D190` | 144 | `LuaController_RegisterGamepadEnumTable` | `__cdecl` | `confirmed-static` | Creates Lua registry table `{"GAMEPAD1"=0, "GAMEPAD2"=1}` (`0x00F0B2C4`) |
| `0x00861880` | `0x461880` | 75 | `InputActionMap_Init` | `__thiscall` | `confirmed-static` | Binds pad handle (`+0x1A50`) & constructs action profile (`+0x1A48`) |
| `0x008618D0` | `0x4618D0` | 196 | `InputActionMap_Destroy` | `__thiscall` | `confirmed-static` | Resets 3 embedded action pools & frees action profile (`+0x1A48`) |
| `0x007AA170` | `0x3AA170` | 136 | `PlayerAbilityController_AttachVehicle` | `__thiscall` | `confirmed-static` | Binds Nitro/Ram ability controller (`+0x48`, stride `0x26C`) to vehicle |
| `0x007AA200` | `0x3AA200` | 168 | `PlayerAbilityController_DetachVehicle` | `__thiscall` | `confirmed-static` | Unbinds Nitro/Ram abilities, clears boost, resets `Engine+0x790+0x38` |
| `0x008CEC20` | `0x4CEC20` | 23 | `GameVehicle_ApplyControlInput` | `__thiscall` | `confirmed-static` | Forwards 23B `dsf_VehicleControlInput` to `+0x54C` (`0x008E4B00`) |
| `0x008CEB90` | `0x4CEB90` | 22 | `GameVehicle_SetThrottle` | `__thiscall` | `confirmed-static` | Direct throttle float setter (`0x008E4AA0`) |
| `0x008CEBB0` | `0x4CEBB0` | 22 | `GameVehicle_SetSteering` | `__thiscall` | `confirmed-static` | Direct steering float setter (`0x008E4AB0`) |
| `0x008CEBD0` | `0x4CEBD0` | 22 | `GameVehicle_SetBrakeOrBurnout` | `__thiscall` | `confirmed-static` | Direct brake/dual-pedal overlap setter (`0x008E4AC0`) |
| `0x008CEBF0` | `0x4CEBF0` | 11 | `GameVehicle_SetHandbrake` | `__thiscall` | `confirmed-static` | Tail-call `bool8_t` handbrake setter (`0x008E4AD0`) |
| `0x008D1D00` | `0x4D1D00` | 296 | `GameVehicle_SetControlMode` | `__thiscall` | `confirmed-static` | Switches `+0x554` (`0`/`1`/`2`), alloc/frees `+0x54C`/`+0x550`, invalidates caches |
| `0x0088CF70` | `0x48CF70` | 6 | `DrivingActionProfile_GetClassId` | `__cdecl` | `confirmed-static` | Returns `ClassFactory` ID `0xF0` (240) |
| `0x0062BB40` | `0x22BB40` | 86 | `LuaWrap_player_registerController` | `__cdecl` | `confirmed-static` | Lua `player.registerController([localID])` -> `0x007A87F0` |
| `0x0062BBA0` | `0x22BBA0` | 86 | `LuaWrap_player_removeController` | `__cdecl` | `confirmed-static` | Lua `player.removeController([localID])` -> `0x007A8200` |

---

## 1. Input Polling & Device Status (`InputMgr`, `Engine+0x68`)

### `dsf_InputMgr` Layout
Recovered from `InputMgr::Update` (`0x00852F10`), `InputMgr_ApplyDeadzonesFromProfile` (`0x00851620`), and `InputMgr_CheckControllerStatus` (`0x008502B0`), anchored by runtime-confirmed fields (`+0x004`, `+0x348`, `+0x4B4`, `+0x654`, `+0x656`):

| Offset | Size | Type | Field | Notes |
|---|---:|---|---|---|
| `+0x004` | 1 | `bool8_t` | `initialized` | Master guard in `Update`, `ApplyDeadzonesFromProfile`, `CheckControllerStatus` |
| `+0x006` | 1 | `bool8_t` | `auto_rescan_enabled` | Enables periodic 5-second hot-plug rescan in `Update` |
| `+0x008` | 4 | `IDirectInput8A*` | `dinput8_interface` | Passed with global `DAT_0143d118` and flag `2` to mouse/keyboard re-init |
| `+0x010` | 1 | `bool8_t` | `keyboard_connected` | Head of keyboard sub-device block (`+0x010..+0x317`, `0x308` B); polled by `0x00856950` |
| `+0x318` | 1 | `bool8_t` | `mouse_connected` | Head of mouse sub-device block (`+0x318..+0x347`, `0x30` B); polled by `0x00856E60` |
| `+0x348` | 364 | `dsf_DirectInputSlot` | `diSlot0` | Stride `0x16C`; `is_connected` (`bool8_t`) at `+0x3F0` (`slot + 0xA8`). Exact boundary: `0x348 + 0x16C == 0x4B4` |
| `+0x4B4` | 372 | `dsf_XInputSlot` | `xiSlot0` | Stride `0x174`; `is_connected` (`int32_t`) at `+0x560` (`slot + 0xAC`). Exact boundary: `0x4B4 + 0x174 == 0x628` |
| `+0x628` | 24 | `uint32_t[6]` | `xi_poll_status` | Stores return value of `InputMgr_PollXInput` (`0x008564E0`) per slot |
| `+0x640` | 4 | `uint32_t` | `poll_counter` | Incremented every `Update`; bit 0 (`poll_counter & 1`) selects double-buffer index |
| `+0x654` | 2 | `uint16_t` | `diCount` | Enumerated DirectInput gamepad/wheel count |
| `+0x656` | 2 | `uint16_t` | `xiCount` | Enumerated XInput controller count |
| `+0x65A` | 1 | `bool8_t` | `frame_activity_device_a` | Per-frame activity pulse (cleared at end of `Update`) |
| `+0x65B` | 1 | `bool8_t` | `frame_activity_gamepad` | Per-frame gamepad activity pulse (cleared at end of `Update`) |
| `+0x65C` | 1 | `bool8_t` | `frame_activity_kbm_override` | Per-frame KBM activity flag; clears `+0x65D`/`+0x65E` unless paired pulse is set |
| `+0x65D` | 1 | `bool8_t` | `active_device_a` | Latched active device-A state |
| `+0x65E` | 1 | `bool8_t` | `active_gamepad_mode` | Latched gamepad state read by `InputMgr_CheckControllerStatus` (`0x008502B0`) |

> [!NOTE]
> **Single-slot layout proof:** `0x348 + 0x16C == 0x4B4` and `0x4B4 + 0x174 == 0x628`. Although `InputMgr::Update` loops `uVar5 < diCount` and `uVar5 < xiCount`, the embedded `diSlot0` and `xiSlot0` arrays are each sized for 1 slot on PC 1.04 (with keyboard/mouse handling local player 1 and/or split-screen second pad via `xiSlot0`/`diSlot0` coexistence).

### Hot-Plug Rescan Throttling (`0x00852F10`)
Whenever `(auto_rescan_enabled != 0 || force_rescan != 0)` and at least one device class is missing or disconnected (`diCount == 0`, `xiCount == 0`, or any `is_connected == 0`), `InputMgr::Update` calls `Engine+0x1C` (`memory_buffer_allocator` / platform service) `vtbl+0x24(&time_struct)` and checks `abs((int)local_9 - (int)DAT_0143d1bf) > 5` (5-second wall-clock throttle) or `force_rescan != 0`. When triggered, it updates `DAT_0143d1bf` and re-enumerates only the missing subsystems:
- DirectInput gamepad/wheel: `0x00852D00()` (also triggers profile FFB re-apply via `0x00505EF0` / `0x00851AC0`)
- XInput gamepad: `0x00850DF0()`
- Mouse: `0x00857190(this->dinput8_interface, DAT_0143d118, 2)`
- Keyboard: `0x00856C50(this->dinput8_interface, DAT_0143d118, 2)`

### Controller Status & Lua `GAMEPAD1` / `GAMEPAD2` (`0x008502B0`, `0x0060D190`)
- `InputMgr_CheckControllerStatus(pad_index, out_pair)` (`0x008502B0`) returns `0` if `!initialized`. For `pad_index < 2`, it sets `out_pair[0] = active_gamepad_mode ? 5 : 2` and `out_pair[1] = 0`; for `pad_index >= 2`, it sets `{0, 0}`.
- `LuaController_RegisterGamepadEnumTable` (`0x0060D190`, called by `FUN_0060dae0` when registering the `controller` and `pad` Lua tables) anchors a table in `LUA_REGISTRYINDEX` (`-10000`) stored in `DAT_00f0b2c4` mapping `"GAMEPAD1" -> 0.0f` and `"GAMEPAD2" -> 1.0f` (DSF Lua uses `float` as `lua_Number`). `controller.getPad` (`0x0060D490`) resolves pad names through `DAT_00f0b2c4`.

---

## 2. DirectInput VID/PID `ForceFeedback.ini` & Wwise Motion Rumble

### `ProfileManager_LoadForceFeedbackIni` (`0x00505660`)
Called by `0x005058D0` (inside `ProfileManager_LoadProfile` `0x00505A10`), `0x00505D80` (profile apply/restore), and `0x008522A0` (DirectInput device FFB init/reset):

1. Queries `Engine->inputMgr` (`Engine+0x68`, verified at `0x0050567F` and `0x005056A0`) for the 16-bit USB Vendor ID (`0x008509E0(3)`) and Product ID (`0x00850A20(3)`).
2. Formats `"Input\\0x%04x\\0x%04x\\ForceFeedback.ini"` (`uVar4 & 0xFFFF`, `uVar5 & 0xFFFF`).
3. Opens the file with a stack `std::ifstream` (`0x004B3E50(path, ios::in, _SH_DENYNO, 1)`), reads up to 1024-byte lines (`'\n'`-delimited), splits each line on `'='` (`0x3D`), and parses the RHS with `atoi` (`0x00C297D1`) as a `uint16_t`.
4. Matches the key against the 26-entry (`0x1A`) string pointer array at `0x00F04C68` (`PTR_s_SelfCentering_MaxGripAngle_00f04c68`):
   - **Indices `0..21` (`uVar4 < 0x16`), gated by `param_1 != 0` (`load_ffb_params`):** written to `ProfileManager + 0xD2 + idx * 2` (`+0xD2..+0xFC`, 44 bytes).
   - **Indices `22..25` (`uVar4 - 0x16 < 4`), gated by `param_2 != 0` (`load_tuning_params`):** written to `ProfileManager + 0xFE..+0x104` (8 bytes).

### Complete 26-Key `ForceFeedback.ini` / `ProfileManager` Layout
Cross-referencing Wave 2 P4 (`dsf_ProfileBlob+0x0024` = `controller_configs[2]`, `0x40` bytes each, starting at `ProfileManager+0x0C8` and `+0x108`), all 26 `uint16_t` fields pack cleanly into `controller_configs[0]` (`+0xC8..+0x107`):
- `+0x0C8` (`slot0+0x00`, `uint32_t`): `device_type` (`0` = Keyboard, `1` = XInput, `2` = DirectInput; resolved against `xiCount`/`diCount` in `0x005047F0`)
- `+0x0CC` (`slot0+0x04`, `uint8_t`): `rumble_enabled`
- `+0x0CD` (`slot0+0x05`, `uint8_t`): `runtime_flag`
- `+0x0D2..+0x0FD` (`slot0+0x0A..+0x35`, `uint16_t[22]`): `dsf_ForceFeedbackConfig`
- `+0x0FE..+0x105` (`slot0+0x36..+0x3D`, `uint16_t[4]`): `dsf_DeadzoneSettings`
- `+0x106..+0x107` (`slot0+0x3E..+0x3F`): 2-byte tail padding to `controller_configs[1]` at `+0x108`.

| Idx | `ProfileMgr` Off | `slot0` Off | INI Key Name | `.rdata` VA | Group | Verification |
|---:|---|---|---|---|---|---|
| 0 | `+0x0D2` | `+0x0A` | `SelfCentering_MaxGripAngle` | `0x00DD67AC` | FFB (`param_1`) | Pinned by `PTR_s_SelfCentering_MaxGripAngle_00f04c68` |
| 1 | `+0x0D4` | `+0x0C` | `SelfCentering_MinGripAngle` | `0x00DD6790` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 2 | `+0x0D6` | `+0x0E` | `SelfCentering_Coefficient` | `0x00DD6774` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 3 | `+0x0D8` | `+0x10` | `SelfCentering_CoefficientOutCar` | `0x00DD6754` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 4 | `+0x0DA` | `+0x12` | `SelfCentering_Saturation` | `0x00DD6738` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 5 | `+0x0DC` | `+0x14` | `SelfCentering_DeadBand` | `0x00DD6720` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 6 | `+0x0DE` | `+0x16` | `Nitro_Period` | `0x00DD6710` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 7 | `+0x0E0` | `+0x18` | `Nitro_Magnitude` | `0x00DD6700` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 8 | `+0x0E2` | `+0x1A` | `Ram_Period` | `0x00DD66F4` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 9 | `+0x0E4` | `+0x1C` | `Ram_Magnitude` | `0x00DD66E4` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 10 | `+0x0E6` | `+0x1E` | `Collision_Period` | `0x00DD66D0` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 11 | `+0x0E8` | `+0x20` | `Collision_Magnitude` | `0x00DD66BC` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 12 | `+0x0EA` | `+0x22` | `Collision_Duration` | `0x00DD66A8` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 13 | `+0x0EC` | `+0x24` | `GroundDirty_Duration` | `0x00DD6690` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 14 | `+0x0EE` | `+0x26` | `GroundDirty_Period` | `0x00DD667C` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 15 | `+0x0F0` | `+0x28` | `GroundDirty_Magnitude` | `0x00DD6664` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 16 | `+0x0F2` | `+0x2A` | `GroundCobbles_Period` | `0x00DD664C` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 17 | `+0x0F4` | `+0x2C` | `GroundCobbles_Magnitude` | `0x00DD6634` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 18 | `+0x0F6` | `+0x2E` | `Collision_MinDamage` | `0x00DD6620` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 19 | `+0x0F8` | `+0x30` | `SelfCentering_Strength` | `0x00DD6608` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 20 | `+0x0FA` | `+0x32` | `Effect_Strength` | `0x00DD65F8` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 21 | `+0x0FC` | `+0x34` | `GlobalEnable` | `0x00DD65E8` | FFB (`param_1`) | Contiguous descending `.rdata` table |
| 22 | `+0x0FE` | `+0x36` | `SteeringSensitivity` | `0x00DD65D4` | Tuning (`param_2`) | Cross-verified in `0x006FE3A0`, `0x006FE420` |
| 23 | `+0x100` | `+0x38` | `PedalsSensitivity` | `0x00DD65C0` | Tuning (`param_2`) | Cross-verified in `0x006FE3A0`, `0x006FE420` |
| 24 | `+0x102` | `+0x3A` | `SteeringDeadzone` | `0x00DD65AC` | Tuning (`param_2`) | Cross-verified in `0x006FE3A0`, `0x006FE420`, `0x00851620` |
| 25 | `+0x104` | `+0x3C` | `PedalsDeadzone` | `0x00DD659C` | Tuning (`param_2`) | Cross-verified in `0x006FE3A0`, `0x006FE420`, `0x00851620` |

### Wwise Motion DirectInput Rumble (`AkRumbleControllerDirectInput::Init`, `0x00CD0E50`)
Gamepad rumble is routed through Audiokinetic Wwise Motion (`WwiseMotion.Enable()` / `Disable()` in `controlhandler.lua`), whose RTTI hierarchy is `RumbleMixBus` (`0x00EC87F4`) -> `IAkRumbleController` with two concrete implementations: `AkRumbleControllerXInput` (`0x00EC8850`) and `AkRumbleControllerDirectInput` (`0x00EC892C`).

`AkRumbleControllerDirectInput::Init` (`0x00CD0E50`, called from factory `0x00CD0AD0`):
- Installs vtable `0x00EC892C` at `+0x00`, clears `IDirectInputEffect*` at `+0x04`, stores `IDirectInputDevice8A*` at `+0x08`.
- Calls `0x00CD0C30` to initialize the DirectInput rumble effect; if `device == NULL` or creation fails, posts `AK::Monitor::PostCode(0x00EC8860, 2)` (`"Unable to initialise rumble on a direct input device."`).
- Calls `device->Acquire()` (COM vtable slot 7 = `+0x1C`); on non-zero `HRESULT`, posts `AK::Monitor::PostCode(0x00EC88D0, 2)` (`"Unable to acquire a direct input controler."`).

---

## 3. Deadzone & Sensitivity Tuning (`0x006FE3A0`, `0x006FE420`, `0x00851620`)

1. **UI Read/Write (`WheelAdvancedMenu_PushDeadzoneSettings` `0x006FE3A0`, `WheelAdvancedMenu_PullDeadzoneSettings` `0x006FE420`):**
   - Both access `Engine->profileManager` (`Engine+0x36C`) and the menu's settings view at `*(this + 4)`.
   - `0x006FE3A0` (called by `0x006FF8D0`) pushes all four `uint16_t` fields via `vtbl+0x18`: `"steeringSensitivity"` (`+0xFE`), `"steeringDeadzone"` (`+0x102`), `"pedalsSensitivity"` (`+0x100`), `"pedalsDeadzone"` (`+0x104`).
   - `0x006FE420` (vtable commit handler) reads the same four keys back via `vtbl+0x20` and writes them into `ProfileManager+0xFE..+0x104`.
2. **Hardware Application (`InputMgr_ApplyDeadzonesFromProfile` `0x00851620`):**
   - Called on profile load (`0x00505A10`) and profile restore/apply (`0x00505D80`).
   - Guards on `InputMgr::initialized` (`+0x04`) and iterates `i = 0 .. diCount - 1` (`+0x654`):
     - **Pedals deadzone (`ProfileManager+0x104`):** `FUN_00854440((int)((float)pedalsDeadzone * 100.0f))`
     - **Steering deadzone (`ProfileManager+0x102`):** `FUN_00854bf0(0, (int)((float)steeringDeadzone * 100.0f))` (axis index `0` = X/steering axis)
   - The `100.0f` multiplier converts 0–100 integer percentages directly into DirectInput's `DIPROP_DEADZONE` scale (`0..10000`, where `10000 = 100%`).

---

## 4. ActionMap, AbilityController & Vehicle Control Handoff

### Controller Registration Lifecycle (`0x0062BB40`, `0x0062BBA0`, `0x00861880`, `0x008618D0`, `0x0088CF70`)
- Lua `player.registerController([localID])` (`0x0062BB40`) -> `PlayerControlMgr_RegisterController` (`0x007A87F0`):
  1. Instantiates an `InputActionMap` via `ClassFactory_MakeObject(0x0B)` and stores it at `PlayerControlMgr+0x520[local_id]`.
  2. Calls `DrivingActionProfile_GetClassId()` (`0x0088CF70` -> `0xF0`) and `InputActionMap_Init(pad_handle, 0xF0)` (`0x00861880`), which saves `pad_handle` at `+0x1A50`, instantiates the `0xF0` driving profile at `+0x1A48`, calls its `vtbl+0x04` bind method, and performs an initial poll (`0x00861800`).
  3. Sets `control_active_flag[local_id]` (`+0x530`) = `1` and calls `GameVehicle_SetControlMode(vehicle, 1)` (`0x008D1D00`).
  4. Attaches the player's embedded ability controller via `PlayerAbilityController_AttachVehicle(vehicle, action_map, local_id)` (`0x007AA170`).
- Lua `player.removeController([localID])` (`0x0062BBA0`) -> `PlayerControlMgr_RemoveController` (`0x007A8200`):
  1. Detaches abilities (`PlayerAbilityController_DetachVehicle` `0x007AA200`).
  2. Calls `InputActionMap_Destroy` (`0x008618D0`), which resets all three embedded intrusive action pools (`+0x0000..+0x0A13`, `+0x0A18..+0x122B`, `+0x1230..+0x1A43`) and frees `action_profile_obj` (`+0x1A48`) via scalar deleting dtor (`ClassOf == 0x5B`) or `ClassFactory_FreeObject`.
  3. Zeroes vehicle controls via `GameVehicle_ApplyControlInput(&zero_input)` (`0x008CEC20`) and `0x008CEB90(0)`/`0x008CEBB0(0)`/`0x008CEBD0(0)`/`0x008CEBF0(0)`, then calls `GameVehicle_SetControlMode(vehicle, 0)` (`0x008D1D00`).

### `PlayerAbilityController` (`0x007AA170`, `0x007AA200`)
Embedded as a 2-element array at `Engine->playerController + 0x48` with stride `0x26C` (`0x48 + 2 * 0x26C == 0x520`, directly abutting `controller_obj[2]`):
- `+0x004`: `listener_subobj` (unregistered from `Engine+0x348` via `0x005AAFF0` on detach when `+0x269 != 0`)
- `+0x008`: `void *abilities[2]` (Nitro and Ram interfaces: `vtbl+0x10` bind, `vtbl+0x14` unbind, `vtbl+0x30` reset)
- `+0x060` / `+0x1A8`: `nitro_local_id` / `ram_local_id` (populated from `local_id` at `+0x264`)
- `+0x250`: `dsf_GameVehicle *bound_vehicle` (requires `sim_mode == 3` `FULL_DYNAMIC`)
- `+0x254`: `dsf_InputActionMap *action_map`
- `+0x264`: `int32_t local_id`
- `+0x268` / `+0x269` / `+0x26A`: `is_attached`, `listener_registered`, `pending_reset_flag`
- On detach (`0x007AA200`), also clears vehicle boost via `0x008D03D0(0)` and resets `*(float*)(Engine+0x790 + 0x38) = 1.0f`.

### `dsf_VehicleControlInput` Handoff (`0x008CEC20`, `0x008CEB90..0x008CEBF0`)
Cross-referencing `PlayerController::Update` (`0x007A88E0`) and `PlayerControlMgr_RemoveController` (`0x007A8200`), the 23-byte (24-byte aligned) struct passed to `GameVehicle_ApplyControlInput` (`0x008CEC20` -> `0x008E4B00`) is:

| Offset | Size | Type | Field | Source in `PlayerController::Update` (`0x007A88E0`) |
|---|---:|---|---|---|
| `+0x00` | 4 | `float` | `throttle_minus_brake` | `action(0x4C) - action(0x4F)` in `[-1.0, +1.0]` |
| `+0x04` | 4 | `float` | `steering` | `action(0x49)` in `[-1.0, +1.0]` |
| `+0x08` | 4 | `float` | `dual_pedal_overlap` | `min(action(0x4C), action(0x4F))` in `[0.0, 1.0]` (burnout/overlap) |
| `+0x0C` | 4 | `float` | `aux_axis` | `0.0f` |
| `+0x10` | 1 | `bool8_t` | `handbrake_or_action_51` | Digital `FUN_005b3710(0x51)` |
| `+0x11` | 1 | `bool8_t` | `digital_action_4e` | Digital `FUN_005b3710(0x4E)` |
| `+0x12..+0x16` | 5 | `bool8_t[5]` | `reserved_flags` | All `0` |

When `controlsLocked` (`PlayerController+0x54A`) is set, `PlayerController::Update` bypasses `0x008CEC20` and calls the four individual setters to bring the car to an emergency halt until `|v|^2 < 1.0`:
- `GameVehicle_SetThrottle(0.0f)` (`0x008CEB90` -> `0x008E4AA0`)
- `GameVehicle_SetSteering(0.0f)` (`0x008CEBB0` -> `0x008E4AB0`)
- `GameVehicle_SetBrakeOrBurnout(0.0f)` (`0x008CEBD0` -> `0x008E4AC0`)
- `GameVehicle_SetHandbrake(1)` (`0x008CEBF0` -> `0x008E4AD0`, tail-call passing `1` to brake and `0` on `RemoveController`)

### `GameVehicle_SetControlMode` (`0x008D1D00`) — Wave 2 P0 Reconciliation
`0x008D1D00` reconciles Wave 2 P0's `GameVehicle::body_type` (`+0x554`) with the runtime-confirmed name `controlMode`:
- `0` = No control proxy (when `sim_mode == 3`, calls `0x008DB390()` to reset `DynamicVehicleActor`).
- `1` = Player control proxy at `GameVehicle+0x54C` (allocated via `Engine+0x79C` `0x008E4960`, freed via `0x008E49C0`; target of `0x008CEC20` and `0x008CEB90..0x008CEBF0`).
- `2` = AI / carrier / scripted control proxy at `GameVehicle+0x550` (allocated via `Engine+0x79C` `0x008E4990`, freed via `0x008E4A10`).
- Every mode transition writes `FLT_MAX` (`0x7F7FFFFF`) to four float cache timestamps on `GameVehicle`: `+0x57C` (`last_matrix_time`), `+0x580` (`last_velocity_time`), `+0x584` (`last_cache_time_584`, newly identified), and `+0x58C` (`last_speed_time`).
