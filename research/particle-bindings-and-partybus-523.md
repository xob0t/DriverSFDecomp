# Pass 523 particle properties, PartyBus and native bindings

The PC 1.04 landing gate matched 7,050 functions over 550,930 bytes. The 97 additions contribute 13,867 bytes and 687 verified relocation observations. All 6,598 previously verified functions retained their status. Sixteen older functions gained verification, bringing the total to 6,711 verified, 339 unproven and zero failed.

## Particle properties

The 76 new accessors use a 0x490-byte descriptor. The 26 vector setters read argument two through lua_tovector at 0x006012F0. They copy the components from LuaVec4f into Vec4f, check the userdata again and call ApplySlotDesc at 0x0061D340. Ten vector getters use lua_pushvector at 0x006013C0. The other 40 accessors cover integers, floats and blend strings. Only the collision setter in this group normalizes an integer to zero or one.

The two blend parsers default to Add and Source Alpha respectively. Factor 13 has an asymmetric spelling. The parser accepts "Inverse Constant Colour" while the formatter emits "Inverse Contant Colour". Both strings match their own native references. The formatter spans include five and fifteen switch entries, with all twenty branches calling Str_CopySafe at 0x00903B70. Out-of-range indices leave the output buffer untouched. The Lua callers assume valid indices.

The pool removal helper checks the selected handle before passing its address to 0x0040A310. The three Lua entries at 0x0061E6F0, 0x0061E700 and 0x0061E720 return zero, clear all 64 slots through that helper, or remove a single checked slot. The first entry is the registered debug position callback and does no work in this build.

## Native methods and storage

Nine PartyBus methods, three radius callbacks and the loading hint handler account for the other thirteen additions. Menu call sites supply the PartyBus manager in ECX. For example, 0x007034F8 passes the manager from engine offset +0x3AC and one stack argument. The mission result request at 0x007044B3 has four stack arguments and the callee ends in ret 16. The ledger records the corrected member signatures and the individual callers.

| Native storage | Initial value | Purpose |
| --- | --- | --- |
| 0x00F3CFF8 | 0x13E0 | Physics vehicle stride |
| 0x00F3F254 | 0x13E0 | Vehicle dynamics stride |
| 0x00F3EE34 | 0x49C0 | Vehicle specification stride |
| 0x00F3CFE8 | 1 | Replay camera non-bumper flag |
| 0x01D46B38 | Zero-filled | Render state bag handle |
| 0x01D46B3C | Zero-filled | Sampler state bag handle |

Each symbol has one external definition outside COMDAT. The first four initializers agree with the PC image. The two pointer slots lie in the zero-filled portion of the data section. Seven references verify. The selected translation units own the corresponding pool setup, replay mode or shutdown code.

## Verification and open work

The TrafficSpooler and Spawn factories install concrete tables with the same bind slot as their respective base tables. The constructors, module names, alias storage and stack cleanup corroborate both targets. Spawn now uses a single base type. Its generated deleting destructor binding remains unproven. The other call corrections cover five linked map variants, three linked constructor or destructor names, the file slot table constructor and the seeded random generator.

The two low-level AI managers each store 24 pointers starting at +4 and a separate count at +0x64. Checking those fields across both translation units removed three registry errors. The registry still reports 1,074 errors and 2,632 warnings. The UB audit has 63 medium and 325 low findings, with no high or critical findings. The three new low findings identify the two switch tables and the three-byte debug callback.

The diagnostic link still has 1,694 unresolved names. New dependencies are RadiusCallbackEntry::EvaluateTargets, RadiusCallbackEntry::Release, LoadingHintScreenBase::RequestHint and ParticleSystem_StopEffectHandle. The five-byte CutsceneEffectTrack::Activate jump was excluded because the boundary checker rejected the external tail evidence. The attempted radius release body reordered a comparison and was excluded as well.
