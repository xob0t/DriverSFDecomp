# Pass 405: Cross-TU Alignment Unifications & `g_UidTable` Storage Alignment

## Scope

Pass 405 lands the verified Tier 1 and Tier 2 cross-TU `alignment` cleanups audited in `build/spike/000F0756/` against checkpoint `5370682` (`integration404`).

### 1. Complete `alignment` Eliminations (8 Findings + 1 Confirmed `global-size` Conflict)
- **`CityLockManager` (`AIVehiclePathfinder.h`):** Replaced the 1-byte stub with `#include "citylock/CityLockManager.h"` (`8/2752`, refreshing `ai_vehicle_pathfinder.cpp`'s Steering registry row in `docs/REMATCH.md`).
- **`FrontendOverlayManager` & `MmDkPage` (`FrontendSingleplayerHud.h`):** Replaced `_pad_00[0x04]` with `void *m_vftable` (`4/8`, removing 1 `LOW unchecked-layout` UB finding) and inherited `MmDkPage : public MmDkObject` (`4/4`).
- **`OnlineAccessManager` (`DialogsLeaderboardOneShot.h`):** Replaced empty stub with forward declaration `class OnlineAccessManager;`.
- **`PauseMapFlowState` (`FlowStatesScoring.h`):** Forward-declared at line 444 and inherited `PauseMapFlowState : public IActiveLifeBehaviour` (`4/8`).
- **`PlayerGamePlay` (`MultiplayerOnlineHud.h`, `ZapCoreExtended.h`):** Replaced 4-byte `uint8_t` vftable padding with `void *m_vftable` (`4/16` and `4/12`).
- **`PropFragmentManager` (`SkyDomeAnimatedProp.h`):** Added `__declspec(align(8))` (`8/24`).
- **`UidTable` (`SkyDomeAnimatedProp.h`, `vehicle_spec_vsct.cpp`):** Added `uint64_t m_entries[1];` matching `TrafficLaneMovie.h` (`8/8`) while keeping `struct UidTable` (preserving `?g_UidTable@@3UUidTable@@A`), eliminating both the `UidTable` alignment finding and the confirmed `global-size` conflict on `g_UidTable` (`46 -> 45`).

### 2. Partial `alignment` Cleanups (15 Remaining Records)
- Replaced dead 1-byte stubs with forward declarations (`OnlineErrorManager` in `DialogsLeaderboardOneShot.h`, `OneShotSoundManager` in `ZapVisualController.h`) or existing shared headers (`ChunkReader` in `ChunkProvidersPropBill.h`, `RuntimeProp` in `VehicleSimArbiter.h`).
- Upgraded `align=1` byte-padded partial layouts to typed 4/8-byte vftable/word fields across `AIManagerService.h`, `FlowStatesScoring.h` (`AsyncFChunkLoader`), `SpeechParticleCommentary.h` (`AudioManager`), `ReplayCore.h` (`Camera`), `FilmDirectorUI.h` (`ErrorMessageManager`), `FlowStatesTail.h` (`GameSoundManager`, `MoviePlayer` with `+0x18 uint64_t m_shaderUid`), `TrafficRoadSelector.h` (`GameVehicle`), `MoodLoadingOnlineError.h` & `SingleplayerHudOnline.h` (`MmDkMenu`), `LuaRaceAtlasModules.h` (`ProfileManager`), and `Sim120HzAudioBridge.h` (`RuntimeProp`).

## Verification

- `python tools/landing_gate.py --jobs 8`: **3,507/3,507** `EXACT MATCH` (`303,165` bytes, 0 byte diffs).
- `python tools/audit_decomp_quality.py --check`: **0 errors, 0 hygiene warnings, 0 unreviewed**.
- `python tools/ci_compile_link_diag.py --check --baseline build/spike/integration404/paired-ci/report.json`: **261/261 headers, 105/105 TUs, 9 `/W3` warnings, 0 duplicates, 2,603 unresolved external names, Gate findings: 0**.
- `python tools/audit_abi_signatures.py`: confirmed **46 -> 45 (`-1` `global-size` on `g_UidTable`)**, safe **0**, uncertain **630 -> 622 (`-8` `alignment`)**.
- `python tools/audit_ub_false_positives.py`: **1,156 -> 1,155 (`-1` `LOW unchecked-layout` on `FrontendOverlayManager`, `0` added)**.
- `python tools/verify_relocs.py`: **0 regressions**.
