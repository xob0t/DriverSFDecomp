# Pass 450 | Vehicle dynamics and route markers

The route arrows caller now uses the landed `DeleteWorldMarker(uint32_t, bool)` signature. It checks the signed -1 sentinel before passing the handle. The call at 0x007D4946 targets 0x008149C0. Its relocation is the only changed symbol in the 46-function unit. The previous spelling is gone from the unresolved list and the verifier no longer reports an alias at that address.

The 40 additions cover 4,988 bytes and 61 verified relocation sites. The existing camera mask remains at PhysicsVehicle +0xC23. Four actor functions, two projections and the scrape axis use the supplied 000F080F candidates. The 33 wheel, dynamics and panel functions come from 000F0812. The source material table and PC 1.04 data at 0x00E37550 have identical SHA-256 digests across all 4,096 bytes, including 70 zero rows after the first 58. Private evidence is under `build/spike/integration450/trial01/`.

The registry has 1,367 errors and 2,618 warnings. The 59 additional warnings consist of 50 unmapped fields, eight names and one type refinement. The ABI audit reports 39 confirmed, nine safe and 964 uncertain findings. The UB audit adds two low jump-table findings and a low shift-range finding. Clearing a wheel skid bit assumes an index within the eight-wheel array. The code provides no independent range check in that function.

The wheel contact reset remains held because the registry describes individual vectors where the candidate requires a matrix object. Pool operations, insertion before the first element and unchecked vertex appends were excluded from this batch. The raw verifier still exits 1 with 546 existing failed observations.
