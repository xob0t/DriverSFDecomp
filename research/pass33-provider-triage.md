# Pass 33 scratch matches and unresolved providers

The 37 held functions total **5,818 bytes in isolated matches**. This review added **zero** accepted functions and **zero** verified bytes to [the 0ddb63a snapshot](../progress/PROGRESS.md). No shared C++ source, evidence status, function boundary or gate changed.

The saved call graph contains 113 distinct caller–callee pairs for these functions, with 96 different destinations. Of those destinations, 34 have an exact body in [the ledger](../progress/matches.json) and an externally visible definition with that body's decorated name in the 93 compiled objects. The remaining 62 include runtime and third-party helpers. Absence here means no body at that address in this build. A declaration or a verified call target alone cannot satisfy the linker.

* **21 functions** have no direct callee in the ledger.
* **12 functions** mix landed and unlanded callees.
* **4 functions** have every direct callee present. Two still need globals and two need incompatible declarations of the same listener provider.

## Shared dependencies

The engine getter at `0040A690` appears in 12 held functions covering 2,026 scratch bytes. Across the landed build, 999 calls use 25 decorated names. The only spelling with providers is `Engine::GetSingleton()`. It has ten 20-byte inline definitions. Nine use a free getter and `g_Engine`. The [Zap version](../decomp/include/zap/ZapVisualController.h) uses `GetSingletonSlow` and `s_instance`. All 181 sites using this spelling remain unproven. None of the 27 spellings for global `00FE7228` has a provider across 1,991 accesses. Equating the wrappers would leave the global unresolved.

Other shared destinations include the listener at `008D3880` (three callers, 579 bytes), replay sample capture at `00749A70` (two, 311 bytes), quad submission at `006C0F90` (two, 235 bytes) and both Euler helpers at `00822760` and `00C2D300` (the same two callers, 356 bytes). These groups overlap. No held function calls another member of the 37 directly.

## Listener experiments

