# Offline verification backlog

The [v4 checkpoint](../research/verification-v4.md) records the full dsf-build capture, offline replay and [measured dashboard](../progress/PROGRESS.md). The [ABI audit](ABI_SIGNATURE_AUDIT.md), [registry](TYPE_REGISTRY.md) and [ranked registry diagnostics](../progress/type-triage.md) describe declaration evidence. A passing regression comparison allows the known link failures to remain visible.

## Next work in order

1. **Keep the saved evidence reproducible.** All 93 objects and listings were captured from `07eb825`. Check the [reviewed pair](../research/verification-v4.md#checking-the-reviewed-pair) with `python tools/generate_dashboard.py --verify-baselines $audit "$ci/report.json"`. This read-only check requires the original raw hashes. Replay the private archive after verifier changes. Compare new candidates against both the original v4 report and the pinned v3 archive, then rerun the paired CI comparison. Investigate every changed destination, missing observation and provider change before refreshing the dashboard. Never overwrite the original captures.
2. **Provider selection needs independent evidence.** The [caller and provider review](../research/verification-v4.md#what-the-provider-declarations-establish) accounts for the 181 Engine transfers, both `ResourceWrapperBase` downgrades and the two `IResourceWrapper` reviews. No recorded PE target selects among the ten inline wrappers. Keep the 130-byte initializer separate. Preserve both failed C bindings for `_lua_rawequal` until each callee has an independent identity.
3. **Blocked on independent identities.** Resolve the two operator decorations below and the three contradicted landed menu candidates only with additional declaration or provider evidence. The saved addresses alone cannot select a replacement. Source, symbol and layout changes are outside the tooling-only scope.
4. **Declaration evidence needed.** Keep the two parameter lists of `MenuRegistry_GetControllerById` separate. The unsigned overload has both `MenuController*` and `ReplayDirectorHUD*` declarations. A `void*` declaration cannot settle the concrete return type. The [caller inventory](../research/verification-v4.md#menu-controller-return-types) identifies nine references matching the landed definition and 31 with other decorations. Independent object identities are still missing. Review the route manager count at `+0x68` versus `+0x64` and the [AI controller receiver](../research/abi-controller-behaviour.md) at `+0xC8C`. The earlier audit recorded 22 nested findings and two array storage comparisons. Those results provide context only. Do not infer ownership from equal offsets alone.
5. **Keep static findings separate from runtime conclusions.** The [current source review](UB_FALSE_POSITIVE_AUDIT.md#current-pc-104-source-review) reports no HIGH or CRITICAL findings after the typed vector copy at `0x008F8BB0`. The unresolved questions are storage lifetime, the timer's output parameter, listener capacity and light-stack preconditions. No runtime test was performed.

## Source quality handoff

The [current audit](QUALITY_AUDIT.md#current-source-review) and [independent evidence review](#independent-evidence-review) supersede the stale scorecard. Earlier source changes eliminated 20 obsolete TODOs, two repeated destructor definitions, one shared guard and one non-ASCII comment. All 29 [remaining TODOs](../research/quality-todos.md#open-work) refer to untracked addresses. The current audit and the scan before the tooling changes both found zero hygiene warnings, 14 layout operations, four debt operations and zero unreviewed operations.

The [review ledger](REMATCH.md#pointer-review) has 14 rows covering 18 operations. The new checks bind a decision and reason to the containing file, reject duplicate claims, require valid matching notes for all 88 marked units, and reconcile 160 SIZE records covering 22,410 bytes. The [scorecard test](../tests/test_quality_snapshot.py) compares the generated report and the published byte totals. This work used source and archived evidence only. The historical compiler results do not resolve uncertain field identities or runtime bounds.

For source quality, pursue the following evidence in order.

1. **Gear stub, two reads.** Establish the [helper target and actual receiver extent](../research/quality-gear.md) before assigning either word to a field. The second read lies beyond the current declaration. Keep the failed delete binding separate.
2. **Cutscene payload, one read location.** Confirm the [component count and buffer extent](../research/quality-cutscene.md#keyframe-limits) before using the typed payload member. Preserve the runtime stride and account for the third payload word in type-2 events.
3. **OrbitString, one read.** Reconcile [return signedness and the empty sentinel](../research/quality-orbit.md#cross-tu-evidence-and-limits) across the two declarations before sharing the capacity header.
4. **Reviewed layout assumptions.** Check [ASRD successor storage and pool capacity](../research/quality-world.md#evidence-and-limits) and [scene offset ranges](../research/quality-cutscene.md#file-bounds-and-alignment) against independent format evidence. Layout approval alone gives no bounds guarantee.

## Cross-file evidence review

The [link reconciliation](../research/link-agreement.md) covers all 4,805 direct file/name pairs and all 13,956 verifier observations. The [generated totals](../progress/link-reconciliation.md) distinguish compiler passes, weak fallbacks, unsupported sites, binding failures and linker diagnostics. The original probe still fails. Zero baseline regressions indicate agreement with the saved evidence.

- Investigate the [three locally contradicted resolved targets](../research/link-resolved-failures.md#three-cross-unit-contradictions) before treating an available definition as a usable provider. The traffic lane constructor, Lua metadata override and menu update slot each need independent declaration and target evidence.
- The [provider comparison](../progress/provider-comparison.md) covers all 32 original names and seven additional destructor differences. The [archive review](../research/link-provider-ambiguity.md#what-the-archived-objects-add) distinguishes missing observations from failed bindings. Three differences reflect target visibility alone. For the scoring, cutscene and listener families, independent provider selection and dispatch evidence is still missing.
- The [ClassFactory review](../research/provider-factories.md) covers all four destinations in 28 files. It accounts for 265 observed and 152 unobserved fields. Hidden result storage and the concrete return types remain open. Keep the 24 conflicting [Lua names outside the atlas](../research/link-outside-atlas.md#lua-module-metadata) separate from single-base declarations. None of the 575 unknown owners has been promoted.

The [registry reconciliation](../research/registry-reconciliation.md) accounts for all 5,925 earlier diagnostics. The current 5,910 rows represent 5,053 checks, including 1,404 with errors. Source reviews cover 24 owners and [all 16 shared-member storage disagreements](../research/registry-storage.md). Preserve partial views and distinct callback signatures. The pending questions include the two menu table receivers, backbuffer extent and the interpretation of prop user data.

The [ABI evidence index](../research/abi-conflicts.md) covers the [93-unit audit](ABI_SIGNATURE_AUDIT_93TU.md) with 80 confirmed conflicts, 2,607 total findings, 60 stack checks and 114 alignment events. The [105-unit audit](ABI_SIGNATURE_AUDIT.md) records 47 confirmed conflicts, 707 total findings, 1,477 stack checks and 110 alignment events. Use the [comparison tool](../tools/compare_abi_audits.py) to inspect individual changes. The two audits cover different source trees.

- The [AI controller review](../research/abi-controller-behaviour.md) supports an embedded 28-byte behaviour object with a leading dispatch word at `+0xC8C`. Its two mapped destructor references remain unproven. Verify the receiver and ownership before changing the four-byte ledger entry.
- The [input table review](../research/abi-global-sizes.md#two-strides-for-compiled-actions) identifies a 12-byte axis-test stride and a 28-byte end-pointer stride. Check the group and representation reaching each consumer before sharing a table type.
- The [saved route operations](../research/abi-route-count.md#direct-queue-evidence) place the count at manager `+0x68` and array `+0x64`. Review the manager-relative ledger entry separately. The actual admission limit is still unknown.

## Latest offline verification

All 11 stages passed at the provider checkpoint. Across 69 suites, 891 Python tests passed and nine live checks were skipped. The 24 new tests cover [COFF metadata](../tests/test_provider_sections.py), [provider walks](../tests/test_provider_joins.py) and [archived fields](../tests/test_compare_link_providers.py). The original link reconciliation and both formats of the [new comparison](../research/link-provider-ambiguity.md#offline-replay) reproduced. All 93 archived object hashes, 13,956 observation coordinates and 8,519 provider payload and slot records checked out. These checks preserve the original verdicts and the failed link.

### Earlier independent evidence checkpoint

All 11 stages passed at the independent evidence checkpoint. Across 66 suites, 867 Python tests passed and nine live checks were skipped. The 24 new tests cover nested layouts, registry joins, ABI field evidence and pointer verdicts. The quality audit passed `--check` and returned 1 for `--strict` solely on the four debt operations. Snapshot-only and snapshot-plus-AOT results agreed on all records and totals. The earlier [offline comparison](../research/link-agreement.md#offline-reproduction) regenerated the full JSON and Markdown reports. Both compact baselines matched the reviewed raw files. The previous registry check validated its JSON schema and reproduced all row dispositions.

The offline CI replay reproduced the reviewed report byte for byte. Both compact baselines matched the raw pair. Independent comparison found no additions or removals among 11,414 unresolved sites. The [v4 checkpoint](../research/verification-v4.md#link-and-declaration-evidence) distinguishes 2,777 sites without recovered targets from the 2,142 without verifier observations. The link still fails on 2,863 names. The strict audit findings remain open.

## Cross-file verification since `72dd14c`

The [current registry](TYPE_REGISTRY.md#reviewed-pc-104-inventory) reports 1,712 errors and 4,198 warnings. The figures below describe earlier checkpoints. Use `python tools/compare_registry_issues.py build/type_registry_reviewed.json build/type_registry_next.json` to separate changes in evidence from diagnostic changes.

1. **Stack evidence** — `600868c` and `059dbc8` separate name-only candidates from marked addresses, reject inconsistent VA/RVA pairs and reconcile competing returns across rows. All 60 original stack comparisons retained the same predicted and documented values. None proves a mismatch. Two ledger rows have hypothesis status.
2. **Database prototypes** — `f27ad6c` and `a6d1d37` preserve callback convention, pointer depth, nested parameters and inner array bounds. The two audio locale callbacks at `0x00848030` and `0x00848040` no longer disagree solely because the ledger names a callback parameter.
3. **Field owners** — `6bf00ff`, `82bb31c` and `d90999e` preserve namespaces and conflicting primary rows even when an alias matches. Selecting literal spellings removed seven spurious Engine comparisons between `one_shot_sound_manager` at `0x27C` and `oneShotSoundManager` at `0x728`. The remaining 61 ABI field disagreements concern width. All 4,266 compared pairs agree on offset.
4. **Function identity** — `b718dae`, `df54326` and `733ded0` track visibility per translation unit, separate template families, check C names across namespaces and keep concrete disagreements visible. The two `PoolListIter` specialization warnings disappeared. All 31 original linkage findings remain. An additional unsigned menu return conflict surfaced. New name-only comparisons remain unverified.
5. **Registry review** — `13deead` and `07eb825` follow portable typedefs, check pointer depth, distinguish scalar members from backing arrays and reject malformed field evidence. Against `72dd14c`, 42 refinements became type errors and 15 callback comparisons now agree with portable pointer storage. The 1,746 errors and 4,211 warnings include partial layouts. Repeated JSON output was byte-identical.
6. **Include context and aggregate evidence** ? `0a444ab` and `1b0bd8c` record exact nested boundaries and recover block externs using each including translation unit. For 22 of the 61 width findings, adjacent confirmed rows span the nested members exactly. At `0xBC0`, 200 bytes of targets plus the four-byte count at `0xC88` cover 204 bytes. No similar coverage exists for the 28-byte subcontroller at `0xC8C`. Keep all 61 uncertain.
7. **Verification checkpoint** ? 93 translation units and 120 headers, no parse errors, all 3,485 markers joined, 80 confirmed conflicts, 2,503 uncertain findings and 24 consolidation candidates. The 63 ABI fixtures passed. Independent scans produced the same report. No canonical declaration or symbol changes were made.

Run the two strict scans separately. Both currently exit 1 for recorded conflicts. Use new output paths to preserve earlier captures. Compare findings by level, code, name and locations before comparing totals.

```powershell
python tools/type_registry.py --check --json --out build/type_registry_next.json
python tools/audit_abi_signatures.py --check --json build/abi_next.json
python tools/compare_abi_audits.py build/abi_2e99a55.json build/abi_next.json --check
python tools/audit_abi_signatures.py --markdown docs/ABI_SIGNATURE_AUDIT.md
powershell -NoProfile -ExecutionPolicy Bypass -File tests/run_all.ps1
```

## Earlier verification through `ec47f83`

1. **Complete — LINK and COFF reconciliation.** The gate checks object/name pairs, the fatal unresolved total and changes to targets behind individual unresolved sites. All 22 CI fixtures passed, including swapped objects and replaced targets. Offline replay matched all 3,724 pairs and 2,863 distinct names with no new findings.
2. **Complete for offline evidence — allocator identity.** The verifier reports binding destinations, local verdicts and singleton locations per scope and full decoration. The saved 43 scalar new and 142 delete calls reproduced the two singleton sites below. All 185 remain locally unproven and globally failed. A semantic identity decision requires independent evidence.
3. **Complete for v3 — vtable verdicts.** Recovered the dependencies for 280 addresses. All 17 differences (1,821 bytes in 14 TUs) come from other names. The mixed bases have 94/139 failed slots at `00EA5C30`, 9/15 at `00DD64C0`, and 17/19 at `00DE45EC`. All 120 have conflicting bindings. Their local targets are 19 verified, 62 unproven and 39 wrong. Readback rejected swapping the 68-byte exception at `00660CB0` to `006606A0`. V3 has no full provider extent or internal linkage inventory.
4. **Complete — linker ownership.** [Saved site evidence](../progress/link-evidence.md) records 243 fully covered single-target names, 28 partially covered, one mixed and seven name-derived among 279 landed candidates. Three of the seven conflict with actual slot observations. All 8,637 CI-recovered addresses agree. Leave 575 unknown owners unresolved.
5. **Complete — verifier v4 fixtures.** Reproduced nine failing subcases in seven tests against `8252ad2`. The revised verifier checks competing read-only globals, wrong sections, static signatures, vtable lengths and destinations, and propagation from invalid TLS offsets. The first 48 offline verifier unit cases passed before the additional review cases below.
6. **LINK review complete.** Independent reviews of `7700d0c` and `936ac91` found malformed totals, null objects, unsupported address inferences, duplicate keys and unmatched observations. The fixes reject contradictory evidence. All 29 CI and nine join tests pass, including matching by v4 section and definition offset.
7. **Complete — input integrity.** `53bcd92` and `e79bfa6` reject malformed progress values, missing Engine rows and empty ABI inputs. Independent review also found malformed markers skipping ABI checks. `2385fe7` shares the quality scanner grammar. The full ABI run joined every marker and reported 79 confirmed conflicts, 2,488 uncertain and 24 safe findings. The registry still reports 1,719 errors. These findings are separate from passing fixture tests.
8. **Complete — v4 capture.** Check scoped COFF bindings, provider and slot membership, shared physical targets, field overlap and the separation of binding from local errors. The v3 replay retained 8,637 agreements. Synthetic v4 tables, switches, scoped providers and conflicts survive capture. All 11 offline stages passed.
9. **Verifier review fixes implemented.** Five new fixtures reproduced false passes for local labels, writable pointer tables, provider linkage, conflicting extents and competing literals at `cb8e091`. All 54 unit cases now pass. The shared-data fixture preserves three observations while counting two physical binding sites. Differing extents remain unproven in the absence of a confirmed size.
10. **Complete — final integration.** `ec47f83` closes the review cases involving detached table cycles, incompatible slot encodings, omitted competing providers, zero initializers, missing linkage in partial audits and aliases of one physical field. All 58 verifier unit cases passed. Repeated runs produced identical Markdown, JSON and HTML dashboard files and identical CI evidence, Markdown and JSON reports. The original raw reports retain their [recorded hashes](../research/verification-ef8d561.md).

## Evidence and constraints

- Completed at `4991955` — 3,485 functions. Named verifier 1,849 verified, 1,249 unproven, 387 failed. Address grouping 1,849 verified, 1,232 unproven, 404 failed. The link probe failed on 2,863 names. All 11 offline stages passed.
- Local raw inputs are ignored. Use `build/ci_anchored/snapshot.json` for offline replay, `build/ci_anchored/report.json` for comparison and `build/relocs/audit_anchored.json` for captured v3 checks. The fixed review records the report hashes. Never overwrite the original captures.
- The earlier offline batches used saved captures only. The current build-only authorization covers existing code and tests on dsf-build. Game execution, edits to game binaries, new game implementation and distribution remain excluded.
- Final verification used `powershell -NoProfile -ExecutionPolicy Bypass -File tests/run_all.ps1`. All 11 stages passed, including database validation, C11 checks and 259 Python tests. Nine live checks were skipped. The full CI replay reports zero new regression findings against the saved baseline while the underlying link still fails.

Reproduce the historical v3 join with `python tools/ci_compile_link_diag.py --check --offline build/ci_anchored/snapshot.json --baseline build/ci_anchored/report.json --reloc-audit build/relocs/audit_anchored.json --out build/ci_evidence`. For the current paired link report use the v4 checkpoint above. The command checks consistency against known unresolved dependencies. The underlying linker exit remains nonzero.

### Allocator evidence

Filter the v3 sites by exact decoration and group by `base`. The calls all have zero addends. The `InputControlSetManager` constructor at `0x00502A60` and destructor at `0x00500D90` contain the two outliers.

| Decoration | Frequent destination | Singleton destination | Relocation VA |
|---|---|---|---|
| `??2@YAPAXI@Z` | 42 at `0x00C28780` | `0x00C27A03` | `0x00502AC1` |
| `??3@YAXPAX@Z` | 141 at `0x00C2875A` | `0x00C296F2` | `0x00500D9E` |

The frequent destinations have independent references to GameAllocator functions. The other destinations coincide with unproven Orbit calls. None proves either decorated operator. The four placement-new calls have a different decoration. Of 179 affected functions, 148 have only allocator failures, 130 of those still have other unproven checks and seven more have review flags. Never promote all 148 on address frequency alone.

## Independent evidence review

The `dad7517` checkpoint supplies a [fixed inventory](../research/pointer-verdicts.json) of 18 operations, including four separate debt claims. The [quality check](../tools/audit_decomp_quality.py) matches file, owner VA where available, operation kind and normalized statement line, independently of review grouping and line shifts. A new review digest alone cannot reclassify an operation, substitute a different one or erase a prior claim. The existing full-file review still detects changed context. No verdict transition has independent approval in this snapshot.

A change requires evidence for the specific missing fact, a traceable origin distinct from the claim being reviewed and a separately reviewed update to the pinned inventory. Record the prior and proposed decisions, the supporting source and exact locator, and which alternatives it excludes. Changes of source line or review rationale alone do not change a verdict. A digest detects drift. It cannot determine whether two human accounts are independent.

### Remaining evidence in priority order

1. **[Gear receiver](../research/evidence-gear.md).** Verify the original helper association and any receiver adjustment. Establish the dispatch word at +0 and at least eight bytes of receiver storage with a known second word at +4. The file-device constructor alone cannot supply that identity.
2. **[Cutscene payload](../research/evidence-cutscene.md).** Locate an independently documented channel 3 component count and readable key extent. Type 2 requires at least three components and 20 readable bytes from the key start. The derived descriptor location gives no stored value. A format source must also establish the terminal scene offset.
3. **[OrbitString](../research/evidence-orbit.md).** One getter call and 19 sentinel references are unproven. Six further COFF fields have no target. Resolve the provider, return signedness and sentinel initializer independently. The archived linkage report incorporates the relocation observations.
4. **[World bounds](../research/evidence-world.md).** Confirm storage for an ASRD successor at the final index, ATRD payload bounds and admission checks for each list. Nineteen type IDs and 70 runtime objects describe different structures.
5. **[Nested spans](../research/evidence-nested.md).** The 93-unit audit classified all 61 width disagreements as uncertain. Twenty-two findings share 21 exact spans, two compare array storage and 37 lack either annotation. The [registry readback](../research/registry-reconciliation.md#reference-identity-after-the-original-review) keeps all 5,910 diagnostics and records which reference inventory supports each of the 1,078 unmapped findings.
6. **Receiver and type identities.** [Menu ID 11](../research/evidence-menu.md) links indirectly to the +0x50 lookup. The +0x29C pointer still needs a receiver link. The [backbuffer release path](../research/evidence-backbuffer.md) supports a conditional 0x1F8 minimum, pending release binding and extent evidence. [Prop data](../research/evidence-prop.md) supports float use at +0x1A4 and a distinct callback pointer at +0x13C. The consuming read and general ownership remain unknown.

No new executable observation, compiler capture or runtime evidence was collected. The archived reports and all strict source findings are preserved.
