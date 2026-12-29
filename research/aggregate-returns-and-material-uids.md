# Pass 279 ? Return storage and material identifiers

The audit compares a supplied C++ declaration with the signature in the function ledger. An aggregate result often adds a hidden destination to the x86 stack. Counting that destination as an explicit argument as well changes the apparent arity. Each corrected row retains its earlier signature and adds specific observations from callers and the callee. The supplied VC9 symbols establish project types and qualifiers. The original source spelling remains unknown.

## Caller evidence

| Entries | Result observed |
| --- | --- |
| `00401E80`, `00401ED0` | All three callers use the returned address for assignment and separately release the temporary string. The second member accesses a string object through its reference. |
| `004123D0` | Five calls consume a pointer through EAX. Both exits populate the one-word handle, including the null case. |
| `004154A0`, `004155F0` | Normalization fills four lanes. The extents calculation takes an index and an optional configuration pointer. The helper reads configuration offset `29C4h` and the W mask selects 1.0, correcting the old statement that it clears W. |
| `004894D0`, `0048D4C0` | The scale and position calls use four-word destinations. Position includes the additional caller at `0048D158`. The distinct receiver layout descriptions remain separate. |
| `0048C050` | Both callers compare two bounds in memory. The signed key pointer follows the hidden range destination. Neither caller needs the address echo. |
| `008F1880`, `008F24D0` | Velocity is read through EAX. The tangent wrapper forwards its own buffer before the index and interpolation factor. |
| `008F3900`, `008F39A0`, `008F3B10`, `008F3B60` | The four time samplers have 23 direct calls. All seven exits return the destination address and remove the destination and time words. |
| `00BA7640`, `00BA7720`, `00BA7800`, `00BA78A0` | Eleven direct calls supply a matrix destination and four floats. The constructor writes all sixteen elements. The builders leave cleanup to their callers. |

No direct caller was found for the packed color routine at `004893B0`. Its project declaration agrees with the callee, but the ledger stays unchanged pending independent caller evidence.

## Material identifiers

The setters at `00BAA290` and `00BAA300` compare both words of one 64-bit identifier. Loader paths supply a single pair. The getter wrapper at `00BAB8C0` receives a manager in ECX and pops the UID. The helper at `00BAE010` uses caller cleanup. Both pass the result in EDX and EAX. The wrapper overwrites ECX, so its body alone would leave the receiver ambiguous. The two manager loads at the call sites and the project member declaration support the correction.

## Verification

Twenty-two signature changes removed twenty-two arity or result disagreements and one calling convention disagreement. The remaining 2,250 uncertain findings, 47 confirmed and 28 safe findings are retained. The stack checks, alignment observations, relocation records and unresolved references are unchanged. This review changes no implementation or coverage count.
