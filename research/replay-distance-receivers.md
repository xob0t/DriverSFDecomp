# Replay and distance helper receivers

Pass 267 corrects two records using the private dsf-build evidence in `build/spike/000F0095/pass173/evidence.md` and `build/spike/000F0097/pass173/review.md`. Both keep their canonical names, provenance, status and prior signature text. No new runtime evidence is claimed.

* 0074BA20 receives the proxy registered by 0074B6E0. EBP holds that proxy and EDI holds the separate spooler reached via Engine+214h. The snapshot starts at proxy+C and state 2 goes to proxy+8. Update and BeginRestore supply the saved proxy in ECX. This corrects the imported class and placeholder signature.
* 004840A0 receives the entry and reference vector on the stack and writes squared distance at entry+24h. The active and wrecked loops restore the Orphanage receiver in ECX. 00484233 pops eight bytes, contradicting the old cdecl signature. The supplied member declaration and both callers support thiscall. The body overwrites ECX, so the body alone cannot exclude stdcall.

Four mapped transfers complete four functions totaling 287 bytes. All other fields, reviews and failed observations remain.

Pass 265 also tested removing the conflicting Mat4_SetZero alias at 0049A440 and preventing reintroduction by the E4 importer. Replay tests passed but the join to 00436160 exposed Mat44fWords and Mat44 versus dsf_mat44f. The trial remains isolated with both pointer-type findings. No matrix or importer changes landed here.
