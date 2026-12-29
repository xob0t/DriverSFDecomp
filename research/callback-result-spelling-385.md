# Callback result spelling in the ABI audit

The supplied Lua allocator returns a pointer. In pass 338 review 640 its expanded form produced a spacing difference between the ledger parser and Clang. Clang emits `void*(*)(...)`. The parser inserted a space before the callback declarator. Pass 385 joins the declarator directly to a result ending in a pointer or reference. Ordinary scalar return types retain the separator.

The regression fixture compares a pointer-returning allocator, a double pointer to a stdcall callback returning const data and a nested callback. The original parser produced a spurious signature finding on the positive case. The corrected parser accepts it. Changes to calling convention, qualification, indirection, nested return type or argument signedness still produce findings.

All 72 ABI tests pass. The full repository audit has identical findings, stack checks and alignment observations after accounting for the temporary checkout path in anonymous union names. The Lua typedefs and existing ledger declarations remain unchanged. The associated named-type findings remain open.