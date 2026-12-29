# Lua stack and binding evidence for PC 1.04

The static checks use the image identified in builds/pc-1.04.json on dsf-build. The unmeasured callers below are independent of the measured relocation destinations. The earlier free-text annotations alone were insufficient to disambiguate the helpers.

## State and calls

The index resolver at 0x005E91C0 uses eight-byte slots, with top at L+8 and base at L+12. The tag dword at slot+4 selects a name in the table at 0x00DE71F0. The type error routine at 0x005F67C0 reads that tag. The null path in pushstring at 0x005F2DD0 writes tag zero and advances top by eight. Setfield at 0x005EF6D0 consumes one slot.

- **lua_pushnil** at 0x005E9600 takes one state pointer, writes only tag zero at top+4, advances top by eight and returns with caller cleanup. The getSNVFromGameVehicle binding at 0x0061C1C0 takes the failure path through 0x0061C234 and reports one result. ExplosionReflection_Unregister at 0x0063FFF0 uses this helper twice before setfield. The 19-byte body and the discarded result agree with the supplied void declaration.
- **lua_tonumber** at 0x005ED880 takes a state and index. Its 84-byte body uses the index resolver, loads tag 3 as a float, converts tag 4 through 0x005EB950, and returns floating zero on failure. The registered base tonumber function at 0x005F6E60 calls it at 0x005F6EF8 and stores ST(0) as a number. The zoomBlurCentreX binding at 0x00608460 stores ST(0) directly to a float. The density wrapper at 0x0060A5A0 performs its own integer conversion.
- The checked helper at 0x005F6A90 raises argument errors. The particle setters at 0x0061E797 and 0x00624407 pass index 2 to the unchecked converter. The checked userdata argument is index 1. The predicate at 0x005ED760 takes a state and index and returns 0 or 1. Its imported pointer signature remains disputed and unchanged.

## Reflected tables

The 26 module table names in pass 175 use a confirmed global, a confirmed registration record and a separate scan of reflected 16-byte entries in bindings/lua.jsonl. For each added name, select the table VA from the global, check registration_va against its owner, and find the binding whose entry VA equals the table start. Each global records the first binding and registration address. The module declaration and the registration destination distinguish method and property roles. The scan's role label alone is insufficient. Marker tables and alias-name slots are outside this check.

## Other checks in this batch

The two 256-byte visibility arrays agree with the exported ShiftSectorVisibility labels and the initializer at 0x00581430. Exclude the pointer and the larger mask vector. The four projection builders pass a stack receiver and 16 float words to 0x005C27A0, then discard 0x44 bytes. Its inner setter uses ECX. The AI vector method at 0x0040A480 takes only the result object in ECX. The stack cleanup in Normalized3Copy belongs to its outer call.
