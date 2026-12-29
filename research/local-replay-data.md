# Replay data with translation-unit scope

Pass 255 adds a comparison rule for named read-only scalar data. Like the zero-initialized local storage check, it uses the project source path and full VC9 decoration. The record relates a specific compiled object to a location. It adds no global alias and makes no assertion about the original linkage, debug spelling or exclusive ownership.

A confirmed global record must specify the source, full symbol, size and element width. The COFF definition must be static, at offset zero in dedicated .rdata of that exact size, without another named object or any relocation. The .text DIR32 operand must identify an aligned complete element within the recorded object. The provider must cover the entire object and match the original bytes. A different ordinary global binding is an error. The checker retains normal conflict, scope and placement validation. The ordinary global rule and the constraints on zero-initialized local data are unchanged.

## Evidence

- The speed selector at `0073D380` uses elements one through five of a 24-byte array. A separate reader at `0073DAA0` scales both shot and entry indices by four at `00E29F2C`. The six values in order are 1, 4, 2, 0.5, 0.25 and 0.1 rounded to binary32. The whole sequence occurs once. The source and header return int32_t while the older function ledger says uint8_t. This remains an ABI question. The storage check does not resolve it.
- The duration test at `007389E1` loads a separate 2.0f value at `00E2989C` after the active-duration call. Its four-byte provider differs in extent and name from the array containing the same value at `00E29F34`. The supplied volatile qualifier constrains code generation. Original source qualifiers remain unknown.

Independent dsf-build reproduction is in `build/spike/000F0339/pass252` and `build/spike/000F0238/pass212`. The two original audits left the named targets unproven. The scoped comparison now verifies five array references and the threshold load. Only the speed selector changes whole-function verdict.

Run the local read-only and BSS test modules in `tests` to exercise scope, decorations, storage class, range, provider content and conflicting records. The raw integration253 and integration255 audits retain identical identities, provider records, binding conflicts and failures.
