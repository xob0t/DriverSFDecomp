# Offline link evidence

110/110 headers, 93/93 TUs, 45 /W3 warnings, 0 duplicate symbols, 802 resolved and 2863 unresolved external names

The link probe failed.

## Estimated ownership

These estimates describe likely providers. They do not affect the link categories or gate.

| Estimated owner | Names | File/name pairs | Recorded sites |
| --- | ---: | ---: | ---: |
| Internal | 2071 | 2502 | 8840 |
| External | 217 | 523 | 1326 |
| Unknown | 575 | 699 | 1248 |
| Total | 2863 | 3724 | 11414 |

| Reason ownership is unknown | Names |
| --- | ---: |
| Unregistered target outside atlas | 158 |
| Synthetic name | 135 |
| Name only | 131 |
| Unconfirmed import | 66 |
| Unregistered target in atlas | 57 |
| Unique name candidate | 26 |
| Shared empty return | 2 |

## Landed VA mismatches

Coverage counts recorded COFF sites with target addresses. A name lookup adds no covered sites. Multiple observed targets count as mixed even when some sites lack addresses.

| Coverage | Names | Recorded sites | Sites with targets |
| --- | ---: | ---: | ---: |
| Complete, single target | 243 | 374 | 374 |
| Partial, single observed target | 28 | 119 | 68 |
| Mixed targets | 1 | 2 | 2 |
| Name only | 7 | 9 | 0 |
| Total | 279 | 504 | 444 |

## Saved relocation evidence

Verifier v4 report SHA-256 `3a1b365c54702f90b86717a6be1292dd6234864cd6c0281f8778ca16c60d9fd5`.
CI input SHA-256 `cea55cec9758c02b7799a930ff4cc94254ec72ee0b7c86c1e97c2cf7e28e7064`.

The verifier covers 9,272 of 11,414 recorded COFF sites. Multiple observations occur at 6 sites. 0 observations could not be joined. Of 8,637 CI sites with recovered addresses, 8,637 agree, 0 disagree and 0 lack a comparison.

Observations contradict 4 of 26 name-derived candidates, including 3 of 7 landed candidates. Agreement alone cannot prove ABI compatibility.

| Contradicted candidate | Landed | Name-derived VA | Other observed bases |
|---|---|---|---|
| `?GetController@MenuDescriptor@@UAEPAVMenuController@@XZ` | yes | `0x006D2520` | `0x00C28B85` |
| `?OnComplete@ZapTransitionTask_EnterLevel0Base@@UAEXXZ` | no | `0x007CAC00` | `0x0097D7B0` |
| `?RegisterCallbacks@MenuController@@UAEXXZ` | yes | `0x006CA230` | `0x006CC230` |
| `?UnregisterCallbacks@MenuController@@UAEXXZ` | yes | `0x006CA280` | `0x006CB460` |
