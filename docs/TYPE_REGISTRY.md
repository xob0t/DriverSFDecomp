# DSF type registry and shared-header migration

## Run the audit

Use Python 3.10+ with the `libclang==18.1.1` wheel. The wheel supplies both the Python API and the parser. Install it once, then all registry commands and unit tests work offline. No local SDK, game files, Ghidra or compiler invocation is needed for the scan.

```powershell
python -m pip install libclang==18.1.1
python tools/type_registry.py
python tools/type_registry.py --json --out build/type-registry.json
python tools/type_registry.py --markdown --out build/type-registry.md
python tools/type_registry.py --check --json --out build/type-audit.json
python tools/triage_registry.py build/type-audit.json --layout-variants --top 2 --markdown
python tools/compare_registry_issues.py build/type-registry.json build/type-audit.json
python tools/reconcile_registry.py build/type-audit.json --before build/type-registry.json --out build/review.json
python tools/reconcile_registry.py build/type-audit.json --before build/type-registry.json --verify build/review.json
```

The default command summarizes the scan. `--json` writes the full [version 1 registry](../types/registry.schema.json), including every source location and both sides of each comparison. `--markdown` writes an index and the complete findings list. `--out` defaults to stdout. Regenerate these artifacts from the checkout under review. `--root PATH` accepts a separate checkout or test fixture with the same input directories.

**The current tree has existing conflicts.** Report generation succeeds with those findings. `--check` returns 1 for errors including parser failures, 0 for a clean or warnings-only report, and 2 for usage or input errors. While the backlog is being resolved, inspect the affected types on both sides of each change. A smaller total can hide a new conflict elsewhere.

Use a case-sensitive JSON reader because the inventory includes both `MmDkMenu` and `MmdkMenu`.

```python
import json
from pathlib import Path

registry = json.loads(Path("build/type-registry.json").read_text(encoding="utf-8"))
for view in registry["types"]["GameVehicle"]["definitions"]:
    print(view["path"], view["line"], view["size"], view["align"])
for issue in registry["issues"]:
    if issue.get("canonical") == "Engine" and issue.get("offset") == 0x744:
        print(issue["location"], issue["message"], issue["reference"])
```

## What a finding means

- Each header is parsed separately with libclang's i686 Microsoft ABI, MS extensions, function bodies skipped and host headers disabled. The [parser prelude](../tools/type_registry_prelude.h) models VC9 library types used by fields. For example, VC9 on dsf-build measured `string` and `wstring` at 28 bytes, `vector` at 24 and `ifstream` at 140. Extend the model if new library types enter layouts. Only VC9 can verify actual code generation.
- Registry keys join portable `dsf_` names with TU spellings. Each record retains its original spelling, path, one-based lines, fields, bases, methods, size and alignment. Offsets and sizes are bytes. Bitfields include bit positions. A null measurement means the type is dependent or incomplete. Forward declarations, assertion typedefs and actual definitions are separate. Anonymous union members use the enclosing record's offsets.
- `odr.*` groups differing definitions by qualified C++ name under `decomp/include`. Layout signatures include field order, type, storage, bases, alignment and size. Method signatures, enum representations and typedef targets are also compared. Identical repeats remain visible in the index. This is a structural audit. It cannot establish full C++ ODR equivalence of inline bodies or of every template instantiation.
- Both [field evidence](../symbols/fields.jsonl) and [portable layouts](../types/include/) are independent references. The audit also compares portable layouts to field evidence. It checks by normalized member name and by offset, so a displaced field and its replacement can both produce findings. A referenced source and line identify each comparison. Shorter partial views produce `layout.prefix` warnings. Padding and generic Engine backing arrays make no named field claims. Each definition's `coverage` shows how many reference fields have a named occupant at their offset.
- Pointer storage in `ptr32_t` is compatible with an x86 pointer. A change of pointee, pointer versus integer, array extent or wrapper type warrants review. Qualifier changes, refinements of `void *`, differing names and historical aliases have distinct warnings. Embedded aggregates can overlap smaller symbol records. Review the field status, evidence and surrounding structure before changing either source.
- `assert.missing` means a named data-bearing definition lacks a recognized header-local check. The audit recognizes static assertion macros, `DSF_CHECK_OFF`, `DSF_ENGINE_SLOT_ASSERT` and typedef-array checks involving `offsetof` or `sizeof`. A check on one member only verifies that member. The detector does not credit assertions in an unrelated header or a source file.

## Reviewed PC 1.04 inventory

