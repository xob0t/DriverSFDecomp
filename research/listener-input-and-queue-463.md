# Pass 463 | Listener cleanup, input and rendering

## Two repaired call sites

The gameplay destructor at 0x007D6930 must call the 0x007D7430 thunk. VC9 originally folded that call directly into the call to UnregisterCollidedVehicleListener. The instruction bytes matched with relocations masked, but the symbol pointed to two different destinations. Keeping the thunk out of line verifies both 0x007D6934 and 0x007D7431. The thunk now has verified status. The destructor still depends on its vtable. The implementation at 0x007D8490 uses the checked vehicle pointer at +0x1CDC, forwards a deletion listener with priority zero to 0x008D3880 and clears the pointer. This completes the chain and resolves the external. Both driving tracker declarations now agree on the quit reason, vehicle pointer and total extent.

## Nine new matches

The input map constructor at 0x00861C90 initializes the pools in their individual constructors to preserve store order. The slot setter at 0x008630F0 writes a single byte. The 0x00863130 accessor uses a local float and returns zero for disabled or latched slots. The check at 0x0071A360 short-circuits on the button before testing the axis against its threshold. This method returns a full word. Its relationship to the digital evaluator interface is still uncertain. Both calls verified.

The setter at 0x00AB4EC0 was removed during dashboard validation because it lies outside the native engine bands. Its 25-byte match does not count toward native coverage. The two callers remain unresolved. The queue selector at 0x00BB57D0 initializes the producer, consumer, public queue and active index. The barrier assignment at 0x004195F0 copies the two endpoints, four unidentified words, cell ID and intersection value. It leaves the padding at +0x32 alone.

The logical AND evaluator at 0x0060B4D0 tests the second button only if the first is pressed. At 0x0060B500 it reads slot B before slot A and selects between addresses of two local floats. That spelling preserves the original comparison and load order. The evaluator remains abstract because the Update target has not been established. The two single-control forwarding methods were excluded because the boundary audit could not verify their external tails.

## Shared types and exclusions

Lua module registration uses the checked manager layout. Cutscene and prop code share the checked clock. The existing pointer expressions and their enclosing functions were reviewed after the includes moved. The network clock was left alone because the class-to-struct change altered decorated reference sites. The listener interface merge introduced additional vtable dependencies. The Zap selector pointer-only call changed the original argument construction, and the level-up candidate added unresolved sites. None of these trials landed.

## Verification

The initial six additions passed a 683-function focused check. The follow-up listener and two evaluator methods passed a 156-function focused check. All 4,611 full relocation-masked matches passed. The nine additions total 477 bytes. All nine have verified relocation status, and the existing five-byte thunk is now verified as well. Failed sites fell from 546 to 544. The raw verifier still exits 1. Landed address mismatches fell from 27 to 26. Registry errors fell by two to 1,310. The ABI audit recorded two new uncertain signatures and removed one alignment uncertainty. There were no new confirmed ABI or medium or higher UB findings. Private evidence is in `build/spike/integration463/trial11/` and `build/spike/integration463/verified/`.
