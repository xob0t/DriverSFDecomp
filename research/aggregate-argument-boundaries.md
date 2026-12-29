# Pass 291 ? Vector arguments, iterator values and graphics calls

The earlier ledger sometimes described each stack word as an independent parameter. The corrected signatures use the supplied VC9 declarations where the caller's copies, the callee's accesses and the cleanup agree. Each ledger entry preserves the old signature. Names and qualifiers reflect the supplied project. These observations cannot establish the spelling in the original source.

## Stack slots missing from earlier descriptions

* Four callers of `007B1090` supply XYZW. The shield test uses only XYZ, returns a Boolean in AL and removes sixteen bytes.
* `007CC1F0` uses only the position address. The Lua wrapper and facade forward two more floats. The member removes twelve bytes. Speed and time follow the supplied declaration. The separate facade row at `007AE020` still describes its last slot as a Boolean and requires independent review.
* The two callers of `007C2020` provide a target handle, five byte flags in four-byte slots and a float at entry ESP+1Ch. The float reaches the yaw controller separately from duration. The meaning of flag3 remains uncertain. The signature now uses the existing ledger name.

## Aggregate boundaries

| Addresses | Caller and callee checks |
| --- | --- |
| `00412C30` | Three sites copy a factor vector inline. Two consume the returned destination via EAX. The destination, target address and vector occupy 24 bytes. |
| `00483E90`, `00483F10` | Seventeen calls reserve four vectors for the box setter. The constructor receives a vehicle, six-word spline value and role. The supplied OBB type is specific to this build. The separate layout conflict remains open. |
| `0048DD70`, `0048DF20`, `0048E100` | The visitor receives one pointer, stride and type triple. The recursive search and query take two such iterators. The recursive function has a compiled caller reference and a declaration, with no paired definition. No implementation or match is claimed for it. |
| `0050C9A0`, `0050F600` | Both take two vectors, with caller and callee cleanup respectively. The scalar helper returns through ST(0). |
| `00567AD0` | The occupant event receives an ID and one vector. The export omits the call at `008DBB7F`. Reachability of its enclosing code remains unverified. |
| `007CEB10`, `007D01B0`, `007D2FE0` | The shader override receives the shield colour. Its parameter name alone cannot establish position semantics. The other two members receive a translation row with either a local ID or a junction pointer. |
| `008D49F0`, `008D69D0` | Nineteen velocity call sites supply a four-word block. Three internal calls forward the block to the single-vehicle setter. |

## Graphics members

The callers of `00BAC320` and `00BACC10` load the graphics manager into ECX. Both members remove twenty bytes. Their bodies alone cannot distinguish a member call from a callee-cleaned free function. The supplied decorations and caller setup agree. The setter receives two 64-bit identifiers around a pass hash and sets only AL. The sampler receives two floats and one 64-bit identifier alongside a hidden vector destination. Its caller reads the local directly.

The nineteen corrections removed nineteen signature disagreements and two convention disagreements. The focused gate covered 450 functions in twelve units. Stack checks, alignment observations, UB findings, relocation evidence and unresolved references stayed unchanged.
