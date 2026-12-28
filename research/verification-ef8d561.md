# PC 1.04 verification at `ef8d561`

This review uses the 93 translation units behind the compact baselines committed at `ef8d561`, captured from `71915bc`. The [progress report](../progress/PROGRESS.md) tracks the current build. The counts here describe the fixed snapshot.

## Relocation results

| Scope | Verified | Unproven | Failed |
|---|---:|---:|---:|
| Code fields only, by function | 1,915 | 1,334 | 236 |
| Code and slots for the referenced COFF symbol at its address | 1,849 | 1,249 | 387 |
| Dashboard including all slot checks at each shared address | 1,849 | 1,232 | 404 |

The verifier follows every definition of a named vtable at a given address. The dashboard conservatively includes other table names at that address. This moves 17 functions from unproven to failed, with 12 at `0x00EA5C30`, three at `0x00DD64C0` and two at `0x00DE45EC`. No verified function changes category. The separate strict gate also rejects unproven targets and review flags. It rejects 2,078 functions, including 442 with verified targets and outstanding review flags.

### What failed

Of 13,956 checks, 8,335 passed, 4,713 remain unproven and 908 failed. Contradictory bindings affect 871 failed checks and incorrect targets affect 141, with 104 in both groups. The verifier rejects every use of a conflicting name. For example, 62 of the 105 `__purecall` checks point to the correct CRT handler and 43 point elsewhere. All 105 fail.

| Local target | Contradictory binding | Code | Slots | Total |
|---|---|---:|---:|---:|
| Verified | Yes | 4 | 63 | 67 |
| Unproven | Yes | 267 | 433 | 700 |
| Wrong | Yes | 3 | 101 | 104 |
| Wrong | No | 15 | 22 | 37 |

