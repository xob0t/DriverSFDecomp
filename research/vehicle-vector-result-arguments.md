# Vehicle, vector and route calling signatures

Pass 351 records 63 signature corrections from pass 330 reviews 593 through 602. Of these, 23 change the result as well as the arguments. The comparison checks the old and new result spelling for each of these entries, retains the callable and convention, and checks every local return against the independent scan.

The road comparisons and vector predicates return Boolean values. The static barrier test writes AL and the caller tests AL. The square root wrapper returns the output address, which its caller reads. The route copy operations return the destination in EAX. Their callers discard the result, so the reference spelling comes from VC9. The mood lookup consumes a 32-byte predicate and two iterator words. All four exits of the wide-string append restore the receiver in EAX.

The original calls at 005CCE40 and 005CE3AB establish that the bit-four setter has callers. The provider removal function is shared by six vtables. The DDS parser has only a supplied declaration, supported by the descriptor layout and original calls. All eleven local exits have zero callee cleanup. No new definition is inferred.

Five entries stay unchanged. Callers use EAX after 008D0DB0 and 00BA75A0 despite void declarations. The heap at 008F9A20 serves two different caller types. The three callers of 00488A60 supply a fourth word, and 0050CA10 has mixed argument counts.

The audit adds 60 address checks and three by name. All 813 documented cleanups agree. The strict scan retains 210 incomplete entries and two disagreements. No code or relocation coverage changed.
