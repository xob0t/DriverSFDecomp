# Sky dome binding argument

The three direct calls to `00595B60` pass the address of the active mood. The supplied declaration described a float and the ledger omitted the argument. Both now use a pointer to the existing `MoodState` type.

| Call | Address formed | Use of the same object |
| --- | --- | --- |
| 004988BA | 0049888B | Blended output at 00498892 |
| 004989AF | 00498980 | Interpolation receiver at 00498989 |
| 00498B48 | 00498AEA | Copies of 0x93 words at 00498B08 and 00498B17 |

The field at environment offset 0x498 has size 0x24C. These values agree with the field record and the size check in the mood header. The callee tests the binding flag, optionally calls the resolver, and removes four bytes at `00595B6B`. It ignores its argument. The pointer models the observed address. The calls alone cannot distinguish a reference or recover const qualification.

The private replay in `build/spike/000F0466/pass302` records the call evidence. The paired pass 309 gate reproduces 44 functions and 2,965 bytes. The owner spelling of the verified resolver call at `00595B67` changes with the declaration. Its target, status and all other relocation data remain unchanged. The new signature adds one documented stack check and no matched bytes.
