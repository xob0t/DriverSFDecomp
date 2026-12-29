# Audio, graphics, vehicle and cutscene ABI review

Pass 373 accepts 54 ledger corrections from pass 346 reviews 669 through 676. Thirteen rows correct the convention. Seven of these also resolve a separate signature finding. The audit gains 52 stack checks by address and two by name for 1,334 total. Uncertain findings fall by 61 to 837.

The name joins are the 16-bit pointer at 00903F60 and the exported StopAll at 00C52380. The latter already specified __cdecl separately. Its abbreviated ledger declaration now includes the namespace, convention and unsigned argument. Both checks use the supplied header declarations. The two UidHashMap erase specializations at 00BAE0D0 and 00BAE1D0 return an iterator via a hidden output pointer. Each pops eight bytes including the explicit iterator argument.

The existing named result, callback and variadic declarations at 00848330, 0084B680, 0084B6D0, 0084B720 and 00903F20 remain intact. Conflicting exports and receiver evidence remain open. No source body, symbol status, relocation identity or unresolved reference changed. Fully verified coverage remains 2,480 functions and 197,126 bytes.