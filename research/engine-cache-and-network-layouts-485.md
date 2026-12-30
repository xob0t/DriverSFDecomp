# Pass 485 - Engine cache, graphics storage and network layouts

The focused PC 1.04 gate matched 729 functions in 19 units. The full gate matched all 5,331 tracked functions covering 425,408 bytes (10.3325%). The 33 additions contribute 1,910 bytes. All 33 passed relocation verification, including six string references.

## Engine cache

The open question in [cache storage](cache-storage.md) was whether the static Engine member uses the same cell as g_Engine. Independent disassembly on dsf-build identified 352 four-byte address operands at 0x00FE7228 in 117 matched functions across 11 units. These comprise 171 loads, three direct comparisons and 178 stores of EAX immediately after a call to 0x0040A690. Examples include the guard at 0x0076867F and the read and store operands at 0x0075BB6E and 0x0075BB7C.

The alias Engine_s_instance records the shared storage. The evidence does not establish equivalent service layouts or identify a provider for the getter. Callers without an address anchor still require separate evidence.

## Graphics and constants

Of 153 operands checked against the PC image, ten already verified. Ten pairs access the low and high words of the render frame counter at 0x016F49A0 and +4. The expired texture and mesh UID arrays begin at 0x016F49B0 and 0x017009B8. Their counts at +0xC000 and +0x32000 agree with capacities of 6,144 and 25,600 eight-byte entries. The immutable board index at 0x00E366A0 holds -1. Defining these four objects removed seven file/name pairs from the link report.

The eight ZapLevel constants at 0x00F2DD70 through 0x00F2DD8C hold the successive integers 1 through 8. Their aliases identify the referenced data. The linker still lacks definitions for these constants.

## Layouts and code generation

The traffic constructor at 0x007EAB20 clears two bytes at +0x8B8 and +0x8B9 after initializing the pools and IDs. The aligned object occupies 0x8BC bytes. In the matchmaking manager, stores at 0x004B9694 and 0x004B96C6 install virtual tables at +0x4BC and +0x490. The first callback resides at +0x4B8 and the next block begins at +0x4E8. Each embedded result occupies 0x2C bytes. The packet helpers use fixed-size copies for unaligned fields, and the voice capture path records its cursor before calling Start.

The billboard constructor at 0x0081D830 sets two Lua references to -2 and clears a four-byte field at +0x150 whose meaning is unknown. The blend state at +0x2A0 has 22 observed bytes of fields. The extra two bytes of tail padding are inferred from VC9 alignment.

The model iterator at 0x0086FBD0 extends past the 94-byte catalog boundary. The success branch targets 0x0086FC2C (+0x5C), restores EBX and EDI, sets AL at +0x5E, restores ESI and returns through +0x63. The corrected size is 100 bytes. The boundary snapshot and the full match both cover the separate success return.

## Verification and holds

The new storage evidence verified 495 previously unproven sites. Of 15,013 sites, 13,460 verify and 1,061 remain unproven. The remaining 492 failures comprise 264 function pointers, 196 calls and 32 virtual table references. Verified coverage is 4,687 functions and 364,412 bytes. The raw report has 280 unproven and 364 failed functions. The dashboard classifies 262 as unproven and 382 as failed.

All 504 headers and 176 units compiled with nine existing warnings and no duplicate definitions. The link remains incomplete with 1,917 unresolved names and 2,673 file/name pairs. The type registry reports 1,240 errors and 2,670 warnings, one fewer warning. ABI counts remain at 39 confirmed and 1,103 uncertain. The undefined behavior audit remains at 83 medium and 282 low findings.

Unchecked writes at 0x00455D40, 0x004EAC50 and 0x008587B0 remain in scratch. Input scans need consistent slot types. The candidate at 0x007E43D0 and three FilePaths setters introduced unresolved memcpy or strcpy_s calls and were excluded.

The isolated and private runs agree on relocations, ABI, types and undefined behavior. The paired link reports agree after normalization of timings and anonymous identifiers. Evidence is in build/spike/integration485/trial08/ and build/spike/integration485/, including engine-pc.json, graphics-pc.json, net.json and async-layout.txt.
