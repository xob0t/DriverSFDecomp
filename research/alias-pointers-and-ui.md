# Additional Lua alias pointers and direct transfers

Pass 209 adds 32 DIR32 references to 16 writable pointer slots and eight REL32 transfers. The 16 unbind routines account for the full-function gains. The constructor and call owners still have open fields.

## Alias evidence

The constructor clears a four-byte slot and unbind reads the same pointer as a key. The independent bind path reads it and conditionally publishes the address of a separate 128-byte buffer. The factory, concrete vtable and metadata literal distinguish the modules. For example the ZapHighlight class uses the literal ZapRays. Runtime alias population is unobserved.

Private reports 000F0215, 000F0216 and 000F0217 under pass206 give the instruction and buffer addresses for each entry. Two reports include OnlineRaceManager because its constructor and metadata are in different units. Both identify 0123CB44 with buffer 0123CB50. Only one pair of fields is counted. The six race and atlas assignments admitted one solution among 720 permutations. No changes to the conflicting instance table statics follow from these alias slots.

## Call evidence

- Evidence board lookup at 008400F0 walks 30h-byte records and returns an index or all ones. Two callers of 008401B0 support the database reset. All three calls to 008425C0 supply the UI receiver without stack arguments and discard the result. The spool request qualifier and the reverse flag of the track reset remain open.
- The matchmaking loader at 004B8910 returns a byte tested at 004A63B2. Two independent PartyBus callers at 006EA35C and 004A8B9E support the pool and playlist setup at 00833A40. The disconnect helper ignores incoming ECX and remains open.
- The HUD constructor installs the table at 00E1A968. Slot +4 supplies the unadjusted receiver to the helper at 006D6BA0 without extra arguments. The signed event expiry comparison remains under review.
- Shutdown passes CityRenderView +18 to the forwarding entry at 005DF7F0. Its destination at 005DF490 is distinct. Four callers pass the transition manager at PlayerZapController +364 to 007C19D0. The observed calls ignore results. Original return spelling is unresolved.

See private pass202 folder 000F0205 and pass204 folders 000F0208, 000F0209, 000F0211 and 000F0213. The paired comparison against pass 207 retains the field locations, targets, failures and unresolved link references. No implementation or provider was added.
