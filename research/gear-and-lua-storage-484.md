# Pass 484 - Gear callbacks, pooled lists and Lua metadata

The focused PC 1.04 gate matched 556 functions in 13 units. The full gate matched 5,298 functions covering 423,498 bytes (10.2861%). All 31 new functions passed relocation verification. They add 1,609 bytes and two global references to the default TLS value at 0x01D726D4.

## Gear

The eight callback adapters from 0x00407FC0 through 0x004080A0 keep the frame pointer. Their RET immediates account for three to nine stack words. For each adapter, the stack load into ECX identifies the receiver. The virtual call displacement identifies the slot, and the preceding pushes establish the arguments forwarded to it. Unused words are left unnamed. The unobserved virtual slots reserve positions only.

The fixed block reallocator at 0x00404F00 allocates for a null pointer, frees a non-null pointer on a zero request and otherwise returns the same block. The page table and memory manager pointers have separate storage at 0x01D726F0 and 0x01D726EC. Gear_MemFree at 0x00407A20 remains in scratch. The 106-byte candidate missed the original 110-byte body in mask scheduling and byte register selection.

## Lists and snapshots

Each traffic list has ten nodes and a separate sentinel. The zone, trigger and exclusion payloads occupy 0x44, 0x40 and 0x3C bytes. Their common ID field is at +0x38. Deactivation clears the trigger byte at +0x3C. Removal resets the next ID if the list is empty after the search. The insertion paths retain VC9's destination checks when copying the payload. The 16-bit pool removal saves the successor before recycling each matching node.

The vehicle position accessor returns a vector through a hidden result pointer. The rotation accessor copies twelve words to an explicit destination and returns its address. The remaining additions handle the two commentary requests, mission counters, route identity and four road bucket counts.

## Lua storage

In twelve initializers the compiler had used the same symbols for the cached entry pointers and the receivers of LuaFunctionTable::Register. The original stores clear separate pointer caches alongside the instance fields at +0x30 and +0x34. Register at 0x0063EB80 saves ECX at 0x0063EB8B and writes the reference through it at 0x0063EC08. The registration receivers therefore need separate storage. The marker initializer at 0x00662680 copies its incoming entry pointers from ECX and EAX instead of clearing them.

The PC operands support 39 new global records in the affected modules and 61 in eighteen related initializers. Thirteen stores at +0x2C point to the same zeroed 16-byte entry at 0x00DF3DA4. The single shared terminator replaces only those references. Modules with distinct property tables retain their own symbols.

All 48 failed global sites and 77 previously unproven global sites now verify. This brings 29 existing functions to full relocation verification. The verifier covers 4,614 functions and 356,011 bytes. Of 15,007 sites, 264 function pointers, 196 calls and 32 vtable references still fail. The raw report has 320 unproven and 364 failed functions. The dashboard classifies 302 as unproven and 382 as failed.

## Integration

All 503 headers and 176 units compiled with nine existing warnings and no duplicates. Unresolved externals fell from 1,972 to 1,921 names and from 2,731 to 2,680 file/name pairs. The link remains incomplete. The two ambient adapters were held for unresolved vtable targets and undefined behaviour findings. ABI uncertainties fell from 1,110 to 1,103 with 39 confirmed findings unchanged. The type registry still has 1,240 errors and 2,671 warnings. The undefined behaviour audit still has 83 medium and 282 low findings.

The isolated and private runs agree on relocations, ABI, types and undefined behaviour. The paired link reports agree after normalization of timings and anonymous identifiers. Evidence is in build/spike/integration484/trial07/ and build/spike/integration484/.
