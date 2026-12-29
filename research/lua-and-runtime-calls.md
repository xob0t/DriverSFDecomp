# Lua and runtime call evidence

Pass 215 identifies 18 zero-addend REL32 fields for 16 names in eleven translation units. The evidence applies to the project calls. The new labels do not supply linkable definitions.

## Lua

The nine library entries at 00DE6C30 feed 00602060. Independent math and vector openers use luaI_openlib. Vehicle position at 00650696 supplies a vector through the wrapper for 00601500. The indexed setter checks the slot before writing four floats. The six outside callers of 006013F0 include viewport and minimap transformations. That entry creates 64 bytes of userdata and copies sixteen floats. Four outside calls to 005EF5F0 test the full matrix predicate result. The string length and substitution paths consume the optional size and the returned string from 005F69C0.

The single caller of 005F2520 passes -2. The provider copies the top value into the selected slot and pops it. This agrees with replacement, and the observed index masks the distinction from removal. No lua_remove entry was added. Empty hook and loader stubs also remain on hold.

## Other calls

- 00964E20 supplies a nullable pointer to the separate users at 004A9149 and 004A9179. No argument was observed. Zero-argument cleanup alone cannot establish the original convention. 00926260 uses both mutex methods. They pass their receiver's first field to the corresponding critical section functions.
- The two-argument shape lookup at 00BD2230 has independent callers at 0088CAAC and 00BD59A8. Its result feeds the chassis pointer. The fixed-array erase at 008F8CF0 and keyed insertion at 007EE0F0 both write the result iterator and return its destination. Their call shapes do not establish other containers' payload types.
- The original export at ordinal 142 and the archived StopAll reference agree on the complete decorated name. Other SDK entries with enum or integer spelling differences remain open.
- 0082CE70 returns a byte and conditionally writes signed clock ticks. A traffic transition can succeed without an output write. The spool predicate at 0059C5A0 compares a package state to five and returns in AL.
- 00BAF160 takes two floats and updates the view dimensions. 007629C0 consumes two opaque pointers and walks the marker list. Its decoded return is at 00762E11. The 1,108-byte contiguous extent differs from the 1,097-byte export. No size override was changed.

Private replays are under build/spike in pass206 folder 000F0218, pass208 folders 000F0219 and 000F0222 through 000F0224, pass210 folders 000F0226 and 000F0227, and pass212 folders 000F0229 and 000F0230. The comparison from pass 213 to 215 covers every operand and retains all prior failures.
