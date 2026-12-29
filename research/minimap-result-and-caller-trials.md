# Pass 285 ? Minimap result declaration and rejected caller changes

The minimap declaration now takes the address of a render target pointer followed by a viewport index. This matches both existing HUD declarations. The minimap unit neither defines nor references this nonvirtual member. Every compiled COFF record, relocation and unresolved reference is unchanged. The audit reports one fewer parameter-count disagreement.

At `0075C650`, the manager is in ECX. The first stack word addresses output storage and the second supplies the viewport index. All normal exits return the output address in EAX and pop eight bytes. Seven direct callers use the stored pointer, including the indexed HUD call at `006D154F` and the zero-index call at `006D6B51`. The two compiled HUD operands at `006D1550` and `006D6B52` retain their existing target and verified status.

This evidence also permits a lowered one-word handle return. The explicit output address follows the interface used by both supplied HUD callers. The minimap service header forward-declares a struct while the HUDs use a class. A future provider will need an exact VC9 decoration check. Neither the target layout nor the handle storage changed.

## Rejected and deferred trials

- Pass 281 tried the pointer declaration for the transition call to `ZapTargetSelector::SetTarget`. The caller at `007C2140` fell to 91.18% with 194 byte differences. The 313-byte result replaced a 320-byte body. Source mapping at the call showed an immediate zero push in place of reserving the slot and writing through its address. The existing handle call remains.
- Pass 283 tried the supplied variadic `CallLuaFunction` declaration in audio, online sessions and scoring. The five affected sites require no optional parameters. All 505 focused and 3,507 integrated checks passed. The name count fell to 2,616, but each of those three files gained an unresolved reference to the variadic decoration. The per-file gate rejected all three. Both decorations remain unresolved.
- The other proposed changes to activity flags, movie opening, control loading, narrow string copying, concatenation, formatting and sine would also introduce unresolved references under different names at existing sites. The wide string and lookup cases involve distinct pointer types. Vehicle dynamics uses incompatible source expressions. These alternatives remain out of the accepted tree.

The private trial evidence is in `build/spike/integration281`, `build/spike/integration283` and `build/spike/integration285`.
