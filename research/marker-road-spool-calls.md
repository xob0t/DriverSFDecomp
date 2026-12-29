# Marker state and direct transfers

Pass 205 identifies 20 existing zero-addend REL32 fields in 14 callers. Four Lua wrappers at 006635A0, 00663640, 006636E0 and 00663810 now have every operand verified. The animation switch still has a separate unresolved enum-table reference. The ledger labels describe the supplied project calls. They do not establish original decorations or supply definitions.

## Marker state

Creation paths for Lua tags 0 through 3 select the following maps at Engine +764. All offsets are hexadecimal. Each node has a 32-bit key at +8 and a payload at +10. The Lua signed ID and the unsigned ledger ID preserve the key bits in these operations.

| Tag | Map and buckets | Independent evidence |
|---|---|---|
| Minimap | +2A338, 401 | Heading write 008144B5 and size writes 00814795 and 0081479E identify +150 and +130. The flash test compares animation +188 with five. Outside call 006D7855 sets animation with zero. |
| World | +39D58, 211 | Rendering reads flag +FB at 0080EA8D. The loop evaluator at 0080DE61 reaches animation +120 through the pointer at 0080F396. |
| Target | +3C6C0, 37 | Rendering tests +F8 at 00811960. The evaluator at 0080D9D0 uses payload +E8 and +CC for animation and duration. |
| Shift | +44AB0, 211 | Construction at 00818940 and the pair copy at 00818E3F establish radius +7C, animation +98 and duration +88. |

The three float getters return through ST0. Two flash getters return AL and the setters consume one flag byte. Two animation methods pop eight bytes, while Target and Shift accept an extra float and pop twelve. Only Minimap has a second direct animation caller. The other cases use independent producer or renderer evidence.

## Other transfers

- The road wrappers 009081F0 and 00908360 return the supplied matrix destination in EAX. Callers at 008ED8E8 and 007F9228 copy 16 words. Each wrapper duplicates a single hint for its deeper evaluator. The project value return and the ledger output buffer agree on this ABI. Cache member types and the separate projection flags remain open.
- At 0059F3A0 the centre walk passes two coordinates to 0059E860 and returns AL. The companion setter at 0059F360 uses the low byte of its second argument. A separate wrapper at 0066DEF0 passes a variable slot. The position getter has a consumed EAX result and remains on hold.
- The PartyBus forwarders jump to 008339E0 and 00833A10 with Engine +3AC. The two routines start and stop timing and set or clear +15BE. Constructor and reset also clear this byte. No second incoming call or original return-type proof was found. The unrelated render-layer handle overloads remain open.
- The scene skip at 0083FC00 advances event time and clears the two motion flags read at 00793B70. The ordinary frame update uses the same event processor. The timeline getter and page traversal spellings remain open.
- Fog output at 00498650 agrees with the range and color vectors consumed by 0049DB42. Both calls discard EAX. The physics leaf at 00BE6340 increments the world counter at +140. Both callers clean one pointer. The existing ResetSector name labels this use only. The leaf leaves the input in EAX with no observed consumer. The JNR status results remain unresolved.

Private replay material is in build/spike/000F0185 through 000F0191 and 000F0193 under pass198. The pass 203 to 205 ledger comparison verifies all 20 changes with the same field locations, targets and failures.
