# PC 1.04 registry reconciliation

The [offline review index](../tools/reconcile_registry.py) accounts for every diagnostic in the 120-header registry. A cause represents one check against a measured owner and reference. It can include a name warning and a type error for the same pair. Several causes can still have a common fix. The tool never selects a preferred declaration.

## Reproducing the comparison

Use the [registry environment](../docs/TYPE_REGISTRY.md#run-the-audit). Preserve the original JSON. The older parser at `3fb451e` and the updated parser at `b695e84` read the same declarations and symbols. Run the following from the updated checkout. The two JSON inputs have these raw SHA-256 values.

| Input | SHA-256 |
|---|---|
| `build/type_registry_methods17.json` | `8b631fdf21729f5f924c6c381b7d16f9ad7acb5b6eccdab6e50b7fdebb7b7c61` |
| `build/type_registry_current24.json` | `5c059af7924d3f3e296fcb76d94348bd0152d2104f6e45e3cbe252c7d883e6d2` |

```powershell
$old = 'build/type_registry_methods17.json'
$new = 'build/type_registry_current24.json'
python tools/type_registry.py --check --json --out build/type_registry_reproduced32.json
python tools/compare_registry_issues.py $old $new
python tools/reconcile_registry.py $old --out build/registry_review_base32.json
python tools/reconcile_registry.py $new --before $old --out build/registry_review_identity32.json
python tools/reconcile_registry.py $new --before $old --verify build/registry_review_identity32.json
python tools/triage_registry.py $new --layout-variants --top 2 --markdown --out build/type-triage.md
```

Use fresh paths for new outputs. The first command exits 1 for existing errors. The index hashes sorted compact JSON for readback. Its digest is independent of file formatting. `--verify` rebuilds the full report and checks every index, role, issue, cause, disposition and comparison entry. Generated files stay under `build/`.

## Accounting for the original rows

| Measure | Original | Current |
|---|---:|---:|
| Errors | 1,713 | 1,712 |
| Warnings | 4,212 | 4,198 |
| Total occurrences | 5,925 | 5,910 |
| [Triage groups](../progress/type-triage.md) | 4,575 | 4,561 |
| Causes containing an error | 1,405 | 1,404 |
| Warning-only causes | 3,661 | 3,649 |
| All causes | 5,066 | 5,053 |
| Additional diagnostics on those causes | 689 | 688 |
| Repeats within a cause | 170 | 169 |

The older triage groups can combine distinct layouts and split different diagnostics from a single pair. The review index retains each group identity as well as the more specific cause. It preserves the exact type and member spelling, ordered nested fields, size, alignment, base offsets, methods, reference, aliases and callback evidence. Unmeasured or ambiguous declarations stay local to their sites. Both scans have 215 such rows, all incomplete declarations with missing assertions.

`rows[i]` retains the original issue at zero-based position `i`. `causes[id].rows` points back to every occurrence. The first occurrence has role `first`. Another group on that cause is an `additional-diagnostic`. An already seen group on the same cause is a `repeat`. Roles follow input order. Cause severity is the highest severity of its rows.

`comparison.trace.before` records all 5,925 source positions. The 5,830 retained occurrences cover 4,987 unchanged causes. Another 80 identical diagnostics map one-to-one between 66 old and 66 new cause IDs after callback evidence changed. The 15 retired rows account for 13 causes. No new diagnostic occurred. The raw difference of 79 removed and 66 added IDs includes those 66 replacements. A changed diagnostic or an ambiguous unmatched occurrence stays separate in the trace. `comparison.trace.introduced` lists unpaired new indices.

The [operand comparison](../tools/compare_registry_issues.py) separately counts 5,895 unchanged rows, 15 evidence-only changes and 15 removals. It compares the specific field and its declaration measurements. The cause index also incorporates sibling fields in the owner's layout. A callback elsewhere in the same record can therefore change the cause ID while the immediate operands stay identical.

## What changed

The parser records 36 top-level callback fields in 22 owner buckets with 18 distinct canonical declarators. [Callback fixtures](../tests/test_registry_callbacks.py) cover calling conventions, return types, parameter types and qualifiers, variadic functions, arrays, indirection and member pointers. The real headers gained evidence without any new callback diagnostics. Identical storage does not prove ABI compatibility.

[Padding recognition](../tools/registry_fields.py) now handles uppercase hexadecimal offsets beginning with A through F when the measured position agrees. The 15 retired rows consist of 13 unmapped warnings and two comparisons at [MoviePlayer +0xA8](../decomp/include/audio/CommentaryManagerCore.h#L37). The latter overlay a byte of padding on `is_open`. Its actual meaning remains open. Padding still affects sizes and structural comparisons. [Reference selection](../tests/test_registry_operand_identity.py) distinguishes siblings on a shared line, including bitfields, overlapping fields, displaced primaries and records reached through portable typedefs.

## Row dispositions

| Disposition | Original | Current |
|---|---:|---:|
| Assertion gap | 1,971 | 1,971 |
| No matching field in one source | 1,091 | 1,078 |
| Field type | 945 | 944 |
| Name or alias | 820 | 819 |
| Member storage | 304 | 304 |
| Qualifier or refinement | 224 | 224 |
| Shorter view / alignment / larger extent | 105 / 24 / 16 | 105 / 24 / 16 |
| ODR shared member storage / opaque view present | 16 / 115 | 16 / 115 |
| ODR typedef mixed with record / other layout | 8 / 161 | 8 / 161 |
| ODR interface / typedef / incomplete | 122 / 2 / 1 | 122 / 2 / 1 |

The [16 shared member cases](registry-storage.md) cover 19 names, including three owners with displaced fields. This test takes precedence over an opaque view in the same set. A method-only declaration or a shorter prefix can explain a size difference without settling the complete type. The other ODR rows still require individual review.

## Independent family reviews

Select using `issue.get("canonical", issue["type"])`. The eight family reviews and four additional owners have unchanged row and cause counts across both scans. The remaining and total rows below use the current scan. Each review preserves the reporting spelling even when it belongs to another owner.

| Review | Errors | Warnings | Groups | Causes | With errors |
|---|---:|---:|---:|---:|---:|
| [Engine and EngineDirectory](registry-engine.md) | 64 | 340 | 231 | 373 | 64 |
| [GameVehicle](registry-gamevehicle.md) | 76 | 166 | 159 | 193 | 63 |
| [PlayerZapController and PlayerZapState](registry-player-zap.md) | 114 | 117 | 117 | 164 | 85 |
| [ProfileManager and ProfileBlob](registry-profile.md) | 67 | 133 | 154 | 159 | 47 |
| [ReplayStream, ReplaySystem and InputActionMap](registry-replay.md) | 55 | 89 | 113 | 113 | 38 |
| [MinimapViewport, SingleplayerHUD and MenuController](registry-hud.md) | 30 | 125 | 126 | 139 | 23 |
| [Zap settings, city locks, cameras and cutscene state](registry-zap-settings.md) | 54 | 213 | 157 | 222 | 46 |
| [AudioManager and CommentaryManager](registry-audio.md) | 40 | 49 | 86 | 63 | 27 |
| [Vehicle lists, service templates, props and cutscenes](registry-additional.md) | 64 | 81 | 91 | 137 | 60 |
| **24 reviewed owners** | **564** | **1,313** | **1,234** | **1,563** | **453** |
| Remaining 1,523 owners | 1,148 | 2,885 | 3,327 | 3,490 | 951 |
| **All 1,547 owners** | **1,712** | **4,198** | **4,561** | **5,053** | **1,404** |

Every occurrence has a machine disposition. The family notes provide deeper source review for 1,877 occurrences. Independent evidence is still needed to change a field, resolve an ABI disagreement or select a shared definition.

## Reference identity after the original review

The original `registry_review_current24.json` remains an archived output. The new index uses the same two raw captures. Each of the 1,078 current `field.unmapped` rows now includes a digest of the eligible reference inventory. These 1,078 cause identities changed relative to the previous index. No row changed severity or disposition. Both inputs to a historical comparison must use the same indexer. Rebuilding the pair retains the 5,830 / 80 / 15 occurrence split above.

The [index](../tools/reconcile_registry.py) now checks the eligible portable definition or symbol bucket, complete local ODR participation, primary names and missing Engine offsets. An existing alias or slot contradicts an unmapped claim. A displaced owner or ambiguous source stays local to its site. [Triage](../tools/triage_registry.py) rejects nested fields extending beyond their immediate container, including bitfields with inconsistent byte positions. This checks consistency of recorded declarations. It cannot decide which conflicting view represents a particular live object.