The 120-header scan covers 2,983 names, 3,783 definitions and 9,582 field rows. The Engine audit covers 448 slots and 429 claims at 158 distinct offsets in 74 views. The strict check reports **1,712 errors and 4,198 warnings**. The [ranked report](../progress/type-triage.md) groups 5,910 findings into 4,561 candidates. Among fully measured repeated comparisons, 137 of 166 error groups and 266 of 355 warning groups span different owner layouts. Review those definitions separately.

The [reconciliation](../research/registry-reconciliation.md) identifies 5,053 distinct checks. In the JSON review, look up an owner in `by_owner`, follow a row's `cause` to its other occurrences and use `comparison.trace.before` to locate earlier rows. The tool checks the complete saved index with `--verify`. It preserves severity and ambiguous views. The [storage review](../research/registry-storage.md) examines all 16 layout errors with a conflicting measurement for the same named member.

At `3fb451e` the same headers produced 1,713 errors and 4,212 warnings. Recognizing padding with a matching hexadecimal offset removed 15 diagnostics on 13 checks. Callback fields now retain their declared spelling, canonical declarator in `callback_type`, and prototype, result and argument shapes in `callback_shape`. The revised scanner identified no new callback conflicts on this checkout.

The earlier scan reported 1,746 errors and 4,211 warnings on these headers. The comparison removed 32 field diagnostics covering 13 direct `bool8_t` aliases, 10 audio ID aliases and nine equal hexadecimal and decimal array bounds. Missing measurements for `CutsceneScenePtr` now produce an `odr.incomplete` warning. Ten other ODR errors retain known disagreements after excluding missing dimensions. No declaration changed.

Use `compare_registry_issues.py` on saved reports from two scans. The tool pairs unique sites and retains duplicates. The JSON output includes declaration and reference candidates from both reports. Additional type and method evidence alone affected 3,743 comparisons without changing the recorded diagnostics. The optional field property `type_shape` lists array bounds, pointer or reference layers and the canonical Clang kind, outermost first. A definition's optional `integer_typedefs` maps direct aliases by member name. A scalar alias requires matching member identity, offset, size and primitive type. Two distinct domain aliases remain separate.

