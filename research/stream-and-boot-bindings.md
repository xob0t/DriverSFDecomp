# Stream construction, boot registration and provider layout

Pass 247 changes only the function and global ledgers. The comparison against pass 245 covers every relocation, including failed observations. Run `python tools/check_ledger_delta.py build/spike/integration245 build/spike/integration247` to reproduce the five changes. Static analysis used the pinned pc-1.04 image on dsf-build. The private reproduction notes are in pass244 under worker directories 000F0301, 000F0302, 000F0306 and 000F0311.

## Two newly verified callers

- Both calls in `00782800` construct NetBitStream objects at `004EC150`. The independent NetworkController setup at `004E564F` and array setup at `004E5662` agree with a 94h stride and a cursor into the inline buffer. The two calls use ECX and no stack arguments. The existing caller convention and arity finding remains open. The caller cleans 10h on return and overwrites incoming ECX.
- `007907E0` registers the callback at `00791700` in the boot node. The shutdown dispatcher at `004083CA` calls the first word without arguments. The callback obtains the boot byte address through the getter only when the cache is empty. Other getter calls at `00791729` and `0079B4E9` populate the same cache. The project teardown name describes the shutdown role. The observed code does not free or clear the byte.

## Other verified operands and limits

The CPRT factory and the separate initializer at `0048EAE0` set the virtual base pointer at provider +8. The VC9 table at `00DD9FCC` spans eight bytes with signed entries -8 and +618h. The wrapper getter at `0048E740` reaches the tag at +620h. The vfptr at +4 is distinct.

Both `007A511A` and `007A63A2` call `0068E7E0` using component 1 as receiver. This corrects the prior sole-caller assertion. Only this member operation is associated with the Physics spelling. No full layout equivalence follows. The call to `008CEC90` passes zero to a carrier pause setter. The older AI path interpretation remains unsupported.

The three-byte Lua print stub has a known registration but lacks separate identity evidence. The no-op destructor has three additional COFF references outside the checked sites. Neither received an alias. The static vehicle teardown metadata reverses the two identities, and the observed wrappers differ from the one-byte returns. Those remain open as well. No linker provider was added.