Of 387 failed functions in the verifier, 143 have a direct target error, 239 have at least one unproven target and no direct error, and five have all local targets verified. Those five are `0x004126A0`, `0x007D7430` and the [three spawner and Zap destructors](reloc-verification-audit.md#spawner-and-zap-slot-checks). Binding conflicts affect 372 functions, including 128 with direct errors. The 619 failed slot checks cover 500 distinct PE slot addresses.

### Priorities by affected function

Each failed check belongs to one group. Assign `__purecall` first, then classify the referenced symbol. A function can appear in multiple rows. The last column counts functions whose failures all fall in that group. Resolving those failures can still leave unproven targets or flags.

| Group | Code | Slots | Affected functions | Only this group |
|---|---:|---:|---:|---:|
| Operators new and delete | 185 | 0 | 179 | 148 |
| IActiveLifeBehaviour | 0 | 175 | 61 | 4 |
| Cutscene | 0 | 119 | 20 | 16 |
| `__purecall` | 0 | 105 | 141 | 51 |
| Listener and interface classes | 32 | 46 | 29 | 2 |
| Lua module statics and methods | 48 | 25 | 38 | 24 |
| GearSocket, CameraBase, ReplayStream and TrafficEvent | 0 | 77 | 10 | 3 |
| Menu, Orphanage and Zap transition tasks | 1 | 72 | 24 | 16 |
| Other calls and globals | 23 | 0 | 18 | 17 |

1. Check the allocator pair in [the localized key array](../decomp/src/profile/input_control_sets.cpp#L460). Of 43 scalar new references, 42 reach `0x00C28780` and the one in `0x00502A60` reaches `0x00C27A03`. Of 142 deletes, 141 reach `0x00C2875A` and the one in `0x00500D90` reaches `0x00C296F2`. All 185 lack independent target evidence. Frequency alone cannot identify the allocator.
2. Check the Lua lifetime base and reflection interface separately. Of 43 incorrect `__purecall` targets, 37 involve `0x00EA5C30`. Five providers of `ILuaReflectionModule` account for 30 of them. These 30 and the 73 Lua static and method failures form a focused 103-check investigation.
3. Confirm table extents before assigning overrides. Of 58 destinations outside code, 47 belong to ActiveLife, eight to Cutscene and three to Zap transitions.

### Reproducing the counts

Use the v3 JSON from [verify_relocs.py](../tools/verify_relocs.py) with the fixed source snapshot. The captured file has SHA-256 `70c480deaa90648545c814c002676b6810a2a4e16badf9646a87b1450a92eaf9`. The verifier exits 1 when it completes with findings.

Count `functions[*].status` for the verifier rows. For the failure matrix, filter `sites` to `status == "failed"` and group by `source`, `target_status` and whether `binding_error` is nonempty. For caller impact, join code vtable references on `(symbol, base)` to slots on `(owner, owner_va)`. Union the resulting caller sets across providers. Counting the first recorded caller alone misses shared dependencies. For the dashboard, use `vtable_deps` and group slots by `owner_va` alone.

## Link ownership

All 93 source files and 110 standalone headers compiled. The compiler emitted 45 warnings at `/W3`. The link probe omits libraries and an entry point. It failed with 2,863 unresolved decorated names and zero duplicate definitions. The probe's categories describe how it found a candidate. The ownership estimate below asks which project or library likely supplies it.

| Estimated owner | Distinct names | File/name pairs | Recorded sites |
|---|---:|---:|---:|
| Internal | 2,071 | 2,502 | 8,840 |
| External | 217 | 523 | 1,326 |
| Unknown | 575 | 699 | 1,248 |
| **Total** | **2,863** | **3,724** | **11,414** |

COFF and LINK agree on the names and pairs. LINK emitted 2,588 LNK2019 and 1,137 LNK2001 messages. One `g_ResourceManager` reference in `graphics_manager_core.cpp` appears under both codes, accounting for the extra message. The 87 pairs for `__fltused` have no recorded sites.

The original CI groups contain 2,165 unmatched native names, 279 landed-address mismatches, 284 imports and 135 synthetic names. Of the 279 mismatches, relocation evidence connects 272 names to 222 landed providers. These include 152 decoration differences and 120 naming differences. Seven candidates rely on name similarity alone. The internal estimate also includes 1,431 engine dependencies and 368 registered data or vtable names.

The strongest evidence comes from landed providers and explicit Windows or runtime symbols. A TU band by itself can mislead. `ZapComponentBase::Init` and `Update` fall in TU-29 despite the Zap records and declarations. `GameAllocator_Free` lies in TU-37. Some middleware may be linked statically. Keep unresolved cases open until a provider and ABI are established.

Relative to the prior 93-object report (`build/ci_4r/report.json`), seven names entered and six older Zap decorations disappeared. The additions are four `TrafficEventSpawnerBase` methods, `TrafficEventLocationSpawner::TriggerSpawn` and two `ZapVehicleListMgr` methods. The net change is one more unknown name, nine more pairs and seven more sites.

Start provider reconciliation with `g_Engine` at `0x00FE7228` (27 names across 73 pairs) and `Engine_GetSingleton` at `0x0040A690` (24 names across 59 pairs). Check type, calling convention and linkage before unifying declarations. A shared address alone cannot prove ABI compatibility.

### Reproducing ownership estimates

The input is the full [CI diagnostic](../tools/ci_compile_link_diag.py) JSON with SHA-256 `921a4e39aae7b8d4723a9535be7b511616210b2a8fe37f53d49df270293bee06`. The compact baseline omits reference-site details. Run this from the project root with the raw report saved at the path below. The two special addresses correspond to the MSVC raise handler and a shared empty return.

```python
import json, re
from collections import Counter
from pathlib import Path

def ownership(name, item):
    targets = item["targets"]
    addresses = {t["va"] for t in targets}
    if addresses == {"0x01224910"}:
        return "external"
    if addresses == {"0x00598590"}:
        return "unknown"
    if item["category"] == "import":
        runtime = {"__fltused", "__purecall", "__tls_array", "__tls_index",
                   "?_Xran@_String_base@std@@SAXXZ"}
        middleware = r"^[?_]luaL?_|MmDk|Quazal|Hermes|Havok|@AK@@|\?AK_"
        crt = any(t.get("band") == "TU-37" for t in targets)
        if (name in runtime or name.startswith("__imp_") or re.search(middleware, name, re.I)
                or crt and ("@std@@" in name or name.startswith("_")
                            and not name.startswith("_GameAllocator"))):
            return "external"
        return "unknown"
    if targets and item["evidence"] == "relocation" and all(
        t.get("kind") in ("global", "vtable") or
        t.get("kind") == "function" and t.get("category") == "reflections-engine"
        for t in targets
    ):
        return "internal"
    return "unknown"

ci = json.loads(Path("build/ci_anchored/report.json").read_bytes())
refs = {u["path"]: u["coff"]["undefined"] for u in ci["units"] if "coff" in u}
names, pairs, sites = Counter(), Counter(), Counter()
for name, item in ci["unresolved"].items():
    group = ownership(name, item)
    names[group] += 1
    for path in item["referrers"]:
        pairs[group] += 1
        sites[group] += len(refs[path][name])
print(names, pairs, sites)
```

## Dashboard checks after the review

The [generator](../tools/generate_dashboard.py) now reports both function verdicts and records the affected VAs in `relocations.verifier_differences`. The 17 disagreements cover 1,821 bytes. For example, `0x00417220` inherits a failure from another name at `0x00EA5C30` in the dashboard. The original verifier and strict global binding checks remain unchanged.

- Capture reconstructs dependencies by name and address and checks each raw verdict. It rejects duplicate site identities while retaining distinct providers. Of 13,956 fields, 1,546 are vtable slot checks and 202 of those come from a different source file than the caller.
- CI capture rejects missing or duplicate units before writing baselines. Readback checks both build and analysis fingerprints. Changing compiler worker flags makes CI results unknown.
- Size accounting checks the probe and AOT index fingerprints. Without an independent index, it requires the revalidated probe and boundary ledger. Both paths yield 296,298 indexed bytes (7.1966%) and 3,653 net additional bytes for 299,951 matched-span bytes (7.2854%). These percentages use 4,117,174 native bytes.

The [regression tests](../tests/test_dashboard.py) exercise shared vtable providers, different symbols at a single address, omitted results, stale fingerprints and changed boundary evidence. To refresh from the same raw reports with the reviewed tooling and unchanged source inputs, run the following from the repository root.

```powershell
python tools/generate_dashboard.py --capture-baselines build/relocs/audit_anchored.json build/ci_anchored/report.json
python tools/generate_dashboard.py
python tools/generate_dashboard.py --validate --out-dir build/dashboard_reviewed
```

Capture records the checkout commit. Reuse the captured baselines to reproduce the generated reports under a later commit with the same inputs.
