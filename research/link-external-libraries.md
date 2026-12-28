# External ownership in the VC9 link probe

Of 2,863 unresolved decorated names, **217** have `estimated_owner == "external"`. They account for **523 file/name pairs and 1,326 COFF relocation sites**. Only 13 have explicit import-pointer evidence. All 217 remain unresolved. The family estimates and destination checks establish neither a provider nor ABI compatibility.

The [x86 compiler configuration](../builds/compiler-flags.json#L18) uses `/MT` (static runtime model). The [probe flags](../tools/_ci_msvc.py#L21) specify `/dll /noentry /nodefaultlib /opt:noref`. LINK receives [93 objects](../tools/_ci_msvc.py#L197), with no explicit libraries, default libraries suppressed, no entry point required and unreferenced code retained. The snapshot ends in LNK1120. This probe cannot measure which references a final executable needs or which a particular library would satisfy.

## Family breakdown

The [ownership rules](../tools/ci_compile_link_diag.py#L486) run separately from [category selection](../tools/ci_compile_link_diag.py#L574). Of 284 `import` names, 216 are estimated external and 68 remain unknown. The remaining external is `g_StdRaiseHandler` under `unmatched_native`. The table counts exact decorations, including distinct C and C++ spellings. CI and v4 columns count sites. The last column counts names with `target_support.state == "corroborated"`.

| Family or rule | Names | Pairs | Sites | CI target | v4 joined | Corroborated names |
|---|---:|---:|---:|---:|---:|---:|
| Win32 and Winsock, `import_pointer` | 13 | 29 | 67 | 44 | 44 | 8 |
| VC9 CRT and C++ helpers, `crt_symbol` | 33 | 98 | 316 | 188 | 188 | 0 |
| VC9 allowlist, `runtime_symbol` | 5 | 120 | 124 | 0 | 101 | 2 |
| Callback data, `msvc_raise_handler` | 2 | 3 | 12 | 3 | 3 | 1 |
| Lua, C linkage | 52 | 123 | 525 | 525 | 525 | 23 |
| Lua, C++ linkage | 17 | 37 | 77 | 77 | 77 | 12 |
| MenuMaker (MmDk) | 56 | 66 | 131 | 123 | 123 | 0 |
| Wwise (AK) | 27 | 35 | 61 | 60 | 60 | 0 |
| Quazal | 7 | 7 | 7 | 7 | 7 | 0 |
| Hermes | 4 | 4 | 5 | 4 | 4 | 0 |
| Havok | 1 | 1 | 1 | 1 | 1 | 0 |
| **Total** | **217** | **523** | **1,326** | **1,032** | **1,133** | **46** |

### Explicit imports

All 13 `__imp__…@N` names have at least one zero-addend [PE import check](../tools/verify_relocs.py#L834). All 44 observed sites agree. The verifier [retains the IAT address and import name](../tools/verify_relocs.py#L386) and [strips decoration](../tools/verify_relocs.py#L409). DLL ownership, stack signatures and import-library availability remain open. The API families below are inferred from spelling.

- Kernel32-style APIs account for 11 names, 27 pairs and 58 sites. Full coverage for `CreateDirectoryA`, `GetCurrentDirectoryA`, `SetCurrentDirectoryA`, `InterlockedDecrement`, `InterlockedIncrement`, `MultiByteToWideChar` and `ReleaseSemaphore`. Partial coverage for `CloseHandle` (2/8), `QueryPerformanceCounter` (13/14), `QueryPerformanceFrequency` (6/14) and `WaitForSingleObject` (9/11).
- [MessageBoxA](../decomp/src/profile/profile_ext.cpp#L125) (User32) has one pair and 1/1 site. [closesocket](../decomp/include/core/GearCore.h#L22) (Winsock) has one pair and 2/8 sites. The five partial names account for all 23 uncovered import sites.

### Runtime and callback data

These three rules account for **40 names, 221 pairs and 452 sites**.

- `crt_symbol` requires an import-category relocation into [TU-37](../builds/tu-atlas.jsonl#L37) plus `@std@@` or a leading underscore excluding `_GameAllocator*`. It captures `std::_String_base::_Xlen`, compiler helpers such as `__chkstk`, and C routines. All 188 observations are locally unproven. For example, `_memcpy` reaches [Game_Memcpy](../symbols/functions.jsonl#L18893).
- The five `runtime_symbol` names have CI evidence `name_only`. `__fltused` contributes 87 pairs and zero sites. `std::_String_base::_Xran` contributes two pairs and four unobserved sites. [TLS checks](../tools/verify_relocs.py#L826) support one site each for `__tls_array` (TEB offset `0x2C`) and `__tls_index` (PE TLS index address `0x01D70D24`). `__purecall` accounts for the remaining 29 pairs and 118 sites, with conflicting bindings below.
- The singleton CI target [0x01224910](../symbols/globals.jsonl#L1312) triggers `msvc_raise_handler` before category checks. [g_StdRaiseHandler](../decomp/include/network/OnlineSessionBase.h#L28) has one corroborated site. `std::_Raise_handler` has two observed sites out of 11 across two files. Their callback parameter types differ in the LINK log.

### Middleware

The case-insensitive `middleware_symbol` rule accounts for **164 names, 273 pairs and 807 sites**. All 303 locally verified calls in this group are Lua calls supported by the function registry. The other 494 observations lack local proof.

- [Lua](../builds/tu-atlas.jsonl#L12) accounts for 69 names, 160 pairs and 602 sites. Ten names involve [vector or matrix extensions](../decomp/include/lua/LuaHost.h#L206). `lua_getfield` alone has [C](../decomp/include/lua/LuaHost.h#L201) and two C++ declarations taking [lua_State *](../decomp/include/zap/ZapSelectorSpawn.h#L221) or [void *](../decomp/include/ui/GarageFrontend.h#L93). Only the C spelling requests `_lua_getfield`.
- [MmDk](../builds/tu-atlas.jsonl#L32) includes one `Mmdk` spelling. Two `MmDkPage::FindObject` names reach `0x00ABED70` with different declared returns, [MmDkObject *](../decomp/include/ui/MenuControllerOps.h#L265) and [void *](../decomp/include/ui/MmDkMenuController.h#L296).
- Wwise includes 24 scoped `@AK@@` and three flat `?AK_` names. **26 of 27** point into the CRT-labelled TU-37. Only `PostEvent` falls in [TU-38](../builds/tu-atlas.jsonl#L38). The [flat LoadBank](../decomp/include/world/ChunkProvidersAudio.h#L41) and [scoped LoadBank](../decomp/include/audio/AudioSubsystems.h#L90) reach different bases, `0x00C51E70` and `0x00C51ED0`.
- [Quazal and Hermes](../builds/tu-atlas.jsonl#L29) share TU-29. [GetInstance](../decomp/include/network/OnlineSessionBase.h#L421) and [Hermes_GetLANService](../decomp/include/network/MoodLoadingOnlineError.h#L684) both reach `0x00959720`. The single [Havok name](../decomp/src/vehicle/vehicle_spec_vsct.cpp#L17) refers to a C helper at `0x00BD2230` in [TU-36](../builds/tu-atlas.jsonl#L36). These names can include project wrappers.

## Evidence and reconciliation

[Target support](../tools/ci_reloc_evidence.py#L152) describes the destination of a relocation. The 46 corroborated names have full coverage, one base and locally verified evidence throughout. Address-only names lack that local proof. Conflicts take precedence over incomplete coverage.

| v4 state | Names | Pairs | Sites | Joined sites | Observations |
|---|---:|---:|---:|---:|---:|
| `corroborated` | 46 | 107 | 318 | 318 | 318 |
| `address_only` | 141 | 211 | 546 | 546 | 546 |
| `partial` | 26 | 85 | 338 | 168 | 168 |
| `conflicting` | 2 | 31 | 120 | 101 | 107 |
| `unobserved` | 2 | 89 | 4 | 0 | 0 |
| **Total** | **217** | **523** | **1,326** | **1,133** | **1,139** |

The snapshot and report agree on COFF records, input hashes, flags and LINK log. [Mapping object names to paths](../tools/ci_compile_link_diag.py#L669) for 217 LNK2019 and 306 LNK2001 messages gives exactly the 523 selected pairs across 93 files. Of these, 377 have all sites observed, 49 have some, 10 have none and 87 have no sites.

[CI recovered targets](../tools/_ci_msvc.py#L118) for 1,032 sites across 212 names. All agree with v4 on their individual sites. The [v4 join](../tools/ci_reloc_evidence.py#L56) uses owner file, owner section, `owner_offset + va - owner_va`, relocation type and exact symbol. It adds 99 distinct vtable slots and two TLS sites, leaving **193 sites unobserved**. Two names have conflicting bindings.

- `__purecall` has 105 observations of 99 slots across 11 bases. Six slots were observed twice. Of the 105 observations, 62 reach [the recorded handler](../symbols/functions.jsonl#L18894) at `0x00C28B85` and 43 fail locally. All 105 fail the shared binding.
- `_lua_rawequal` reaches `0x005ED7A0` in [markers](../decomp/src/lua/lua_markers_props.cpp#L252) and `0x005ED7E0` in [vehicle code](../decomp/src/vehicle/vehicle_sim_arbiter.cpp#L12). The [three world calls](../decomp/src/world/chunk_providers_prop_bill.cpp#L264) use a different C++ decoration and reach the latter base. Neither C site establishes the callee.

## Reproduce the selection

Run with Python on the archived JSON. Keep the decorated key throughout. The [lookup key](../tools/ci_compile_link_diag.py#L449) would collapse the 217 names to 194.

```python
import hashlib, json, re
from collections import defaultdict
from pathlib import Path

build = Path("build")
r = json.loads((build / "ci_v4_integrity23/report.json").read_text(encoding="utf-8"))
s = json.loads((build / "ci_07eb825_v4_e427f6e2110b/snapshot.json").read_text(encoding="utf-8"))
v = build / "relocs/v4_local_slots_5.json"
e = r["relocation_evidence"]
assert hashlib.sha256(v.read_bytes()).hexdigest() == e["report_sha256"]
assert s["input_sha256"] == r["input_sha256"] and s["link"]["log"] == r["link"]["log"]
u = {n: x for n, x in r["unresolved"].items() if x["estimated_owner"] == "external"}
pairs = {(a["path"], n) for a in s["units"] if "coff" in a
         for n, rows in a["coff"]["undefined"].items()
         if n in u and (rows or n not in a["coff"]["weak"].values())}
assert pairs == {(p, n) for n, x in u.items() for p in x["referrers"]}
groups = defaultdict(list)
for n, x in u.items():
    family = x["ownership_reason"]
    if family == "middleware_symbol":
        tag = re.search(r"^[?_]luaL?_|MmDk|Quazal|Hermes|Havok|@AK@@|\?AK_", n, re.I)[0].lower()
        family = tag[:4] if "lua" in tag else tag
        if tag in ("@ak@@", "?ak_"):
            family = "AK"
    j = e["unresolved"][n]
    for key in ("total", family, j["target_support"]["state"]):
        groups[key].append((1, len(x["referrers"]), x["coverage"]["sites"],
                            x["coverage"]["sites_with_target"], j["joined_sites"],
                            sum(len(t["observations"]) for t in j["sites"])))
for key, rows in groups.items():
    print(key, *map(sum, zip(*rows)))  # names, pairs, sites, CI, joined, observations
```
