# Pass 293 ? Return storage and stack cleanup

Each of the twenty changed records now documents the exit operand in the static evidence. The ABI audit compares those values with the cleanup predicted from the supplied C++ declarations. All twenty agreed. Nineteen checks join by function address. The file reader joins by name, with a separate verified call operand. All sixty previous checks remain.

## Result use

* `00412B80` and `00417420` write separate local vectors. The callers inspect the locals and ignore EAX. The project COFF supports a value return in both cases, although an explicit output could also explain the original calls. In contrast, the caller at `00564854` reads the updated input of `00412BB0` and reuses the separate result space. That proposed change is held.
* Calls to `00412CF0`, `004173E0`, `00417500`, `004A0DC0` and `004A0E50` read lanes through the returned address. The replay packer and unpacker use different cleanup conventions.
* The two quaternion calls restore ECX for `008210C0` and consume two separate results. The channel accessor at `00821E50` has 108 direct call sites. The earlier count of 24 was partial. Both members remove eight bytes. The receiver's original const qualification remains uncertain.
* All 29 direct emitter creation calls use the destination through EAX. The vehicle target, aggressor and occupant queries return one-word handles. The occupant caller reads fields 30h and 44h of a descriptor. A C string cannot be inferred from the project name.
* The prediction calls return matrices. The speed variant also writes one scalar through an explicit argument. The three simulation anchor allocators write a pointer on success and zero on exhaustion.
* The resource resolver at `00BADFB0` takes one UID address and a tag in addition to result storage. Six of eight callers read through EAX, one reads the local and one discards the result. ECX reaches the manager lookup. This and the paired decoration support the member convention.

## File reader

Fourteen direct calls to `008573B0` supply the handle, destination and byte count. The cutscene call at `00823D3D` has a verified displacement at `00823D3E`. The supplied declaration, VC9 reference and separately recorded runtime interface agree. No observed caller depends on a returned value. Void is the project interpretation. The prior runtime attribution confirms usage and does not independently establish a prototype. Its text, status and provenance are preserved. No new runtime test was performed.

The ledger preserves all earlier signatures. The twenty signature corrections and two convention corrections leave the code, existing observations, unresolved references and coverage unchanged. The focused gate covered 474 functions across eleven units.
