# Controller and listener virtual slots

Pass 259 identifies 21 targets at fixed cells of existing tables. The private dsf-build checks are in the numbered directories under `build/spike`, reports 327, 329 and 330 in pass 248 and 333 through 336 in pass 250. The per-entry static evidence records the exact cells, dispatch and receiver evidence.

* Sixteen Zap entries cover initialization, enable transitions, updates and three vehicle deletion callbacks. For all three callbacks ECX is the IVehicleDeletionListener subobject at complete object +14h. Do not use a complete controller pointer in its place. The visual controller's vehicle at +C4h is still within padding in the supplied header.
* The menu wrappers dispatch +50h and +54h at 006CA246 and 006CA288. The individual hooks allocate and release the callback array. The release hook alone gives no evidence of reset. The wrapper failures remain.
* The profile event callback receives six arguments. The other two identities are PlayerCoreStats::OnPlayerJoined and PlayerGamePlay::Update. Excluded the inherited PlayerCoreStats::Update no-op and PlayerGamePlay::OnPlayerJoined which ignores the arguments.

These records do not change primary extents, resolve secondary class conflicts or supply missing implementations. Run `python tools/check_vtable_delta.py build/spike/integration257 build/spike/integration259` on the paired snapshots. All 21 changes are isolated function pointer observations on 13 owners in eight units. No provider or whole-function verdict changed. All 908 failed observations remain.
