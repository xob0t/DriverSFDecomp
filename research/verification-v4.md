# PC 1.04 verification checkpoint

The dsf-build build of `07eb825699ab0246226a30808ffb8256e8e56342` compiled 93 source units and 110 standalone headers. The [dashboard](../progress/PROGRESS.md) covers 3,485 annotated functions and 299,951 bytes. A matching byte span can still contain an incorrect relocation. No runtime behavior was tested.

## Results

| Evidence | Verified | Unproven | Failed |
|---|---:|---:|---:|
| Functions by named provider | 1,849 | 1,249 | 387 |
| Functions grouped by destination address | 1,849 | 1,232 | 404 |
| Code observations | 8,009 | 4,112 | 289 |
| Additional slots | 137 | 790 | 619 |

The 13,956 observations cover 13,926 distinct COFF fields and 13,714 distinct PE addresses. Twenty COFF fields occur twice and five occur three times. Multiple providers can also share a PE address. Grouping by address adds 17 failing callers spanning 1,821 bytes in 14 source units. Local checks failed on 141 observations and binding checks failed on 871. The 104 shared failures count once in the total of 908.

The pinned v3 and original v4 reports joined on all observations with no changed targets, adjusted bases, alias groups or function verdicts. Replaying the original v4 objects with the stricter verifier retained those invariants. Of 185 changed site results, 183 moved from verified to unproven and two gained review reasons only.

- **Engine**. The 181 relative transfers across 127 callers reach `0x0040A690`. Nine 20-byte providers use `g_Engine` and `Engine_GetSingleton`. The Zap provider uses `Engine::s_instance` and `Engine::GetSingletonSlow`. Matching instruction templates do not establish equivalent external bindings. The mapped target is a 130-byte initializer. Keep the cached wrapper and initializer separate.
- **ResourceWrapperBase**. References at `0x00729B26` and `0x0058616C` reach `0x00DD64C0`. Their one-slot providers use different symbols, `??_EResourceWrapperBase@@UAEPAXI@Z` and `?VSlot00@ResourceWrapperBase@@UAEXXZ`. Both slots resolve to `0x00C28B85`. The declaration disagreement remains open.
- **IResourceWrapper**. References at `0x0048E7AC` and `0x0048EB8E` gained review reasons because the providers disagree on slot `+4`. Their verdicts did not change.

### What the provider declarations establish

