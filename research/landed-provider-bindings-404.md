# Pass 404: Zero-Cast Landed-Provider Bindings & Cross-TU Parameter/Dead-Declaration Cleanups

## Scope

Pass 404 lands the cast-free, zero-UB-regression cross-TU signature unifications audited in `build/spike/000F0755/` and `build/spike/000F0752/` (Tier 1B) against checkpoint `15123dc` (`integration403`).

### 1. Landed Provider Bindings (-6 Unresolved External Names, 0 `reinterpret_cast` Added)
- **`GraphicsManager::UpdateDynamicMeshBuffers` (`0x00BAB930`, -4 unresolved externals across 4 TUs):** Extracted the canonical 4-byte non-trivial `struct DynamicMeshFillCallbackRef` into `decomp/include/render/DynamicMeshFillCallbackRef.h` and unified provider (`GraphicsManagerCore.h`, `graphics_manager_core.cpp`, using `static_cast<void * const volatile *>(&cb.ptr)`) and all 4 callers (`VehicleShadowEngineSlots.h`/`vehicle_shadow_engine_slots.cpp`, `DynamicLightPool.h`/`dynamic_light_pool.cpp`, `ParticleExplosions.h`/`particle_explosions.cpp`, `GraphicsManagerService.h`/`scene_render_view.cpp`).
- **`AudioManager::RemoveStreamedBank` (`0x008497D0`, -1 unresolved external):** Aligned provider (`AudioManager.h`, `audio_manager.cpp`) from `ChunkSoundBank *` to existing 4-byte non-trivial `ChunkSoundBankPtr`, matching caller `audio_subsystems.cpp` (`0x0084BFF0`).
- **`MspaceTable::SetSlotThreadSafe` (`0x0075A1E0`, -1 unresolved external):** Aligned caller (`OrbitStringOnlineAccess.h`, `orbit_string_online_access.cpp`) and `NetworkMemoryAllocator::SetSlot2Param` (`0x004A3B40`) to `bool`, resolving directly to landed `minimap_mspace.cpp`.
- **`PlayerZapController::GetLevelSettings` (`0x007CC2F0`, ABI cleanup):** Aligned provider (`PlayerZapController.h`, `player_zap_controller.cpp`) from `int32_t` to `ZapLevel`.

### 2. Pure Header & Inline/Template Cleanups (Zero COFF Regressions)
- **Landed/Virtual & Dead-Declaration Cleanups (20 findings across `parameter-type`, `method-cv`, `parameter-count`, `return`):**
  - `MenuController::UpdateImpl` (`MmDkMenuController.h`), `Camera::SetMatrix` & `Camera::SetPrevMatrix` (`ReplaySystem.h`), `GameVehicle::UnregisterDeletionListener` (`OrphanageAssist.h`), `OneShotSoundManager::PlayUIOrCountdownByEventId` (`ZapVisualController.h`), `OnlineAccessManager::CancelRequestsByType` & `EnqueueRequest` (`DialogsLeaderboardOneShot.h`), `RuntimeProp::Destroy` (`HinfPropSystem.h`), `SNVMgr::FindByGameVehicle` (`ZapTransitionEnterL0.h`), `SNVMgr::FindById` (`SNVMgrCalls.h`), `ZapTimeController::SetTimeControlDisabled` (`ZapState.h`), `LowLevelAIPathManager::CancelRequest` (`AIPathManagerStuck.h`), `OverlayRenderLayer::AddOverlay` (`MoodLoadingOnlineError.h`), `PlayerZapState::SnapToLevel` (`ZapTransitionEnterL0.h`), `TrafficEventsManager::AddActiveEvent` (`FelonyEventsLists.h`, `PlayerAnalysisFelony.h`), `ZapCallbackMgr::OnArriveLevel0` (`ZapState.h`).
  - `000F0752` Tier 1B dead declarations: `GameVehicle::IsArtic` (`ZapSelectorSpawn.h`, `ZapTransitionEnterL0.h`), `GameVehicle::GetTowingLink` (`ZapSelectorSpawn.h`, `ZapTransitionEnterL0.h`), `SpoolCentreManager::GetPosition` (`VehicleSimArbiter.h`), `PlayerVehicleMgr::GetPlayerPosition` (`ZapEventsTasks.h`, `ZapTransitionEnterL0.h`).
- **Inline / Template Unifications (7 findings):**
  - `FixedArray<T, Capacity>::PushBack` (`LuaModulesFelonyShop.h`), `FixedVector<T, Capacity>::Erase` (`UiFontDialog.h`/`ui_font_dialog.cpp` + removed dead `Erase`/`pop_back` in `ReplayVehicle.h`), `GunTargetHandle::GunTargetHandle` & `TrajectoryHandle::TrajectoryHandle` (`GameVehicleKinematics.h`), `PoolIter` -> `SnoPoolIter` (`NetworkEventSNO.h`), `RenderTargetHandle::RenderTargetHandle` (`Sim120HzAudioBridge.h`), `Vec3f::Set(FloatInVec, FloatInVec, FloatInVec)` overload (`CutsceneTrackTypes.h`).

## Verification

- `python tools/landing_gate.py --update --jobs 8`: **3,507/3,507** `EXACT MATCH` (`303,165` bytes, 0 byte diffs).
- `python tools/audit_decomp_quality.py --check`: **0 errors, 0 hygiene warnings, 0 unreviewed**.
- `python tools/ci_compile_link_diag.py --check --baseline build/spike/integration403/paired-ci/report.json`: **261/261 headers, 105/105 TUs, 9 `/W3` warnings, 0 duplicates, 2,603 unresolved external names (`-6`), Gate findings: 0**.
- `python tools/audit_abi_signatures.py`: confirmed **46** (unchanged), safe **0**, uncertain **658 -> 630 (`-28`)**.
- `python tools/audit_ub_false_positives.py`: **1,156 -> 1,156 (`0` added, `0` removed)**.
- `python tools/verify_relocs.py`: **0 regressions**, call review notes `2,822 -> 2,815` (`-7`), aliases `253 -> 252` (`-1`).
