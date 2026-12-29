# Verifier demangling for template arguments and namespaced vtables

Pass 398 fixes two identifier-parsing gaps in [verify_relocs.py](../tools/verify_relocs.py) without modifying any source file or ledger record. Twenty-four previously unproven call sites now match their existing confirmed `Class_Method` database entries, promoting 17 functions and 2,062 bytes to full relocation verification.

`identifier()` previously tested `"?$" in name` against the full decorated symbol rather than only the qualified name before `@@`. Ordinary non-template functions whose parameter or return types included template wrappers (`PtrHandle<T>`, `WeakHandle<T>`, `ObjPtrHandle<T>`, `ObjectHandle<T>`, `PtrArg<T>`, `FixedList<T,N>`, `FixedPoolHashMapBase<...>::Iterator`) stayed mangled and failed to resolve against their confirmed `Class_Method` rows. Limiting the `"?$"` guard to the pre-`@@` qualified head fixes all 24 sites while keeping template classes and functions mangled.

`check_name()` now checks exact decorated aliases before calling `identifier()`, preserving the four existing verified sites backed by raw decorated aliases (`0x00490400`, `0x008015D0`, `0x00847130`, `0x00861660`). For `??_7` vtable symbols, `@`-separated namespace segments now reverse when `"?$"` is absent, yielding `stdext_bad_alloc` rather than `bad_alloc@stdext` while leaving template vtables untouched.

The full 105-TU relocation capture and offline paired CI replay reproduced all 13,978 observations with zero regressions (`10,537 verified`, `2,533 unproven`, `908 failed`), raising dashboard coverage to 2,500 verified functions and 199,494 bytes. All 93 unit cases in [test_verify_relocs.py](../tests/test_verify_relocs.py) and the full offline verification suite passed.
