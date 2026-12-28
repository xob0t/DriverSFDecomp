# Matching Decompilation Guide (`Driver.exe` PC 1.04)

The instructions below describe live matching on a separately configured host. See [environment setup](ENVIRONMENT.md) for prerequisites. For a fresh clone, start with the [offline checks](../README.md#run-the-offline-checks).

This repository performs byte-exact matching decompilation of Reflections' native C++ game engine inside `Driver.exe` (PC v1.04, 18,242 native functions / 4,117,174 code bytes) using the **exact original compiler** (`Microsoft Visual C++ 2008 SP1, 15.00.30729.01`) running natively on `dsf-build` via `wibo` (`/opt/dsf-re/bin/cl9.sh`, ~26 ms/compile).

## 1. Proven Compiler Configuration ([builds/compiler-flags.json](../builds/compiler-flags.json))
```
/nologo /c /O2 /Ob2 /Oi /Ot /Oy /GF /Gy /GR- /GS- /EHs-c- /arch:SSE /fp:fast /MT
```
- **`/arch:SSE` (not SSE2):** Verified across 128 KiB of `TU-21` (`5,337` `*ss/*ps` vs `0` SSE2 `*sd/*pd`/int instructions). Single-precision `float` uses SSE scalar (`movss`/`mulss`/`comiss`); `double` and `sqrt()` drop to x87 (`fld`/`fsqrt`/`fcompi`).
- **`/fp:fast`:** Required for exact `0x0089E9B0` (`VehicleCollisionConfigMgr_ComputePrimaryDamage`, 81/81 bytes) and float constant/comparison folding.
- **`/GS-`, `/GR-`, `/EHs-c-`:** Zero `___security_cookie` (`0x00FDC020`) checks, zero MSVC RTTI, and zero C++ EH unwinds in Reflections native TUs.
- **`#define _HAS_EXCEPTIONS 0`:** Required before including VC9 STL headers (`<vector>`, `<string>`, `<fstream>`, `<algorithm>`) to match `Driver.exe`'s `/EHs-c-` STL COMDATs byte-for-byte.
- **Per-TU `#pragma optimize("", off)`:** Confirmed on select Reflections TUs such as `ReplayGameStateClient.cpp` (`0x0074BF40..0x0074F8F0`, 24/24 byte-exact).

## 2. Source Annotation Convention (`reccmp` Compatible)
Every function in `decomp/src/**/*.cpp` must carry a `// FUNCTION: DRIVER 0xXXXXXXXX` annotation immediately above its definition:
```cpp
// FUNCTION: DRIVER 0x007BAA80
void PlayerZapState::GetCurrentLevel(int32_t *out_level) const {
    *out_level = m_currentLevel;
}
```
Optional size override (only when Ghidra's function boundary differs from the true code extent):
```cpp
// FUNCTION: DRIVER 0x007BAA80 SIZE 0x0C
```

## 3. Code Quality & Verification Rules
1. **Machine-verified `EXACT MATCH` only:** A function is marked `MATCH` only when `python tools/match.py <file.cpp>` reports `EXACT MATCH` (100% relocation-masked byte equality against `/opt/dsf-re/bin/Driver.exe`).
2. **No raw pointer-offset slop:** Never write `*(int*)((char*)this + 0x544)` in landed code. Define real typed structs/classes with verified padding in `decomp/include/`.
3. **Idiomatic C++ first:** Write natural VC9 C++ matching the original Reflections style. Any unnatural construct required strictly to coax MSVC 2008 SP1 codegen must be logged in [docs/REMATCH.md](REMATCH.md).

## 4. Developer Workflow
```powershell
# Compile on dsf-build and verify exact + fuzzy match % for every annotated function in a .cpp file
python tools\match.py decomp\src\zap\zap_state.cpp

# Classify mismatches mapped to C++ source lines via /FAsc .cod + Capstone disassembly
python tools\diagnose.py decomp\src\zap\zap_state.cpp --va 0x007B1090

# Run coordinator landing gate across all decomp/src/**/*.cpp & update progress/matches.json
python tools\landing_gate.py --update
```

For isolated header changes, pass the same `-I` directory to both `match.py` and
`diagnose.py`. Each directory must exist. The compiler searches explicit include
directories in command-line order before the project include directories.
Quoted includes can still resolve next to the including file first. Check the
`/FAsc` listing when a declaration affects only a relocation. The landing gate
always uses the project headers.

The landing gate uploads one archive to `dsf-build` and compiles up to 12 files at a time.
Each file has its own working directory, sibling headers, object and listing. The
gate rechecks every requested function on each run. Use `--jobs 4` to reduce
remote concurrency when the host is busy. For a quick check, pass a list of
source paths without `--update`. Run the full gate before publishing progress.
