# Menu overflow, Lua state and matrix operations, and two storage aliases

Pass 263 uses reproducible private dsf-build checks in the numbered directories under `build/spike`. See 348 through 350 in pass 254 and 352 in pass 256. Run `python tools/check_ledger_delta.py build/spike/integration259 build/spike/integration263` for the paired check.

* The overflow menu lookup at 00AD7D10 takes the original slot ID and a receiver at table +39Ch. The separate ordinal walk at 00AD80E0 and flat search at 00AD7FA0 confirm the head after the 230 inline slots. Only two calls and a tail transfer are mapped. Two unlocated inline copies, full object size and property types remain open.
* The public Lua state close path at 005F4F70 selects the main state, processes __gc and reaches the allocator through 005F4C80. The two package close references and DeleteLuaState argument discrepancy remain open.
* The matrix reader at 00601340 uses the matrix registry entry and copies 16 floats in payload order. Viewport, minimap and four particle setters independently supply the final output buffer. The three mapped uses ignore any register result.
* Startup installs (1, 1, 0, 0) at 01438864. Manager initialization and shield deletion consume the same transform. All four original addends remain. The getAIEvadeType registration leads to the 25-word category table at 00F3EDD0. The getter does not enforce a category bound.

The isolated pass 261 additionally tested two spellings for 006012F0. Its six vector fields introduced an uncertain argument comparison between LuaVec4f * and float *. Excluded both here, preserving the multiple-symbol review. No provider, historical spelling or new implementation is claimed. Twelve observations gained verification. Five functions totaling 671 bytes crossed the whole-function threshold.
