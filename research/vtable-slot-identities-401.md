# Verified non-destructor vtable slot identities

Pass 401 adds 17 confirmed-static function rows and 4 alias updates in [functions.jsonl](../symbols/functions.jsonl) covering 21 independently verified non-`??_E` virtual method targets (8 Lua `BindToLua` methods, 4 missing aliases on already-confirmed rows, 5 Zap virtuals, and 4 unique-body virtuals across `ReplayMemStream`, `NetReplicatedObject`, and `CutsceneTransformTrackBase`). Five additional proven targets (`0x0066F850`, `0x00677A90`, `0x00CE8DD0`, `0x00CE8FA0`, `0x00CE9050`) remain outside this commit to avoid shifting unresolved CI category buckets.

Together with Pass 400's `??_EPlayerZapTransitionMgr` weak alias, verifying `PlayerZapTransitionMgr::Init` (`0x007C1910`) and `PlayerZapTransitionMgr::Update` (`0x007C24C0`) completes all four slots of `??_7PlayerZapTransitionMgr@@6B@` (`0x00E2E380`), upgrading three `.text` vtable provider references and promoting two whole functions (`0x007C18C0` and `0x007C2110`, +121 bytes) to full verification.

All 23 targeted vtable slot observations (`322 -> 345 verified`, `606 -> 583 unproven`, `619 failed` unchanged) verified cleanly with zero CI, ABI, UB, or dashboard regressions. Reproduce the binary proofs with `python -B build/spike/000F0757/proof.py`.
