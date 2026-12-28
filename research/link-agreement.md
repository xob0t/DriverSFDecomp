# Agreement between the saved build, relocation and link reports

**The link failed.** The reviewed x86 build compiled 93 objects and 110 standalone headers. The probe used `/nodefaultlib` and reported 2,863 unresolved names. The zero regression count means the known failures agree with the baseline. None of the checks establishes runtime readiness.

The [generated report](../progress/link-reconciliation.md) gives the counts by compiler pass, resolution path, owner estimate, COFF section and observation scope. It uses the [reviewed v4 pair](verification-v4.md#checking-the-reviewed-pair) and the original compiler snapshot. The parser and report changes required no new build.

## From compiler input to LINK

1. The object pass has five warnings in two source units. The independent /W3 passes have 32 warnings in 15 source units and 13 warnings in seven headers. Counting the object pass again would overstate the /W3 total. The compiler [fixtures](../tests/test_ci_compiler_agreement.py) preserve input identity and include command-line diagnostics.
2. The 93 COFF objects contain 4,815 undefined file/name entries. Ten weak defaults have no direct relocation, nine in `gear_core.cpp` and one in `replay_game_state.cpp`. The remaining 4,805 pairs consist of 1,081 resolved and 3,724 unresolved. The 87 site-free references to `__fltused` count as unresolved pairs. They are ordinary references in the symbol table.
3. LINK reports 1,137 LNK2001 and 2,588 LNK2019 errors. Both codes occur for `?g_ResourceManager@@3UResourceManager@@A` in `unit0151.obj`, the [graphics manager](../decomp/src/render/graphics_manager_core.cpp). This accounts for the extra message. Comparing the distinct file/name pairs gives exact agreement with COFF. LNK1120 counts distinct names. Exit 96 is the low byte of 1120. The [transcript tests](../tests/test_ci_link_agreement.py) also check truncated messages, inconsistent exits and duplicate definitions.
4. The 13,617 undefined COFF fields have 10,480 observed positions. V4 records 10,502 observations there because some slots have several image locations. The 907 resolved and 8,637 unresolved sites with worker-recovered targets all agree with every observed, addend-adjusted base. Target agreement does not select an implementation.

Of the 3,137 fields without observations, 312 are resolved DIR32NB records in `.debug$F`, 105 are DIR32 records in `.rdata` and 2,720 are in code sections. The [worker](../tools/_ci_msvc.py#L118) only recovers addresses for eligible DIR32 and REL32 fields in matched functions. The 312 debug entries span 255 names across 67 objects. Keep them distinct from missing code observations. Both unresolved SECREL fields have TLS observations and no worker target.

## Ownership of all 2,863 unresolved names

The following disjoint selections use the original `estimated_owner` and `ownership_reason`. The observed column counts COFF fields with at least one v4 observation. No estimates were promoted.

| Review | Names | File/name pairs | Fields | Observed |
|---|---:|---:|---:|---:|
| [Internal estimates](link-internal.md) | 2,071 | 2,502 | 8,840 | 7,070 |
| [Expected libraries and runtime](link-external-libraries.md) | 217 | 523 | 1,326 | 1,133 |
| [Outside the atlas](link-outside-atlas.md) | 158 | 160 | 246 | 243 |
| [Synthetic names](link-synthetic.md) | 135 | 164 | 318 | 242 |
| [Name-only and tentative targets](link-name-only.md) | 157 | 199 | 317 | 292 |
| [Unconfirmed imports](link-unconfirmed-imports.md) | 66 | 116 | 274 | 224 |
| [Inside the atlas and shared returns](link-inside-atlas.md) | 59 | 60 | 93 | 68 |
| **Total** | **2,863** | **3,724** | **11,414** | **9,272** |

The last five selections cover all 575 unknown owners, 699 pairs and 1,248 fields. Twenty-four Lua names account for all 48 failed fields outside the atlas. Synthetic names account for another 82 failed observations. Expected libraries remain hypotheses until a link actually supplies the exact definitions.

## Why resolution still leaves failures

- The [resolved reference review](link-resolved-failures.md) covers all 219 failed observations at 203 COFF fields. Three local contradictions involve a traffic lane constructor, a Lua metadata override and a menu update slot. The other 216 fail only the binding check.
- The [binding review](link-binding-failures.md) accounts for all 871 binding failures on 841 distinct fields. Exact name membership alone would put 218 in the resolved set. Matching the referring object puts 217 there. The extra `MenuController::UpdateImpl` slot at `0x00E19064` belongs to the defining object. Another 270 binding failures are unresolved and 384 have a definition in their own object. The 104 failures shared with the local checks count once.
- The [provider review](link-provider-ambiguity.md) distinguishes 421 coalescible definitions by name from 54 resolved reference spellings with multiple possible providers. Of those 54, 24 follow weak aliases. Differences in section metadata or outgoing references flag 32 coalescible names for further review. A COFF selection rule cannot establish equal behavior.

## Offline reproduction

Run from the repository root against the original saved files. The tool replays the snapshot, checks the complete saved CI report, reattaches the audit and compares every recorded target. The full JSON preserves exact symbols, provider lists, alias chains, per-object counts, section offsets, linker codes and zero-based indices into the v4 observations. The input hashes in the Markdown identify the reviewed files.

```powershell
$pair = @(
  '--snapshot', 'build/ci_07eb825_v4_e427f6e2110b/snapshot.json',
  '--baseline', 'build/ci_anchored/report.json',
  '--ci', 'build/ci_v4_integrity23/report.json',
  '--audit', 'build/relocs/v4_local_slots_5.json'
)
python -B tools/reconcile_link.py @pair --out build/link-review.json
python -B tools/reconcile_link.py @pair --verify build/link-review.json
python -B tools/reconcile_link.py @pair --markdown --verify progress/link-reconciliation.md
```

Exit 0 indicates reproducible evidence. Inspect `link.exit`, `gate_findings` and `by_scope` separately. Invalid inputs or a differing saved review return 2. The [synthetic fixtures](../tests/test_reconcile_link.py) exercise conflicting bases, changes of scope, repeated pairs, unsupported fields and overlapping relocation storage.
