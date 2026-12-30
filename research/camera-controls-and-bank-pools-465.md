# Pass 465 ? Camera actions, vehicle controls and commentary bank pools

The PC 1.04 gate matched 453 focused functions and all 4,698 functions in the full run. The 74 additions account for 1,275 bytes. All 74 passed relocation verification, including five call sites, fourteen function pointers and two vtable sites. The raw verifier still reports existing failures.

## Evidence

* At 0x005860D0, HinfResourceWrapper::Load takes the reader first and the entry index second. The compiler listing loads the index, saves the receiver, loads the reader into ECX and pushes the index. The call operand at 0x005860DD resolves to ChunkReader::GetPtr at 0x008FB3A0. The result goes to +8. Only that wrapper's signature and evidence changed in the function ledger.
* The two CommentaryBankPool constructors at 0x00731630 and 0x007316F0 each occupy 82 bytes. The explicit out-of-line specializations keep both calls from 0x00732520 and resolve both previously missing constructors. Each clears the count twice, once before clearing the banks and once after.
* Sharing GearArray across core math and Gear removes one conflicting layout. The destructor retains three calls to Clear. The manual control proxy copies 24 bytes and its handbrake method stores to +0x11. The names of the two adjacent flags are still provisional.
* Camera tracking passes 52 bytes by value. The shot transition method uses a Boolean return to reproduce the full EAX result. Behaviour tree Stop reads its parent before clearing the active flag. Control remapping, drift debug state, vehicle dynamics, wheel contacts, callback nodes and light slots use checked record layouts.
* The D3DX9 calls use a checked 0x11C-byte prefix of the effect method table. SetBool compares its byte argument with one. No assumption about the complete SDK interface size is needed.

## Limits

The separate shader and adapter candidates still need their layouts reconciled. The ABI audit has twelve new uncertain findings and no new confirmed conflicts. The registry reports thirteen additional warnings. Three new low-severity findings cover tiny methods. No new medium, high or critical finding was recorded. No aliases or audit exceptions were added.

Private evidence is under `build/spike/integration465/trial07/` and `build/spike/integration465/`.
