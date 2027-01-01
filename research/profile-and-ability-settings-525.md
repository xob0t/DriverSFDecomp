# Pass 525 profile statistics and ability settings

The PC 1.04 gate matched 7,347 functions covering 570,800 bytes. The 167 additions contribute 10,235 bytes and 752 verified relocation sites. Each new function's calls were checked against its original instruction stream. All existing sites retained their target, addend and status.

## Profile statistics

The 60 getters read the statistics block at ProfileManager +0x1BA8, through Engine +0x36C. Six use float fields. The other 54 convert a signed integer directly from memory to single precision. The 51 setters store the result of luaL_checkinteger at 0x005F6BE0 or luaL_checknumber at 0x005F6A90. Both validate argument one. The setters capture the profile pointer before making the Lua call.

The distance getter reads +0x4D0 within the block. The other 59 offsets are now named and checked in the existing 0x2C60-byte layout. The two translation units that include this layout agree on its size and tested offsets.

## Nitro and ram

The playerController slot at Engine +0x688 supplies the receiver for AbilityController::GetNitroSettings and GetRamSettings at 0x007A8070 and 0x007A8090. The player stride is 0x26C. The header uses the engine field ledger's name for this view of the same controller.

The 28 getters select player zero. Each setter first checks that Lua argument one is numeric, then fetches the appropriate settings and converts the value separately for players zero and one. The native setter spans include six bytes of alignment skipped by the branch to the loop. Fourteen new RamAbility field checks cover offsets +0x4C through +0x84, leaving +0x80 opaque.

## Shared declarations and diagnostics

Nine engine views now use g_Engine. All 302 tracked references previously using Engine::s_instance resolve to 0x00FE7228 before and after the change. The diagnostic build also contains 87 references to the old symbol outside that target comparison. The camera headers each gain twenty field checks against the PC ledger.

The paired link has 1,687 unresolved names across 2,451 file and name pairs. The removed Engine::s_instance dependency is offset by the new luaL_checknumber dependency. The relocation audit verifies 7,008 functions and 19,092 of 19,964 sites. It leaves 339 functions unproven with zero failures. The registry still reports 1,058 errors and 2,632 warnings. The UB audit retains 63 medium and 325 low findings.
