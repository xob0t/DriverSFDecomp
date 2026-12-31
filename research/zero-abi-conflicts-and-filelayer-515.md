# Pass 515: Zero Confirmed ABI Conflicts & FileLayer/Wwise/App Integration

## Summary

Pass 515 combines **Track B Wave 4** (`build/spike/000F183C`, 117 files) with **+13 new native PC 1.04 matches** in `decomp/src/core/file_layer_io.cpp` (FileLayer, Wwise I/O, ForceFeedback, AsyncSpoolJobManager, ApplicationBase/Win32Application), reaching **zero confirmed ABI conflicts repo-wide (`4 -> 0`)** while maintaining **zero failed relocations repo-wide (`0`)**, **zero duplicate COFF symbols**, and **zero regressions** across all live and offline gates.

| Metric | Pass 514 (`f3dd00c`) | Pass 515 | Delta |
| --- | ---: | ---: | ---: |
| Exact matched native functions | 6,559 / 18,242 (35.96%) | **6,572 / 18,242 (36.03%)** | **+13 (+0.07%)** |
| Matched native code bytes | 505,284 / 4,117,174 (12.2726%) | **506,024 / 4,117,174 (12.2906%)** | **+740 B (+0.0180%)** |
| Confirmed ABI conflicts (`audit_abi_signatures.py`) | 4 | **0** | **-4 (-100%)** |
| Relocation verified / unproven / failed (`verify_relocs.py`) | 6,155 / 404 / 0 | **6,194 / 378 / 0** | **+39 / -26 / 0** |
| Relocation binding conflicts | 0 | **0** | **0** |
| Standalone headers (`ci_compile_link_diag.py`) | 554 / 554 | **563 / 563** | **+9 new, 0 failed** |
| Translation units (`ci_compile_link_diag.py`) | 176 / 176 | **177 / 177** | **+1 new, 0 failed** |
| Duplicate COFF symbols / `matched_va_mismatch` | 0 / 0 | **0 / 0** | **0 / 0** |
| `/W3` warnings | 11 | **11** | **0 new** |
| Resolved / unresolved external names (CI) | 1,700 / 1,716 | **1,713 / 1,678** | **+13 / -38 net** |
| `type_registry.py` errors / warnings | 1,224 / 2,739 | **1,199 / 2,722** | **-25 / -17** |
| `type_registry.py` `odr.typedef` / unchecked headers | 5 / 0 | **0 / 0** | **-5 / 0** |
| `audit_ub_false_positives.py` CRIT / HIGH / MED / parse errors | 0 / 0 / 83 / 0 | **0 / 0 / 83 / 0** | **0 / 0 / 0 / 0** |

## Track B Wave 4: Zero Confirmed ABI Conflicts & ODR/Reloc Hardening

1. **Unified `Engine_GetSlot` onto `EngineServiceHandle`** (`decomp/include/common/EngineServiceSlot.h`): replaced three incompatible 4-byte return handle structs (`MarkerManagerHandle`, `RaceManagerHandle`, `GameVehicleManagerHandle`) and `Engine_GetSpoolSlot` across `LuaMarkersProps.h`, `LuaRaceAtlasModules.h`, `GameVehicleExt.h`, and `CutsceneTrackTypes.h`.
2. **Unified `g_Engine`, `g_EngineSingleton`, and `Engine_GetSingleton` onto `class Engine *`**: standardized 40+ header views and 12 `.cpp` consumers onto `class Engine *`, moved TU-local `Engine` out of `VehicleSpecVsct.h`, and disambiguated static vs instance overloads (`Engine::GetCityLockManagerRef`, `Engine::GetSpoolSystemStatic`, `Engine::GetSplitScreenManagerRef`).
3. **Shared canonical headers & `odr.typedef` elimination (`5 -> 0`)**: extracted canonical `ChunkReader.h`, `ShiftRequestManager.h`, `StringManager.h`, `Vec2f.h`, `Quatf.h`, `PropResource.h`, `SceneResourceBase.h`, and `IPlatformUserListener.h`.
4. **Aligned all 26 pre-existing unproven `.text` `function_pointer` symbols and 25 unproven `call` sites** to verified `symbols/functions.jsonl` labels, plus fixed `LuaHost.h`/`lua_host.cpp` `lua_replace` binding (`0x005F2520`) and `extern "C"` declarations for `lua_rawset`.

## Track A: +13 Verified Native PC 1.04 Matches (`TU-25`)

- **FileLayer / Wwise / ForceFeedback / App (`decomp/include/core/FileLayerIO.h`, `decomp/src/core/file_layer_io.cpp`, `+13` functions):** `CAkFilePackage::ScalarDeletingDtor` (`0x0084D820`), `CAkDefaultIOHookBlocking::~CAkDefaultIOHookBlocking` (`0x0084DBC0`), `CAkDefaultIOHookBlocking::ScalarDeletingDtor` (`0x0084DFA0`), `ForceFeedbackMgr::ResetFromIni` (`0x008522A0`), `FileLayer_Open/Read/GetSize/IsBusy/IsHandleInvalid/Close` (`0x008558F0..0x00855BD0`), `AsyncSpoolJobManager_FlushAll` (`0x0085A6C0`), `ApplicationBase::ScalarDeletingDtor` (`0x0085D610`), and `Win32Application::ScalarDeletingDtor` (`0x0085DA60`).

## Verification

- `python -B tools/landing_gate.py --update --jobs 12` — **6,572 / 6,572 EXACT MATCH (`506,024 / 4,117,174 B = 12.2906%`)**
- `python -B tools/audit_decomp_quality.py --check` — **0 errors, 0 unreviewed, 0 hygiene warnings, 1,012/1,012 SIZE boundaries verified**
- `python -B tests/test_shared_layouts.py` — **31 / 31 OK**
- `python -B tools/verify_relocs.py --jobs 3 --json` — **exit 0 (`6,194` verified, `378` unproven, `0` failed, `0` binding conflicts)**
- `python -B tools/ci_compile_link_diag.py --jobs 4 --check` + paired offline CI — **563/563 headers, 177/177 TUs, 0 duplicates, 0 gate findings**
- `python -B tests/test_reloc_bypass_proof.py --live` — **12 / 12 OK**
- `DSF_RELOC_LIVE=1 python -B tests/test_verify_relocs.py` — **93 / 93 OK**
