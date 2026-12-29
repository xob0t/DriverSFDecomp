# Engine service registry storage

Pass 381 verifies three replay references to the four-byte receiver at 0144984C. WriteEndMarker at 0074D600 and StepRecord at 0074DD80 gain full relocation verification, covering 234 bytes. This brings the total to 2,482 functions and 197,360 bytes.

## Evidence

The pc-1.04 startup table contains 00DB5070 at 00DD528C. The initializer reads the engine pointer at 00FE7228. On a miss it calls 0040A690 and publishes the result to 00FE7228. Both paths store EAX at 0144984C through 00DB5083. The replay system and film director independently use the same cache and getter, then read the replay service at Engine +22C.

The preceding 507-entry service table starts at 0144905C and ends at 01449848. Class factory code at 0086A4C0 and 0086A4F0 uses the next DWORD as a separate table cache. The formatting buffer starts at 01449850. Both 0086A56F and 0086A604 pass its address with length 2000 hex. The store fills the four-byte interval between these neighbors. The replay header checks size and member offset on x86. The medium wrapper finding now reports one field and four bytes.

Pass 216 review 244 recovered 49 receiver loads for 20 indices. The getter ignores ECX and uses the separate singleton cache. The stored pointer has no inferred ownership or lifetime. Pass 354 review 698 independently established the neighboring addresses and pointer provenance. The replay transcript is in `build/spike/integration381/registry-check.txt`.

## Verification

The layout-only trial leaves every relocation and owner unchanged. Running `python tools/check_ledger_delta.py build/spike/integration381/layout-only build/spike/integration381` isolates the global entry. Only 0074D60F, 0074DDA9 and 0074DDCB gain verification. The two unmapped COFF fields remain unassigned. The linker still has five references to this unresolved symbol. The owner estimate changes from unknown to internal. No defining unit or implementation was added.