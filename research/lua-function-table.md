# Lua function registration on PC 1.04

The earlier [link review](link-internal.md) identified an arity discrepancy for 0063EB80. Both the ledger and its phase 2 generator had the same three explicit parameters. The existing C++ call takes two and agrees with the provider.

## Evidence

ECX is saved in EBP. The first incoming stack word becomes the state passed to lua_createtable at 0063EB8D. The second is a nullable array of reflected entries. With two saved registers and three pending arguments, the read at 0063EB92 accesses entry ESP +8. The provider steps by 16, reads the name at +0 and upvalue keys at +8, and terminates on a null callback at +4. The [reference layout](../types/include/LuaReflection.h) also records the docstring at +12. The registrar does not read it. All paths store the luaL_ref result through EBP at 0063EC08 and return with ret 8 at 0063EC0D.

The independent reader at 0063EC30 passes the first receiver word to lua_rawgeti. The lookup uses a signed key. The unref path at 0063EC10 also tests a signed reference, though no direct caller was found. All 108 observed direct Call sites use receivers also passed to Register. Of 300 direct registrations in 100 routines, 210 in 70 routines are outside the mapped set. They agree on the two arguments. No explicit return use was found and 58 outside routines can leave EAX intact. The existing void declaration is compatible. Original return spelling and const qualification remain open.

## Scope

All five modules share [ReflectedLuaEntry](../decomp/include/lua/ReflectedLuaEntry.h). Three use the shared [LuaFunctionTable](../decomp/include/lua/LuaFunctionTable.h) with a signed reference. The layout test checks every shared view. The 90 REL32 calls in 30 owners identify one registrar. This yields no whole-function gain.

The pass 201 trial renamed 24 early zero stores in the race and spawn modules. It passed byte checks but would describe two storage locations as one. For example OnlineRaceManager clears 0123CB48 and 0123CBD0 before using 0123CBD4 and 0123CBD8 as receivers. CameraSystem at 006128EE stores entry lists separately from its receivers. None of the 24 early destinations belongs to the 297 observed registration addresses. Pass 203 leaves both older pointer declarations and all stores untouched pending separate storage declarations and linkage evidence. The [conflicts](link-binding-failures.md) remain visible. No storage aliases or providers were added.

Private evidence is under build/spike/000F0076/pass167 and build/spike/000F0194/pass200. The latter replay joins the checked PE observations to the archived operand addresses. Pass 203 compares all 13,978 fields with pass 199, including each owner, offset, spelling, addend and target. Only the 90 registrar call verdicts and their evidence change. The linker still lacks a definition.
