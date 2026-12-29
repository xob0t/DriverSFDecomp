# Pass 301 ? Minimap road tile arguments

The ledger described no arguments to `007689C0`. The supplied member had seven slots, with unsigned integers in the first and last. Three direct calls supply a pointer in the first slot and a float in the last. This change updates the declaration, definition signature and ledger together. The body remains unchanged.

* The lane width and HUD calls at `0075A504` and `0075CB65` use viewport fields for width, flags, colours and outline width. The last argument is stored as a float at `0075A4E5` and `0075CB4A`.
* The map call at `0076293A` passes the traffic table loaded via `00FE7AC0`. Its outline width is 1.0, stored by the x87 instruction at `007628EE`. No float-to-integer conversion occurs.
* The callee ignores the incoming slots and removes 28 bytes at `00768A69`. This explains why the old signature also matched. No original pointee layout is inferred. The opaque pointer follows the HUD interface and preserves the outstanding disagreement about traffic table views.

The symbol changed from `?LoadTileHashes@MinimapRoadTileGrid@@QAEXIM_NI0II@Z` to `?LoadTileHashes@MinimapRoadTileGrid@@QAEXPAXM_NI1IM@Z`. There is no paired consumer of the old name. The progress comparison found only this decoration change. Its ten relocation records changed only in owner spelling. All 172 bytes still match under the existing mask. All unresolved sites, including those inside this method, remain. The new stack check agrees. No UB classification changed.
