# Prop, camera and HUD call signatures

Pass 307 records 27 signatures and 27 independently observed cleanup values. The original calls and returns were checked on dsf-build against the supplied VC9 declarations and object records. The private reports and replays are under `build/spike/000F0463` through `000F0472` in each worker's `pass302` directory. Pass 305 changed unrelated audio methods. The paired gate rechecks the proposals against that checkpoint.

* The prop system uses the eight-byte pointer and generation handle in its own declaration context. The other 16-byte type with the same name does not describe these calls. The validator result follows VC9 signed spelling. Its observed caller tests AL only. The user data store uses a float despite the older field annotation.
* The velocity and transform wrappers provide separate destinations. The two helper names for the call operand at `00593C20` remain unresolved. The HINF creator returns a service handle through caller-supplied storage, as shown by registration and dispatch through slot 96h.
* The camera calls use a selector and result slot. The garage and HUD map insertions likewise separate the result from their input. The six sprite attachment callers set ECX and pass both the sprite and the owner. It is the owner that is stored at resource offset 40h.
* The HUD dispatcher forwards three argument slots to `006D4610`. Only the first two low bytes are used. The supplied type of the final slot is retained. The unresolved helper identity at `007AD5F0` is independent of the preview index.

## Open evidence

The transform step at `0058A2B0` only establishes a meaningful low byte. The sky binding calls at `00595B60` pass an address despite the float declaration. No direct call established the unused eviction parameters at `00595F80`, the viewport result at `006C2EE0` or the menu setter at `006CB730`. Callback and count types at `006CC940` need reconciliation. The shared list entry at `006D2710` cannot be assigned exclusively to one HUD specialization.

Focused matching covers 395 functions and 33,024 bytes in nine units. No source, match, relocation or unresolved reference changes are attributed to this ledger update.
