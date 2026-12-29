# Direct calls and Gear manager storage

The ten local names in pass 199 affect nine REL32 and five DIR32 operands. Each operand has zero addend. The existing signatures remain in place.

* Both safe-copy labels have the same four-argument cdecl encoding. The copies at 004CF53D, 004CF54F and 004CF561 share 48 bytes of cleanup. The provider at 00903BB0 checks both limits and returns zero or -1. Both names retain the multiple-symbol review.
* Reflection at 00DE9AE8 and the facade at 005AAB70 pass one camera handle to the controller. Its map search and one-word cleanup identify the deletion method at 005AC9A0.
* The lane worker at 008F0AF0 contains a call at 008F0B47 missing from the archived graph. The receiver comes from service +188. Six arguments agree with the typed occupancy method at 008EF730, including a fifth float called speed in the ledger and radius in C++.
* The displayed speed wrapper at 00654171 consumes a float from ST0. Three independent uses of the vehicle selector at 008018B0 consume the full model ID from EAX. The nearest-vehicle selector only writes AL and remains separate.
* The text setter at 00815D60 accepts a string from Lua at 00664703. The icon setter at 00815E20 writes the two words of the UID at +A8 and +AC. It has one direct caller. Both methods use the target marker pool at +3C6C0. The style argument still has conflicting signedness.
* The v5 ANOD header in ECX is preserved in the wrapper at +4. The sole direct call targets 0048D950. The header fields and 20h stride agree with the separately catalogued relocation routine.
* The startup object at +18A8 is published at 004076AD. The manager pointer at 01D726E0 is distinct from the device bundle at 01D726DC. An outside load at 00CF5385 leads to the device list at +194 and +198. Shutdown poisons the pointer at 00CFB97E. This establishes the five mapped loads only. It does not determine the object extent or the ten generated references without owner anchors. The separate allocator has 127 pointer slots before the counter, conflicting with the header's 128.

The independent traces are in the local pass 193 report for worker 171 and the pass 195 reports for workers 174 through 177 and 182. To check the exact observed effect after reviewing the evidence, run the [offline comparison](../tools/check_ledger_delta.py) from the project root.

    python tools/check_ledger_delta.py build/spike/integration196 build/spike/integration199

The comparison validates each raw report against its own saved tree. It checks that the changed operands are precisely the new ledger names and that the other observations retain their results. A successful comparison cannot establish the evidence for an individual name.
