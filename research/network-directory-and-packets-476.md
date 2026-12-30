# Pass 476 ? Network directory, packets and matchmaking

All 304 focused functions and all 5,066 tracked functions matched on PC 1.04. The 35 additions cover 1,172 bytes and have no relocation sites. Matched coverage is 415,258 bytes (10.0860%). Relocation verification includes 4,351 functions and 342,841 bytes.

## Two controller objects

The engine entry at +0x588 is the object replication controller. Five headers now use one declaration. RegisterObjectManager at 0x004E52F0 reads a free pointer at +0x20D8C, advances by a 12-byte node or follows the recycled link, and appends at the two-pointer sentinel at +0x20E88. The scratch bitstream begins at +0x20E90. The field registry now describes the node pointer and both sentinel links. This removed a layout conflict, a size conflict, a field type conflict and an uncertain alignment finding.

The registered player directory is a separate object at engine +0x738. The original function labels use NetworkController for both objects. The 14 player methods use NetworkPlayerDirectory to reflect the eight 24-byte slots at +0x18. The two lookup loops at 0x00787470 and 0x007874A0 remain outside the batch pending independent boundary evidence.

## Packet and telemetry layouts

The 13 packet readers copy unaligned words into typed fields using fixed-size memcpy calls. The interest mask needs an explicit low-bit comparison to one. The vehicle history reader copies the first word separately and then copies 14 bytes together. These methods use the original fixed packet sizes and assume the caller supplies a complete packet.

Three matchmaking score methods select current, baseline or published data. Five telemetry updates use the search record at +0x200. The field registry had four-byte sizes for both records despite describing each as a 0x60-byte block. The next record starts at +0x260 and the following timer at +0x2C0. The checked declarations and corrected sizes agree with those boundaries.

The registry added seven warnings overall. The confirmed ABI and UB counts stayed unchanged. The link still has 2,084 unresolved names across 2,858 unit and symbol pairs.

Private evidence is in `build/spike/integration476/trial03/` and `build/spike/integration476/`.
