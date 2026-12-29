# Virtual table addresses and physics calls

## Address and slot verification

Pass 179 adds 22 lookup names to confirmed entries in symbols/vtables.jsonl. The table address and the bindings of its individual slots are separate questions. The live comparison with pass 176 changed 38 direct address fields. All 1,547 slot observations were identical, including their status, owner, target and errors. Every affected table provider retains unproven slots. No caller gained a fully verified verdict from a table address alone.

The two orphanage primary tables explicitly identify the vehicle manager listener at zero. The camera render subobject at +4 has an OnRenderCameraEvent entry. The secondary tables for vehicle listeners, the SNO buffer container and the audio listeners use the corresponding receiver adjustments of 4, 8, 20, 40, 44 or 68 bytes. Check the adjustment encoded in the first provider slot against the recorded subobject offset. Both SNO buffer providers agree on the four-byte table and +0x44 adjustment. This does not resolve the incompatible primary providers.

The camera and player control tables have recorded slot-zero entries. ZapVisualController has its deleting entry at slot one. For the four other primary Zap tables, compare the sequence of initialization, deletion, enable and update entries to the ledger. The two commentary pool template arguments encode 20 and 60. Their distinct release and deletion entries agree with the separate pool layouts.

The pass 178 scratch run retained unproven status on two external AI visitor tables and one external network message table. The diagnostic changed to missing slot providers. The final batch excludes those three names. No weak spelling, deleting wrapper or generated code received new credit.

## Physics call labels

The four new entries describe observed caller contracts. They do not identify original library names or supply definitions.

- PhysicsBody_Destroy at 0x00BCFBE0 takes a single opaque body and can defer release. The terrain and city wall operations clear the handle after the same call. Independent body releases in scoring at 0x00788E21 and vehicle dynamics at 0x008AC46E agree. The separate two-argument cleanup at 0x00BE89B0 is excluded.
- The two mask setters take a handle, two floats and a mask slot. The helper at 0x00C03440 locates a record. SetLimitA writes +0x14 and +0x18. SetLimitB writes +0x3BC and +0x3C0 and sets the flag at +0x3B4. The mounted prop path at 0x00871690 and wheel path at 0x008B1351 exercise both with mask 3. Only the low byte is used. The names do not establish physical axes, units or the original mask type.
- PhysicsWorld_LookupPropShape at 0x00BD5940 takes four words and returns a byte. Two Hinf descriptor builders pass the world, resource ID, descriptor and output pointer. A missing resource or 0xFFFF mapping returns zero without writing. Success changes the high byte and preserves the remaining 24 bits. The two builders and the entry behavior supply the evidence. There is no third known direct caller.
