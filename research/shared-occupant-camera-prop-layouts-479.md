# Pass 479 - Shared layouts for vehicle occupants, camera services and static props

## Results

The focused gate covered 378 functions in nine translation units. The full gate matched all 5,133 functions. The match ledger is unchanged. All 14,871 relocation sites, their statuses and the binding conflicts are identical to pass 478. All 498 headers and 176 translation units compiled with nine existing warnings and no duplicate symbols. The link still has 2,051 unresolved names across 2,816 pairs.

The registry removed four conflicting definitions and one field type error. There are 1,244 errors and 2,678 warnings remaining. The ABI audit dropped two uncertain layout findings and reports 39 confirmed and 1,099 uncertain. The UB report remains at 83 medium and 282 low findings, with none high or critical.

## Occupant model IDs

The manager view combines the table pointer at +0x0C with the embedded active set at +0x14. Its full extent is unknown. The 100 signed 16-bit model IDs precede the unsigned count at +0xC8. The empty slot marker is -1. At 0x008CD1B0, assigning either -1 or 0xFFFF directly to a signed slot changed two bytes of the immediate. Copying the unsigned 16-bit representation preserves the original zero-extended load of 0xFFFF. Both match.py and the full relocation comparison confirm that the two-byte copy introduces no external call.

## Static props

The streaming and chunk-provider views now share the checked 20-byte record. The low half of the word at +8 contains the Y coordinate and the high half contains the model index. A narrow load at 0x0048D4C0 generated MOVZX and removed the mask, shortening the function from 147 to 142 bytes. A temporary copy restored the length but changed register selection. Masking the packed word directly matches all 147 bytes and avoids accessing alternate union members.

## Camera services

Both camera consumers now use one engine prefix through the scene manager at +0x350. It covers 0x354 bytes of the 0x800-byte engine. The volatile pointer slots preserve the qualifiers required across both views. This prefix is for field access only. The proposed CameraSceneOutput merge is separate because changing the matrix type also changes the decorated SetIdentity reference. The real provider remains AIMat44 at 0x0040A4F0.

## Evidence

The private trial is in `build/spike/integration479/trial07/` and the live reports are in `build/spike/integration479/`. Trials 01 and 02 document the static prop mismatch. Trials 05 and 06 document the sentinel mismatch. The final live and isolated reports agree after normalizing build timing and anonymous identifiers. The quality audit verified 285 size boundaries, 171 steering rows and 18 pointer reviews.
