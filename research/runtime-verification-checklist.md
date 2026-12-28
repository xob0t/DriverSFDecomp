# Deferred Runtime Verification Checklist (PC 1.04)

This checklist defines low-risk, read-only runtime memory/breakpoint probes for later manual confirmation inside a live `Driver.exe` (PC 1.04, SHA-256 `847224A7DF8536E653A6D39C65D9A242E7A42F4E9D87F14A3D02DCABCF5DC34B`) session. No live game execution was performed during static analysis; confirming any item below promotes its corresponding `symbols/*.jsonl` record from `confirmed-static` to `confirmed-runtime` with explicit `evidence.runtime`.

## 1. Core `Engine` Singleton & Positive Controls
- [ ] Read `*(uint32_t*)0x00FE7228` (`g_Engine`) after menu load → confirm equals `0x00FE7234` (`Engine_GetSingleton`).
- [ ] Read `*(uint32_t*)(g_Engine + 0x778)` (`VehicleSpecManager*`) and confirm vtable `+0x14` is invoked on vehicle swap (`0x008D88E0`) returning `GameVehicle->vehicle_spec (+0x5B4)`.
- [ ] Read `*(int32_t*)(*(uint32_t*)(g_Engine + 0x7C) + 8)` across 1 second of unpaused driving → confirm increment of ~120 ticks/sec.
- [ ] Read `*(uint32_t*)0x0122B498` (`g_lua_State`) and verify `registry[*(int32_t*)0x00F0DC40][gv->lua_registry_id]` resolves to the exact `dsf_LuaGameVehicleBox` userdata.

## 2. P0 — `GameVehicle` & Player Attachment
- [ ] While driving in freedrive, break/log `PlayerVehicleMgr_GetPlayerVehicle` (`0x007A7650`, `localID = 0`):
  - Confirm `this+0x688 == 0` while driving, and `gv = *(this+0x678)` is non-null.
  - Inspect `gv`:
    - `+0x044..0x083`: 4x4 transform matrix (`row[3].xyz` matches `GameVehicleResource.position`).
    - `+0x084..0x093`: velocity vector matches `vehicle.velocity`.
    - `+0x544`: `sim_mode == 3` (`DSF_VSIM_FULL_DYNAMIC`); `+0x554`: `body_type == 1`.
    - `+0x5AC`: `model_id` matches current car UID; `+0x5E7`: `is_active == 1`.
- [ ] Shift out of car → confirm `PlayerControlMgr_RemoveController` (`0x007A8200`) sets `this+0x520[0] = 0` and `this+0x548[0] = 0`.

## 3. P1 — Shift / Zap End-to-End Probes
- [ ] Enter Zap Level 1 (`SetZapLevel(1)`):
  - Confirm `g_Zap = *(uint32_t*)(g_Engine + 0x678)` has `*(int32_t*)(g_Zap + 0xED8) == 0` (`localID`).
  - Confirm `PlayerZapState_GetCurrentLevel` (`0x007BAA80`) and `GetRequestedLevel` (`0x007BAA90`) both transition `0 -> 1`.
  - Confirm `_g_SimSpeed` (`0x0079DAA0`) drops from `1.0f` to `0.2f` in single-player freedrive.
- [ ] Hover reticle over a civilian car vs. a wrecked/locked car:
  - Log return of `ZapTargetSelector_GetTarget` (`0x007C28E0`) and `ZapTargetSelector_IsVehicleZappable` (`0x007C3390`).
  - Verify a vehicle added via `zapcontroller.AddLockedVehicle` appears in the `+0x400` intrusive list and makes `0x007BBC30` return `true` → `0x007C3390` return `false`.
  - Verify a vehicle with `damage >= 1.0` fails predicate #9 (`0x008CE810`) inside `0x007C3390`.
- [ ] Trigger Shift-in (`Zap_In`) and Return-to-Vehicle (`Zap_Return` from >300 m away):
  - Confirm `0x007C2280` enters the `dist_sq > 90000.0f` branch on >300 m return.
  - Confirm `0x007C1790` emits `_G.CallbackOnZapToVehicle` with `{GameVehicle, ShowPreview, localID}`.
  - Confirm `PlayerVehicleMgr_AttachVehicle` (`0x007A7BF0`) and `PlayerControlMgr_RegisterController` (`0x007A87F0`) execute in order before `ZapController_OnExitZapCB` (`0x007AD360`).

## 4. P2 / P3 / P4 — Main Loop, Felony, Replay & Profile
- [ ] Trigger a freedrive police pursuit: confirm `FelonyChase_AddChaser` (`0x007FDED0`) appends `0x24`-byte chaser records at `this+0x294`, and `FelonyChase_Update` (`0x007FF070`) fires `escapingStarted`/`escaped` callbacks.
- [ ] Open Film Director: confirm `*(int32_t*)(*(uint32_t*)(g_Engine + 0x22C) + 0x4E588)` transitions `1 (Recording) -> 2 (Playback)` and `stream+0x10 == 0x25`.
- [ ] Verify save profile buffer at `*(uint32_t*)(g_Engine + 0x36C) + 0x9A8C == 1` and active blob size `0x4CF8` at `+0x00A4`.
