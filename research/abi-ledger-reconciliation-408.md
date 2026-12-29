# Pass 408: Binary-Verified ABI Signature, Calling-Convention & Field-Width Ledger Updates

## Scope

Pass 408 reconciles **112 unique `symbols/functions.jsonl` rows** and **19 `symbols/fields.jsonl` rows** backed by independent PC 1.04 `Driver.exe` disassembly, caller/vtable checks, and `ret N` stack-cleanup verification across four disjoint worker audits (`000F0749`, `000F0751`, `000F0758`, `000F0761`, and `000F0750`):

### 1. `symbols/functions.jsonl` (112 Unique Verified Rows; 0 `hypothesis` Rows Promoted)
- **12 calling-convention corrections (`000F0749`):** 10 `__cdecl -> __thiscall` (`0x00401000`, `0x00487BD0`, `0x00488A50`, `0x004A5DD0`, `0x004A64F0`, `0x0058E680`, `0x00782800`, `0x00798450`, `0x00BAB930` using Pass 404's `DynamicMeshFillCallbackRef`, `0x00BAC3A0`) and 2 `__thiscall -> __cdecl` (`0x0050CA70`, `0x006CB160`). Reduces `symbol-convention` from **18 to 6** (only the 5 proven Gear custom-register `__usercall` routines and 1 CI-baseline-held unmatched declaration `0x004A27B0` remain).
- **22 `symbol-placeholder` concrete-type updates (`000F0758`):** Typed pointers, scalar-deleting destructors, `CallbackHandle` dialog chain, `lua_pushinteger` (`0x005E9640`), `PropProvider_QueryOwnedWrappers`, `VectorFixedString68_MoveBackwardWrapper`, `ResourceManager_FindTyped`, `BlockedLaneList_Find`, etc.
- **75 additional VA-joined `symbol-incomplete`/`symbol-signature` updates (`000F0751`, deduplicated against `000F0758`):** 3 `symbol-incomplete` (`0x00BAAEA0`, `0x00BABB10`, `0x00BACD70`), 11 additional scalar-deleting destructors, 16 proven AL-only `bool` returns, 8 VC9 `sret` hidden-return-buffer methods, `UiText_FormatLocalized`/`UiText_FormatWide` (`va_list`/`char *` instead of `...`), and arity/arg/return fixes.
- **3 name-joined `symbol-signature` updates (`000F0761`):** `0x00407000` (`Gear_StrLen`), `0x00568FE0` (`WorldLight_ComputeHeightAttenuatedAmbient`), `0x0086A4C0` (`ClassFactory_CreateService`).

### 2. `symbols/fields.jsonl` (19 Verified Width/Offset Rows; Prior Holds Respected)
- Applied 18 proven field-width rows plus the paired `+0x64 -> +0x68` offset fix on `dsf_HighLevelAIRouteManager.active_count` (`L3600`, matching `research/abi-route-count.md`) from `000F0750`.
- Explicitly **preserved prior holds** on `L850` (`AIVehicleController.m_behaviourSubcontroller`, per `research/abi-controller-behaviour.md`) and `L3460` (`GraphicsManager.backbuffer_target`, per `research/evidence-backbuffer.md`).

## Verification

- `python tests/validate_db.py`: **PASSED** (0 schema/provenance/RVA errors).
- `python tools/verify_relocs.py`: **Summary identical** across all 13,961 relocation sites (0 regressions).
- `python tools/ci_compile_link_diag.py --check --baseline build/spike/integration407/paired-ci/report.json`: **261/261 headers, 105/105 TUs, 9 `/W3` warnings, 0 duplicates, 968 resolved, 2,602 unresolved, Gate findings: 0**.
- `python tools/audit_abi_signatures.py`:
  - `uncertain`: **601 -> 470 (`-131`)** (`symbol-convention` 18 -> 6, `symbol-signature` 293 -> 214, `symbol-placeholder` 59 -> 37, `field-layout` 51 -> 36, `symbol-incomplete` 77 -> 74)
  - `confirmed`: **45** (unchanged)
  - `safe`: **0 -> 1** (`UiText_FormatLocalized`, newly unlocked for consolidation after removing wrong `...` in `symbols/functions.jsonl`)
  - Verified `stack_checks`: **1,485 -> 1,578 (`+93`)**
- `python tools/audit_ub_false_positives.py`: **1,155 -> 1,140 (`-15` MEDIUM `field-conflict` findings)**.
- `python tools/check_abi_returns.py --relocations`: **3,295 agree / 210 incomplete / 2 mismatch** (0 regressions).
