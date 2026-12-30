# Pass 456 | Race removal, tracker reset and shared declarations

The four new functions add 380 bytes. The race and tracker entry points resolve two external names. All four new functions and their two internal calls verified.

## Race player removal

The Lua call at 0x00675EB0 targets 0x007DE8B0. Its call at 0x007DE8CA targets the sorted equal-range lookup at 0x007DF510. The 0x49-byte span includes the final three-byte return. The output holds two link pointers. Only live nodes expose the key at offset 8. The lookup checks for the sentinel before either comparison, and removal only relinks a found player.

The list at 0x1C0C contains eight 0x3C-byte nodes. Its sentinel at relative offset 0x1EC is exactly two links. A full node at that location would overlap the next fields, including the checkpoint list at 0x1E04. The other candidate accessors that read or write beyond the sentinel on a miss remain excluded. Player nodes and route arrows now use one checked projection hint.

## Mission reset

The call at 0x007D740F reaches 0x007DA1C0. Its jump at 0x007DA1C1 targets 0x007DA0E0. The body initializes a local block of 30 words in the observed order and copies it to offset 4. It sets state 2 and zeroes five floats from 0xF4 through 0x104. The cumulative block and online flag are untouched.

The older parent record at symbols/fields.jsonl line 3231 describes only 0x108 bytes. The detailed GameplayTrackingZapStats entries and TU-22_p02.c lines 137?143 identify the byte at 0x108. The existing 0x10C extent includes this byte and alignment padding up to the position tracker. The two consumer headers now share this layout. Some counter names and types remain provisional. Using integer stores for eight of the time and distance fields yielded a 200-byte body with eight SSE store differences. The float stores recover the 216-byte body.

## Hardening and verification

Sharing LaggedFibRng, DirectorShot and its reference, ReplayPackedTransform and GameplayZapTracker removed three interface conflicts and one layout conflict. Consolidation also removed four repeated field diagnostics. The orientation field still differs from the ledger's quaternion type. The single remaining report has the same field, message and reference as each of the three previous reports.

Registry totals fell to 1,344 errors and 2,607 warnings. The ABI audit still records 39 confirmed, nine safe and 992 uncertain findings. One tracker alignment finding disappeared and the equal-range output signature remains uncertain. The UB audit still reports 83 medium and 268 low findings, with none high or critical. The raw relocation verifier exits 1 with 546 existing failed sites. The standalone and paired comparisons found no new unresolved file and symbol pairs. Private evidence is in `build/spike/integration456/trial03/` and `build/spike/integration456/`.
