# Network handles and vehicle call sites

Pass 317 corrects 27 ledger signatures using the private reports and replays in `build/spike/000F0483` through `000F0489` under `pass306`. The investigations used paired pass 305 VC9 evidence. The focused pass 317 build covers 415 functions and 37,924 bytes in 13 units against pass 315.

* The network getters supply a separate handle or position destination. The traffic setter passes a one-word handle and a two-word ID. The corresponding lookup has a result destination instead of that handle. The setter retains its historical ledger name and the manager receiver.
* The road callback at `007AF0B0` is an external declaration. Its address is registered and forwarded to two indirect calls. Its cleanup check joins by name. The other 26 checks join by address. The two route copies are checked together through the outer call at `007D6160`.
* At `007D0620` and `008D1F00` the local return establishes the four-byte cleanup independently of the outgoing jump. Both remain incomplete in the bounded return audit. The call at `007AC797` supersedes an older claim that the overlay method had no callers.
* Both texture calls take a single 64-bit identifier. The stamp helper uses caller cleanup and unlock uses callee cleanup.

The packet-size method at `007A3280` has conflicting receiver evidence. The focus getter at `007CFB70` has no independent caller. The anchor array at `008F8CB0` has multiple payload interpretations. The sole known caller of `00BADF70` discards the putative result. These four signatures remain open. No change to any matching, relocation or unresolved reference count is claimed.
