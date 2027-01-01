# Pass 527 progression flags and minimap queries

The 55 new native functions cover 4,624 bytes. All 308 new relocation sites verified. The total is 7,449 byte matches over 579,397 bytes, with 7,196 functions relocation-verified and 253 still unproven. No existing site changed target or verification status.

## Shared progression layout

The Lua profile view now includes the same 0x1A58-byte progression class as the profile implementation. Both use the constructor at 0x00508760. The Lua receiver is ProfileManager +0x14C, which is the active profile blob at +0xA4 plus the progression block at +0xA8. A shared layout test compares the seven ID and flag arrays in both translation units.

The 29 Lua wrappers comprise 21 flag tests and eight updates. Each captures the profile manager before checking the ID at stack index one. Slot searches at 0x005080C0 and 0x005084D0 walk the mission and collectable arrays. They prefer an existing ID and otherwise claim the first free entry. As in the existing vehicle search, callers must supply an existing ID or have a free slot. The setters at 0x00508150 and 0x00508560 call these searches. The dare setter at 0x005082A0 has the search in its body. The collectable test at 0x00508510 returns false when no entry matches.

## Shift bounds

The bit argument must be below 32. The audit flags seven new low-severity shifts across the four flag methods. Explicitly masking the count produced an extra AND instruction in VC9. The audit retains these findings. All new Lua callers use constant indices from 0 to 4.

Of 135 native direct calls across twelve flag methods, 133 use constants in the range 0 to 6. At 0x005089B1 the vehicle setter forwards its bit argument. Its six identified callers pass 0, 2, 1, 2, 2 and 1 at 0x00678DDE, 0x00678DEA, 0x00678E87, 0x00678F24, 0x0070FE28 and 0x00710FA6 respectively.

At 0x0067982E the dare setter receives the result of the lookup at 0x00679815. That lookup uses 0x0123CF20, registered from the three entries at 0x00E0E060. Their integer values are 5, 3 and 4. This accounts for normal registered values. A modified Lua table or an indirect caller could still violate the precondition.

## Minimap and verification

The 20 minimap queries use viewport zero unless argument one exists and is numeric. Each reads the manager at Engine +0x760 and returns one number. All spans end after 109 bytes.

The diagnostic link has 1,683 unresolved names. Sharing the progression constructor retired one spelling. The two additional file and name pairs come from lua_pushboolean and lua_pushnumber. The registry still reports 1,058 errors and 2,632 warnings. The UB audit has 63 medium and 332 low findings, with no high or critical findings.
