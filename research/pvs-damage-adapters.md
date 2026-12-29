# PVS diagnostics and damage list adapters

Pass 275 preserves the two existing table names, adds their class spellings and records the seven slots of each. The private dsf-build checks in 000F0354 and 000F0355 under `build/spike` establish the independent factory stores and per-slot contracts. Run `python tools/check_vtable_delta.py build/spike/integration271 build/spike/integration275` on the paired evidence.

* 00E08BC4 ends just before 00E08BE0. The PVS factory changes the table at 0066B3FC. Service 121h dispatches binding through +4 and unbinding through +8. Binding at 0066AF70 uses the metadata supplied by the concrete table.
* 00E13F68 ends just before 00E13F84. The factory changes the table at 0068061C. Concrete metadata at 00680510 supplies damageFakerVehicleList. Binding at 0067FFA0 uses the alias pointer shared with construction and unbinding.

Three table operands and two binding slots gained address evidence. The concrete tables replace +14h. The adapter purecall conflicts and provider failures remain. No function verdict changed.

## Excluded trial

Integration273 also tested the common Lua documentation collector and a pair of network distance predicates. The evidence in 000F0365 and 000F0368 supports the machine roles. For collection, 36 records describe 34 physical words. Joining the 69 parent stores by address alone adds six false links. The network providers are shorter than the observed primary tables. The trial moved two synthetic placeholders to unmatched native, raising that count from 2,156 to 2,158. The combined dashboard failed. All three extra labels and their 38 observations stay out of this checkpoint.
