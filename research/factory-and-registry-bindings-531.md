# Pass 531 factory and Lua registry bindings

Static analysis of PC 1.04 added 33 exact functions spanning 1,809 bytes. All 117 new relocation fields verified. Six earlier fields moved from unproven to verified. Every earlier effective address and addend stayed the same.

## Factory calls

At 0x0086A360 the caller supplies storage followed by the class ID. The function forwards the storage, the table pointer and the ID to 0x0086A2A0, then returns the original storage address in EAX. The slot helper indexes a four-byte function pointer array and passes the address of a temporary to the selected creator. It copies one word from the returned address into the caller's storage. The service entry at 0x0086A4C0 uses the same helper. The writer at 0x0086A280 stores one function pointer at the given index.

This accounts for the explicit output pointer in the machine-level signatures in the symbol ledger. The matched C++ represents that argument as VC9 hidden return storage for ClassFactoryHandle. Both creator helpers now accept the first element of the array so service and class callers can use their own bounds. Their decorated names changed while their 16-byte and 30-byte bodies stayed exact. The 32 existing references to the factory now use one declaration. Separate scopes for the two calls at 0x006C2D3A and 0x006C2D65 allow the compiler to reuse the return slot.

| Table | Initializer | List node | Storage | Cache |
| --- | --- | --- | --- | --- |
| Pool specifications | 0x00869A10 | 0x01447FEC | 0x01447FF4 | 0x01448BFC |
| Class creators | 0x0086A2C0 | 0x01448C00 | 0x01448C08 | 0x01449050 |
| Service creators | 0x0086A420 | 0x01449054 | 0x0144905C | 0x01449848 |

The specification count is at storage +0xC00. The separate pool table cache occupies 0x01448BF8. The other two initializers clear 0x112 and 0x1FB words respectively. Each eight-byte registration node holds its callback and the previous list head. The callbacks test the cache and invoke the initializer only when it is empty. The class and service initializers remain unresolved because the current candidates differ in instruction order.

## Lua registry

The 13 calls to 0x0063EF20 use eight-byte name and value pairs. The two former array declarations have identical layout and share one registration target. The builder at 0x0063EDE0 creates a reverse table followed by a forward table when called from Register. The lookup at 0x0063ED00 pops the numeric result. The reverse lookup at 0x0063ED70 retains the string on the Lua stack. All callback users now pass a lua_State pointer. The vector read and write variants share signatures and original targets at 0x006012F0 and 0x006013C0.

Independent inspection of the API entries established the following external bindings. No external library implementation was added to the native match count.

| Target | Evidence |
| --- | --- |
| 0x005E9360 | Shifts successive eight-byte slots over the selected slot and decrements top. |
| 0x005ED9B0 | Uses the key at top minus eight and writes the lookup result back over the key. |
| 0x005ED7A0 | Rejects absent indices and compares two slots without passing the state to 0x005EB8F0. |
| 0x005ED7E0 | Checks tags and passes the state and both slots to 0x005ED430. |
| 0x005F2520 | Replaces the indexed value, handles the environment index separately and pops a slot at 0x005F25C9. |

The previous unproven fields were at 0x005E8974, 0x00662334, 0x008F631F, 0x0048C9FA, 0x0048CAF3 and 0x0048CBE0.

## Limits

Both towing accessors copy the pointer at +0x58 into the supplied storage and return that storage address. A source-level handle return could also account for this sequence. The current spelling describes the observable ABI. The scene model view retains opaque list storage through +0x53F and locates the count at +0x540. The shared layout tests check the factory sizes, cutscene vehicle offsets, mutable dynamics handle, towing interface, quad storage and enum registration types.

The diagnostic link still has 1,662 unresolved names. The static comparison does not establish a fully linked image or runtime behavior.
