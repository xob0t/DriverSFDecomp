# Camera, replay and dispatch declarations

Pass 383 incorporates 62 ABI corrections from pass 356 reviews 699 through 708. The cutscene effect at 0082B7E0 has both a convention and a placeholder finding. The audit clears 63 uncertain findings, preserves five camera stack checks and adds 55 address and two name checks for 1,477 total. The name checks cover the road search at 007B09C0 and vector selector at 004085D0.

A new safe consolidation candidate appears for Hash_ComputeCrc32. PipCivilianTraffic.h, GraphicsManagerCore.h and UiFontDialog.h already declare the same pointer to const bytes and two unsigned words. The ledger correction at 00BA6DE0 removes the previous disagreement. The original loop reads bytes and returns the seed or updated result. All three declarations remain intact.

The GEBI functions return consumed handles. Both garage constructor callers discard EAX, as do the reviewed road tracker callers. The consumed route-filter and audio default constructor results remain intact. Conflicts remain at 0074F760, 00771570, 007A5560, 0050F520, 0069A1A0, 0086A400, 005C27A0, 005E47A0 and 00BAB930.

Relocation identities, fully verified coverage, UB findings and unresolved references are unchanged.