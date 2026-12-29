# Verified weak scalar-deleting destructor aliases

Pass 400 appends 105 independently proven VC9 weak deleting-destructor aliases (`??_E...@@UAEPAXI@Z`) to existing confirmed rows in [functions.jsonl](../symbols/functions.jsonl) (6 single-blocker slots from `000F0740`, 11 from `000F0741`, and 88 confirmed non-single-blocker slots from `000F0754`; the 3 `hypothesis` rows and all 85 rejected/held candidates remain untouched).

Each alias is backed by an independent PC 1.04 executable-section scan of the VC9 COMDAT `??_G` helper with only COFF relocation fields masked, selecting the target VA uniquely without using the vtable slot or `operator delete` as selection keys, plus post-selection confirmation of slot pointer, bit-0 flag test, conditional free (`0x00C2875A`), `EAX` receiver restore, `ret 4`, and exact instruction-level equivalence with zero extra cleanup.

[check_weak_delta.py](../tools/check_weak_delta.py) was generalized (with 12 unit cases in [test_weak_delta.py](../tests/test_weak_delta.py)) to verify non-zero destructor slot offsets (`+4` and `+20`), template class names (`CommentaryBankPool<20>` / `<60>`), identical multi-TU COMDAT `ANY` fallbacks, and unchanged retained `ScalarDeletingDtor`/`ScalarDeletingDestroy` and reverse-alias review notes.

Running `python tools/check_weak_delta.py build/spike/integration399 build/spike/integration400` verified all 105 slot addresses, 110 `.text` provider reference upgrades, and 32 promoted whole functions (+1,815 bytes), raising dashboard coverage from 2,511 functions (201,204 bytes) to 2,543 functions (203,019 bytes) with zero regressions and all 908 failed observations unchanged.
