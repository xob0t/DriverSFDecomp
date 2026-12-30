# Pass 483 - Road lanes, route weights and shared rendering state

The focused PC 1.04 gate matched 749 functions across 18 units. The full gate matched 5,267 functions covering 421,889 bytes (10.2471%). The 31 additions contribute 1,144 bytes. All 29 new relocation sites verified, including 23 globals, three calls and three floating-point references.

## Roads

The offset curve occupies the first 12 bytes of a 36-byte lane. The segment ID at +4 addresses the segment table through 0x016DA840. The lane search routines at 0x00907180 and 0x00907280 read the table at 0x016DA810, start indices at +0x0C and counts at +0x22. The two count bytes form one array indexed by direction. Traffic metadata at 0x007691C0 uses the full lane stride. The lane links at 0x016DA848 have separate storage.

The bidirectional search returns 0xFF and clears its direction output when no lane matches. The single-direction predicate at 0x009071D0 requires a Boolean result to reproduce the original branch sequence. The curve accessors and the SPOL UID lookup are compiled separately from their callers. Even a noinline declaration on the latter allowed VC9 to eliminate a singleton reload in 0x005956E0.

## Route weights and presets

The indexed route setter at 0x004126A0 reads four arrays of eight floats. In address order they are tables 2, 0, 3 and 1 at 0x00DD68A4, 0x00DD68C4, 0x00DD68E4 and 0x00DD6904. The constructor at 0x00412970 uses 0x00DD68E8 three times and 0x00DD68C8 once. Matching the identical 250.0 values alone obscured the shared reference. All eight references now verify and four previously failed sites cleared.

The corona renderer and CityState share the level lookup at 0x0122B458. Four indexed operands at 0x005E339C, 0x005E36C5, 0x005E36CC and 0x005E4691 establish the base and stride. The inferred extent of nine entries ends at the separate mode table at 0x0122B47C. The renderer maps its prior level only when leaving mode 1.

## Integration

All 502 headers and 176 units compiled with nine existing warnings and no duplicate definitions. Unresolved externals fell from 1,996 to 1,972 names and from 2,756 to 2,731 file/name pairs. The link remains incomplete. The two garage setters stayed in scratch because unifying the competing service names changed the unresolved COMDAT sites in either the Lua wrapper or service teardown.

The verifier covers 4,554 functions and 349,697 bytes. Of 15,005 sites, 540 still fail. The raw report has 337 unproven and 376 failed functions. Dashboard classification gives 319 unproven and 394 failed. Type registry errors fell by three to 1,240 and warnings by six to 2,671. ABI findings remain at 39 confirmed and 1,110 uncertain. The undefined behaviour audit remains at 83 medium and 282 low. All 285 size boundaries, 171 steering rows and 18 pointer reviews passed.

Private evidence is in build/spike/integration483/trial06/ and build/spike/integration483/. The two runs agree on relocations, ABI, types and undefined behaviour. The paired link reports agree after normalization of timings and anonymous identifiers.
