# Pass 506 ? Road atlas and render targets

The focused gate verified 753 functions across 14 translation units. The full gate verified 6,200 functions covering 493,074 bytes. All 49 additions matched individually on dsf-build and contributed 905 bytes. Their 34 global references verified. Six string definitions and the evidence-board constructor removed seven unresolved names. The link still fails with 1,782 unresolved names across 2,493 file/name pairs, including 22 matched-address mismatches.

## Road atlas

The 35 road methods use the same two endpoint and direction indices as the existing atlas fields. The grid first fetches a 16-bit road index and then selects a 52-byte segment. The loader at 0x009075C4 checks the overlap count at +0x32 and takes the starting index at +0x30. The loop uses eight-byte entries at the base held in 0x016DA824. Its call to 0x0090FEF0 stores the supplied segment base in 0x016DA878. At 0x0090FF00 the target ID at link +4 selects a segment from this base. The junction link setter shares the 0x016DA834 definition with the audio bridge. Defining it again in the traffic unit caused a duplicate in the third trial.

The sidewalk path at 0x009075A1 selects 28-byte records and calls 0x0090F0E0. That routine passes the original receiver to 0x0090B8F0 for offset curve fixup. The first link index at +0xC follows the 12-byte curve. The two corner accessors return null for 0xFFFF. Their first trial reversed the registers in the comparison. Keeping the sentinel on the left produced the original VC9 instruction order.

## Other methods

The three render getters copy the four-byte target through caller storage like the primary getter at 0x00697C80. The calls at 0x006C003D, 0x006C017F and 0x006C02C1 consume those copies. The release routine at 0x00698560 passes the addresses of all four fields to 0x00BAB850. The separate viewport setter returns the old signed index. The garage accessors keep offset-based names where semantics remain uncertain. The music lifecycle clears three flag bytes and toggles the first one. Vehicle damage uses a fixed-size zone copy and separate variant and overall damage fields.

The constructor at 0x00842ED0 initializes three words and copies the invalid board index. Keeping it beside the destructor preserved the call from 0x00792F90. In the earlier combined trial VC9 inlined the constructor into that caller.

## Data and holds

The original pointer slots at 0x00F04CF0, 0x00F28AA4, 0x00F28AAC, 0x00F0F934, 0x00F11B74 and 0x00F11B7C provide the controls filename, two replay paths, spool table name and two UI prefixes. The decoded strings are recorded in `build/spike/integration506/names.json`.

The part-state setter at 0x008E5F40 matched individually but introduced an unresolved shift-helper call and two shift-range warnings. It stays in scratch. The control-set loader at 0x005024A0 writes AL on both paths. Reconciling the conflicting return declarations still requires a linkable provider. The accepted trial is in `build/spike/integration506/trial04/`. The live comparison and original evidence are in `build/spike/integration506/`.
