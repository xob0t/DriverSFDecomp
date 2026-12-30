# Pass 454 | Input IDs, package limits and character upgrades

The seven definitions add 271 bytes. Four unresolved names now have providers. The three other definitions serve as callees in the same batch. The standalone and paired comparisons found no new unresolved references.

## Input routing

The profile reads device slot 3 at 0x0050472D and 0x0050474F. The manager methods accept the existing 32-bit argument and select the low 16 bits. Type 1 selects DirectInput. Other device types return zero. The two calls to the ID getters at 0x00850A06 and 0x00850A46 target 0x00854550 and 0x00854560.

The input manager has four routes and one embedded joystick. The rescan at 0x00852D00 zeroes the count and enumerates controllers. The callback at 0x008513F0 skips XInput and failed opens. It increments the count after success and continues only while that count is below one (TU-25_p02.c lines 2094 to 2104). Rescan then publishes route 3 with index zero. The getters rely on a valid route and this initialization invariant.

## Package capacity

The three garage sites at 0x006C338C, 0x006C33EC and 0x006C3466 use package 12 of 14 and bucket zero of four. The provider checks state 2 before accessing the package. The field at offset 0x6FD90 uses the ledger's unsigned type. The separate getter preserves the call at 0x0059C5E0 and zero-extends the count byte from the parsed package header.

## Character upgrade queue

The queue rejects 0xFFFF and a full budget before checking for duplicates. The constructor at 0x0081EF30 sets the limit to four. The scene setup at 0x0081E3D0 caps it at four. TU-23_p04.c lines 7405 to 7410 and 7716 to 7720 initialize or reset the cursor to offset 0xB1C, both counters to zero and the links to the sentinel at 0xB4C. The typed list occupies 0x44 bytes at offset 0xB10. The sentinel is never accessed as a value-bearing node.

The preload caller at 0x0082B6F1 resolves to 0x0081EEA0 and the queue's call at 0x0081EEED resolves to 0x008201D0. Two other observations in the preload caller remain unproven. The independent callback pool trial was excluded because registration lacks a demonstrated capacity invariant.

## Verification

The registry retains 1,352 errors and records 2,615 warnings. The ABI audit has 39 confirmed, nine safe and 988 uncertain findings. The five additional uncertain signatures concern the character ID, input indices and package getters. No high or critical UB findings were reported. The 83 medium and 268 low findings did not increase. The full relocation verifier exits 1 with 546 existing failed sites. Private verification evidence is in `build/spike/integration454/trial03/` and `build/spike/integration454/`.
