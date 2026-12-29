# Engine cache and Lua state storage on PC 1.04

Pass 190 identifies two four-byte storage locations in the existing caller code. The project aliases in [the global ledger](../symbols/globals.jsonl) leave the original runtime provenance and all type reviews intact.

## Engine cache

The initializer at `0040A690` zeros the directory beginning at `00FE7234`, links a destructor node at `00FE722C` and returns the directory address. Callers publish EAX in the distinct cell at `00FE7228`. Compare `work/campaign_d/tu01_part2.c` lines 3250?3268 and the service creator output at `tu26_part1.c` lines 6846?6860.

For a local replay, use the pass 185 evidence in `build/spike/000F0143/pass185/evidence.json`. Check the 91 input digests. From each annotated owner and its declaration, form the VC9 name with the local class key. Match each event against the numbered row in `work/exports/engine_offsets.jsonl` by function, instruction address and text. The export preselects cross-references and cannot discover a competing address. Check completeness separately by comparing the multiset of unit, owner, operand address and full decoration against every anchored `?g_EngineSingleton@@` field in the pass 188 relocation report. Only then compare destinations and addends.

The 187 accumulator loads and 189 stores place the operand at instruction +1. The single direct comparison at the cache guard in `00510400` uses +2. All 377 operands across ten decorations, 152 owners and 19 units have a zero addend. The archived assignments include 188 direct guards and one early return. Count stores independently of loads because two branches can publish after one load.

The archive records 190 direct service accesses across 60 offsets within the local layouts. For the following checks, join the setup function to `work/exports/callgraph.jsonl` and require calls to both `0086A4C0` and `0040A690`. Check the directory write against a paired read and an outside read at the same offset. The 18 outside functions are absent from the paired relocation owners. Indexed or delayed references may be absent from the archived offset scan.

| Offset | Setup instruction | Paired functions | Outside instruction | Outside function |
|---|---|---|---|---|
| 0x138 | 0x00537362 | 0x00415200, 0x00413530 | 0x008D4DF3 | 0x008D4B50 |
| 0x794 | 0x00536F40 | 0x00416470 | 0x0042899B | 0x00428770 |
| 0x68C | 0x00537D75 | 0x00410680 | 0x0047F8B2 | 0x0047F890 |
| 0x74C | 0x00537045 | 0x007328A0 | 0x007344F4 | 0x00734190 |
| 0x748 | 0x0079B014 | 0x007328A0, 0x0082A230, 0x00514A50 | 0x0073451A | 0x00734190 |
| 0x720 | 0x006C7AD7 | 0x0072CCC0 | 0x006FA956 | 0x006FA8D0 |
| 0x1E8 | 0x0079AFC3 | 0x0072F0E0 | 0x0076C1B8 | 0x0076C0B0 |
| 0x29C | 0x0054566D | 0x008241D0 | 0x00824246 | 0x00824210 |
| 0x2A8 | 0x005370DB | 0x00829340 | 0x00829755 | 0x00829460 |
| 0x728 | 0x0079AF55 | 0x00827880 | 0x00794F0A | 0x00794BC0 |
| 0xC | 0x0086669B | 0x0050E300 | 0x005220F4 | 0x00522090 |
| 0xC | 0x0086669B | 0x00729980 | 0x005A8F4D | 0x005A8F20 |
| 0x1C | 0x00864DD1 | 0x0074AC80, 0x005028D0, 0x00738B30 | 0x0085D180 | 0x0085CF60 |
| 0x22C | 0x007970B3 | 0x0051D290, 0x00741320, 0x007389B0 | 0x0073E866 | 0x0073E850 |
| 0x314 | 0x0048A7D1 | 0x005148D0 | 0x008E6C11 | 0x008E6B80 |
| 0x120 | 0x005E4C37 | 0x005E7D80 | 0x0065A9BB | 0x0065A9A0 |
| 0x1F4 | 0x00698435 | 0x00729980 | 0x005A8F72 | 0x005A8F20 |
| 0x14 | 0x008666F5 | 0x00593290, 0x005E4630, 0x0058A7B0 | 0x006B8355 | 0x006B8150 |
| 0x174 | 0x0059FF48 | 0x0058A8A0 | 0x0058CD2E | 0x0058CC90 |
| 0x16C | 0x0059FDF9 | 0x005855A0 | 0x00585677 | 0x00585610 |

The alias applies to the cache cell. The [declaration audit](abi-engine-views.md) still applies to the nominal types, volatility and divergent service names. The 86 unanchored COFF references lack a caller proof. The 352 class-static operands retain their separate review, including the renderer adjustment at +0xF0. The [181 wrapper transfers](verification-v4.md) still have competing providers.

## Lua VM

At `005E7DBC` the initializer calls lua_newstate. The store at `005E7DC2` publishes the result at `0122B498`. Registration loads it at `005E4C71` and `005E4FB8`. Shutdown calls lua_close at `005E7E81` and clears the slot at `005E7E9B`. All 25 operands in seven owners use `?g_luaState@@3PAUlua_State@@A` and pass the loaded pointer to a Lua API. Check the four declarations in ZapAttackShield, ZapCoreExtended, CityLockAutoPilot and CityLockBarriers against the archived operand list in `build/spike/000F0144/pass185/comparison.json`. All 134 other references retain their prior results, including the distinct void pointer review. The spool enum object remains outside this change because its class definitions conflict.
