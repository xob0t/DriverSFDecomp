# Call signatures and receivers

Pass 229 corrects ten machine-level prototypes and adds twelve project aliases for fourteen original calls. The edits retain all earlier evidence. The new observations supersede contradictory argument and return descriptions. Explicit result pointers describe VC9 lowering and do not determine original typedefs.

- At 0040A720 both exits pop the index. All 49 callers supply the same ECX address. This supports the project member convention even though the callee does not inspect ECX. The three global references to that address still need a storage layout.
- The assignment at 007F5D70 returns its destination after copying both maps. At 008CEEF0 the parent is written into a one-word slot and the returned address is dereferenced by seven consumers. At 008015D0 the second argument points to ten chaser slots followed by a count. The next routine reads the count at +28 hex. The earlier description of a single chaser does not apply.
- String erase returns its receiver. The checked iterator constructor leaves its receiver in EAX. The full VC9 names distinguish the offset/count overload and the const iterator from the range overload and the mutable wrapper.
- The animation facade at engine +4C uses the rig bank. Clip lookup uses the pool at +48 and returns a result slot that 00829449 dereferences. No claim is made about interchangeable bank types.
- Five callers supply a graphics receiver for the settings writer. Device arena setup and shutdown take the wrapper at 019B0CD0. Its inner pointer and the wrapper still have a naming conflict.
- The group acquisition path takes a slot address and returns the selected group. The callee of its forwarding call ignores the argument. No write through this address is inferred. The leave callback passes a level address that 007C40EA dereferences.

The comparison against integration227 accounts for every alias and signature edit and preserves all prior failures. The shared copy routine, the conflicting async release entries and the two partition helpers remain open. Private evidence is under build/spike in pass216 folders 000F0244 and 000F0247 and pass220 folders 000F0257 through 000F0260.
