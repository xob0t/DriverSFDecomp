# Filter dispatcher and event result storage

The pass 251 check compares two calls against pass 247. The supporting dsf-build observations and commands are under `build/spike/000F0305/pass244` and `build/spike/000F0306/pass244`. Only the function database, the E4 importer and offline test inputs change.

## Dispatcher ownership

At `00BAAEF7` a direct call reaches `00BBC0C0`. The latter passes `00BC5460` as a callback at `00BBC1D7`. E4 previously assigned the dispatcher's name to the worker, then retained it as an alias when suffixing duplicate names. The worker keeps its address-qualified name and historical aliases except the dispatcher spelling. The offline test imports three prior naming states twice in a temporary database and checks the dispatcher remains unchanged.

In pass 249 the alias correction exposed a previously ambiguous signature. The header takes a range and queue, but the old ledger listed only the range. The caller pushes the queue and the pair's address, then recovers eight bytes. Pass 251 records the supplied interface and preserves the old description. The body reads only the range and the caller ignores EAX. Original formal parameter types and return type remain uncertain.

## Traffic event result

The call at `007A24B7` forwards a result address. The independent receive path calls the same factory at `007A2452` and reads the handle through EAX at `007A2457`. Both factory exits return the hidden destination and pop 28 bytes, consistent with six visible arguments and result storage. The prior void description with explicit output is preserved as evidence. The supplied NetworkEventSNO declaration and the object handle copy constructor explain the lowered ABI. No general equivalence between network header layouts is inferred.

Both references remain unresolved at link time. The strict comparison requires the same providers, aliases in the relocation audit, binding conflicts, failures, function verdicts and all unrelated observations. The additive ledger checker stays unchanged.
