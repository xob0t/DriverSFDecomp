# Pass 452 | Replay, flow state and resource providers

The 11 definitions add 1,474 bytes. The verifier confirmed all 16 new relocation sites. The existing 54-byte ReplayVehicleManager::RemoveEffectsForVehicle at 0x0074A9F0 also reached verified status when FixedPoolEffectsList::EraseRange became available. Unresolved names fell from 2,145 to 2,134 and file/name pairs fell from 2,929 to 2,917.

## Evidence and assumptions

- The shared FlowStateMachine declaration removes the divergent opaque view and retains the checked 0x158-byte layout. Its first pointer must refer to a live active state until OnExit returns. Trial 01 inlined the call at 0x00796F26. The noinline declaration from 000F0832 restored the direct relocation at 0x00796F27 to 0x0085C7D0. The 0x30-byte EvidenceBoardDef layout now checks its string pointer at zero. The 0x00792E3B caller and 0x0084011C hash call both verified.
- The replay byte swap uses byte copies for unaligned input. All 11 callers, both switch table bases and eight entries verified. The 373-byte extent includes the table and index map. The caller supplies storage for the full repeated format. Sector visibility likewise expects a complete run encoding. The nibble reader still receives the call at 0x00580CCA.
- The replay write service uses a 32-bit address and one wrap before pointer conversion. The constructor review in 000F082A found 0x40000 and 0x80000 byte rings with aligned 0x8000-byte advances in write mode. This assumes a valid allocation without address-space wrap.
- The renderer passes the address of an eight-byte texture UID. The resolved pointer and high sentinel occupy separate four-byte words on x86. The call from 0x00BAA018 to 0x006BDCA0 and the lookup at 0x006BDCC4 to 0x00BAE770 verified. The ledger still describes an older calling convention. This operation does not retain a resource reference.
- Gear buffer comparison preserves frame pointers. The two existing raw receiver reads in the separate GearHashDevice helper remain recorded as debt. The pinned pointer inventory is unchanged.

## Holds and audit deltas

The scheduler introduces unproven frequency-cache references and new import sites. The garage destructor calls a target that does not verify against ResetTimers. The accessory trial added a floating-point runtime reference to a previously integer-only unit. None of those candidates entered this pass.

Registry errors fell by three to 1,364 and warnings by one to 2,625. ABI findings include 39 confirmed, nine safe and 983 uncertain, a net increase of five uncertain. Medium UB findings stayed at 83, with no high or critical findings. The low count rose by one to 267. The full relocation verifier exits 1 with 546 existing failed sites. No new failed or unproven sites appeared. The comparison covers the private trial in `build/spike/integration452/trial03/` and final evidence under `build/spike/integration452/`.
