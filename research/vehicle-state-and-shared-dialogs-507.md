# Pass 507 ? Vehicle state and shared dialogs

The focused gate matched all 908 functions in 16 translation units. The 32 additions matched individually on dsf-build and contributed 385 bytes. All nine globals and three floating-point relocations in their bodies verified. The full gate matched 6,232 functions covering 493,459 bytes. The accepted trial is in `build/spike/integration507/trial03/`.

## Vehicle state

The 204-byte powertrain starts at VehicleDynamics +0xE0 and ends at the wheels at +0x1AC. Two existing getters return its address. The gear read at 0x008AD7F0 and reverse check at 0x008BBDC0 agree on +0x178, which is 0x98 into the powertrain. The interpolation getter multiplies the accumulated time at +0x1340 by 25. The steering conversion uses the single-precision constant at 0x00E3A258.

The first-gear calculation at 0x008C2960 needs the same grouping as the other gear speed calculation. VC9 emitted the original x87 order when the ratio, wheel radius, final drive and radians conversion were grouped before multiplying by idle RPM. The writable launch multiplier at 0x00F3F36C is 2.5. The first trial differed by four bytes.

The cell-list getter returns the caller's output address. The visibility and model getters use the existing two-player and four-seat arrays. The signed model result preserves the -1 sentinel. Refreshing the nearby set sets its dirty byte and returns the existing 64-entry pool.

## World state and service methods

The settings methods return mutable and const views at +0x10C. Character update slice indices at +0x103600 and +0x103604 follow the pedestrian manager. The imposter viewport disables the same byte that its enable method sets. The billboard callback range at 0x00F3061C starts at 70. The billboard reset clears the two counts. The cleanup flag at game mode offset +0xA is independent of the four-byte mission mode at +0xC. The advertising zone count and table pointers occupy adjacent cells at 0x014367E4 and 0x014367E0.

The three interlocked spool operations share the zero-initialized count at 0x0144749C. The slot setters update the kinematics and type without changing the lane stride. The road profile predicate reads the type at +4 in the first profile. Returning bool restored the zero extension and register order missing from the first trial. The weighted pairs setter stores an opaque pointer at 0x016DA940.

## Shared data

The first dialog trial put six pointer definitions into writable storage. Seven references failed the relocation check. The six original slots at 0x00E29154 through 0x00E29168 are read-only. Four also have sign-in dialog names. Both callers now use the same six constant pointers. The title and body tables each have eleven slots, including a null at index five. The director camera and speed tables have six and three constant entries. Other providers cover the initial page, last return-page hash, two split-screen rectangles and 25 vehicle evasion categories.

The isolated and live reports agree. Verification added 105 proven sites. The link still fails with 1,764 unresolved names across 2,475 file/name pairs and 22 matched-address mismatches. The existing graphics backbuffer conflicts moved from field record 3466 to 3467 because of the cleanup flag insertion. The original and current backbuffer records are identical. The audit tools and thresholds were unchanged.

## Remaining virtual dispatch conflicts

The live report attributes 69 records to the same __purecall symbol. Of these, 58 point to 0x00C28B85. The other 11 records cover five distinct slots. The independent dsf-build reads in `build/spike/integration507/purecall-check.json` show why the conflicts must stay open.

- Seven records read 0x00EA5C34, immediately after the purecall at 0x00EA5C30. The second word points to 0x00C5AE30, which loads a member through ECX. The store at 0x00C59AAD installs a vptr at the second word itself. The shared interface extents need checking.
- At 0x00DE45EC the target 0x00791990 checks a deletion flag and stores 0x00EA5C30 through the receiver. This is a separate stage of the listener lifetime.
- At 0x00DE4470, 0x00DE4474 and 0x00DE4478 the prop callbacks return with 12, 16 and 12 bytes of stack cleanup, respectively. Their argument layouts still need proof.

The replay memory stream also needs its own overrides for slots +4, +8, +0x1C and +0x20. The base table at 0x00E2A3B0 has pure entries there. The memory stream table at 0x00E2A33C points to 0x007454C0, 0x00745970, 0x007454E0 and 0x00745520. The caller at 0x00747047 tests AL after dispatch through +0x1C. These findings are investigation notes only. This pass leaves the affected vtables unchanged.
