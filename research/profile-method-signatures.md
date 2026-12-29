# Profile method source signatures

Pass 325 records source types for five confirmed methods after the [VC9 layout review](vc9-iterator-cleanup.md). The ledger keeps the prior descriptions of stack words in static evidence and preserves each decorated symbol. No game source or type aliases changed.

The name getter at 00504E20 returns a wide string by value. At 00506390, 00506630 and 00506AE0 the VC9 definitions return iterator classes by value. The callers at 0050661A, 005052DF and 00506C37 provide the result address and pass secure iterators as two words apiece. Insert also receives a value by reference. The source parameters omit hidden storage in all four cases. The wide string construction specialization at 00506720 takes mutable endpoints and a forward iterator tag. The caller at 00504E98 supplies that final slot.

All five documented cleanups agree with the independent predictions and original local exits. The measured values in address order are 4, 20, 20, 12 and 16 bytes. The five signature findings disappear, taking the total of documented checks to 282. No changes to return traversal, relocations, unresolved sites, warnings, UB findings or verified byte coverage. The two strict Gear disagreements and 210 incomplete functions remain.
