# Pass 416 — Bounded Tail-Jump / Leaf-CFG Return Checker (`000F078A`) & Unlocked ABI Signatures (`000F078D`)

Two complementary Wave 3 improvements were landed together:

1. **Verification pipeline upgrade (`tools/check_abi_returns.py` + `tests/test_abi_returns.py`, `000F078A`):**
   - Added bounded BFS over matched `ranges` tail-jumps (Tier 1: `65` functions / `2,700 B`) and bounded call-free unlanded leaf CFG traversal (`max_steps=128`, rejecting all `call`, indirect, trap, and overlap instructions; Tier 2: `24` functions / `1,045 B`).
   - Resolves **89 of 210 `incomplete` functions (`-42.4%`)**: `agree` rises from `3,295 -> 3,384` (+89), `incomplete` drops from `210 -> 121` (-89), `mismatch` remains `2` (Gear `__usercall`), with `0` false positives and `12/12` offline unit tests passing (`9` existing + `3` new).
2. **Newly unlocked binary-verified `symbols/functions.jsonl` ABI signatures (`000F078D` — 8 rows):**
   - `0x007B12E0`, `0x007CC3C0`, `0x008D0CF0` (newly return-agreed via `000F078A`), `0x00593350` (hypothesis promoted via Pass 410 confirming `0x00BE8D40`), `0x005892E0` & `0x00BA13B0` (unblocked by Pass 413), plus `0x006C0C70` and `0x0076F490`.
   - Clears **-8 uncertain ABI findings (`427 -> 419`)** (`-5 symbol-signature`, `-1 symbol-placeholder`, `-2 symbol-incomplete`) with **+8 new documented stack checks (`1,633 -> 1,641`)** and `0` added findings.

## Verification

- `python tests/validate_db.py`: PASS (`19,309` function rows, `0` errors).
- `python tests/test_abi_returns.py`: PASS (`12/12`).
- `python tools/check_abi_returns.py --relocations ... --json`: `3,384` agree (+89), `121` incomplete (-89), `2` mismatch.
- `python tools/audit_abi_signatures.py`: `45` confirmed, `0` safe, `419` uncertain (`-8`), `1,641` stack checks (`+8`).
- `python tools/verify_relocs.py`, `ci_compile_link_diag.py`, `audit_ub_false_positives.py`, `generate_dashboard.py`, and `tests/run_all.ps1`: PASS with 0 regressions.