The exact decoration `?GetSingleton@Engine@@SAPAV1@XZ` has 236 COFF references. Of these, 181 join to the 127 mapped callers in 14 translation units. The other 55 lack recorded targets. All 181 mapped references have a zero addend and a cache relocation five bytes later in the same owner section. The cache address is `0x00FE7228`. Nine units use `Engine::s_instance` at 153 sites and five use `g_EngineSingleton` at 28. The [input-control caller](../decomp/src/profile/input_control_sets.cpp#L405) shows the cache check outside the member. The ten wrapper definitions come from other translation units. Their 30 internal relocations lack recorded PE targets. Neither an identical wrapper checksum nor address agreement selects a provider.

For `ResourceWrapperBase`, the [UI declaration](../decomp/include/ui/UiFontDialog.h#L347) occupies four bytes and has a virtual destructor. The [Hinf declaration](../decomp/include/world/HinfPropSystem.h#L202) occupies sixteen bytes and declares a virtual `VSlot00`. Both four-byte vtables point to the same address. That coincidence leaves the interface conflict open.

The six-slot `IResourceWrapper` providers agree on five relocation identities. At `+4`, both read `0x008EC3A0`. [Audio](../decomp/include/world/ChunkProvidersAudio.h#L201) supplies an empty method. [PropBill](../decomp/include/world/ChunkProvidersPropBill.h#L172) declares it pure, which emits a reference to `__purecall` whose documented address is `0x00C28B85`. This contradicts the PropBill slot and leaves the Audio identity unproven. Across both wrapper names the four provider sections contain 14 slot observations. Eight have verified local destinations and failing bindings, five are unproven, and one fails both checks.

## Link and declaration evidence

The link probe failed with 2,863 unresolved names across 3,724 file/name pairs. The [CI comparison](../progress/link-evidence.md) found no new regressions against the anchor. All 8,637 recovered addresses agreed and no verifier observation in the join was left unmatched. Of the 11,414 unresolved COFF sites, 2,142 have no verifier observation. All 575 unknown owners remain unknown.

An independent comparison of the anchored and replayed CI reports found **zero additions and zero removals** among the 11,414 sites. For each unresolved name, count each occurrence in `units[].coff.undefined` by file, decoration, section index, section name and COMDAT key, section offset, relocation type, recovered caller and target. Include the sorted section definitions with each definition's name, value, binding and function flag. Compare those counts in both directions to preserve repeated occurrences. Both reports contain 802 resolved names, 421 coalescible names and 266 alias chains.

The CI worker recovered no target address for 2,777 sites. Of these, 635 still have a matching verifier observation and 2,142 have none. For a site without a recovered caller, the regression check uses section identity and the nearest preceding definition, preferring function starts and retaining aliases. This can distinguish changed callers at equal offsets. It cannot prove a function extent or supply a virtual address.

The [unobserved-site report](../tools/triage_unobserved_sites.py) locates 2,066 of those sites in 793 code sections with one function start at zero. Another 76 are in 13 read-only sections whose COMDAT keys begin with `??_7`. None of these 806 sections occurs as a verifier owner or provider. No missing site has a recovered CI target. The exact decoration occurs at a joined site in the same file for 2,058 gaps and only in another file for 34. The remaining 50 span ten decorations with no joined observation. These counts cannot establish the missing targets or the reason for the gap.

To check the 806 sections, join the uncovered rows to `units[].coff.definitions` by file and section. Each contains a single recorded definition at offset zero. None of its exact file and symbol pairs occurs in `progress/matches.json`. A function start alone cannot establish its extent. Of the 2,142 gaps, 2,092 involve a partially observed decoration. For the 50 with no joined use, 20 code sections and one vtable section account for all ten names.

| References | Source of the uncovered fields |
|---:|---|
| 33 | Seven [Gear register-convention helpers](../decomp/src/core/gear_core.cpp#L6) reference `_Gear_OpaqueExternal`. Fourteen incoming references to those helpers are independently unproven. |
| 4 | Two [formatter helpers](../decomp/src/ui/ui_font_dialog.cpp#L440) each reference both argument consumers. |
| 7 | Two [local static exit destructors](../decomp/src/cutscene/cutscene_track_types.cpp#L205), three [menu factory destructors](../decomp/include/ui/MmDkMenuController.h#L206) and two [traffic destructors](../decomp/include/vehicle/FelonyEventsLists.h#L242). |
| 4 | Emitted string operations in the profile and lane units reference `std::_String_base::_Xran`. |
| 2 | The [ZapInputComponentBase](../decomp/include/zap/ZapInputController.h#L104) vtable references `SetEnabled` and `Update`. |

Of 26 name-derived candidates, 21 have corroborating local evidence, one has address support only and four are contradicted. Three contradictions affect landed candidates. Neither an address agreement nor a matching C spelling proves a declaration's ABI.

| Candidate | Expected | Observed |
|---|---|---|
| GetController | `0x006D2520` | `0x00C28B85` |
| OnComplete | `0x007CAC00` | `0x0097D7B0` |
| RegisterCallbacks | `0x006CA230` | `0x006CC230` |
| UnregisterCallbacks | `0x006CA280` | `0x006CB460` |

The ABI scan retained 80 confirmed conflicts, 2,503 uncertain findings and 24 consolidation candidates. All 61 field disagreements concern widths. Exact nested members explain the storage span of 22 findings. Two further comparisons identify different array capacities. The route manager count moves from ledger offset `+0x64` to header offset `+0x68`. The camera count stays at `+0x2194` despite a 99 versus 100 slot difference. Physical storage does not establish a usable limit.

For 31 linkage disagreements, 30 have both exact spellings, 25 have transfers on both sides and 20 have only verified transfers to one shared base. Of 522 undefined COFF sites, 495 join to REL32 observations with 424 verified, 69 unproven and two failed. The other 27 lack observations. A REL32 field alone does not identify the instruction. Twelve of 14 callback transfers join to undefined sites. The other two are local to their units.

Both failures use `_lua_rawequal` with zero addends. The [marker caller](../decomp/src/lua/lua_markers_props.cpp#L252) references `0x005ED7A0` at `0x00662334`. The [vehicle caller](../decomp/src/vehicle/vehicle_sim_arbiter.cpp#L12) references `0x005ED7E0` at `0x008F631F`. Both local targets are unproven. The shared C name fails the single-destination check. Three [world calls](../decomp/src/world/chunk_providers_prop_bill.cpp#L264) use a separate C++ decoration and reach the latter address. Neither destination has an independently confirmed callee identity.

### Menu controller return types

Filtering the saved audit for symbols containing `MenuRegistry_GetControllerById` yields 40 mapped references in eight units, all reaching `0x006C9DA0`. Compare each exact symbol with the CI report's resolved and unresolved dictionaries. The [30-byte definition](../decomp/src/ui/mmdk_menu_controller.cpp#L190) takes an unsigned ID, checks the registry through index 12 and returns a `MenuController*` or null. Only nine references use that exact decoration. The other 31 agree on the target but remain unresolved by name.

| ID type | Declared return | References | Caller evidence |
|---|---|---:|---|
| Unsigned | `MenuController*` | 9 | Four [garage lookups](../decomp/src/ui/garage_frontend.cpp#L380), four [front-end lookups](../decomp/src/ui/frontend_singleplayer_hud.cpp#L180) and one [online HUD lookup](../decomp/src/ui/singleplayer_hud_online.cpp#L222) |
| Unsigned | `ReplayDirectorHUD*` | 23 | [Film director](../decomp/src/replay/film_director_ui.cpp#L47) uses ID 8 and calls HUD-specific methods |
| Unsigned | `void*` | 6 | [Flow states](../decomp/src/scoring/flow_states_scoring.cpp#L173) and [tail](../decomp/src/scoring/flow_states_tail.cpp#L153) cast the returned pointers |
| Signed | `MenuController*` | 1 | [Profile](../decomp/src/profile/profile_ext.cpp#L6) requests ID 11 |
| Signed | `MenuScreenWrapper*` | 1 | [Network](../decomp/src/network/orbit_string_online_access.cpp#L579) also requests ID 11 |

The [HUD declaration](../decomp/include/replay/FilmDirectorUI.h#L208) names no base class. Use at ID 8 supports that caller's expected view, without establishing the dynamic type of each registry entry. Neither signed call tests a negative ID. Keep the return disagreements and the two parameter lists distinct.

## Reproduction

Keep the original inputs in ignored directories. Use fresh output paths for each run. The saved archive contains COFF objects and listings with separate hashes. The offline verifier also checks the local PE fingerprint, source inputs, complete TU inventory, progress symbols and effective annotation spans. It never launches the game.

| Private input or result | SHA-256 |
|---|---|
| Original v4 audit | `9793f1f995a1590d9096a58e24eb9d6d9045e8dcdd886250396ea34734386cf1` |
| Raw CI snapshot | `a23b9f84f0d266b12b36b10946f969a91e31a210800200a3babcfa5b5742d58b` |
| Stricter replay at dashboard commit `b98114d` | `3a1b365c54702f90b86717a6be1292dd6234864cd6c0281f8778ca16c60d9fd5` |
| Paired CI report at `b98114d` | `2e8c318c554b7d9b1ecd04c7886d6e3968904cad84310bfb9f09e17ba8fa1b9a` |

Use binary stdout capture for byte-identical JSON on Windows. PowerShell redirection can change the encoding. Verifier exit 1 indicates findings. Exit 2 indicates missing or invalid evidence. The two strict declaration scans also report existing findings with exit 1.

```powershell
$tag = '07eb825_v4_e427f6e2110b'
$original = "build/relocs/$tag/audit.json"
$audit = 'build/relocs/v4_next.json'
$ci = 'build/ci_v4_next'
python -c "import subprocess,sys; f=open(sys.argv[1],'xb'); sys.exit(subprocess.call([sys.executable,'-B','tools/verify_relocs.py','--offline-artifacts','build/relocs/archive_07eb825','--jobs','2','--json'],stdout=f))" $audit
if ($LASTEXITCODE -notin 0,1) { throw 'Archive replay failed' }
python tools/compare_reloc_audits.py build/relocs/audit_anchored.json $original
python tools/compare_reloc_audits.py --v4-v4 $original $audit
python tools/ci_compile_link_diag.py --check --offline "build/ci_$tag/snapshot.json" --baseline build/ci_anchored/report.json --reloc-audit $audit --out $ci
python tools/audit_abi_signatures.py --check --json build/abi_next.json
python tools/abi_linkage_evidence.py --abi build/abi_next.json --ci "$ci/report.json" --audit $audit
python tools/triage_unobserved_sites.py --ci "$ci/report.json" --audit $audit --top 5
python tools/type_registry.py --check --json --out build/type_registry_next.json
python tools/triage_registry.py build/type_registry_next.json --layout-variants --markdown --top 2
python tools/generate_dashboard.py --validate --out-dir build/dashboard_next
powershell -NoProfile -ExecutionPolicy Bypass -File tests/run_all.ps1
```

### Checking the reviewed pair

`--validate` checks the compact baselines against the current source inputs and their internal totals. To verify every compact value against the reviewed raw files, run this standalone read-only check with the audit and CI report whose hashes appear above.

```powershell
python tools/generate_dashboard.py --verify-baselines $audit "$ci/report.json"
```

The check rebuilds both compact reports in memory using the recorded snapshot commit. It compares keys, scalar types, list order and values. Use `--reloc-baseline` and `--ci-baseline` to select another saved compact pair. Both compact files must identify the same capture. Whitespace in the compact JSON may vary. Even a newline added to a raw file changes its SHA-256 and fails the check. A new candidate with different hashes needs separate review.

Compiler diagnostics and warning counts must agree with the saved logs. The COFF inventory must account for object totals, providers, aliases and referring files. The checks reject omitted providers and swapped unresolved referrers even when aggregate counts agree. Historical landed addresses still require independent evidence beyond COFF.

After reviewing a new pair, run `python tools/generate_dashboard.py --capture-baselines $audit "$ci/report.json"` on a clean source snapshot. Verify the pair again, then regenerate with `python tools/generate_dashboard.py --validate --out-dir progress`. Compare the new CI evidence and both dashboard generations before committing.
