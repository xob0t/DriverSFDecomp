# Replay, grid and font destructor identities

Three VC9 weak references now identify scalar helpers for the supplied object set. Four existing functions gain full verification, adding 243 bytes. There is no matcher claim for a generated helper.

* ReplayGameStateClient, slot 00E2A818. The 44-byte section has 36 fixed bytes and 379 candidates. Only 0074F970 calls the independently identified 0074BF90 destructor. The constructor and destructor both install this table. The weak reference selects section 88, checksum 483606554. The scalar symbol has no independent relocation in the undefined inventory. Its definition and fallback are present in the object.
* MinimapRoadTileGrid, slot 00E2B608. The 63 fixed bytes select 00768A70 uniquely. The vptr, Reset at 00768670 and conditional free at 00C2875A agree with independent references. The destructor at 00768980 gains verification. The constructor still has an unproven UID table at 0076864A.
* FontPageTexture, slot 00E27EC8. The 59 fixed bytes select 00719150 uniquely. The manager, unregister call, base destructor and vptr agree with the clear loop. The 0x38-byte texture and 0x40-byte font record share the relevant prefix. Keep the existing MmDkTexture name. This evidence does not identify the entire class layout.

Each table has one emitted slot. The three helpers conditionally free the receiver, return it in EAX and pop four bytes. The original decorated names, final link and global operator delete binding remain open. Libraries can override SEARCH_LIBRARY. The two sound manager helpers at 0072ECB0 and 0072F550 have extra cleanup in the original and remain excluded.

Run the pass 344 replay scripts under `build/spike/000F0663`, `000F0664` and `000F0665` with their frozen pass 361 inputs. The independent pass 367 captures reproduce all recorded lines. The comparison checks each provider and weak fallback in both CI inventories, the three original slots, five provider references and four owner transitions. It compares ABI references by ledger address after inserting the grid entry. No other relocation or ABI observation changed.
