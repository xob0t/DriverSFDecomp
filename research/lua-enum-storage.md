# Lua enum receivers and input arrays

The [shared enum layout](lua-enum-layout.md) makes the same eight-byte registry object visible to every user. Pass 213 identifies 19 references to eleven such objects and five references to separate input arrays. All fields are absolute with zero addends. The marker animation wrapper and two spool helpers gained full verification.

## Storage evidence

The SpoolSystem factory installs vtable 00E0984C for service F7. The descriptor at 00E09868 holds 14 name and value pairs followed by a null record. Registration uses 0123C2B8. Forward lookup 0066D939 is outside the eight selected fields. Reverse lookups 0066D14C and 0066D1ED use the same object. Its eight-byte span ends at the distinct alias slot 0123C2C0.

Chase.Start uses 0123DF68. The same descriptor at 00E151C0 is registered separately by Getaway on 0123E1F0. The road direction input at 00E0D48C also has distinct receivers. RouteArrowsManager, OnlineRaceManager, RaceManager and Atlas reach them at 00673D8B, 00675B65, 00676925 and 0067823A. Atlas uses the adjacent extremity receiver in both directions. ProfileSettings reads the units object at 00679815.

Marker type, icon and animation have independent lookups at 006670B3, 006660F1 and 006643EA. The radius and event receivers have only registration references and remain open. A separate receiver at 0123B978 is used for CheckpointType. No registration was inferred from neighboring addresses.

## Read-only arrays

Each Marker array was checked for eight-byte stride, name pointers, values and a final zero pair. The following names denote project roles. The radius array covers several properties. No trailing allocation size or inverse uniqueness is assumed.

| Start | Project role | First and last names | Live pairs | Terminator |
|---|---|---|---:|---|
| 00E06C90 | Type | Minimap, Willpower | 6 | 00E06CC0 |
| 00E06C48 | Icon | Destination, Racer | 8 | 00E06C88 |
| 00E06BE0 | Animation | None, OwnerTransferred | 12 | 00E06C40 |
| 00E06B98 | Radius | radius, offset | 8 | 00E06BD8 |
| 00E06B5C | Event | onEnter_Driving, onExit_HigherZap | 6 | 00E06B8C |

Private replay sources are 000F0144/pass185, 000F0202/pass200 and 000F0214/pass206 under build/spike. The ledger comparison between passes 211 and 213 retains all field identities, failed operands, diagnostics and unresolved references.
