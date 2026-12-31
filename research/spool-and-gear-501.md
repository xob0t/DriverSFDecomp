# Pass 501 ? Spool job scheduling and Gear manager storage

The focused check covered 406 functions in eight translation units. The full gate verified 6,026 functions and 490,623 bytes. The 30 additions cover 601 bytes. Two indexed functions contribute 217 bytes to indexed coverage, bringing it to 5,652 functions and 473,832 bytes.

## Native evidence

The constructor at 0x0059B010 installs 0x00DE4920. The scheduler owns sixteen 0x20-byte jobs. Seventeen methods are table entries and the binder at 0x0059AA30 receives two pointers from the enqueue path. Its 172 bytes of instructions precede five local switch entries. All five entries and their base verify. This accounts for the one new low-severity jump-table finding. The counter at 0x012249B0 wraps at 16 bits. When its previous value is 0xFFFF the job stores zero, so adjacent jobs can both receive zero. Unsigned storage models this behavior without assuming the original typedef.

The request supplies its kind at +0, deadline at +4, explicit duration at +0x10 and signed byte count at +0x418. Both early exits from the callback test at 0x0059AFA0 lead to 0x0059AFB9. The pointer clears and final byte clear are unconditional. The exact meanings of the last two flags and of unused stack arguments remain unknown.

The fixed-size and DL malloc allocator tables at 0x00EE16A4 and 0x00EE1720 expose the name and version at offsets +0x24 and +0x28. The fixed allocator also reads its alignment at slot +0x20. Five device destructors and the getter at 0x00407510 all read 0x01D726E0. The shared typed definition removes the separate unresolved device manager reference. All six existing references and both sequence counter references verify.

The other seven methods cover trail length, the CHAI tag, arms attachment, assist state, presence and camera target reset. Calls at 0x008E924B and 0x008E9272 select the two trail methods. The call at 0x0064A48A passes the assist flag as a stack argument. Its low byte controls whether the previous vehicle is cleared. The other four entries have table references recorded in the function ledger.

## Verification and holds

All 30 additions and their 21 relocation sites verify. The 537 headers and 176 translation units compile with nine warnings and zero duplicate symbols. The remaining 1,804 unresolved names account for 2,518 file/name pairs and include 22 matched-address mismatches. The ABI audit still reports 28 confirmed conflicts. No medium or higher UB finding was introduced.

The initial placement of the scheduler in world_small_leaves.cpp introduced a new __fltused reference. The accepted implementation lives with the other streaming jobs. An explicit sentinel let checkpoint removal at 0x0080B1E0 match but changed the existing copy constructor at 0x0080B2E0. Both variants remain isolated.

The accepted build is in `build/spike/integration501/trial08/paired/`. The same integration directory contains the native evidence in `anchors.json`, `native.json` and `job.json`.
