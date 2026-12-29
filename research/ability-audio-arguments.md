# Native arguments of the two empty ability audio methods

Both existing methods return immediately. Their three bytes establish stack cleanup, but give no type information. The two direct calls supply the missing evidence. The private scan and replay are in `build/spike/000F0461/pass296`. The paired build is in `build/spike/integration305`.

* At `0063CE15`, the Lua wrapper passes the vehicle pointer from `Lua_UnwrapGameVehicle` or null, the string from Lua slot two, and an optional integer from slot three. The native call supersedes the argument order inferred in the old Lua note. The meaning of the integer remains open. The exit at `0053C0B0` removes 12 bytes.
* At `007AAE03`, the argument is the same vehicle field used as the receiver for `GameVehicle_GetPhysicsVehicleConst` at `007AADB7`. The exit at `0053C0C0` removes four bytes.

Both calls use the service at engine offset `0x288`. The supplied declarations and definitions now express the pointer values the callers pass. A single-word wrapper cannot be distinguished from a pointer solely by its representation. Neither method uses the value. The ledger retains both earlier signatures and the original provenance.

The two decorated names change. No relocation or unresolved reference changes. The focused gate reproduces all 47 functions and 3,663 bytes of the unit. These are signature corrections with no additional matched bytes.
