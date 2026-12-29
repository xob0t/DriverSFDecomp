# D3D9 wrapper and device field

The two TU-35 records formerly shared one name. The struct symbol `?g_D3D9Device@@3UD3D9Device@@A` belongs at 019B0CD0. All 17 references from the two graphics units use that address as the receiver with zero addend. The constructor at 00BB1F20 clears two distinct words. The layout ledger places the factory at offset zero and the device at +4.

The dsf-build capture in `build/spike/000F0261/pass228` found 150 immediate ECX setups for the wrapper. All six literal references to 019B0CD4 load a full word. The call at 00BB02E9 writes its CreateDevice result into the second word. The code at 00BB030A reads it for GetDeviceCaps. The release sequence at 00BB1566 through 00BB1575 clears that same field. Two copies into resources alone do not establish the old flag hypothesis.

`g_D3D9Device_device` is a descriptive ledger key derived from the existing field name. It adds no storage and has no independent COFF spelling. Preserve the original pointer type, provenance, runtime evidence and historical flag alias. Reconcile the wrapper name after merging shards so that neither input order restores the ambiguity. The regression tests cover both orders, unrelated records and independent names.

The comparison against integration231 checks every field identity. Only the 17 ambiguous wrapper references acquire global evidence. Five functions have no remaining blockers. The other six owners retain independent dependencies. No ABI or linker finding is cleared by this naming change.
