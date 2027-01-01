# Pass 534 controller maps and direct calls

The PC 1.04 comparison adds 30 exact functions and 1,860 bytes. All 125 new relocation fields verified. Twelve previously unproven fields now have independent evidence, completing eleven functions. The remaining 223 functions have 623 unproven fields. No prior target or addend changed.

## Input and callbacks

The controller owns three pairs of action maps, followed by two 0x1ACE0-byte state maps and two 0x74-byte stacks. The initialization walk at 0x0060E580 and the resets at 0x0060E1E0 and 0x0060E210 agree on the first stack at +0x359D8 and the second at +0x35A4C. Each stack holds eight nodes and an embedded sentinel. The update at 0x0060EC00 dispatches callbacks first, then visits gameplay, camera and menu maps for each pad.

At 0x0060E8B0, 0x0060E910 and 0x0060E970 the release paths call the map destructor at 0x008618D0. This establishes the call destination. The destructor body and pending callback dispatcher still lack linked definitions.

The traffic interval callers at 0x0077C832 and 0x0077C95A both zero-extend AL after calling 0x0077B380. The jump distance and end callbacks build Lua tables with localID and Distance. The start callback takes a player number.

## Direct targets

The evidence on each target in the function database records caller argument order, receiver layout or stack cleanup. The following addresses identify relocation fields inside the callers.

| Field | Target | Evidence |
| --- | --- | --- |
| 0x008619C0 | 0x00861FB0 | Action ID pointer in, node value at +0x0C out |
| 0x0086B45E | 0x00556F60 | SPID key pointer and 16-byte map node |
| 0x0085D774, 0x0085DA6A | 0x0085D390 | Base destruction resets both interface tables |
| 0x0090837F | 0x00908210 | Matrix result and four arguments agree with 20-byte cleanup |
| 0x00BC5404 | 0x00BC5380 | Destruction before testing the delete flag, count at +0x22 |
| 0x00BBFB54 | 0x00BC1F40 | Interface release at receiver +0x10C |
| 0x0074B562 | 0x00BBEB90 | Two links and a 48-byte sample payload |
| 0x008C94BB, 0x008C94FB | 0x008CAEC0, 0x008CAF30 | Distinct map and list sentinels select the two adapters |
| 0x008DC27E | 0x0074B210 | Shared dynamics snapshot with velocity rows at +0x40 and +0x50 and mask at +0x80 |
| 0x00888A2A | 0x0088A4C0 | Four 0x1C-byte pool descriptors in a 0x70-byte allocator |

Other fields in 0x0085DA60 remain unproven. The shared wrapper slot at +4 reaches 0x008EC3A0, which returns with 12 bytes of stack cleanup. Eight references now use the inherited three-word declaration. The readiness target at 0x004903B0 returns one in AL. Identical code folding leaves argument meanings and individual source identities ambiguous. These slot corrections receive no additional relocation credit.

## Verification scope

The static diagnostic link compiled 627 headers and 271 translation units with 11 warnings and no duplicates. It still reports 1,645 unresolved names across 2,399 file and name pairs, including the fly-to camera reset. The type registry reports 1,046 errors and 2,632 warnings. The undefined behavior audit retains 62 medium and 323 low findings. No runtime behavior was tested.
