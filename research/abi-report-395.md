# Reproducing the current ABI report

Pass 395 refreshes the [current audit](../docs/ABI_SIGNATURE_AUDIT.md) from the supplied 105 translation units. The 269 headers in the ABI scan include ten portable headers in addition to the 259 standalone C++ compilation checks. The [93-unit audit](../docs/ABI_SIGNATURE_AUDIT_93TU.md) retains the original bytes and all ten historical citations. Its SHA-256 is `2020a6777884584c2dcae70aafdd1588f2403a77004fd8e1890d8a5add2a1dd2`.

Three anonymous union names previously included the checkout path. Clang can use different slash styles in a source location and its display name, so the audit normalizes the local filename before replacing it with the relative source path. Packing and alignment events sort by file and numeric line. The report separates known padding from the complete observation list. The current Game_Snprintf conflict concerns language linkage. Str_CopySafe also has conflicting return types.

The scratch scan retains all 707 findings and 1,477 stack checks exactly. All 110 alignment events agree after applying only the three path substitutions and numeric ordering. The strict ABI check exits 1 for the 47 confirmed conflicts. No declaration, ledger record, coverage result or failure was changed.

Run `python tools/audit_abi_signatures.py --check --markdown build/spike/integration395/review.md` in the private checkout to reproduce the report with the strict exit status. The separate strict return check retains two disagreements.