# Pass 505 ? Selection, vehicle and audio settings

The eight affected translation units passed the focused gate with 505 matches. The full gate matched 6,151 functions covering 492,169 bytes. The 33 new methods cover 507 bytes and have no body relocations. For each method the dsf-build check decoded the native body, verified its direct call target and checked for padding after the return.

## Player selection and map markers

The player stride is 0xEE4. The two wrappers at 0x007ADF10 and 0x007ADF30 select a player before accessing the same float at +0x508. This is +0xB4 within the visual controller, which starts at +0x454. Its purpose remains unknown. The missile and aerial scale setters call separate methods at 0x007CC310, 0x007CC330 and 0x007CC350. The flag at visual +0xD1 also retains a position-based name. Both attack declarations agree on state +0x84, warning mode +0xD5 and target +0x17C. The target getter uses the existing four-byte GameVehicleHandle.

The call at 0x006161D1 passes the address of two words to the highlighted gadget setter. It copies them into the existing 64-bit ID. The two adjacent floats hold scale and vertical offset. Viewport-indexed candidates stay in scratch because the inspected callers can forward an unchecked index.

## Vehicle and audio

The shader accessor addresses the embedded parameter block. Two masks return normalized bits in EAX. The render and pulse getters copy the component pointer into caller storage and return that address. The trail getter uses the existing handle type. These declarations model the observed calling convention. The original source spelling of a hidden result versus an explicit output argument remains uncertain.

The audio headers share one transition service declaration across the three zap users. Two existing destructor declarations now live with the music and environment fields. The pass-by loop clears just the vehicle pointer of each of eight slots. The first trial reversed the immediate-zero comparison and EAX-zeroing sequences for two predicates. The line mappings at 0x00543C80 and 0x0054B170 support bool8_t for the chapter test and bool for the zap-back test in VC9. All twelve audio methods matched in the second trial.

## Data definitions

The original image supplied 168 action names in order from 0x00F049A0 and three control-set paths from 0x00F04CE4. The pointers at 0x00F2ED24 and 0x00F2ED28 select the zap namespace and level-reached callback. At 0x0088D067 the formatter passes a 260-byte capacity for 0x00F3EE58. The original buffer contains the vehicle path followed by zero fill. The caliper load at 0x008A3D50 uses 0x00F3EE88 as an indexed displacement. IDs 0x9B through 0xA2 read the eight words starting at 0x00F3F0F4, beyond the buffer.

The first combined input-table trial made VC9 insert alignment padding after the single axis placeholder. The verifier then treated the extra word as part of the placeholder. Defining the 168-entry action table before the placeholder preserves both COFF extents. The environment ledger records the separate active bytes, environment IDs and volumes written at 0x0054CE2A through 0x0054CE31 and 0x0054CDE4 through 0x0054CDF1.

These five definitions remove five unresolved names. Linking still fails with 1,789 names, 2,500 file/name pairs and 22 matched-address mismatches. Isolated and live audit reports agree. Native checks and the accepted trial are under `build/spike/integration505/` and `build/spike/integration505/trial04/`.
