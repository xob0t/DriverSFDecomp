# Pass 489 - Array operators and engine queries

The PC 1.04 landing gate matched 565 functions in the 11 edited translation units and all 5,457 tracked functions in the full run. The 32 new matches contribute 2,149 bytes, bringing coverage to 433,914 bytes (10.5391%). All 32 passed relocation verification.

## Scalar and array calls

The localized keyboard table in InputControlSetManager has 143 elements. VC9 emitted scalar operator names for its allocation and release. Those two calls reached different PC addresses from the 183 scalar calls. Giving both array operators inline forwarding definitions with declspec(noinline) keeps their distinct entry points in the object. The definitions forward to the corresponding scalar operators. They do not contribute to the match count.

The Pass 422 libcmt.lib scan in build/spike/000F079A/crt_new_delete_scan.json gives a single full-section candidate for scalar new. Each short forwarding section has five byte candidates before checking its outgoing jump. The following targets distinguish the three thunks. The PC array jumps were also checked directly on dsf-build.

| Operator | Entry | Outgoing target | Verified calls |
| --- | --- | --- | ---: |
| Scalar new | 0x00C28780 | Allocation routine with new-handler retry | 42 |
| Scalar delete | 0x00C2875A | _free at 0x00C28F7F | 141 |
| Array new | 0x00C27A03 | Scalar new at 0x00C28780 | 1 at 0x00502AC1 |
| Array delete | 0x00C296F2 | Scalar delete at 0x00C2875A | 1 at 0x00500D9E |

Three calls still fail. Two references named _lua_rawequal reach different functions at 0x005ED7A0 and 0x005ED7E0. The other is the TrafficLaneTrack constructor at 0x0077D8B0. The 264 failed function pointers and 32 failed vtable entries are unchanged.

## Shared data and compiler details

One zero-initialized RuntimePropHandle at 0x01224064 replaces four unresolved spellings. SpawnRuntimePropByUid copies both words into the existing PropHandleRet return object. Separate assignments changed register loads and the epilog. This cleared one confirmed global type conflict. The other two resolved names are GameResMesh3D::RegisterPageBinding and LodThresholdTable::LodThresholdTable.

The LOD constructor copies ten categories of five levels from 0x00F104E8. All 1,000 initializer bytes in the compiled render object agree with the PC records read on dsf-build. The reference at 0x006A4DEA is the only new relocation. Keeping the render records with the existing floating-point code avoids another __fltused dependency.

The vehicle group lookup computes the sentinel before loading its first link. The two traffic avoidance queries load the first link first. Reversing the order changes registers. The model exclusion test at 0x00559450 ends with ret 4 at +0x44 and padding at +0x47. The icon grid and Gear string comparison use callee cleanup of 8 and 12 bytes respectively. See the [rematch notes](../docs/REMATCH.md) for the other compiler details.

Three candidates at 0x0046FD80, 0x00455D40 and 0x0056CD00 stayed in scratch after the audit flagged unchecked writes. Backward copy, skidmark sample copy and vector rotation passed the same checks.

## Verification

All 513 headers and 176 units compiled with nine existing warnings and no duplicate definitions. The incomplete link has 1,876 unresolved names and 2,630 file/name pairs, both down six. The 24 matched address mismatches remain. The ABI audit found 31 confirmed and 1,103 uncertain issues. The type registry reports 1,240 errors and 2,663 warnings. The undefined behavior audit reports 83 medium and 282 low findings.

Of 15,043 sites, 13,734 verify, 1,010 remain unproven and 299 fail. All 13,546 previously verified sites still verify. Another 185 failed calls and two unproven data sites now verify. No new failed or unproven sites appeared. Verified coverage reached 4,935 functions and 383,661 bytes.

The dashboard flags two increases in the unproven category, from 248 to 291 functions and from 29,534 to 31,908 bytes. Recomputing each function from both compact baselines, including dependent vtable fields, gives these transitions.

| Previous status | Current status | Functions | Bytes |
| --- | --- | ---: | ---: |
| Failed | Verified | 102 | 8,526 |
| Failed | Unproven | 44 | 2,577 |
| Unproven | Verified | 1 | 203 |

A failed field takes precedence over an unproven field. Fixing the last failure exposes existing unproven fields. Every changed function gained verified fields. No function gained a failed or unproven field. The dashboard counts 231 failed functions after including dependent vtables. The raw verifier reports 211 failed and 311 unproven.

Both optional live suites passed all 105 tests. Local evidence is under build/spike/integration489/ and trial09/ there, including callees.json, lod.json, verify.json and the paired audit reports.
