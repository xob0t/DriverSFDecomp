# Pass 287 ? W component setter

Both relative calls below have the same target, `00415430`. The project names identify the roles of those calls. The linker still lacks both external definitions. The compiled definition belongs to `AIVec4`, and the verifier retains the different-definition and multiple-symbol warnings.

| Operand | Caller evidence |
| --- | --- |
| `005646F0` | The cockpit matrix composer sets ECX to the translation row at `005646D8`. Stores through `005646EC` supply all four words before the call. The function returns the matrix in EAX. The project spelling is `Vec4fInit_SetWFromSelectMask`. |
| `0088D429` | On the successful attachment path, `0088D40E` loads the output pointer into ECX. Four writes from `0088D414` through `0088D425` precede the call. The project spelling is `Vec4fOps_SetWFromSelectMask`. |

The helper saves ECX at `0041544F`. The call at `0041547C` takes a local destination, the lane mask, the original vector and four copies of 1.0. It reads all four input words, including the old W. The helper writes the four selected words back and returns without popping arguments at `0041549E`. XYZ retain their bits and W becomes 1.0. The camera call at `005AB9F6` and sample call at `008EBA8D` independently supply only the receiver. The earlier ledger source parameter is unsupported and is retained here for separate signature review.

The cockpit downcast from a matrix row does not establish a derived object. The vehicle output also lacks a proven derived lifetime. The label check concerns the machine calls only. The C++ downcasts and different external names remain unresolved. No source, provider, compiler setting, relocation rule or UB classification changed.

The ledger comparison checked every one of 13,978 observations. Only these two operands gained function database evidence. The two callers account for 251 bytes. All 908 failed observations and 10,897 unresolved references remain. The private comparison can be replayed with `python tools/check_ledger_delta.py build/spike/integration285 build/spike/integration287`.
