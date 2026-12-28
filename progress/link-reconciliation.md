# Offline build and link reconciliation

The link probe **failed** with exit 96. The baseline comparison recorded 0 findings. Agreement checks verify the saved reports. They cannot certify a working build.

| Compiler pass | Runs | Failed | Inputs with warnings | Warning occurrences |
|---|---:|---:|---:|---:|
| Object | 93 | 0 | 2 | 5 |
| Translation unit /W3 | 93 | 0 | 15 | 32 |
| Header /W3 | 110 | 0 | 7 | 13 |

## Undefined COFF references

The 93 objects contain 4815 undefined entries. Removing 10 weak fallback entries without direct references leaves 4805 file/name pairs.

Files count distinct referring translation units within each row. Pairs count each file and exact decorated name once, including references without sites. A fallback follows the recorded alias chain. Multiple providers leave selection open.

| Group | Names | Files | Pairs | Sites | Observed sites | Recovered targets | Observations | Failed |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Direct single | 506 | 84 | 657 | 1513 | 725 | 717 | 725 | 189 |
| Direct multiple | 30 | 51 | 101 | 327 | 189 | 189 | 189 | 0 |
| Fallback single | 242 | 64 | 242 | 280 | 225 | 1 | 230 | 10 |
| Fallback multiple | 24 | 42 | 81 | 83 | 69 | 0 | 80 | 20 |
| Resolved | 802 | 84 | 1081 | 2203 | 1208 | 907 | 1224 | 219 |
| Unresolved | 2863 | 93 | 3724 | 11414 | 9272 | 8637 | 9278 | 288 |

LINK recorded 1137 LNK2001 and 2588 LNK2019 diagnostics across 3724 distinct pairs.

- `decomp/src/render/graphics_manager_core.cpp` and `?g_ResourceManager@@3UResourceManager@@A` occurred 2 times.

## Sites without verifier observations

Section names come from the referring COFF object. Empty coverage alone cannot establish a failure.

| Resolution | COFF section | I386 relocation | Sites |
|---|---|---|---:|
| Resolved | `.debug$F` | DIR32NB | 312 |
| Resolved | `.rdata` | DIR32 | 29 |
| Resolved | `.text` | REL32 | 654 |
| Unresolved | `.rdata` | DIR32 | 76 |
| Unresolved | `.text` | DIR32 | 928 |
| Unresolved | `.text` | REL32 | 1136 |
| Unresolved | `.text$yd` | REL32 | 2 |

## Relocation observations

Defined here means that the owning object supplies an external definition. Static references and unbound data stay separate. Local and binding failures overlap.

| Scope | Verified | Unproven | Failed | Local failures | Binding failures | Both |
|---|---:|---:|---:|---:|---:|---:|
| Defined here | 918 | 689 | 401 | 71 | 384 | 54 |
| Resolved | 539 | 466 | 219 | 3 | 217 | 1 |
| Static | 0 | 100 | 0 | 0 | 0 | 0 |
| Unbound | 1346 | 0 | 0 | 0 | 0 | 0 |
| Unresolved | 5343 | 3647 | 288 | 67 | 270 | 49 |

## Estimated ownership of unresolved names

These categories preserve the original CI estimates. Every row still contributes to the failed probe.

| Reason | Names | Files | Pairs | Sites | Observed sites | Failed observations |
|---|---:|---:|---:|---:|---:|---:|
| registered engine or data | 2071 | 91 | 2502 | 8840 | 7070 | 17 |
| middleware symbol | 164 | 34 | 273 | 807 | 797 | 2 |
| synthetic name | 135 | 21 | 164 | 318 | 242 | 82 |
| crt symbol | 33 | 46 | 98 | 316 | 188 | 0 |
| unconfirmed import | 66 | 52 | 116 | 274 | 224 | 3 |
| name only | 131 | 28 | 156 | 255 | 230 | 27 |
| unregistered target outside atlas | 158 | 28 | 160 | 246 | 243 | 48 |
| runtime symbol | 5 | 89 | 120 | 124 | 101 | 105 |
| unregistered target in atlas | 57 | 25 | 57 | 73 | 65 | 0 |
| import pointer | 13 | 17 | 29 | 67 | 44 | 0 |
| unique name candidate | 26 | 14 | 43 | 62 | 62 | 4 |
| shared empty return | 2 | 3 | 3 | 20 | 3 | 0 |
| msvc raise handler | 2 | 3 | 3 | 12 | 3 | 0 |

## Input SHA-256

- audit `3a1b365c54702f90b86717a6be1292dd6234864cd6c0281f8778ca16c60d9fd5`
- baseline `921a4e39aae7b8d4723a9535be7b511616210b2a8fe37f53d49df270293bee06`
- ci `2e8c318c554b7d9b1ecd04c7886d6e3968904cad84310bfb9f09e17ba8fa1b9a`
- snapshot `a23b9f84f0d266b12b36b10946f969a91e31a210800200a3babcfa5b5742d58b`
