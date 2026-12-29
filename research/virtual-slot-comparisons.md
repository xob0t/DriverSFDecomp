# Comparing virtual addresses and slot evidence

Pass 253 adds `tools/check_vtable_delta.py`. Run it with the two saved integration directories as positional arguments. Both must contain the paired tree and the raw v4 audit. The direct ledger checker retains its existing scope. These comparisons test the effect of a reviewed change. Independent evidence for names must come from outside the comparison.

The new tool checks source identity, the two audit graphs, the full provider records and every site. It permits narrowly scoped vtable records and added virtual function names. Slot indices, RVAs and counts must agree with complete provider extents and PE target words. The checker preserves each failed observation and each whole-function verdict. It reports observations separately from distinct PE field addresses.

Archived passes 235 to 237 reproduce 18 observations at 15 addresses. Passes 237 to 239 reproduce eight at eight. The current pair, 251 to 253, adds 26 at 26. Each pair retains all 13,978 observations and 908 failures. The private reports are in `build/spike/integration253/tables-*.json`.

## Adapter tables

Construction and teardown use the same seven-word adapter for each module. Each factory replaces that table on the same receiver. Only the metadata entry at +14h changes in the concrete table. The bind operation is inherited at +4. The following are the adapter, factory store and concrete addresses.

| Module | Adapter | Store | Concrete |
|---|---|---|---|
| Garages | 00E14594 | 0068244C | 00E145B0 |
| Shop | 00E14AB0 | 00682D5C | 00E14B1C |
| Chase | 00E14D88 | 00684C3C | 00E14DA4 |
| FelonyVehicleSpawnManager | 00E1544C | 006852FC | 00E15468 |
| Getaway | 00E1558C | 00686E3C | 00E155A8 |
| AlleyChaser | 00E08DD8 | 0066BA6C | 00E08DF4 |

The 12 references and six bind slots above leave destructor uncertainty, Garages metadata disagreement and existing purecall failures visible. Separately the Zap controller bind and unbind calls, Highlight, PropSystem and two spooler bind calls take a Lua state and agree with their named slots. The prop visitor slot at 006684D0 instead reaches a deleting destructor. Its callback at 00668460 takes an additional float and returns a byte. Neither receives a visitor alias.

## Pool accessors

The manager constructs pools with capacities 20 and 60. Both GetBank methods take one signed index and return a bank pointer in EAX. The caller reads the name at +348h, and the accessor uses a 39Ch stride starting at +4. The two bodies differ in the capacity immediate. Neither rejects negative inputs. Only the fully decorated template aliases identify those slots. Positional placeholders remain open.

Private dsf-build reproduction material is under worker 0307 for pass 244, 0313, 0314 and 0320 through 0322 for pass 246, and 0323 through 0325 for pass 248. The existing sources and provider inventory are unchanged. No new function body or complete provider is certified by these observations.
