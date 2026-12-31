# Pass 498 ? Trailer paths, grid cells and named resources

The private PC 1.04 build gained 44 exact functions and 664 bytes. The focused gate matched all 293 functions across four affected translation units. All 5,935 tracked functions match, covering 488,634 native bytes. The 44 additions use measured SIZE boundaries. Indexed coverage remains 5,626 functions and 473,160 bytes.

## Native evidence

- Factories 0x008ED310 and 0x008ED360 install the 96-sample and 20-sample trailer tables at 0x00E3ABE8 and 0x00E3AC30. The buffers share a 32-byte sample layout. The fourth lane of the position vector stores relative time. The end-time methods require a nonempty buffer and the sample getters require a valid index. Both interval setters compute a reciprocal and reference 1.0f at 0x00DD6414. Splitting the vectors into triples and scalars reproduced the code but disagreed with the field registry. Using the recorded vectors eliminated those conflicts.
- At 0x0059BB9F and 0x0059E1D6 the grid cell receives table 0x00DE4A80. Eleven methods expose the entity ID, load time, backing state, flag at +0x49 and presence of the package and model.
- The resource factory at 0x006C9C50 installs table 0x00E18FC0. Thirteen named overrides now forward the owner to the next virtual slot. The unused second argument accounts for RET 8. The font, sprite and two mesh wrappers remain in scratch because their native provider slots allocate game-specific objects. Their current header implementations return null.

## Data and relocation checks

The visibility initializer at 0x00581430 passes 0x012221F0 as the resize receiver and uses the same address for the all-ones fill and both pointer assignments. The first 256 bytes and the size at +0x100 start at zero. The zero mask at 0x01222040 has separate storage. Replacing the duplicate mask declaration with the buffer's data member and defining both buffers resolved three external names.

AMBV and HINF store 0x00DE43D0 at provider +8. The read-only pair contains signed displacements -8 and +8. The AMBV compiler table has the identical eight-byte payload. The HINF provider now uses the typed pair directly, resolving one more external name. CPRT at 0x00DD9FCC uses -8 and +0x618 and remains distinct.

All 44 new functions and both new float references verify. The three previously unproven references at 0x0048E79E, 0x0058143C and 0x0058615E now verify. Of 15,551 sites, 14,282 verify, 970 are unproven and 299 fail. Linking remains incomplete with 1,812 unresolved names, 2,526 file/name pairs and 22 matched-address mismatches. All 534 headers and 176 translation units compile with nine warnings and no duplicates. The ABI, type registry and undefined behavior finding counts are unchanged.

Local evidence is in `build/spike/integration498/`. The remote captures are `anchors.json`, `storage.json` and `ambv.json`. The accepted isolated build is `trial03/paired/`.
