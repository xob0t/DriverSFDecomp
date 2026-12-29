# VC9 runtime entry checks

Run `python -B tools/verify_crt.py` from the repository root. The read-only scan runs on dsf-build. It checks the PC 1.04 manifest and the supplied x86 release libcmt.lib with SHA-256 `bd9700d126d378f31f32736abc0c88cb08a8e0f0914acb6e2c8cbfd1ab99f411`. The project uses /MT. These findings establish compatible library entries. They cannot establish which archive was used for the original link.

The scan receives no game call sites, DB addresses or progress records. Both archive indexes must name the same single provider. The reader checks every fixed span at all possible placements in the PE text section, including overlapping matches. It checks internal fields against the candidate section base, accounts for the COFF addend and applies each public symbol offset. The output lists external field constraints and alternative placements. It never updates the database. The regular relocation verifier consumes the separately reviewed names.

## Memory, stack and arithmetic

| COFF name | Entry | Evidence |
|---|---|---|
| _memset | 0x00C286E0 | One placement with 114 fixed bytes. The two fields select the shared SSE2 flag and __VEC_memzero. |
| _memcpy | 0x00C28820 | _memcpy_s names this candidate at +0x46. Preserve Game_Memcpy and its 711-byte extent. |
| _memmove | 0x00C2A540 | Control only. _memmove_s names the other candidate at +0x50. |
| _memcpy_s | 0x00C28BD6 | Unique 125-byte section. Its +0x57 field also names _memset. |
| _memmove_s | 0x00C29695 | Unique 93-byte section. Both wrappers also name __errno and __invalid_parameter. |
| __chkstk | 0x00C287F0 | All 43 bytes fixed. __alloca_probe shares the same entry. |
| __alloca_probe_16 | 0x00C2D290 | Both +0x12 and +0x28 name __chkstk. The second field belongs to __alloca_probe_8 at +0x16. |
| __allshl | 0x00C28F60 | Unique 31-byte shift section. |
| __aullshr | 0x00C2BEA0 | Different unique 31-byte shift section. |
| __ftol2_sse | 0x00C28630 | Unique 171-byte contribution. Both direct references select the same SSE2 flag. |
| __ftol2 | 0x00C28666 | Public offset +0x36 in the preceding section. |

The two 869-byte copy and move sections have identical unlinked contents. Each has 46 internal fields and two external references. Both fit both placements. The independently located wrappers distinguish the entries by their named REL32 fields. The SSE2 flag at 0x01D750A8 also selects the initializer at 0x00C38845 over the alternative at 0x00C39102, which uses a different data word. The two helper placements and flag agree across the selected sections. Section lengths include adjacent entries and tables and do not set function sizes. The symbol ledger uses the verifier's existing one-underscore normalization for C symbols.

The offline tests exercise malformed and conflicting indexes, internal and external addends, overlapping placements and ambiguous wrapper targets. The complete build still needs its own field and link checks.

## Further runtime entries

The second scan uses [the reviewed helper and data addresses](vc9-crt-targets.json) after the remote search. This file contains constraints on the library fields, separate from the game caller inventory. Each additional section must have exactly one placement satisfying every field. All 118 fields in these 22 sections have zero addends. The helper names include object-local labels scoped to the pinned archive contributions. The constraints do not verify every transitive dependency.

* The two case-insensitive comparisons refer to the locale flag identified by _setlocale at +0xBB. Their narrow ASCII and locale-specific targets exclude the other collating wrappers. The weak __strcmpi alias leaves the original spelling uncertain. The substring helper is an interior public label at +0x16 in the strchr section.
* __invalid_parameter_noinfo and _atexit name the separately placed __invalid_parameter and __onexit sections. Each target section ends where its wrapper begins.
* The __CIfmod and __CIacos exports begin at +0x0A and +0x40. The 80-byte fmod table has 16 relocated slots. The first points back to the same section at +0x14 and the other 15 select labels in the dispatcher at 0x00C39200. The acos name, indefinite value and the complete floor constant block each have one placement. The 28-byte finite check has no relocation fields.
* The narrow file opener and its wide counterpart share fixed bytes. Their +0x0E calls distinguish __fsopen from __wfsopen. The +0x14 call in _fread selects _fread_s over the unlocked alternative. Each 28-byte exception record uses its own handler label. The shared epilogue starts at +0x45 in the prologue section.
* The allocation checks use KERNEL32 import slots, heap state corroborated by _realloc and __calloc_impl, and the _free exception handler at +0x56. The 142-byte archive section leaves Game_Free's prior 133-byte boundary unchanged. Only one of nine candidate aligned allocation wrappers calls __aligned_offset_malloc at 0x00C2E920.
* The narrow _sscanf wrapper uses __input_l and the private narrow scan helper. The formatted output and checked copy sections independently agree with the same error handlers.

| COFF name | Entry | Member | Export offset | Section bytes | Fields |
|---|---|---|---|---|---|
| _atexit | 0x00C28590 | 7174730 | +0x00 | 23 | 1 |
| _floor | 0x00C28C60 | 1986164 | +0x00 | 289 | 10 |
| __CIfmod | 0x00C28F2A | 1890988 | +0x0A | 50 | 6 |
| _free | 0x00C28F7F | 8160162 | +0x00 | 142 | 13 |
| _malloc | 0x00C2905C | 8092282 | +0x00 | 202 | 14 |
| __stricmp | 0x00C294D6 | 2979220 | +0x00 | 82 | 5 |
| __invalid_parameter_noinfo | 0x00C29685 | 3568964 | +0x00 | 16 | 1 |
| _strcpy_s | 0x00C297DC | 5696626 | +0x00 | 104 | 3 |
| __strnicmp | 0x00C29E4A | 2926278 | +0x00 | 94 | 5 |
| _strstr | 0x00C29EB0 | 5144160 | +0x00 | 134 | 1 |
| _fwrite | 0x00C2B77C | 6331928 | +0x00 | 130 | 8 |
| _fseek | 0x00C2B8F6 | 6392586 | +0x00 | 133 | 8 |
| _fclose | 0x00C2BA37 | 6487888 | +0x00 | 124 | 8 |
| _sprintf | 0x00C2BC36 | 6110612 | +0x00 | 125 | 4 |
| _sscanf | 0x00C2BE58 | 6100598 | +0x00 | 34 | 2 |
| _fread | 0x00C2C9AE | 6423902 | +0x00 | 29 | 1 |
| _ftell | 0x00C2CB68 | 6365146 | +0x00 | 110 | 8 |
| _fopen | 0x00C2CC9A | 6447748 | +0x00 | 23 | 1 |
| __finite | 0x00C2D1A2 | 1128260 | +0x00 | 28 | 0 |
| __CIacos | 0x00C2E2B0 | 1916538 | +0x40 | 326 | 17 |
| __aligned_free | 0x00C2E9BD | 8204876 | +0x00 | 26 | 1 |
| __aligned_malloc | 0x00C2E9D7 | 8204876 | +0x00 | 23 | 1 |
