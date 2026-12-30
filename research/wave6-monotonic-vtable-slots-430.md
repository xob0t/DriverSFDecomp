# Pass 430 — Wave 6 Strictly Monotonic Non-ICF Vtable Slot Fixes (`000F07B6`)

## Summary
Pass 430 lands the strictly monotonic 5-family Wave 6 failed-`vtable_slot` fixes (`build/spike/000F07B6`: `W6-1`–`W6-5`) across 8 header files (zero `.cpp` edits), 41 genuine non-ICF `symbols/functions.jsonl` additions, 8 `symbols/functions.jsonl` updates, 6 `symbols/vtables.jsonl` alias/slot-name updates, and 1 `progress/matches.json` decorated symbol refresh (`0x00482090` `QAE -> UAE`). Zero synthetic positional aliases (`VSlotNN`, `SlotNN`, `PureSlot`) and zero shared `/OPT:ICF` stub aliases were added.

## Five Strictly Monotonic Families (`W6-1`–`W6-5`)
- **`W6-1` (`LuaReflectionModuleBase.h`, `LuaSpawnRoutesModules.h`, `0x0064FB00`):**
  - Named `LuaReflectionModuleBase::RegisterLuaDocumentation` (`0x00640F50`, 199 B; co-occurs 197/197 at `+0x04` stride with `+0x10` across all 197 `LuaReflectionModuleBase`-derived vtables), verifying 36 unproven `vtable_slot`s across all 5 Lua TUs (leaving `/OPT:ICF`-folded `0x00647B70` untouched).
  - Overrode concrete `BindToLua` on 5 modules (`VehicleLodSpooler`, `RouteArrowsManager`, `IntelligentCamera`, `ChaseManager`, `OnlineRaceManager`; aligning `OnlineRaceManagerLuaModule` ODR with `LuaRaceAtlasModules.h`) while keeping `SpawnLuaModuleBase`/`TrafficSpoolerLuaModule` held to avoid promoting `0x0066F630` `failed -> unproven`.
  - Added `Lua_UnwrapGameVehicleOut` alias on `0x0064FB00`, promoting 4 Lua wrapper functions (`0x006628E0`, `0x00663180`, `0x006847D0`, `0x00684A00`, `+835` B) `unproven -> verified`.
- **`W6-2` (`OrphanageAssist.h`, 15 non-ICF funcs, `0x00482090` `QAE -> UAE`):**
  - Declared `IVehicleManagerListener::RemoveVehicle` (`+0x04`) and concrete `IOrphanage` slots (`+0x04`, `+0x08 RemoveVehicle` MI thunks `0x00483E60`/`0x00486FE0`, `+0x0C`, `+0x14`, `+0x18`, `+0x1C`, `+0x30 ReleaseTrafficSlot`, `+0x34 OnVehicleLocalityOrControlChanged`) on `OnlineOrphanage` and `Orphanage`, holding `+0x28` to preserve zero `unproven_funcs` regression (`-13` failed slots, `+18` verified slots).
- **`W6-3` (`CutsceneTrackCore.h`, `CutsceneTrackTypes.h`, 6 `vtables.jsonl` aliases):**
  - Fixed all 3 non-`Accept` `CutsceneTrack*` slots (`+0x14 PreStepEvaluate`, `+0x1C Update`, `+0x20 SyncAtFrameTime` on camera tracks `0x00820330`), plus `CutsceneScene` (`+0x04..+0x2C`), `CutsceneEventChannel` (`+0x04..+0x14`), and inherited `CutsceneTransformTrackBase`/`CutsceneChannelBase` dtors (`-25` failed slots, `-4` unproven slots, `+29` verified slots).
- **`W6-4` (`FlowStatesScoring.h`, `FlowStatesTail.h`):**
  - Bound `FlowStateBase::RequestShutdown` (`0x0078E860`), `FrontEndFlowState::RequestShutdown` (`0x0078E730`), and `SplitScreenLobbyFlowState::CanPause` (`0x00798680`) (`-5` failed slots, `+5` verified slots).
- **`W6-5` (`ZapEventsTasks.h`, `0x007B81B0`):**
  - Bound `IZapTransitionTask::IsTransitionActive` (`0x009B5110`, 3/3 refs) and `LeaveLevel5`/`EnterLevel5::Abort` (`0x007C5980`, `0x007C66D0`), plus `??_EZapRoadTracker@@UAEPAXI@Z` on `0x007B81B0` (`-3` failed slots, `-4` unproven slots, promoting `0x007B7B90` and `0x007B7CC0`, `+294` B, `unproven -> verified`).

## Verification Results
- **DB Validation (`tests/validate_db.py`):** PASSED (`functions.jsonl`: `19,468`, `vtables.jsonl`: `1,680`).
- **Exact Matches (`tools/landing_gate.py --update --jobs 8`):** `3,507 / 3,507` tracked `EXACT MATCH` (`303,165` B).
- **Relocations (`tools/verify_relocs.py`):**
  - Verified functions: `2,774 -> 2,780` (**`+6` functions, `+1,129` B** -> `229,178` B); verifier `unproven 354 -> 348 (-6)`, `failed 379 -> 379`.
  - Failed relocation observations: `606 -> 555` (**`-51`**; `vtable_slot 324 -> 273 [-51]`).
  - `call`: verified `6,354 -> 6,359 (+5)`, unproven `299 -> 294 (-5)`.
  - `vtable`: verified `343 -> 351 (+8)`, unproven `260 -> 252 (-8)`, review `262 -> 256 (-6)`.
  - `vtable_slot`: verified `592 -> 684 (+92)`, unproven `516 -> 479 (-37)`, failed `324 -> 273 (-51)`, review `763 -> 761 (-2)`.
- **CI (`tools/ci_compile_link_diag.py`):** `282/282` headers, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `981` resolved, `2,564` unresolved (`-3`, `2,567 -> 2,564`), `Gate findings: 0`.
- **ABI / UB / Quality:** ABI `45` confirmed, `0` safe, `382` uncertain, `1,745` stack checks (`0` regressions); UB `324` (`0` regressions); Quality `0` errors / `0` PV digest changes.
- **Dashboard & Offline Suite:** Zero regressions (`regressions == {'status': 'compared', 'unknown': [], 'changes': []}`), `tests/run_all.ps1` passes. Private evidence in `build/spike/integration430`.