The [current provider](../decomp/src/vehicle/game_vehicle_ext.cpp#L449) takes a raw pointer and an unused string parameter. None of 24 existing calls to its address uses that decoration. The [earlier study](link-internal.md) documents the different wrappers. Changing existing callers to raw pointers broke three matches. This pass instead tested the supplied provider with each caller's by-value wrapper in an isolated copy.

| Provider declaration tested | Provider TU | Caller TU including candidate | Existing unresolved sites supplied in the object comparison |
|---|---:|---:|---|
| `PointerArgHandle, int32_t` | 42/42 | 44/44 felony | Two listener calls and the `AddVehicle` call to `RemoveVehicle` |
| `DeletionListenerPtr, bool` | 42/42 | 45/45 minimap | One listener call from `0075B240` |

Both provider variants matched all 101 bytes at `008D3880`. Replacing only each trial pair in the saved COFF symbol inventory produced no new or increased unresolved names. The new caller in each pair references the exact decoration emitted by that provider. These are mutually exclusive experiments at one address. They do not establish a common ABI, full relocation verification or a passing integrated link.

The minimap class uses a secondary listener base. Preserving its adjustment while using the felony wrapper gave six differing bytes in `0075B4F0`. Caching the adjusted pointer inside the guard reduced that to **three register differences** in 111 bytes despite a 100% fuzzy score. Moving it outside the guard grew the body to 135 bytes. The original minimap wrapper passed the full caller TU as a control. There is no evidence here for an alias, a duplicate provider or an adjustment-free cast.

## Per-function evidence

Addresses are PC 1.04 VAs in hexadecimal. The last two address columns partition the saved direct callees by body availability. A present body can still have a different C++ declaration. Global references, indirect calls and generated table entries are outside that partition. New sites for names already unresolved in a TU still fail the [link check](../tools/ci_compile_link_diag.py).

| Held VA | Bytes | Present | No landed body | Additional evidence |
|---|---:|---|---|---|
| `00401CE0` | 123 | — | `004030C0`, `00C28820` | No `GearString::AllocBuffer` or default allocator definition. The copy also uses the unresolved CRT `memcpy` binding. |
| `00415240` | 243 | `00415750` | `0040A690`, `00415EE0`, `00416020`, `00422560` | The request lookup in the same file `00415EE0` is still mismatched. Cancellation and submission are absent too. |
| `004156E0` | 111 | — | `008B6640` | Batch 3 verified the call target, but the link check found no `AIVehicleSimState::Reset` definition. |
| `0048BF40` | 215 | — | `008FB3A0`, `0048C0A0`, `0040A690` | No chunk reader or position-map provider. Check the 215-byte override against 208 indexed bytes. |
| `00502150` | 272 | `00501FB0`, `00501D80`, `00502050`, `00501EF0` | — | The four helpers exist. The scratch object needs `g_InputControlSetManagerA` four times. No provider. The 16-bit result conflicts with the ledger’s 32-bit result, and the override covers 272 versus 253 indexed bytes. |
| `00595B70` | 199 | `00BAA250` | — | The hash provider takes `const void *` while the caller requests `const char *`. The list head, empty string and cleanup callback also lack providers. |
| `006C10B0` | 90 | — | `006C0F90` | Missing `ScreenQuadRenderer::SubmitQuad`. |
| `006C1110` | 145 | — | `006C0F90` | Same missing `SubmitQuad` provider. |
| `00731D60` | 197 | `00730D90`, `007311C0` | `00730F50`, `00903B70`, `00C29C33`, `00C29EB0` | `GetEnabledEvent` returns `CommentaryEvent *` rather than the requested `CommentaryEventExtern *`. The reset method also uses the landed class. No provider for `GetName` or the C-linkage `Str_CopySafe` call. The object also needs `__strlwr` and `_strstr`. |
| `00738DA0` | 144 | — | `00737A50`, `0040A690`, `008C96F0` | No director-camera apply or vehicle update provider. Check `ReplaySystemFull` versus `ReplaySystem` at incoming sites. |
| `00739CB0` | 114 | `0074D600` | `0040A690` | The end-marker writer resolves. Batch 1 added a getter site and two global sites even though the TU already referenced these names. |
| `0073C3C0` | 86 | `005AB580`, `005AB540`, `005AB600` | `0040A4F0` | `SetFov` resolves. Two matrix setters use references where the WIP passes pointers. `SetIdentity` has no provider. |
| `0073C790` | 66 | `005AACF0` | `0040A690` | Camera deletion resolves. No definition for `g_ReplayCameraNonBumperFlag`. |
| `0074A430` | 180 | — | `00749A70` | `CaptureSample` has a verified address in batch 1 but no compiled provider. |
| `0074A800` | 131 | `0074B170`, `00749A10` | `0074A600`, `00749A70` | No `CaptureSample` or `InsertMappings`. The scratch `FixedVector::Erase` differs from `ReplayFixedVector::Erase`. Registration also uses a handle instead of the shared pointer parameter. |
| `0075B4F0` | 111 | `008D3880` | — | Only the deletion listener call remains. The minimap trial passed the separate match and symbol checks. |
| `0075C650` | 156 | — | `0040A690` | One getter reference finds competing wrappers and two `Engine::s_instance` accesses have no provider. The override spans 156 versus 136 indexed bytes. |
| `007BE7D0` | 156 | — | `0040A690`, `00815050`, `00814F20`, `00814BB0`, `00816740` | No providers for the four marker setters covering visibility, colour, position and fade. |
| `007C1E70` | 144 | `007C1D70` | `0086A360`, `0086A400`, `007C8870`, `007AD450` | Reset exists. Factory creation, class lookup, task initialization and transition notification are absent. The level global also needs a definition. |
| `007C6550` | 179 | `00415430` | `0040B110` | Fast sine is absent. The W setter has a different member declaration. The supplied expression reads an uninitialized W component. |
| `007CAC00` | 320 | `007CA730`, `005E8910`, `005E4760`, `008D3880` | `005F2EA0`, `005F2DD0`, `005E9640`, `005EDA20`, `0040A690`, `0054C920`, `0054CBF0` | Cleanup and Lua table lookup exist. Lua protected call arity and the listener declaration differ. Four Lua routines and two sound methods have no landed body. |
| `007CD010` | 314 | `007B7CC0`, `007BA440`, `007C18C0`, `007BAA20`, `007C0080`, `007B5FC0`, `007B6620`, `007B6DC0`, `007BBC90`, `007BD900`, `007B6E50` | `007CD420`, `007B8BC0`, `007AD2E0`, `007BE3C0`, `007CD320` | Eleven component constructors exist. Missing attack, visual, dispatcher, spawn validator and settings constructors. |
| `007F1180` | 181 | — | `0040A690`, `008010E0`, `00805DD0`, `008CE810` | No chase, getaway or damage query bodies. Batch 1 verified the damage target only among those three. |
| `007F1ED0` | 132 | — | `00866500`, `00866370` | Both RNG targets verified in batch 1 without linked definitions. The emitted vtable also needs six targets including an unproven deleting thunk at `007F2290`. |
| `007F2640` | 148 | `008D3880` | — | Only the deletion listener call remains. The felony specialization also resolved the existing call from `007F27F0` in the isolated object comparison. |
| `007F39C0` | 139 | — | `0040A690`, `007F3500`, `007F32D0` | No fake-damage or pruning provider. Check the 139-byte override against 136 indexed bytes. |
| `00822A50` | 178 | — | `00822760`, `00C2D300` | Missing angle wrapping and the compiler inverse sine helper `__CIasin`. |
| `00822B10` | 178 | — | `00822760`, `00C2D300` | Same two missing bindings as the other Euler conversion. |
| `008267F0` | 82 | — | `0089B0B0` | No deformation snapshot constructor. The `Construct` reference to the same address is itself unresolved. |
| `008277F0` | 134 | `0072DC00` | `0040A690` | `OneShotSoundManager::Stop` exists. Existing references to engine symbols in this TU do not cover new sites. |
| `0088C820` | 207 | — | `00BD1F30`, `00BD1F70`, `00BD1E60`, `00BD2060`, `00BD1E10`, `00BD5200` | Six Havok helper references have no providers in the object set. |
| `00890E50` | 179 | — | `004085D0` | No C `Vec4_Select` provider. The C++ `AIVec4` spelling is also unresolved. |
| `00891620` | 72 | — | `00C286E0` | The CRT `memset` target is known. Its 35 existing sites remain unproven. |
| `008CF000` | 78 | — | `008E90E0` | No `VehicleTrailComponent::SetTrailColor` provider. |
| `008D1E30` | 158 | `005AC500` | `0040A690`, `007A7650`, `0078B5E0` | Player lookup and stunt notification are absent. The camera flag provider takes `bool8_t` while the scratch call uses `bool`. |
| `00BAE6B0` | 185 | — | `00BB4EE0` | Pool release and rendering globals are unresolved, including the frame counter, release diagnostics and pool owner. |
| `00BAEA10` | 71 | — | `00BAED90` | No resource hash acquisition provider. The scratch body also overwrites volatile slot fields before their final assignments. |

## ABI comparison

Matching uncertain findings by VA, code and symptom, with the qualified name for findings without a VA, retains 2,502 entries. Ten new findings across nine VAs and one removed finding give **2,503 → 2,512**. The confirmed and safe counts remain 80 and 24. The existing iterator-return warning at `0074B5D0` followed its definition from `ReplayVehicleManagerExt` to `ReplayVehicleManager`. The removed warning concerned the parameter of `Vec4fOps::operator-` after the move to [static subtraction](../decomp/include/world/HinfPropSystem.h#L547).

| VA | Finding | Evidence and limit |
|---|---|---|
| `00401A70` | Convention and arity (two) | The static three-argument function forwards event data. The ledger describes two arguments and a custom convention. No landed inbound call establishes the external ABI. |
| `00502420` | Table pointer | Byte cursor versus opaque pointer. No landed inbound call. |
| `00502830` | Signed slot | Both are 16 bits. The unsigned branch matched. Intent outside the ordinary slot range is open. |
| `005876A0` | Output pointer | Four-float vector versus float buffer. One verified inbound target. |
| `0058A3A0` | Result and argument types | The byte result compiled to 194 bytes with zero differences. The unsigned 32-bit trial produced 197 bytes with 24 differences. No landed inbound call proves the return contract. |
| `007B7AB0` | Constructor result | The ledger models an explicit receiver result. One verified inbound target. |
| `007F0620` | Copy argument | Reference versus pointer to a 10-node list. Three network calls verify the target. Vehicle naming remains unresolved. |
| `0088D750` | Recompute flag | Boolean and unsigned byte share a width. No landed inbound call. |
| `008F1880` | Vector return and arity | Implicit result storage is consistent with the explicit output pointer in the ledger. Two verified inbound targets. |

All nine addresses have zero byte differences and verified relocation status. Neither property alone proves source-level type equivalence. The comparison established no new confirmed ABI failure.

## Reproduction inputs

Use the saved local files from the PC 1.04 checkout. The raw files and experiments are ignored by Git.

* Read the 37 rows under “Exact only” in `build/spike/integration33/disposition.md`. For each, select one `pass33` log recording zero differences and equal lengths. Only these 37 addresses contribute to the scratch sum.
* Join `work/exports/callgraph.jsonl` by caller VA and deduplicate destinations per caller. Look up each target in `progress/matches.json`, then look up the ledger spelling among nonstatic definitions in `build/ci_s33batch4b_paired/report.json`. Check the caller's spelling separately. The export sizes come from `work/exports/functions.jsonl`. Four spans differ from the export. None was approved here.
* Use `build/s33batch4b.json` for current target and inbound-site evidence. Its input digest matches the paired report's relocation evidence. The rejected batch 1 and 3 reports supply historical sites only. Compare `build/abi_bounds_cv.json` with `build/abi_s33batch4.json` for finding identities.
* `build/spike/integration34/evidence.json` records input and log hashes, direct targets and the normalized ABI delta. The same directory contains the focused object summaries, listener source copies, match logs, diagnostics and the two separate provider comparisons. All new compilations used the project build tools on dsf-build.
