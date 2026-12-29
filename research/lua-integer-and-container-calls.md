# Signed Lua conversion, dialog IDs and container calls

Pass 225 verifies 26 fields in eight units. No helper bodies or storage definitions were added.

## Conversion at 005ED8E0

After resolving the Lua state and index, this entry converts a float with CVTTSS2SI or parses a string before the same signed conversion. Failed parsing yields zero. The particle setter at 00624227 reads EAX. Atlas and spawn code consume that word as an unsigned index or model ID. An unsigned destination cannot establish an unsigned conversion. In particular, 0xC0000000 expressed as a positive float is outside signed range. With invalid exceptions masked the instruction produces 0x80000000 for that input.

Pass 221 exposed the unsigned result declaration through a new ABI finding. Pass 223 left the alternate name open and added a review note on three sites, outside the additive comparison contract. Neither trial was adopted. Both declarations of lua_tointeger_u now return int, and the original unsigned assignments and both external spellings remain. The multiple-name reviews are preserved.

The ledger-only comparison from 219 to 221 accounts for all 26 gains. The 225 symbol files are byte-identical to 221. Both raw relocation reports agree apart from their input digests. The compiler snapshots agree after excluding the input hash and elapsed milliseconds, including all COFF and link records. The ABI and UB findings in 225 agree with 219.

## Other references

- The five narrow dialog slots hold pointers to distinct ASCII IDs in read-only storage. Outside users 00836C60 and 004D2B10 corroborate the argument positions. The footer and option names retain four alias pairs. The wide Retry slot uses the same key as Cancel and remains open. No translation or independent allocation is inferred.
- The checked vector insertion consumes a two-word iterator and 72-byte elements. The streambuf reset and filebuf finalization use the specific VC9 char specializations. The overloaded clear, two partition aliases and ambiguous placement helper remain open.
- The sixteen-slot insertion and ten-slot removals retain complete decorated names. The two listener wrappers remain distinct. A separate 32-slot insertion disagrees with the direction in the catalog and remains open.

Private evidence under build/spike uses folders 000F0092 and 000F0108 for Lua, and 000F0241, 000F0246, 000F0248 and 000F0250 for the other fields.
