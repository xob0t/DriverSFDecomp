# VC9 retail iterator and member return checks

Pass 323 changes the Clang audit model only. The original VC9 build uses x86 /MT and secure iterators. The compiler evidence and original calls for the profile unit show two words per iterator, an owner or auxiliary word followed by the element pointer. Modeling the iterator aliases as raw pointers lost the first word and also lost the hidden result address.

| Entry | ABI inputs besides ECX | Cleanup in bytes |
| --- | --- | ---: |
| 00506390 string erase | caller result address and two string iterators | 20 |
| 00506630 vector erase | caller result address and two vector iterators | 20 |
| 00506AE0 vector insert | caller result address, vector iterator and reference | 16 |
| 00504E20 profile name | caller storage for the 28-byte wide string | 4 |
| 00506720 wide string construction | two pointers and a one-byte forward tag in a stack word | 12 |

The audit requires a complete definition from its own prelude and checks the canonical specialization, size, alignment and member calling convention. Only marked methods can use the wide string result and tag input rules. Unmeasured STL records stay unknown. The unit tests cover both supported and excluded cases. The original return scan remains independent of the prediction.

The private pass 294 compiler and call evidence for 445 and 446 and the pass 312 prelude experiment for 512 support these layouts. The latter also compared all 5,787 registry rows. The integrated comparison with pass 321 retained every original exit and control flow issue across 3,507 functions. Three findings moved from placeholder to signature and the same five ledger discrepancies remain visible. All 277 existing documented cleanup checks were preserved.

Both strict scans still exit 1. Direct traversal has 3,248 agreements and 257 incomplete functions. With checked relocation tables there are 3,295 agreements and 210 incomplete functions. Both flag 00401A70 and 00402180, where ordinary stack conventions do not describe the internal register inputs. No changes to game code, symbol evidence or verified byte coverage.
