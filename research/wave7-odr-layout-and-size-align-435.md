# Pass 435 — Wave 7 `layout.size`/`layout.align` Clearance (`4 -> 0`, `3 -> 0`) & `odr.layout` Fixes (`000F07C8`)

## Summary
Pass 435 lands Wave 7 hardening audit `build/spike/000F07C8` across 48 non-PV files (`8` new standalone `/W3`-clean shared headers + `34` modified headers + `6` modified `.cpp` files, zero `docs/REMATCH.md` Pointer review edits, zero steering-marker changes):
- **Eliminated 100% of `layout.size` (`4 -> 0`)**: `EngineDirectory`, `Camera` (x2 via `ZapCamera : public Camera`), and `ReplayEventEnvelope` (via `ReplayGameStateEvent : public ReplayEventEnvelope`).
- **Eliminated 100% of `layout.align` (`3 -> 0`)**: `PlayerControlMgr`, `BinkPlayer`, and `VehicleDynamics`.
- **Eliminated 14 `odr.layout` errors (`182 -> 168`)**: `AudioPlayingEvent`, `AudioPlayingEventArray`, `EnvironmentLightingState`, `GameSoundManager`, `GameVehicleTuningOverrides`, `HudMenuVars`, `PauseMenuFlowState`, `PhysicsVehicle`, `RenderView`, `ReplayCamera`, `ReplayEventEnvelope`, `ReplayStreamHeader`, `SplitScreenManager`, and `TrafficSpooler` (consolidating 8 new shared headers, all with PC 1.04-proven `DSF_LAYOUT_ASSERT` checks so `headers_without_checks` remains `0`).

## Verification Results
- **Exact Matches (`tools/landing_gate.py --update --jobs 8`):** `3,507 / 3,507` tracked `EXACT MATCH` (`303,165` B).
- **Relocations (`tools/verify_relocs.py`):** Exact match with Pass 434 (`2,780` verified functions / `229,178` B, `330` dashboard unproven / `348` verifier unproven, `397` dashboard failed / `379` verifier failed, `555` failed observations, `0` regressions).
- **CI (`tools/ci_compile_link_diag.py`):** `333/333` headers (`+8` shared), `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `981` resolved, `2,564` unresolved external names, `Gate findings: 0`.
- **Type Registry (`tools/type_registry.py`):** `headers_without_checks` **`0 -> 0`**, `layout.size` **`4 -> 0`**, `layout.align` **`3 -> 0`**, `odr.layout` **`182 -> 168` (`-14`)**, `errors` **`931 -> 901` (`-30`)**, `warnings` **`1,935 -> 1,903` (`-32`, `-62` total)** (`assert.missing 807 -> 798`, `field.size 189 -> 187`, `field.type 492 -> 485`, `field.name 230 -> 226`, `field.unmapped 633 -> 616`).
- **ABI (`tools/audit_abi_signatures.py`):** `45` confirmed, `0` safe, **`371 -> 370` uncertain (`-1`, `0` added)**, `1,745` stack checks.
- **UB / Quality / Dashboard / Offline Suite:** UB `283` (`0` added, `0` removed), Quality `0` errors / `0` PV digest changes, `regressions == {'status': 'compared', 'unknown': [], 'changes': []}`, `tests/run_all.ps1` passes. Private evidence in `build/spike/integration435`.
