# Marker and callback operands on PC 1.04

Pass 194 binds twelve REL32 fields to existing entries and six DIR32 fields to independently located callback entries. Each uses its exact project declaration, has a zero addend and lacks a competing binding. The ledger identifies the target of each existing use. Original C++ spelling and complete class layouts remain open.

## Marker properties

The manager at Engine +764 has two distinct pools. World creation uses +2A988, with the bucket table at +39D58. Target creation uses +3A0B0 and the bucket table at +3C6C0. Both look up the key at node +8 and begin the payload at +10. The Lua wrappers use a signed 32-bit key. The archived unsigned key gives identical equality and bucket operations. Signedness in the original source remains unresolved.

| Property | Independent producer | Consumer | Node offset |
|---|---|---|---|
| Heading | 008185EE | 0080EBDC | DC |
| Willpower | 00818617 | 00810D52 | F0 |
| U and V | 00818643 through 0081866F | 0080F5CD and 0080F61E | 100 and 104 |
| Radius | 00818807 | 008124A6 | C4 |
| Show distance | 008187BC | 008119F9 | 10A |
| Zap back prompt | 008187E0 | 00811969 | 10E |
| Above car prompt | 00818824 | 00810BD6 | 10F |
| Attached text | 00818722 | 008120FE | 10 |

Match the four float results through ST0, three flags through AL, and integer and text results through EAX. The position, offset and colour setters write distinct vectors at +90, +A0 and +CC. The scale setter has two COFF declarations. Its three sites remain open. The scale getter separately returns a used output pointer missing from the archived void prototype.

## Callback evidence

| Immediate field | Entry | Independent call behavior |
|---|---|---|
| 004A3B78 | 004A3A80 | 004AB10E passes one pointer through 016DD21C, using pool 1. |
| 004A3BA3 | 004A3AE0 | 004AB0FD passes one pointer through 016DD210, using pool 0. |
| 004A3BDD | 004EB510 | 0095EDAD passes one size and uses the returned block. |
| 004A3BE7 | 004EB530 | 0095EE73 recovers the base and invokes the release pointer from its header. |
| 008F0D14 | 008F0AF0 | 00922C90 passes the worker, which holds the service at +14. |
| 008F850C | 008F7060 | 008F95DF passes two references to eight-byte scores and tests AL. The comparator orders the floats at +4 descending. |

All six use caller cleanup. The adjacent allocation and reallocation callbacks in the first two pools receive an additional tag. The ascending predicate also operates on sixteen-byte records. Keep those declarations open. No virtual table field or linker provider changes.

For local replay, use the independent traces under `build/spike/000F0151/pass189`, `000F0166/pass193` and `000F0156` and `000F0157` under their respective `pass191` directories. Compare the exact decorations and operand addresses to pass 192, keeping every owner, target and unrelated verdict fixed.
