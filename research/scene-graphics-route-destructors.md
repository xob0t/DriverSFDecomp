# Scalar helpers identified by their table writes

Pass 369 verifies three previously unproven slot-zero references. The AIRouteGoal copy constructor at 00483E00 and the scene subobject constructor at 00821BB0 gain full verification, adding 61 bytes. The scene destructor at 00820280 still has a failed operand. The derived SubMeshResource table at 00E980B0 still prevents verification of 00BAA380.

The supplied VC9 scalar helpers share a 31-byte pattern. Scanning PC 1.04 executable sections on dsf-build with only the two COFF fields variable gave 67 candidates. Each table address below was established from owner code before reading the corresponding slot. The vptr at +0A selected one candidate in each case. The separate call field at +12 resolved to 00C2875A in all three. No allocator target was used to select the candidates.

* 0081E310 restores 00E30C54, independently established by 00821BB4 and 00820299. The replacement table at 00E30C68 shares this entry.
* 00BAA270 restores 00E980A8. The SubMesh, index and vertex buffer destructors all restore the same graphics base table.
* 00460370 restores 00DD7AF4, independently established at 00483E11. Other users share this table. The AIRouteGoal name describes the supplied object view only. The incompatible ordinary destructor declarations remain separate.

The weak library searches select the corresponding scalar providers in these objects. No original library choice, exclusive class identity, global operator delete resolution or helper match is claimed. The MmDk factory remains excluded because the generated code calls a destructor where the original writes the vptr inline. The traffic promotion table requests a destructor at zero while the independently identified entry 007A0D40 is at +0C. Keep that discrepancy.

Pass 344 reviews 667 and 668 supply the replay scripts and evidence. The independent pass 369 replay reproduced the decoded candidates and all comparison lines, including the separate offline checks on the 317 candidate rows for review 667. The comparison checked both raw relocation inventories, compiler providers, four dependent table references and both owner transitions. All other sites, linker observations and ABI findings remain unchanged.
