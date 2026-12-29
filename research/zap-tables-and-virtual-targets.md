# Event tables and virtual targets

The pass 237 comparison against integration235 covers 18 COFF observations at 15 physical addresses. The other 13,960 observations compare exactly, including failed fields. Only the nine event owners change their direct verified and unproven counts. No function changes verdict.

## Zap dispatchers

| Class suffix | Table | Two slot targets | Constructor, execution and destructor calls |
| --- | --- | --- | --- |
| OnExitZap | 00E2E4B0 | 007C4410, 007C4230 | 007AD379, 007AD381, 007AD389 |
| OnLevelChanged | 00E2E4F8 | 007C4A80, 007C4480 | 007AD339, 007AD341, 007AD349 |
| OnArriveLevel0 | 00E2E540 | 007C51E0, 007C4B70 | 007AD3CF, 007AD3D7, 007AD3DF |

Each dispatcher uses the same stack receiver for all three direct calls. The constructor and both teardown paths install the same table. Each provider has two relocated words, bounded in the image by non-code data. The last table ends immediately before the callback string. The classes use project names. No original RTTI spelling was recovered. The level-change and arrival execution aliases supplement the existing transition names. The exit execution target was already verified.

The first slot of each table still refers to a weak deleting destructor. An explicit scalar anchor and a matching checksum cannot identify the final weak binding. The three separate operator-delete failures remain at 007C4427, 007C4A97 and 007C51F7.

## Matrix and exception slots

The transform getter at 00820400 receives the interface at track+84h. The dispatch at 0081FB4B supplies a hidden destination. The getter copies sixteen words from receiver+4, returns the destination in EAX and pops four bytes. The two emitted 23-byte bodies agree with the image. Three observations cover 00E33FEC and 00E315F4. The providers stop short of the next observed slot. The neighboring position getter, conflicting Boolean declarations and parameterless bulk setter remain outside this change.

The RTTI-backed base and derived exception tables share 004A60A0. Two providers observe the inherited method at 00E44430 and the derived raise thunk at 00E44434. The different landed spelling and multiple-symbol reviews remain. The existing base observation at 00E44420 is unchanged. The derived table ledger still understates its extent. No table alias or throw-stub identity is inferred.

The independent captures and replay scripts are under `build/spike/000F0266/pass228`, `000F0267/pass228` and `000F0270/pass228`. The integration comparison preserves every provider payload, slot list, verdict and binding conflict.
