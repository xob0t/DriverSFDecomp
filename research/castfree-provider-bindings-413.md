# Pass 413 — Cast-Free Landed-Provider Bindings (`000F0775`)

Audit `000F0775` examined all 36 remaining `matched_va_mismatch` unresolved externals and verified 7 zero-regression cast-free provider bindings across 11 headers, 7 `.cpp` files, and 3 paired 1-line `symbols/functions.jsonl` signature updates:

1. **`AsyncFChunkLoader::CreateRequest` (`0x0048B250`) & `AsyncFChunkLoader::SubmitRequest` (`0x0048B380`):** derived `class ChunkBatchLoader : public FChunkRequest` with `FChunkRequestFlags` + `ObjectHandle<ChunkBatchLoader>` and defined `static_cast<ChunkBatchLoader *>`.
2. **`ErrorMessageManager::OpenConnecting` (`0x0072B630`):** derived `struct OnlineDialogCallbackHandle : public CallbackHandle` with `memcpy(m_context, &memberFn, sizeof(memberFn))`, eliminating the repository's only `MEDIUM alignment` UB finding (`0x004A5B40`).
3. **`PropSystem::FindAttachedProps` (`0x005892E0`):** shared trivial 4B `struct PropVehiclePtrArg { void *m_ptr; };` + unified `class IPropVisitor` (with inline empty `OnPropFound` in `LuaSpoolPropsModules.h` to avoid emitting a new `__purecall` COMDAT site; `HinfPropSystem.h:509` pointer review digest refreshed in `docs/REMATCH.md` with unchanged `layout` verdict).
4. **`RenderBoundsBox::TransformByMatrix` (`0x00BA13B0`):** `struct Mat44Ex : public Mat44f {}; struct Mat44fEx : public Mat44Ex` in `PropMatrix.h` for implicit derived-to-base binding across 4 sites in 2 TUs with 0 `.cpp` edits.
5. **`ProfileManager::GetName` (`0x00503C60`):** return `FixedString68 *` and unify `ReplaySystem.h` `ProfileNameBuffer -> FixedString68` (`c_str()`), promoting both `0x007389B0` and `0x00738A90` to `verified`.
6. **`LevelChunkLoader::~LevelChunkLoader` (`0x0048AF80`):** rename `LevelChunkLoader_DestroyCoreServices` to `LevelChunkLoader::~LevelChunkLoader()`, resolving 5 sites in `flow_states_scoring.cpp`.

**Explicit holds discovered/confirmed during integration gating:**
- `[05] MenuController::~MenuController` (`FrontendSingleplayerHud.h`): making `~MenuController()` virtual synthesizes `FrontEndMenuController` destructor COMDATs referencing `??1MenuBackgroundMovie@@QAE@XZ` and `??1ProfileStatsDisplay@@QAE@XZ`, failing CI `--baseline` (+4 unresolved sites).
- `[34] SNO::UnpackUpdate` (`NetworkEventSNO.h`): places `UnpackUpdate` at a different vtable slot than `sno_snv_managers.cpp`, causing `same TU expected 0x007A2E30` / `contradictory binding 0x007A2E30, 0x007A5170` on `??_7SNO@@6BNetReplicatedObject@@@`.
- `[36] GameplayDrivingTracker::UnregisterCollidedVehicleListener` (`route_arrows_tracking.cpp`): reclassifies 1 symbol from `matched_va_mismatch` to single-target `unmatched_native`, violating dashboard monotonicity on `unmatched_native`.
- All 26 other `matched_va_mismatch` symbols remain held (`5` `HOLD_TAG_KIND`, `10` `HOLD_NEEDS_CAST`, `8` `HOLD_CODEGEN`, `3` `HOLD_FALSE_CANDIDATE`).

## Verification

- `python tools/landing_gate.py --update --jobs 8`: `3,507/3,507` `EXACT MATCH` (`303,165` B).
- `python tools/audit_decomp_quality.py --check`: PASS (`0` errors, `18/18` pointer candidates reviewed, `0` hygiene warnings).
- `python tools/verify_relocs.py`: `+2` newly verified functions (`2,693 -> 2,695`: `0x007389B0`, `0x00738A90`), `-12` call review notes (`2,716 -> 2,704`), `0` vtable regressions.
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci`): PASS (`Gate findings: 0`, `975` resolved `+7`, `2,595` unresolved `-7`).
- `python tools/audit_abi_signatures.py`: `-6` uncertain (`433 -> 427`), `0` added, `+2` stack checks (`1,621 -> 1,623`).
- `python tools/audit_ub_false_positives.py`: `-1 MEDIUM alignment` (`185 -> 184`, total `1,137 -> 1,136`).
