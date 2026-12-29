# Menu, render and HUD references

Pass 217 covers 14 operands in seven units. All refer to existing project declarations. Static names identify addresses for verification, without defining the objects or claiming original linkage.

## Menu calls

The two text calls read the capacity less one from 00ADC2A0. Ten other callers, text slot 46 and its wide terminator placement corroborate the index. The menu loader forwards four caller-cleaned arguments to 00AE3D30 with a separate local receiver. The caller checks the output and stores the loaded menu. Prepare receives that menu in ECX and calls the menu script context getter three times. The project uses no return value from either call. No other direct callers of these last two entries were found. MarkDirty is shared across resource types and the formatter consumes ECX in addition to its stack arguments. Both remain open.

## Graphics and UI storage

- The mode pair at 00F401CC and 00F401D0 is selected independently at 006A63A0 and 006C1B50. The fallback result at 00F401F4 is distinct from the imposter input. These file-backed hash values establish the four-byte views. Original constness and initialization remain open.
- The graphics cache record at 019B6440 owns the pointer used by the render-state lookup. Seven callers load this slot before the same 31-bucket lookup. Its new alias preserves the existing type and allocation evidence. The allocation request of 0x270 does not establish the pointee size.
- The 512 by 512 map transform supplies a type-3 key with ID 97DEA85A. Separate reads on either side constrain the ID to a word at 00F40588. The two HUD slots point to iMulti_Voicechat_ and multi_voicechat_outro_ in read-only storage. The latter has a single direct reader and a distinct timeline lookup.
- Three level-zero references use the existing ZapLevel_Zero storage. The city preset tables belong to a separate initialized object and the final element counts remain open.

Private replays are in build/spike/000F0231, 000F0233, 000F0234, 000F0236 and 000F0238 under pass212. The ledger comparison against integration215 preserves every operand location and all prior failures.
