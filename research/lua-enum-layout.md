# Bidirectional Lua enum tables

All five Lua units now include [LuaEnumTable.h](../decomp/include/lua/LuaEnumTable.h). The class stores two signed registry references. The former four-byte Chase view omitted the second word. The two existing registration signatures remain distinct because the object files use both entry tags for function and array symbols.

## Size and offsets

The builder called twice from 0063EF20 stores the reverse reference at +4 at 0063EE10 and the forward reference at +0 at 0063EE15. The subsequent stride of eight applies to the input pairs. The reader at 0063ED00 uses +0 and checks for a number. The reverse reader at 0063ED70 uses +4 and checks for a string. The field ledger records both signed references.

Adjacent Atlas objects start at 0123CDD8 and 0123CDE0. The Marker objects at 0123B960, 0123B968 and 0123B970 also require both words. Factory 00496880 clears two words and a separate flag byte at +8 in a twelve-byte holder. Five receivers starting at 0123B334 have four-byte alignment without eight-byte alignment. Together these observations support an eight-byte object with four-byte alignment.

Each input record has a name pointer at +0 and a value at +4. The Marker event array and road direction array both start four bytes past an eight-byte boundary. Profile units store values 5, 3 and 4, and two Marker names map to 4. The array index does not define the value.

## ABI review

Atlas invokes the reverse reader at 006780A3 and 00678191. Both calls pass the state and the numeric key, with ECX supplying the receiver. The provider pops eight bytes. The symbol ledger and campaign correction script now include the missing state argument.

The common class declares both existing Register signatures. Six calls use LuaEnumEntry and seven use ReflectedLuaEnumEntry. Both reach 0063EF20. All 13 sites and their associated data names retain their existing spellings. Neither original overloads nor two distinct native implementations follow from this observation.

The ABI comparison removes only the previous parameter-type uncertainty for LuaEnumTable::Register because both overloads are now visible together. Sharing the definitions removes six duplicate record declarations and five duplicate method declarations. All relocation site records and unresolved references remain unchanged. The layout test checks both record tags, offsets, alignment, signed receiver fields and overload arguments in every unit.

Independent private evidence is in 000F0144/pass185, 000F0202/pass200 and 000F0214/pass206 under build/spike. No missing implementations or runtime observations are assumed.
