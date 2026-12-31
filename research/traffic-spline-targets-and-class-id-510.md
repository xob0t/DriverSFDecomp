# Traffic spline targets and the MmDk class ID, pass 510

The focused gate matched 547 functions across 11 translation units. The full gate matched 6,329 of 18,242 functions, covering 496,302 of 4,117,174 native bytes. The 32 additions account for 622 bytes. The isolated and live relocation, ABI, type and undefined-behavior reports agreed byte for byte.

## Traffic

The civilian initializer at `0x0064E4B0` writes nine words. Its caller supplies a stack record, and `0x0064E500` copies that record into an interloper entry. The AI constructor at `0x00462BB0` instead installs table `0x00DD7B80`, initializes an evaluation cache and iterator, and writes through byte `+0xA8`. The sample now owns the nine-word initializer. The AI target retains its matrix setter and gains 14 methods. The C++ target covers the observed prefix. Its compiled size of `0xAC` does not establish the native allocation size.

The table has 19 observed slots. Slots 3 and 6 independently return the matrix address. Slots 9, 13 and 15 return floating-point zero, and slot 11 returns false in AL. These four three-byte entries explain the four additional low-severity findings. The numbered methods have provisional names. The source models the table pointer explicitly and leaves the unverified virtual interface open. Slot 0 was already covered. Slot 1 is a bare return, and slots 2, 4 and 5 remain outside this pass.

At `0x0077C050`, the road uses a lane stride of `0x7FC`. The active list starts at lane offset `+0x4C8`. Its begin operation reads the sentinel link relative to that list. The tail cursor at `+0x4C4` passes through two node payloads to reach a 28-byte traffic slot. The native caller supports a one-word cursor returned through a buffer. The original iterator template name remains unknown. The pooled spline track retains its separate stride of `0x16C`.

## Other layouts

- The scene model tables at `0x00E370E0` and `0x00E37118` select different state queries at slot 12. The second model also exposes its pending byte through slot 16.
- The camera completion listener receives one effect word. The observed handler at `0x007A9B40` returns with four bytes of stack cleanup. The scoring handlers consume eight. The camera list uses a separate pointer type and four slots followed by the count at `+0x22C`.
- The pedestrian validity flag is cleared before the vector assignment. The two driving tracker declarations agree on the collision threshold at `+0x1CE8`. The siren collection contains twelve 24-byte entries followed by a signed count. The particle capacity comparison uses unsigned arithmetic on the signed pool counters.
- Both new relocations belong to the radius timer. The multiplications reference 120 at `0x00DDA8FC` and the single-precision approximation of 1/30 at `0x00DD95F0`, in that order. Both targets verified.

## Linkage and remaining uncertainty

The MmDk registration code at `0x00B24757` checks a zero-filled word, builds a packed class ID from the hierarchy depth and path, and stores it at `0x016E51D0`. It stores the address separately at `0x016E5198`. The getter at `0x006D4050` reads the ID, and the mask test at `0x006D4010` consumes the depth nibble. Defining the unsigned word resolves one external symbol and its three references. The historical symbol spelling is retained.

The full link still fails with 1,749 unresolved names, including 21 matched-address mismatches. The ABI audit has 27 confirmed conflicts and 1,160 uncertainties. The 25 new uncertainties comprise 19 missing symbol records, four placeholder records and two signature questions. The type registry has 1,227 errors and 2,691 warnings. The pedestrian layout removed two errors. The additional warnings concern field names and fields without ledger entries. The undefined-behavior audit has 83 medium and 298 low findings, with none higher.

The verifier counts 5,821 verified functions, 297 unproven and 211 failed. Across 16,288 sites, 15,029 verify, 960 remain unproven and 299 fail. The dashboard uses a stricter classification for 20 functions. All 32 new functions verify under both classifications.
