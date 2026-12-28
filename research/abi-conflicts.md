# Cross-file ABI evidence for PC 1.04

The [source audit](../docs/ABI_SIGNATURE_AUDIT.md) has **80 confirmed declaration conflicts**. The table assigns every finding to one review. Two declarations can disagree even if both references reach the same address. The VC9 names and listings describe the reconstructed sources. They do not establish original types or runtime behavior.

| Review | Findings | Main question |
|---|---:|---|
| [C and C++ linkage](verification-v4.md#link-and-declaration-evidence) | 31 linkage | Which spellings have defined providers, and why does one C name reach two destinations? |
| [Storage extent](abi-global-sizes.md) | 4 global size | Which sizes describe method-only views? Why do two consumers use different action strides? |
| [Scalar and string globals](abi-scalar-globals.md) | 10 global type | Which qualifiers and wrappers have evidence beyond a shared address? |
| [Engine](abi-engine-views.md) | 2 global type, 2 return | Which cache names and pointer types occur together? How are slot handles returned? |
| [World and rendering](abi-world-views.md) | 4 global type, 1 return | Which fields do the callers access and what remains opaque? |
| [Audio](abi-audio-returns.md) | 4 return | Which callers save IDs or depend on priority values? |
| [Vehicles](abi-vehicle-returns.md) | 6 return | Which getters require caller-provided storage? Which lock results are discarded? |
| [Profile and network](abi-profile-returns.md) | 7 return | Which callers need a success value or depend on its width? |
| [Strings and class factories](abi-helper-returns.md) | 5 return | Which results are consumed, and do paired operations agree on signedness? |
| [Menu pages](abi-menu-pages.md) | 2 return | Does the first word contain a name or a virtual table pointer? |
| [Menu registry](verification-v4.md#menu-controller-return-types) | 2 return | What evidence distinguishes the signed and unsigned overloads and their return types? |

## Independent reference counts

Filter confirmed findings to the two groups below. Count each qualified name once within its group. For the return group this gives 28 names because two parameter groups of `MenuRegistry_GetControllerById` have separate findings. Include all emitted overloads under a selected name. An overload or pointer spelling identified this way is a candidate for review. The individual notes distinguish the declarations actually in conflict.

| Group | Names in source | Distinct undefined COFF names | COFF fields | With recovered target | Without target | v4 observations |
|---|---:|---:|---:|---:|---:|---:|
| Global size and type | 20 | 59 | 2,449 | 1,773 | 676 | 1,773 |
| Return | 28 | 72 | 1,553 | 1,110 | 443 | 1,111 |

All 2,883 recovered fields join to a v4 observation. The extra observation is the same-unit [GetWorldMatrix call](abi-vehicle-returns.md#compiler-identities-and-call-sites). Of the global observations 1,355 are verified and 418 unproven. Of the return observations 1,106 are verified and five unproven. These are relocation verdicts. The linkage review overlaps some of the same functions, so do not add its site counts to this table.

To reproduce the counts with the [reviewed pair](verification-v4.md#checking-the-reviewed-pair), select COFF names equal to `_` plus the source name or beginning with `?` followed by the reversed components of the qualified name separated by `@`, then `@@`. For example, select `?GetWorldMatrix@GameVehicle@@`. Compare the following rows as multisets, retaining duplicate occurrences.

- In `units[].coff.undefined`, take the unit path, exact symbol, section, section offset, relocation type, caller and target. Count references without a target separately.
- In v4 `sites`, take `owner_file`, `symbol`, `owner_section`, `owner_offset + va - owner_va`, `relocation`, `function` and `base`. Parse addresses as hexadecimal. Compare the base after removing any addend.

## Audit identity and classifier tests

The reviewed scan at `2e99a55` and the scan after correcting the classifier both have SHA-256 `299423b561c1c3d1d86593ca174e04917bbad4badecc050ae8d3735269216a33`. The [VC9 capture](verification-v4.md#reproduction) comes from `07eb825`. The read-only baseline check verified that the current source inputs still match that capture. The filenames in these notes refer to private, ignored reports.

```powershell
python tools/audit_abi_signatures.py --check --json build/abi_next.json
if ($LASTEXITCODE -notin 0,1) { throw 'ABI scan failed' }
python tools/compare_abi_audits.py build/abi_2e99a55.json build/abi_next.json --check
```

The strict scan exits 1 for the outstanding conflicts. The comparison exits 0 for the reviewed pair. All 2,607 findings, 60 stack checks and 114 alignment observations agree. The 2,503 uncertain findings and 24 consolidation candidates retain their classifications. No new finding replaced a removed one at equal totals.

The [comparison tool](../tools/compare_abi_audits.py) compares complete rows with multiplicity and reports changes as removals and additions. It ignores row order and citation order. Use `--json` for full details. Without `--check`, differences are informational. With it, changed or unknown input identity, coverage changes or different observations return 1. Invalid input returns 2.

- [Array fixtures](../tests/test_abi_array_compatibility.py) distinguish completion of an array object's outer bound from a change inside a pointer, reference or template argument. Conflicting known bounds remain visible even when the element size is unknown.
- [Qualifier fixtures](../tests/test_abi_parameter_cv.py) preserve pointee qualifiers when comparing parameters, results and globals. A difference solely in the qualifiers of `void` is distinct from a placeholder for a concrete pointee. Separate C++ overloads still require identity evidence.
- [Uncertain field widths](abi-controller-behaviour.md) include the distinction between a leading dispatch word and the enclosing object at controller offset `+0xC8C`. The source ledger remains unchanged.
- [Route manager queue operations](abi-route-count.md#direct-queue-evidence) consistently put the count at manager `+0x68`. Array-relative and manager-relative offsets differ by four bytes. A storage span alone cannot establish an admission limit.
