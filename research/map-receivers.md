# Map receivers and return values on PC 1.04

Pass 176 updates three signatures in symbols/functions.jsonl. These describe the calling contract used by the supplied declarations. No caller, original extent, imported name, status or code changed.

## Player analysis

The engine points to PlayerAnalysis at +0x6EC. Its channels_map field starts at +0xC0 and has the ledger type dsf_FixedPoolMap256_Cap4. The constructor at 0x007F5AE8 places pool storage at owner+0xCC and the sentinel at +0x4CC. The wrappers pass the map address in ECX. The routine at 0x007F5FA0 forwards this address unchanged to 0x008267A0, which looks for the sentinel at map+0x40C. The miss path at 0x007F5F30 advances by 0x100 and constructs a 0xF4-byte channel after links and key. Both paths return node+12 and pop the address of the signed key.

Keep the pointer spelling for the references in this ledger signature. The source continues to use a reference-returning subscript on FixedKeyedMap. The map's used prefix ends at +0x414. A trailing pad in the source leaves the full size unresolved.

## Resource lookup

The map in GraphicsResourceMgr.h has 32,768 buckets and 24-byte nodes. Insertion writes three payload words at node+12. At 0x00BAEE00 the two UID words select a bucket and are both compared. Lookup follows node+8, returns zero on a miss, and adds 12 on a hit at 0x00BAEE3E. Replace and UnregisterRef use the holder and chain at offsets 0 and 8 of this result. Interpreting it as a node would instead access the UID and link.

Both exits pop eight bytes. FindTyped forwards exactly those two words. The supplied uint64_t UID and mutable ResourceSlotNode pointer express this contract. The import used an ellipsis and returned a node pointer. The machine alone does not distinguish two words from a single UID argument. Other resource pools and slot types remain separate.

## Matrix transform

At 0x00408F70 ECX identifies the matrix, followed by output and input pointers on the stack. EAX takes the output address at 0x00408FF4. The stores to all four lanes preserve it through ret 8. The bounds path at 0x00BA13B0 reads four results through EAX using hidden output storage. The blast-cloud path at 0x0051D3E0 uses an explicit output pointer. The old void result omitted a value consumed by both callers.

## Lua table access

The wrappers share a stack index resolver at 0x005E91C0. Independent callers outside the matched set distinguish their behavior.

- TaskSystem_IsVehicleInCoolDown at 0x00627720 supplies a key at top minus eight. The gettable wrapper passes that slot as both key and result. The old rawgeti annotation on RadiusCallbackSpec_Equals describes a two-argument gettable sequence.
- BillboardManager_Update at 0x0081DBB0 and controller lookup at 0x0060BC30 pass a registry index and a third integer to rawgeti. The helper probes array or hash without metatable dispatch and pushes one slot.
- The controller loop at 0x0060BC64 and the AI readers test the return of next. Success pushes a value alongside the next key. Exhaustion removes the key.
- OutdoorCharacter_TriggerEvent at 0x0060AD5B and 0x0060AD6E tests string convertibility before tolstring. Tags 3 and 4 pass. GameVehicleResource.position at 0x0065064E and 0x0065065D distinguishes a generic userdata check from the vector metatable check using 0x00F0AD74.

C and C++ linkage variants keep their separate linker requirements. The replay engine spelling applies to the static initializer with a platform-host prefix at +0x1C. The cache pointer and competing cached wrappers remain unproven.