- Only unqualified portable record names lose their `dsf_` prefix. A dedicated owner or portable typedef takes precedence over the Engine suffix heuristic. Only actual backing arrays qualify for the Engine overlay exemption.
- The method inventory records static membership and pure virtual declarations, including virtual destructors. These distinctions changed evidence for 19 interface and 33 layout errors without changing any reported verdict. For example, the `IResourceWrapper` declarations differ on whether `vslot04` is pure. See the [provider review](../research/verification-v4.md#what-the-provider-declarations-establish).
- The registry compares exact primary names within each PC owner independently of header coverage. A `symbol.conflict` lists all participating lines and the properties that disagree. An alias cannot suppress a displaced primary. Different primary names can share storage.
- Compared with `72dd14c`, 42 former pointer refinement warnings became type errors. These include pointers compared with scalars, aggregates, arrays or pointers of a different depth. Separately, 15 prior type errors involved callback pointers compatible with portable `ptr32_t` storage. This establishes storage compatibility only. The ABI audit checks callback signatures separately.

## Initial audit

The base revision `15f4b8b` has 79 landed translation units and 78 decomp headers, including `dsf_decomp.h`. Adding three opt-in headers gives 81 decomp and 10 portable headers. The scan records 2,536 names, 3,005 definitions, 516 forward declarations and 9,579 field records for 1,103 owners. The 654 assertion typedefs are catalogued separately.

| Finding | Count | Interpretation |
|---|---:|---|
| ODR layout | 231 names | 146 differ in size, 103 in alignment, 57 in bases and 228 in fields. These overlap. |
| Other ODR | 92 interfaces, 2 typedefs | Constructor and method differences often matter for wrappers. |
| Engine | 6 offset, 61 type | Three moved members and 50 type discrepancies by distinct local source line. Both references may report one site. |
| Other fields | 4 offset, 259 size, 764 type | Includes 30 size and 67 type disagreements between portable headers and symbols. |
| Record layout | 21 alignment, 16 larger, 87 shorter | Check the intended scope of each view. |
| Assertions | 1,664 definitions | 1,656 decomp and 8 portable. 57 decomp headers have data definitions without any recognized checks. |

The report contains 1,456 errors and 3,725 warnings. Counts measure review findings, including intentionally partial types and different representations of the same storage. The largest layout groups include `Engine` (30 definitions), `GameVehicle` (23), `IActiveLifeBehaviour` (22), `EngineDirectory` (13), `Camera` and `MenuController` (11 each), and `PlayerZapController` (10). All three `ProfileBlob` views span `0x4CF8` bytes, yet the view in `ProfileManager.h` has alignment 1 and the others have alignment 4.

### High-priority comparisons

[Engine.h](../types/include/Engine.h) agrees with all 448 known slots. The [singleton pointer](../research/engine-manager-table.md) lives at `0x00FE7228` and the backing storage starts at `0x00FE7234`. A slot index is the byte offset divided by four. The portable directory spans `0x800` bytes including padding. The scan compares 343 named claims across 62 local views at 132 distinct offsets. Unused offsets in partial views are normal.

| Site | Evidence to reconcile |
|---|---|
| Engine `+0x3D4` | [LuaMarkersProps](../decomp/include/lua/LuaMarkersProps.h), [LuaModulesFelonyShop](../decomp/include/lua/LuaModulesFelonyShop.h) and [LuaSpoolPropsModules](../decomp/include/lua/LuaSpoolPropsModules.h) place `m_luaReflectionManager` here. Both references put `lua_script_binding_manager` here and `lua_reflection_manager` at `+0x3D8`. Check the service identity before moving an access. |
| Engine `+0x744` | Four views use pointers for `localPlayerCount`. Both references specify a `uint32_t` value. Inspect how callers consume the word. |
| Engine `+0x780` | Three headers use `VehicleProvider` or a wrapper for the `vedit_manager` slot. Verify the provider identity against its callers. |
| Engine `+0x244` | Four `m_propSystem` views agree with the current `PropSystem` pointee. The old alias `prop_system` also names `prop_lua_watch_manager` at `+0x1C8`. This is an alias warning. |
| [LineSegmentQuery](../decomp/include/citylock/CityLockBarriers.h) | The header places `m_closestPoint` at `+0x40` and `m_clampedT` at `+0x60`. Symbol records assign the names in reverse order. |
| [SectorCallbackPalette](../decomp/include/world/WorldStreaming.h) | The header places `m_paletteCount` at `+0x400` and `m_lastCallbackPtr` at `+0x181C`. The database reverses those offsets. |

## Phased consolidation

1. **Record the affected layouts and baseline.** Save the JSON before changing a TU. Check its direct and transitive includes and run the current match verifier. Keep ambiguous fields local until their evidence is reconciled. No landed header currently needs to include the new common headers.
2. **Start with math PODs.** [dsf_math.h](../decomp/include/common/dsf_math.h) aliases `dsf::Vec4f` and `dsf::Mat44f` to the existing PODs and provides `dsf::Vec4fWords` for the word overlay. Check the two minimap word views first. Preserve constructors, unions and return conventions of `Vec4fVal`, `AIVec4` and matrix adapters until their code generation is verified.
3. **Migrate wrappers by calling convention.** Start with the two world chunk-provider headers. [dsf_base.h](../decomp/include/common/dsf_base.h) supplies a plain `dsf::ServiceSlotRef<T>`, a converting `dsf::ServiceProxy<T>` and an explicitly copied `dsf::ObjectHandle<T>`. Compare `PtrHandle` and `PodHandle` separately. Constructor, conversion, volatile access and hidden return-pointer behavior can differ at equal size. Compare pool node, free-list and sentinel layouts before adopting `FixedPoolList` from [dsf_decomp.h](../decomp/include/dsf_decomp.h).
4. **Check Engine views one service at a time.** [dsf_engine_slots.h](../decomp/include/common/dsf_engine_slots.h) supplies 17 shared byte offsets. For a simple view name, `DSF_ENGINE_SLOT_ASSERT(VehicleEngineDirectory, m_networkClock, network_clock)` checks position and width. Add constants using the portable member spelling, then run the remote smoke test. Keep partial views separate through this stage.
5. **Unify larger types incrementally.** Start with verified common fields in `GameVehicle` and `PlayerZapController`. Give incompatible slices distinct names and add size, alignment and offset checks. Repeat for `ProfileBlob`, `ReplayStream`, `Camera` and `AudioManager`. Compare each new report to its baseline. Resolve fresh differences before extending the migration to a second TU.

## Verification

```powershell
python tests/test_type_registry.py
.\tests\run_all.ps1
python tests/verify_common_headers.py
python tools/match.py decomp/src/world/chunk_providers_async.cpp
python tools/landing_gate.py
```

The first two commands are offline. The opt-in smoke test sends the common and canonical headers to an isolated temporary directory on dsf-build. It uses the manifest flags plus `/WX`, provides a VC9-only test adapter for `stdint.h` and `static_assert`, and checks the math ABI, all 448 Engine positions and widths, and every shared offset. The last two commands verify byte matching on dsf-build. For a mismatch use [the matching workflow](MATCHING.md) and `tools/diagnose.py` on the affected VA before coordinator integration. The landing gate runs read-only without `--update`.
