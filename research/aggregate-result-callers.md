# Pass 289 ? Aggregate results in the signature ledger

The fifteen corrected signatures use the return types of the existing VC9 declarations. On x86 a caller can supply the address of a temporary result without that address appearing in the source argument list. The ledger retains each previous signature and the instruction addresses that support the change. The names and qualifiers come from project declarations. The observed calls cannot establish the original source spelling.

## Evidence and limits

| Entries | How the result is used |
| --- | --- |
| `004175E0`, `00417660`, `00417830` | Subtraction and multiplication return four lanes in caller storage. The two square calls are in one function. One forwards the result as the receiver of the next call, the other reads all four lanes. |
| `00489050` | Both callers provide a four-byte local for the unpacked pair and consume it in memory. Neither needs the address returned in EAX. |
| `008F0E40`, `008F4390`, `008F43E0` | The road proxy and both trajectory allocations return a handle through a local. The proxy failure exit also writes the local. Callers read the pointer through EAX. |
| `008F6B90`, `008F6EB0`, `008F6F30`, `008F7120` | Callers use one vehicle pointer, a pointer and generation, the translation row of a matrix, or an anchor pointer. The matrix observation depends on the prop vtable slot at `00E3AEE4`. The anchor lookup has one explicit vehicle argument. |
| `00BAA110`, `00BAA180` | Each shader pool call has a capacity in addition to the destination. The caller removes eight bytes. |
| `00BABF50`, `00BABFC0` | Two allocation calls at `00BAC00A` and `00BAC085` forward result storage, superseding the earlier single-caller description. The creation path consumes the target descriptor separately. Seven calls to the creation path were observed. |

The six calls to `004175A0` discard the returned address and leave the result unused. Separate storage and the project symbol support a possible return by value. The ledger remains unchanged there pending stronger evidence.

## Checks

The focused gate reproduced 264 functions across seven units and the full gate reproduced all 3,507 masked matches. The audit removed only the fifteen corresponding signature disagreements. Stack, alignment, undefined behavior, relocation observations and unresolved sites were unchanged. This is a metadata correction with no coverage gain.
