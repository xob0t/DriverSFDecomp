# Pass 490 - Profile progression and engine records

The private PC 1.04 gate matched 1,410 functions across 29 changed units and all 5,502 tracked functions in the full build. The 45 new matches cover 4,526 bytes. Function coverage is 30.1612% of 18,242 entries. Matched spans cover 438,440 bytes (10.6491% of 4,117,174), including the size adjustments. All 45 additions passed relocation verification, including six calls and two float constants.

## Profile and gameplay

The progression lookup walks entries by pointer and compares IDs by value. Capturing the matching entry and breaking keeps the null test that VC9 removes with an immediate return. The insertion path remembers the first free slot but completes the search for an existing ID. As in the PC build, the caller must ensure there is room for a new ID and that flag indices are in the range 0 through 31. The eight flag methods account for ten new low-severity shift findings. In trial 19 an explicit mask emitted an extra AND or changed register allocation at all eight addresses. The statistics initializer stores counter 31 before 30. The two telemetry paths differ in the order of the first two floating stores.

The menu input table occupies 0x2B0 bytes at +0x10. The earlier field record counted only one word. The second word of each eight-byte action carries the state. The traffic cooldown array at +0x520 has eight duration and elapsed pairs. The shared traffic and vehicle audio views preserve the two-link sentinels and their separate payload sizes. The music pool has two 28-byte entries. The priority override pool holds three 16-byte entries.

## Cross-unit evidence

The targeted vehicle queries now return the same four-byte GameVehicleHandle through both calls. The caller in the autopilot reads its pointer directly. This removes the alternate linker name and one confirmed ABI disagreement. The particle manager forwards the hidden result buffer to virtual slot +0x48. The vehicle damage mask belongs to the 0x30-byte submesh region at spec +8. Both GameVehicle callers retain the spec pointer. The draw-record copy stops at the relocation word, preserving the destination's final word.

The PC image supplies 23 initial values for previously external writable globals. They include shader IDs, camera shake limits, the random state and bit masks, visibility switches and road tracking parameters. The bank and traffic parameter layouts and the partial virtual interfaces cover the fields and slots used here. Semantics of unnamed fields remain provisional.

## Gates and holds

All 519 headers and 176 units compiled with nine existing warnings and no duplicate symbols. The unresolved set fell from 1,876 to 1,849 names and from 2,630 to 2,603 file/name pairs, with no added unresolved sites. The link is incomplete. Matched-address mismatches remain at 24. The ABI audit reports 30 confirmed conflicts and 1,129 uncertain findings. The type registry reports 1,239 errors, 2,683 warnings and no unchecked headers. The UB audit reports zero critical or high findings, 83 medium and 292 low.

Of 15,051 relocation sites, 13,742 verify, 1,010 are unproven and 299 fail. The raw verifier counts 4,980 verified functions covering 388,187 bytes, 311 unproven and 211 failed. The dashboard counts 291 unproven and 231 failed after its review classifications. Both live suites passed all 105 tests.

The three failed calls still include two distinct Lua equality operations at 0x005ED7A0 and 0x005ED7E0. Splitting those names requires a provider for the second operation. The traffic constructor at 0x0077D8B0 initializes a different layout from 0x00769DC0. Treating those constructors as aliases would lose that distinction. The other 296 failures are 264 function pointers and 32 vtable entries.

The Euler wrap and analog ramp matched bytes but added four unresolved runtime sites. Defining the two input control singletons added two startup calls to atexit. The exact road-mask cast added an aliasing finding and its memcpy version changed code generation. All four cases remain in scratch. Evidence is under build/spike/integration490/ including trial18/, globals.json and families.json. The prior call disassembly is in build/spike/integration489/callees.json. See the [rematch notes](../docs/REMATCH.md) for further VC9 details.
