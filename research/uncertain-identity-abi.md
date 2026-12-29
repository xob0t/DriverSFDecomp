# Measured calling conventions and uncertain identities

Pass 341 reconciles nine signatures with the supplied VC9 definitions. The eight entries already marked as hypotheses keep that status and their incomplete findings. Only the diagnostic text for their signatures changes. The evidence comes from private reviews 494, 495, 529, 539, 546 and 548.

At 00503B50 the confirmed profile validator receives its blob in ECX with no stack arguments. Both exits return a full integer. The earlier missing convention made the ledger count the blob as an ordinary parameter. The unsigned spelling of the two arguments to the empty stub at 00583110 comes from VC9. Its caller at 00538ACE supplies ECX and both words, which the callee pops. This supersedes the earlier claim that there were no callers.

The commentary accessors load bytes but return full integers. One result feeds signed division. The other has only a zero test, so its signedness comes from VC9. The call at 0085DA24 followed by a test of AL contradicts both previous claims of no direct callers for 00BA6B70. The Boolean result leaves the geometry attribution open.

The three floating inputs at 00489CC0 come from single-precision x87 stores. The three string constructors take a buffer and signed length, a pointer to unsigned 16-bit units, and a const object reference respectively. Project type names describe the supplied source. Original class identities remain uncertain.

The check compares every changed record, including its status and evidence history, and requires identical diagnostic sites for all eight hypotheses. Nine signature findings, one missing convention on the confirmed entry and one convention conflict are resolved. All 544 documented checks agree. The two strict return disagreements, 210 incomplete scans and all relocation and linker failures remain.
