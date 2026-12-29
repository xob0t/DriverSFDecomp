# Resource registration and external call evidence

Pass 187 adds 24 independently identified function entries and two caller labels. The ledger gives each exact constructor destination, registration call, primary table write and paired destructor. None of these records provides a linker definition.

## Resource registrations

Check the PC 1.04 image on dsf-build using the pass 182 evidence for 000F0130 and 000F0131. The switch at 006C9700 dispatches single-object requests by index. Index 0 is the font path. For indices 1 through 16, use the separate named registrations in 00AE3D30. Each constructs on the stack with a null owner, reads the primary table through EAX, destroys that storage and records size. The RTTI and table writers must agree. Lines precedes Sound in the switch, and SpecialTexture comes last. Ordering by function address would give incorrect names.

The 16 factory transfers are E9 branches. Their successful paths preserve the owner word and give ECX the new object. The constructors return the receiver and pop four bytes. Some go through intermediate zero-offset bases. The caller views do not establish a complete hierarchy. Preserve the factory calling convention discrepancy and allocator failures. No probe-mode or array constructor gets a label.

The IResBase constructor stores the owner at +C. Font data occupies the last eight bytes at +2C in the 34h allocation. Independent GameResFont cleanup and the RTTI-backed base wrapper corroborate the member and base teardown order. The same member cleanup also occurs on a texture at +18. The separate texture base has its own table and teardown path. See pass 180 report 000F0115. These names describe observed uses only.

## Other calls and exclusions

* The outside shape initializations use both 70h and 610h buffers. Only the first 10h bytes are the initialized header. Keep the unrelated collision classification getter open because its byte declaration truncates the original result.
* The two gameplay thunks use the zero-offset tracker prefix. Their outside callers independently pass a collision type and event address or a single ability index. Preserve both thunk addresses and leave the event type open.
* Lua userdata tests both tags 2 and 7. The setter uses the top two slots and supports __newindex. Preserve both linkage spellings. The distinct equality path through 005ED430 can invoke __eq. Leave all three disputed C++ raw equality calls and both failed C controls unchanged.

The additional evidence is in pass 185 directories 000F0133 through 000F0135. Compare the pass 186 and 187 reports by complete relocation identity after the focused and integrated gates. Exactly 36 zero-addend REL32 fields in 30 callers changed from unproven to verified. All 908 failed fields remain.
