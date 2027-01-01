# Driver: San Francisco · PC 1.04 matching progress

Regenerate with `python tools/generate_dashboard.py`. Run `python tools/generate_dashboard.py --validate` to check without writing.
Open [the interactive dashboard](dashboard.html) offline or read [the JSON report](dashboard.json).

- **Indexed code coverage** · 553,425 / 4,117,174 B (13.4419%) across 6,805 indexed functions
- **Matched-span coverage** · 594,197 / 4,117,174 B (14.4322%) with relocations masked
- **Fuzzy coverage** · 14.4322% by weighted span

**7,687 / 18,242 functions** (42.1390%) · 7,687 tracked · 271 landed source files · 20 subsystems · 28 / 28 active bands

0 fuzzy-only functions (0 B). Weighted fuzzy coverage totals 594,197.0 B.

## Span reconciliation

The denominator sums Reflections engine code in the TU atlas within the PE `.text` section. The landing gate compares original spans with relocation fields masked. Remaining counts subtract landed spans and functions from atlas totals.

The AOT index agrees with the atlas in every native band. 1408 `SIZE` annotations account for +40,772 B net.

| Component | Bytes |
|---|---:|
| Indexed code | 553,425 |
| Switch-table data (70 tables) | +3,663 |
| Switch-table alignment | +107 |
| Internal alignment gaps | +2,484 |
| Additional code beyond indexed sizes | +932 |
| Tail exclusions | −402 |
| Unindexed functions (882) | +34,088 |
| Gaps and switch data already counted above | −100 |
| **Matched spans** | **594,197** |

Unindexed entries · `0x00404E40` `0x00404E50` `0x00404F80` `0x00407B80` `0x00407B90` `0x00409140` `0x004123C0` `0x00462A10` `0x00462A40` `0x00462A50` `0x00462A60` `0x00462A70` `0x00462A80` `0x00462AA0` `0x00462AB0` `0x00462AD0` `0x00462AE0` `0x00462AF0` `0x00462B00` `0x00462C90` `0x00463130` `0x0047FF10` `0x0047FFC0` `0x00482000` `0x00482280` `0x00484020` `0x004876E0` `0x00487710` `0x00487720` `0x00487770` `0x00489D10` `0x0048C020` `0x005080C0` `0x00508150` `0x00508180` `0x005082A0` `0x005084D0` `0x00508510` `0x00508560` `0x0050A170` `0x0050D080` `0x005196E0` `0x00519700` `0x00519740` `0x00519750` `0x00519760` `0x00519790` `0x005197A0` `0x005197B0` `0x005197C0` `0x005197F0` `0x00519810` `0x00519840` `0x0051A840` `0x0051A850` `0x0051A860` `0x0051A870` `0x0051A8A0` `0x0051A900` `0x0051A920` `0x0051A960` `0x0051A970` `0x0051A980` `0x0051A9B0` `0x0051A9C0` `0x0051A9D0` `0x0051A9E0` `0x0051AA10` `0x0051AA30` `0x0051AA60` `0x0051AD00` `0x0051AD10` `0x0051AD20` `0x0051AD30` `0x0051AD60` `0x0051ADF0` `0x0051AE10` `0x0051AE50` `0x0051AE60` `0x0051AE70` `0x0051AEA0` `0x0051AEB0` `0x0051AEC0` `0x0051AED0` `0x0051AF00` `0x0051AF20` `0x0051AF50` `0x0051B220` `0x0051B230` `0x0051B240` `0x0051B250` `0x0051B280` `0x0051B2E0` `0x0051B300` `0x0051B340` `0x0051B350` `0x0051B360` `0x0051B390` `0x0051B3A0` `0x0051B3B0` `0x0051B3C0` `0x0051B3F0` `0x0051B410` `0x0051B440` `0x0051B660` `0x0051B670` `0x0051B680` `0x0051B690` `0x0051B6C0` `0x0051B720` `0x0051B740` `0x0051B780` `0x0051B790` `0x0051B7A0` `0x0051B7D0` `0x0051B7E0` `0x0051B7F0` `0x0051B800` `0x0051B830` `0x0051B850` `0x0051B880` `0x0051BB40` `0x0051BB50` `0x0051BB60` `0x0051BB70` `0x0051BBA0` `0x0051BC00` `0x0051BC20` `0x0051BC60` `0x0051BC70` `0x0051BC80` `0x0051BCB0` `0x0051BCC0` `0x0051BCD0` `0x0051BCE0` `0x0051BD10` `0x0051BD30` `0x0051BD60` `0x0051C020` `0x0051C030` `0x0051C040` `0x0051C050` `0x0051C080` `0x0051C0E0` `0x0051C100` `0x0051C140` `0x0051C150` `0x0051C160` `0x0051C190` `0x0051C1A0` `0x0051C1B0` `0x0051C1C0` `0x0051C1F0` `0x0051C210` `0x0051C240` `0x0051C510` `0x0051C520` `0x0051C530` `0x0051C540` `0x0051C570` `0x0051C600` `0x0051C6B0` `0x0051C6C0` `0x0051C770` `0x0051CAC0` `0x0051CAD0` `0x0051CAE0` `0x0051CAF0` `0x0051CB20` `0x0051E790` `0x00543CC0` `0x0054B1E0` `0x00559410` `0x005594A0` `0x0055A120` `0x00566990` `0x00566A70` `0x00566CA0` `0x00566D70` `0x00566E50` `0x00567290` `0x00567B30` `0x00583000` `0x00586FE0` `0x00597B30` `0x0059AB70` `0x0059AC30` `0x0059ACA0` `0x0059ACE0` `0x0059ACF0` `0x0059AD20` `0x0059AD70` `0x0059AD80` `0x0059AD90` `0x0059ADA0` `0x0059AE10` `0x0059AE20` `0x0059AE30` `0x0059AFD0` `0x0059AFF0` `0x0059B000` `0x0059C250` `0x0059C270` `0x0059C290` `0x0059C2C0` `0x0059C2E0` `0x0059C2F0` `0x0059C300` `0x0059C310` `0x0059C320` `0x0059C330` `0x0059C340` `0x0059C350` `0x0059C360` `0x0059C370` `0x0059C380` `0x0059C390` `0x0059C3C0` `0x0059C3D0` `0x0059C3E0` `0x0059C3F0` `0x0059C410` `0x0059C450` `0x0059C460` `0x005A8540` `0x005A8570` `0x005AB5D0` `0x005AB5E0` `0x005AB5F0` `0x005ACB70` `0x005ACBE0` `0x005ACC00` `0x005B5A70` `0x005B5A80` `0x005BB160` `0x005BB260` `0x005BEF70` `0x005BEF80` `0x005C6860` `0x005CB790` `0x005D47C0` `0x0060FC20` `0x0060FCA0` `0x0060FCC0` `0x00610730` `0x00610870` `0x00610920` `0x00610980` `0x00610DD0` `0x00610EE0` `0x006140B0` `0x00614120` `0x00614190` `0x00614200` `0x00614270` `0x006142E0` `0x00614350` `0x006143C0` `0x00614430` `0x00614640` `0x006146B0` `0x00614720` `0x00614790` `0x00614800` `0x00614870` `0x006148E0` `0x00614950` `0x006149C0` `0x00614A30` `0x00614AA0` `0x00614B10` `0x00614B80` `0x00614BF0` `0x00614C60` `0x00614CD0` `0x00614D40` `0x00614DB0` `0x00614E20` `0x00614E90` `0x006152E0` `0x006153C0` `0x00615770` `0x00615850` `0x006158C0` `0x00615A20` `0x006164E0` `0x006165E0` `0x006166E0` `0x00616A90` `0x00616F90` `0x00617000` `0x00618A50` `0x00618B00` `0x00618B80` `0x0061E6F0` `0x0061E700` `0x0061E720` `0x0062B740` `0x0062B780` `0x0062B8C0` `0x0062B920` `0x0062B980` `0x0062B9D0` `0x0062BA20` `0x0062C350` `0x0062C3A0` `0x0062C3F0` `0x0062C440` `0x0062C490` `0x0062C4E0` `0x0062C530` `0x0062C580` `0x0062C5D0` `0x0062C620` `0x0062C670` `0x0062C6C0` `0x0062C710` `0x006308D0` `0x00630920` `0x00630970` `0x006309C0` `0x00630A10` `0x00630A60` `0x00630B30` `0x00630B60` `0x00630D20` `0x00633F50` `0x00633FE0` `0x00634070` `0x00634100` `0x00634190` `0x00634220` `0x006342B0` `0x00634340` `0x006343E0` `0x00634470` `0x00634500` `0x00634590` `0x006346B0` `0x00634740` `0x00634880` `0x006348E0` `0x00634940` `0x0063F650` `0x0063F6E0` `0x0063F850` `0x00640530` `0x00640560` `0x00640590` `0x006405C0` `0x006405F0` `0x00640620` `0x00640650` `0x00640680` `0x006406B0` `0x006406E0` `0x00640710` `0x00640740` `0x00648420` `0x006484C0` `0x00648560` `0x00648600` `0x006486A0` `0x00648740` `0x006487E0` `0x00648880` `0x00648920` `0x006489C0` `0x00648A60` `0x00648B00` `0x00648BA0` `0x00648C40` `0x00648CE0` `0x00648D80` `0x00648E20` `0x00648EC0` `0x00648F60` `0x00649000` `0x006490A0` `0x00649140` `0x006491E0` `0x00649280` `0x00649320` `0x006493C0` `0x00649460` `0x00649500` `0x0064D8C0` `0x0064D8F0` `0x0064D970` `0x0064D9A0` `0x0065BED0` `0x0065BF40` `0x0065BFB0` `0x0065C020` `0x0066E610` `0x0066E720` `0x00678D40` `0x00678E00` `0x00678EA0` `0x00678F30` `0x00678FE0` `0x00679030` `0x006790C0` `0x00679110` `0x006793A0` `0x00679450` `0x006794A0` `0x006794E0` `0x00679530` `0x00679570` `0x00679640` `0x00679690` `0x006796D0` `0x00679780` `0x00679880` `0x006798D0` `0x00679910` `0x00679A50` `0x00679AF0` `0x00679BD0` `0x00679CC0` `0x00679D10` `0x00679D50` `0x00679DA0` `0x00679DE0` `0x00679FC0` `0x0067A040` `0x0067A080` `0x0067A0C0` `0x0067A140` `0x0067A180` `0x0067A1C0` `0x0067A240` `0x0067A2C0` `0x0067A300` `0x0067A340` `0x0067A380` `0x0067A3C0` `0x0067A440` `0x0067A4D0` `0x0067A550` `0x0067A590` `0x0067A5D0` `0x0067A610` `0x0067A650` `0x0067A690` `0x0067A6D0` `0x0067A710` `0x0067A750` `0x0067A790` `0x0067AA00` `0x0067AA40` `0x0067AA80` `0x0067AAC0` `0x0067AB00` `0x0067AB40` `0x0067AB80` `0x0067ABC0` `0x0067AC00` `0x0067AC40` `0x0067AC80` `0x0067ACC0` `0x0067AD00` `0x0067AD40` `0x0067AD80` `0x0067ADC0` `0x0067AE00` `0x0067AE40` `0x0067AE80` `0x0067AEC0` `0x0067AF00` `0x0067AF40` `0x0067AF80` `0x0067AFC0` `0x0067B000` `0x0067B040` `0x0067B080` `0x0067B0C0` `0x0067B100` `0x0067B140` `0x0067B180` `0x0067B1C0` `0x0067B200` `0x0067B240` `0x0067B280` `0x0067B2C0` `0x0067B300` `0x0067B340` `0x0067B380` `0x0067B3C0` `0x0067B400` `0x0067B440` `0x0067B480` `0x0067B4C0` `0x0067B500` `0x0067B540` `0x0067B580` `0x0067B5C0` `0x0067B600` `0x0067B640` `0x0067B680` `0x0067B6C0` `0x0067B700` `0x0067B740` `0x0067B780` `0x0067B7C0` `0x0067B800` `0x0067B840` `0x0067B880` `0x0067B8C0` `0x0067B900` `0x0067B940` `0x0067B980` `0x0067B9C0` `0x0067BA00` `0x0067BA40` `0x0067BBF0` `0x0067BC30` `0x0067BCC0` `0x0067BD00` `0x0067BD40` `0x0067BD80` `0x0067BDC0` `0x0067BE00` `0x0067BE40` `0x0067BE80` `0x0067BEC0` `0x0067BF00` `0x0067BF40` `0x0067BF80` `0x0067BFC0` `0x0067C000` `0x0067C040` `0x0067C080` `0x0067C110` `0x0067C2E0` `0x0067CE50` `0x0067CEC0` `0x0067CF10` `0x0067CF50` `0x0067CFB0` `0x0067ECE0` `0x0067ED40` `0x0067EDA0` `0x0067EE00` `0x0067EE60` `0x0067EEC0` `0x0067EF20` `0x0067EF80` `0x0067EFE0` `0x0067F040` `0x0067F0A0` `0x0067F100` `0x0067F160` `0x0067F1C0` `0x00699960` `0x00699970` `0x00699B30` `0x00699BB0` `0x00699D30` `0x006B3DB0` `0x006B3DC0` `0x006B3DD0` `0x006C08D0` `0x006C4330` `0x006C4350` `0x006C4520` `0x006C45F0` `0x006C4F50` `0x006C4F70` `0x006C5150` `0x006C5160` `0x006C52D0` `0x006C55A0` `0x006C55C0` `0x006C55E0` `0x006C5620` `0x006C5670` `0x006C7D00` `0x006C7D10` `0x006C7D40` `0x006C83E0` `0x006C8400` `0x006C8420` `0x006C8440` `0x006C90A0` `0x006C90B0` `0x006C90C0` `0x006C90D0` `0x006C90E0` `0x006C90F0` `0x006C9100` `0x006C95D0` `0x006C95E0` `0x006C9610` `0x006C9620` `0x006C9630` `0x006C9640` `0x006C9650` `0x006C9660` `0x006C9670` `0x006C9680` `0x006C9690` `0x006C96A0` `0x006C96C0` `0x006CA0E0` `0x006CA100` `0x006D2F90` `0x0071A850` `0x0071AD20` `0x0071AD50` `0x0071AD80` `0x0071ADB0` `0x0071ADE0` `0x0071AE10` `0x0071AE40` `0x0071AE70` `0x0071AEA0` `0x0071B020` `0x0072F820` `0x00730F60` `0x00730FD0` `0x00731030` `0x00731050` `0x00731080` `0x00731090` `0x007310C0` `0x007310D0` `0x00731190` `0x00731250` `0x00731370` `0x00731470` `0x00731490` `0x007314D0` `0x007315D0` `0x007315F0` `0x00731630` `0x007316F0` `0x00736530` `0x00745530` `0x0075A340` `0x0075A360` `0x0075A380` `0x0075A3C0` `0x0075A3E0` `0x0075A400` `0x0075A420` `0x0075A440` `0x0075A460` `0x0075A480` `0x0075A530` `0x0075A570` `0x0075A590` `0x0075A5B0` `0x0075A5D0` `0x0075A5F0` `0x0075A610` `0x0075A630` `0x0075A650` `0x0075A690` `0x0075A6B0` `0x0075A6D0` `0x0075A6F0` `0x0075A710` `0x0075A730` `0x0075A750` `0x0075A770` `0x0075A830` `0x0075A850` `0x0075A870` `0x0075A890` `0x0075A9A0` `0x0075A9C0` `0x0075AB00` `0x0075B0B0` `0x00791700` `0x0079DB70` `0x0079FC20` `0x007B1860` `0x007B5340` `0x007B6650` `0x007B6BB0` `0x007B7BA0` `0x007B8E60` `0x007BAAC0` `0x007BB900` `0x007BB9C0` `0x007BBB40` `0x007C2C80` `0x007C3A70` `0x007C5950` `0x007C5CC0` `0x007C66A0` `0x007CBFC0` `0x007CBFD0` `0x007CBFF0` `0x007CC000` `0x007CC020` `0x007CC030` `0x007CC050` `0x007CC060` `0x007CC080` `0x007CC090` `0x007CC0B0` `0x007CC0C0` `0x007CC0E0` `0x007CC0F0` `0x007CC110` `0x007CC210` `0x007CC310` `0x007CC330` `0x007CC350` `0x007CC370` `0x007CC3A0` `0x007CC3B0` `0x007CD770` `0x007CE950` `0x007CE9B0` `0x007CE9D0` `0x007CE9E0` `0x007CE9F0` `0x007CEA00` `0x007CEA20` `0x007CEA40` `0x007CEA60` `0x007CEA70` `0x007CEAC0` `0x007CEAE0` `0x007CEAF0` `0x007D5990` `0x007D5BA0` `0x007D8020` `0x007E4690` `0x007E46A0` `0x007E46B0` `0x007E46D0` `0x007E46F0` `0x007E4710` `0x007E48D0` `0x007E48F0` `0x007E6BC0` `0x007EB3A0` `0x007EB3C0` `0x007EB3E0` `0x007EB400` `0x007EDFF0` `0x007EE000` `0x007EFEC0` `0x007F2E60` `0x007F2E80` `0x007F4FC0` `0x007F4FE0` `0x007F5000` `0x007F54C0` `0x007FD840` `0x007FD860` `0x00801870` `0x008019A0` `0x00802940` `0x00802950` `0x00802960` `0x008029B0` `0x008065E0` `0x008065F0` `0x00806600` `0x00806DA0` `0x00806DB0` `0x00807AB0` `0x00807AC0` `0x00807AD0` `0x00807AE0` `0x00807AF0` `0x00807B00` `0x0080CB80` `0x0080CB90` `0x0080CBA0` `0x0080CBB0` `0x0080CBC0` `0x0080CBD0` `0x0080CBE0` `0x0080CBF0` `0x0080CC00` `0x0080CC10` `0x0080CC50` `0x0080CC60` `0x0080CC90` `0x0080CCA0` `0x0080CCB0` `0x0080CCC0` `0x0080CD10` `0x00814510` `0x00814680` `0x00815200` `0x00815890` `0x00815A50` `0x00815B50` `0x00815C00` `0x00815CB0` `0x008161F0` `0x00816350` `0x0081A050` `0x0081D710` `0x00820DD0` `0x00820F40` `0x00820F60` `0x00820FE0` `0x00829170` `0x00829180` `0x00829190` `0x008291A0` `0x008291B0` `0x008291C0` `0x0082CBF0` `0x0082CC00` `0x00831990` `0x008319B0` `0x00831A30` `0x00844DF0` `0x0084BE70` `0x0084BE80` `0x00850840` `0x00850850` `0x00850870` `0x00850890` `0x00856100` `0x00856130` `0x00857850` `0x00857A20` `0x00859330` `0x00859340` `0x0085DD60` `0x0085DF80` `0x00862020` `0x00862040` `0x00867A80` `0x00867BA0` `0x00867BB0` `0x00867BC0` `0x00867C00` `0x00867C10` `0x00867C20` `0x00867C30` `0x00867C50` `0x00868640` `0x00868650` `0x00869B50` `0x00869B70` `0x0086A340` `0x0086A4A0` `0x0086C500` `0x0086C540` `0x0086C600` `0x0086C670` `0x0088CFB0` `0x008A1B80` `0x008A1C40` `0x008CD520` `0x008EC2E0` `0x008EC300` `0x008EC320` `0x008EC340` `0x008EC350` `0x008EC380` `0x008EC390` `0x008EC3B0` `0x008EC3C0` `0x008EC3D0` `0x008EC3E0` `0x008ECAE0` `0x008ECD40` `0x008ECD60` `0x008ECD70` `0x008ECDA0` `0x008ECDB0` `0x008ECDC0` `0x008ECDD0` `0x008ED0D0` `0x008F7040` `0x008F7060` `0x009072F0` `0x00BA9720` `0x00BAFF90`
`decomp/src/ai/ai_small_leaves.cpp` · `decomp/src/ai/ai_vehicle_pathfinder.cpp` · `decomp/src/audio/audio_small_leaves.cpp` · `decomp/src/audio/audio_subsystems.cpp` · `decomp/src/audio/commentary_event_accessors.cpp` · `decomp/src/audio/commentary_liab_leaves.cpp` · `decomp/src/audio/commentary_manager_core.cpp` · `decomp/src/audio/speech_particle_commentary.cpp` · `decomp/src/camera/camera.cpp` · `decomp/src/camera/camera_controller_scene.cpp` · `decomp/src/citylock/citylock_barriers.cpp` · `decomp/src/citylock/route_arrows_tracking.cpp` · `decomp/src/cockpit/cockpit_occupant.cpp` · `decomp/src/cockpit/pedestrian_accessories.cpp` · `decomp/src/common/input_codes.cpp` · `decomp/src/common/input_evaluator.cpp` · `decomp/src/common/lua_cb_race_infra_leaves.cpp` · `decomp/src/common/misc_high_fanin_leaves.cpp` · `decomp/src/common/object_pool_factory.cpp` · `decomp/src/core/core_input_scheduler_leaves.cpp` · `decomp/src/core/engine_singleton.cpp` · `decomp/src/core/gear_core.cpp` · `decomp/src/core/vehicle_shadow_engine_slots.cpp` · `decomp/src/cutscene/channel_activation.cpp` · `decomp/src/cutscene/cutscene_track_types.cpp` · `decomp/src/fx/dynamic_light_pool.cpp` · `decomp/src/fx/particle_explosions.cpp` · `decomp/src/fx/shift_input_particle_leaves.cpp` · `decomp/src/lua/lua_ability_settings.cpp` · `decomp/src/lua/lua_camera_player.cpp` · `decomp/src/lua/lua_civilian_traffic.cpp` · `decomp/src/lua/lua_game_tracking.cpp` · `decomp/src/lua/lua_handling_assists.cpp` · `decomp/src/lua/lua_host.cpp` · `decomp/src/lua/lua_minimap_settings.cpp` · `decomp/src/lua/lua_particle_setters.cpp` · `decomp/src/lua/lua_player_vehicles.cpp` · `decomp/src/lua/lua_race_atlas_modules.cpp` · `decomp/src/lua/lua_vehicle_fx.cpp` · `decomp/src/minimap/minimap_marker_manager.cpp` · `decomp/src/minimap/minimap_mspace.cpp` · `decomp/src/minimap/traffic_lane_reset.cpp` · `decomp/src/network/party_bus_manager.cpp` · `decomp/src/profile/profile_ext.cpp` · `decomp/src/profile/profile_manager.cpp` · `decomp/src/render/graphics_manager_core.cpp` · `decomp/src/render/render_d3d_leaves.cpp` · `decomp/src/render/render_small_leaves.cpp` · `decomp/src/render/scene_render_view.cpp` · `decomp/src/render/viewport_camera.cpp` · `decomp/src/replay/replay_gameplay_leaves.cpp` · `decomp/src/replay/replay_stream.cpp` · `decomp/src/scoring/flow_states_scoring.cpp` · `decomp/src/scoring/flow_states_tail.cpp` · `decomp/src/scoring/scoring_system_lua.cpp` · `decomp/src/ui/frontend_singleplayer_hud.cpp` · `decomp/src/ui/garage_frontend.cpp` · `decomp/src/ui/mmdk_menu_controller.cpp` · `decomp/src/ui/mmdk_ui_helpers.cpp` · `decomp/src/ui/singleplayer_hud_online.cpp` · `decomp/src/vehicle/felony_events_lists.cpp` · `decomp/src/vehicle/game_vehicle_kinematics.cpp` · `decomp/src/vehicle/player_analysis_felony.cpp` · `decomp/src/vehicle/traffic_spooler_leaves.cpp` · `decomp/src/vehicle/vehicle_1hop.cpp` · `decomp/src/vehicle/vehicle_sim_arbiter.cpp` · `decomp/src/vehicle/vehicle_small_leaves.cpp` · `decomp/src/vehicle/vehicle_spec_vsct.cpp` · `decomp/src/vehicle/vehicle_swap_leaves.cpp` · `decomp/src/world/billboard_unload.cpp` · `decomp/src/world/chunk_spool_pool.cpp` · `decomp/src/world/hinf_prop_system.cpp` · `decomp/src/world/orphanage_assist.cpp` · `decomp/src/world/world_small_leaves.cpp` · `decomp/src/world/world_streaming.cpp` · `decomp/src/zap/citylock_autopilot.cpp` · `decomp/src/zap/player_zap_controller.cpp` · `decomp/src/zap/zap_camera_ctrls.cpp` · `decomp/src/zap/zap_core_extended.cpp` · `decomp/src/zap/zap_lists_settings.cpp` · `decomp/src/zap/zap_selector_spawn.cpp` · `decomp/src/zap/zap_state.cpp` · `decomp/src/zap/zap_transition_completion.cpp` · `decomp/src/zap/zap_visual_controller.cpp`

## Relocation verification

measured · `5ba248bd` · verifier v4

A failed field takes precedence over an unproven one. Verified functions have neither. The verifier follows each named vtable at its PE address. The dashboard also counts failures from other table names at that address. Shared vtable slots count once. The code-only columns exclude table slots. Review flags can overlap any outcome.

| Outcome | Dashboard functions | Dashboard bytes | Verifier functions | Verifier bytes | Code-only functions | Code-only bytes |
|---|---:|---:|---:|---:|---:|---:|
| verified | 7,464 | 575,088 | 7,464 | 575,088 | 7,562 | 582,609 |
| unproven | 223 | 19,109 | 223 | 19,109 | 125 | 11,588 |
| failed | 0 | 0 | 0 | 0 | 0 | 0 |
| unknown | 0 | 0 | 0 | 0 | 0 | 0 |

**Relocation-verified coverage** · 40.9166% of native functions and 13.9680% by matched span. 3,095 verified functions have no relocation fields. 0 symbols have contradictory bindings (0 in code). 0 failed literal or constant checks.

21,570 observations cover 21,379 COFF fields at 21,181 distinct PE addresses. Several providers can share an address, and one COFF field can appear at several addresses.

| Observations | Verified | Unproven | Failed |
|---|---:|---:|---:|
| Annotated code | 19,190 | 204 | 0 |
| Additional slots | 1,757 | 419 | 0 |
| Total | 20,947 | 623 | 0 |

## CI and link readiness

measured · `5ba248bd`

**271 / 271 TUs compiled (100.00%)** · 627 / 627 standalone headers · 11 `/W3` warnings (1 in headers).

**Link probe failed** · 0 LNK2005 symbols (0 strong duplicates, 0 COMDAT mismatches). The probe omits libraries and an entry point. The linker reported 1,645 unresolved externals. COFF identified 1,645 distinct names across 2,399 file/name pairs.

| Unresolved COFF names | Count |
|---|---:|
| Landed VA mismatch | 0 |
| Unmatched native | 1,317 |
| Expected CRT / Win32 / middleware | 273 |
| Synthetic | 55 |


## Regressions

4 regressions in comparable metrics.
- `unresolved_total in decomp/src/camera/camera.cpp` · 2 → 3
- `unresolved_total in decomp/src/scoring/scoring_system_lua.cpp` · 7 → 11
- `Unmatched native · ?DispatchPendingCallbacks@LuaControllerManager@@QAEXXZ` · absent → present
- `Unmatched native · ?Reset@ICamFlyToState@@QAEXXZ` · absent → present

## Native bands

| Band | Area | Functions | Left | Func % | Span B | Left | Span % | Mean B |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| TU-01 | Core Bootstrap & Engine Singleton | 140 / 412 | 272 | 33.98% | 9,211 / 48,818 | 39,607 | 18.87% | 65.8 |
| TU-02 | Native AI, Pathfinder & Behaviour Trees | 245 / 1,154 | 909 | 21.23% | 18,973 / 405,797 | 386,824 | 4.68% | 77.4 |
| TU-03 | Resource & Spool Chunk Providers | 248 / 576 | 328 | 43.06% | 18,814 / 97,951 | 79,137 | 19.21% | 75.9 |
| TU-04 | GameNetwork Bridge (Kiev Game Layer) | 254 / 1,997 | 1,743 | 12.72% | 17,627 / 313,797 | 296,170 | 5.62% | 69.4 |
| TU-05 | ProfileManager & Save Serialization | 216 / 304 | 88 | 71.05% | 20,779 / 64,342 | 43,563 | 32.29% | 96.2 |
| TU-06 | ParticleSystem, Explosions & Terrain Markers | 197 / 246 | 49 | 80.08% | 9,038 / 103,140 | 94,102 | 8.76% | 45.9 |
| TU-07 | Simulation 120 Hz Core, Audio Bridge & Characters | 222 / 758 | 536 | 29.29% | 21,901 / 137,147 | 115,246 | 15.97% | 98.7 |
| TU-08 | Cockpit, Occupant Pose & In-Car Animation | 107 / 334 | 227 | 32.04% | 9,592 / 112,078 | 102,486 | 8.56% | 89.6 |
| TU-09 | World Streaming, PropSystem, FrameUpdate & Spooler | 329 / 732 | 403 | 44.95% | 21,497 / 143,417 | 121,920 | 14.99% | 65.3 |
| TU-10 | Camera System, Transitions & Shift Render Config | 184 / 702 | 518 | 26.21% | 12,778 / 183,184 | 170,406 | 6.98% | 69.5 |
| TU-11 | Lua Script Host & Engine Bridge | 47 / 50 | 3 | 94.00% | 4,398 / 17,283 | 12,885 | 25.45% | 93.6 |
| TU-13 | Lua Reflection Registrar & API Wrappers | 897 / 1,263 | 366 | 71.02% | 89,961 / 207,242 | 117,281 | 43.41% | 100.3 |
| TU-14 | ActiveVehicles, World LOD & Shift Renderer | 128 / 612 | 484 | 20.91% | 9,983 / 196,158 | 186,175 | 5.09% | 78.0 |
| TU-15 | Frontend UI, HUD, Garage/Shop & MmDk Bridge | 548 / 1,342 | 794 | 40.83% | 35,679 / 276,682 | 241,003 | 12.90% | 65.1 |
| TU-16 | OneShotSound, Speech & CommentaryManager | 262 / 315 | 53 | 83.17% | 22,633 / 50,185 | 27,552 | 45.10% | 86.4 |
| TU-17 | Native Replay Engine (Stream v0x25) | 267 / 533 | 266 | 50.09% | 23,145 / 108,045 | 84,900 | 21.42% | 86.7 |
| TU-18 | MinimapManager, PIP & Civilian Traffic | 243 / 350 | 107 | 69.43% | 19,587 / 131,455 | 111,868 | 14.90% | 80.6 |
| TU-19 | ScoringSystem, PlayerGamePlay & Pause/SimTime | 265 / 419 | 154 | 63.25% | 23,241 / 81,422 | 58,181 | 28.54% | 87.7 |
| TU-20 | SNO/SNV Replication, PlayerVehicleMgr & Abilities | 173 / 317 | 144 | 54.57% | 12,620 / 43,754 | 31,134 | 28.84% | 73.0 |
| TU-21 | Shift / Zap Core Subsystem | 326 / 383 | 57 | 85.12% | 24,892 / 99,640 | 74,748 | 24.98% | 76.4 |
| TU-22 | CityLock, RouteArrows, OnlineRace & RadiusCallbacks | 205 / 505 | 300 | 40.59% | 14,035 / 106,266 | 92,231 | 13.21% | 68.5 |
| TU-23 | Felony / Chase / Getaway & World Markers | 325 / 684 | 359 | 47.51% | 23,682 / 162,441 | 138,759 | 14.58% | 72.9 |
| TU-24 | CutsceneDirector, PartyBus UI & EvidenceBoard | 264 / 704 | 440 | 37.50% | 18,801 / 124,444 | 105,643 | 15.11% | 71.2 |
| TU-25 | Audio/Bink/Input Managers & MainLoop FrameScheduler | 254 / 544 | 290 | 46.69% | 14,935 / 76,215 | 61,280 | 19.60% | 58.8 |
| TU-26 | ClassFactory, InputActionMap & Vehicle Physics Core | 349 / 950 | 601 | 36.74% | 27,984 / 338,298 | 310,314 | 8.27% | 80.2 |
| TU-27 | VehicleManager, GameVehicle Core & VehicleSwapMgr | 430 / 770 | 340 | 55.84% | 24,943 / 169,355 | 144,412 | 14.73% | 58.0 |
| TU-28 | Archive/Chunk Streamer, Demo, Atlas & Utilities | 268 / 531 | 263 | 50.47% | 19,375 / 174,574 | 155,199 | 11.10% | 72.3 |
| TU-35 | Low-Level D3D9 Renderer & Graphics Resource Pools | 294 / 755 | 461 | 38.94% | 24,093 / 144,044 | 119,951 | 16.73% | 82.0 |

## Estimated remaining difficulty by native subsystem

Heuristic points = (remaining functions + remaining bytes / 256) × (1 + mean remaining bytes / 512) + 2 per unmatched indexed function ≥ 512 B. Without an index the large-function term is unknown and omitted. Control flow, EH and SIMD complexity are unknown. Atlas bands define the subsystem denominators. Source folders have no measured remaining totals.

| Band | Subsystem | Functions left | Bytes left | Mean left (B) | ≥ 512 B | Heuristic points |
|---|---|---:|---:|---:|---:|---:|
| TU-01 | Core Bootstrap & Engine Singleton | 272 | 39,607 | 145.61 | 6 | 560.07 |
| TU-02 | Native AI, Pathfinder & Behaviour Trees | 909 | 386,824 | 425.55 | 187 | 4,805.44 |
| TU-03 | Resource & Spool Chunk Providers | 328 | 79,137 | 241.27 | 31 | 999.37 |
| TU-04 | GameNetwork Bridge (Kiev Game Layer) | 1,743 | 296,170 | 169.92 | 82 | 4,026.32 |
| TU-05 | ProfileManager & Save Serialization | 88 | 43,563 | 495.03 | 21 | 549.78 |
| TU-06 | ParticleSystem, Explosions & Terrain Markers | 49 | 94,102 | 1920.45 | 52 | 2,083.15 |
| TU-07 | Simulation 120 Hz Core, Audio Bridge & Characters | 536 | 115,246 | 215.01 | 38 | 1,476.32 |
| TU-08 | Cockpit, Occupant Pose & In-Car Animation | 227 | 102,486 | 451.48 | 54 | 1,288.52 |
| TU-09 | World Streaming, PropSystem, FrameUpdate & Spooler | 403 | 121,920 | 302.53 | 59 | 1,516.78 |
| TU-10 | Camera System, Transitions & Shift Render Config | 518 | 170,406 | 328.97 | 95 | 2,134.16 |
| TU-11 | Lua Script Host & Engine Bridge | 3 | 12,885 | 4295.00 | 3 | 506.72 |
| TU-13 | Lua Reflection Registrar & API Wrappers | 366 | 117,281 | 320.44 | 42 | 1,423.92 |
| TU-14 | ActiveVehicles, World LOD & Shift Renderer | 484 | 186,175 | 384.66 | 78 | 2,277.24 |
| TU-15 | Frontend UI, HUD, Garage/Shop & MmDk Bridge | 794 | 241,003 | 303.53 | 120 | 3,004.23 |
| TU-16 | OneShotSound, Speech & CommentaryManager | 53 | 27,552 | 519.85 | 17 | 357.71 |
| TU-17 | Native Replay Engine (Stream v0x25) | 266 | 84,900 | 319.17 | 43 | 1,056.20 |
| TU-18 | MinimapManager, PIP & Civilian Traffic | 107 | 111,868 | 1045.50 | 66 | 1,786.79 |
| TU-19 | ScoringSystem, PlayerGamePlay & Pause/SimTime | 154 | 58,181 | 377.80 | 29 | 720.60 |
| TU-20 | SNO/SNV Replication, PlayerVehicleMgr & Abilities | 144 | 31,134 | 216.21 | 16 | 409.78 |
| TU-21 | Shift / Zap Core Subsystem | 57 | 74,748 | 1311.37 | 54 | 1,350.83 |
| TU-22 | CityLock, RouteArrows, OnlineRace & RadiusCallbacks | 300 | 92,231 | 307.44 | 52 | 1,160.75 |
| TU-23 | Felony / Chase / Getaway & World Markers | 359 | 138,759 | 386.52 | 66 | 1,713.22 |
| TU-24 | CutsceneDirector, PartyBus UI & EvidenceBoard | 440 | 105,643 | 240.10 | 50 | 1,352.52 |
| TU-25 | Audio/Bink/Input Managers & MainLoop FrameScheduler | 290 | 61,280 | 211.31 | 31 | 809.86 |
| TU-26 | ClassFactory, InputActionMap & Vehicle Physics Core | 601 | 310,314 | 516.33 | 148 | 3,937.66 |
| TU-27 | VehicleManager, GameVehicle Core & VehicleSwapMgr | 340 | 144,412 | 424.74 | 65 | 1,784.13 |
| TU-28 | Archive/Chunk Streamer, Demo, Atlas & Utilities | 263 | 155,199 | 590.11 | 85 | 2,041.10 |
| TU-35 | Low-Level D3D9 Renderer & Graphics Resource Pools | 461 | 119,951 | 260.20 | 60 | 1,521.96 |

## Largest matches and next clusters

Candidate windows span 4 KiB and exclude tracked VAs. Indexed windows rank by the number of functions up to 256 B, then total bytes. With symbols alone they rank by entry count. These are leads for review.

| Band | Largest landed functions | Candidates by address window |
|---|---|---|
| TU-01 | `Quat_Multiply` (411 B)<br>`Mat4_TransformVec4` (346 B)<br>`Mat4_SetIdentity` (217 B) | `0x00406250–0x00406F90` · 38 funcs · `GearFormat_UInt32ToCStr`<br>`0x00407060–0x00407EE0` · 37 funcs · `Gear_StrChr` |
| TU-02 | `Mat4_FromQuatAndTranslation` (1345 B)<br>`AIVehicleObstacleBuffer_SetCorridorClipPlanes` (323 B)<br>`Mat4_TransposeUpper3x3` (280 B) | `0x00468080–0x00468FE0` · 39 funcs · `AIBTSequence_GetName`<br>`0x00469000–0x00469F80` · 28 funcs · `ActiveLifeBehaviour_OnComplete` |
| TU-03 | `ImaAdpcm_DecodeBlock` (420 B)<br>`ImaAdpcm_DecodeBlock_00489D10` (357 B)<br>`PropLuaWatchManager_RemoveWatchByCallbackAndHandle` (244 B) | `0x00493120–0x00493F50` · 32 funcs · `NetVehicleHistoryMap_EqualRange`<br>`0x00497200–0x00497F50` · 23 funcs · `ChunkLoadJob_ReloadSync` |
| TU-04 | `ImaAdpcm_DecodeStreamChunk` (420 B)<br>`ImaAdpcm_DecodeBuffer` (357 B)<br>`OnlineError_GetBodyStringId` (300 B) | `0x004AE000–0x004AEDF0` · 50 funcs · `HermesVectorU32_PushBackThunk`<br>`0x004EC080–0x004ECE90` · 45 funcs · `OnlinePlayerManagerBase_Construct` |
| TU-05 | `InputControlSet_RemapKeyGlyph_French` (322 B)<br>`InputControlSet_LocalizeKeyEntry` (308 B)<br>`ProfileStats_SubBlock1298_Init` (290 B) | `0x005001B0–0x00500C10` · 11 funcs · `thunk_PlayerGamePlayMgr_ReservePartyTeamSlots`<br>`0x0050B070–0x0050BE10` · 12 funcs · `ProfileSection0_DisplayLocaleDefaults_Init` |
| TU-06 | `Mat4_SetTransposedScalars` (304 B)<br>`ParticleRibbonPool_FreeSlot` (238 B)<br>`VehicleExplosionManager_UpdateLights` (220 B) | `0x00530000–0x00530F50` · 15 funcs · `SkidmarkManager_AcquireRibbon`<br>`0x0051E230–0x0051EF90` · 13 funcs · `thunk_BlastCloudManager_Tick120Hz` |
| TU-07 | `ImaAdpcm_DecodeStream_TU1` (420 B)<br>`ImaAdpcm_DecodeStream_TU2` (420 B)<br>`ImaAdpcm_DecodeStream_TU3` (420 B) | `0x0053D190–0x0053DFF0` · 28 funcs · `Sound_EnterAudioState`<br>`0x0053E020–0x0053EFC0` · 27 funcs · `SoundPreviewService_QueueMissionBank` |
| TU-08 | `DroppedAccessory_BuildRenderBounds` (335 B)<br>`Pedestrian_UpdateBounds` (305 B)<br>`VehicleOccupant_AddImpactForce` (211 B) | `0x00571010–0x00571FB0` · 32 funcs · `VehicleOccupantUpdateChannel_PrepareActiveSlice`<br>`0x00572020–0x00572FC0` · 23 funcs · `CharacterUpdateScheduler_Ctor` |
| TU-09 | `BallisticPropFragment_Init` (326 B)<br>`ShiftSectorVisibility_DecodeRleNibbleCount` (255 B)<br>`PropSystem_FindRuntimePropsFiltered` (240 B) | `0x0059E030–0x0059EE00` · 25 funcs · `SpoolRefCountMap_Erase`<br>`0x005A52C0–0x005A5F40` · 23 funcs · `Std_PushHeap_Ptr` |
| TU-10 | `Vec4HistoryBuffer5_ComputeMeanDelta` (423 B)<br>`ImaAdpcm_DecodeStreamAndSmooth` (420 B)<br>`ImaAdpcm_DecodeChunkAndSmooth_Alt` (420 B) | `0x005DF030–0x005DFFF0` · 28 funcs · `PostProcessOverrideMap_AllocNode`<br>`0x005C6030–0x005C6F50` · 25 funcs · `ICamFlyToState_Reset` |
| TU-11 | `Lua_GetMatrixFieldFromStackKey` (217 B)<br>`Lua_GetMatrixFieldTransposedFromStackKey` (217 B)<br>`Lua_SetMatrixAtIndex` (204 B) | `0x005E47A0–0x005E4C70` · 2 funcs · `CallLuaFunction`<br>`0x005E69C0–0x005E69C0` · 1 funcs · `Lua_UnregisterAllLibraries` |
| TU-13 | `ParticleSystem_ParseBlendFactor` (859 B)<br>`ParticleSystem_FormatBlendFactor` (440 B)<br>`ImaAdpcm_Commentary_DecodeChunk` (420 B) | `0x0060F090–0x0060FD20` · 25 funcs · `LuaInputActionMap_EraseNode`<br>`0x0065A200–0x0065AF20` · 21 funcs · `ScriptLoader_CloseScriptPackage` |
| TU-14 | `Box3_GetFaceCornerIndices` (280 B)<br>`ShiftHierarchy_SkipSubtreeVisibilityBits` (227 B)<br>`ShadowPolyhedron_Copy6Planes` (221 B) | `0x006B6000–0x006B6F80` · 20 funcs · `SectorCallbackPalette_Reset`<br>`0x0068D0B0–0x0068DFC0` · 19 funcs · `ActiveVehicles_OnRemoteVehiclesReceived` |
| TU-15 | `ImaAdpcm_DecodeStreamChunk_00708AF0` (420 B)<br>`MultiplayerHUD_ResetState` (413 B)<br>`ImaAdpcm_DecodeBuffer_00708980` (357 B) | `0x0071A150–0x0071AAE0` · 22 funcs · `InputActionMap_IsActionJustPressed`<br>`0x006FA070–0x006FAFC0` · 23 funcs · `OnlineTutorialsScreen_SetHeaderIcon` |
| TU-16 | `CommentaryManager_Ctor` (889 B)<br>`UiQuad_Transform2DVertices` (557 B)<br>`ReplayAudio_DecodeImaAdpcmStream_TuA` (420 B) | `0x007361A0–0x00736F40` · 7 funcs · `CommentaryManager_ScalarDeletingDtor`<br>`0x00737080–0x00737FA0` · 6 funcs · `Comdat_GetFloatAtOffset04` |
| TU-17 | `ReplayAudio_DecodeImaAdpcmStream` (420 B)<br>`ReplayDirectorTrack_SerializeCustomShots` (374 B)<br>`ReplayAudio_DecodeImaAdpcmBlock` (357 B) | `0x007500D0–0x00750FA0` · 17 funcs · `ReplayFreeCameraClient_StepRecord`<br>`0x00754480–0x00754F70` · 17 funcs · `ReplaySFXClient_RecordCreateBlastCloud` |
| TU-18 | `TrafficVehiclePool_InitDirtDamageTable` (816 B)<br>`Audio_DecodeImaAdpcmStream` (420 B)<br>`Audio_DecodeImaAdpcmBlock` (357 B) | `0x0077A530–0x0077ADA0` · 11 funcs · `TrafficVehiclePool_Reset`<br>`0x0077B2E0–0x0077BF40` · 13 funcs · `TrafficVehiclePool_ClearAll` |
| TU-19 | `ImaAdpcm_DecodeBlock_TU1` (420 B)<br>`ImaAdpcm_DecodeBlock_TU2_0078EC80` (420 B)<br>`ImaAdpcm_DecodeBlock_TU3_0078F9D0` (420 B) | `0x0079E3F0–0x0079EF50` · 15 funcs · `InputControllers_FlushState`<br>`0x0078B1C0–0x0078BFC0` · 14 funcs · `OvertakingVehicleList_PushBack` |
| TU-20 | `ImaAdpcm_DecodeStreamChunk_007AE630` (420 B)<br>`ImaAdpcm_DecodeChunk` (357 B)<br>`ZapAutoPilot_Reset` (356 B) | `0x007A5690–0x007A5FF0` · 21 funcs · `SNVMgr_NotifyCollisionEvent`<br>`0x007AD2E0–0x007AD860` · 18 funcs · `ZapEventDispatcher_Construct` |
| TU-21 | `ZapSpawn_ComputeClosestApproachDistSq` (525 B)<br>`ImaAdpcm_DecodeStream_TU21` (420 B)<br>`LineSegmentQuery_Init` (380 B) | `0x007C12E0–0x007C1F40` · 5 funcs · `PlayerZapTransition_CreateSimpleEnterLevel0Task`<br>`0x007B0090–0x007B09C0` · 4 funcs · `ZapAutoPilot_ResolveDirectionToTargetVehicle` |
| TU-22 | `GameplayTracking_InitEventNameMap` (839 B)<br>`Audio_DecodeImaAdpcmStream_tu22` (420 B)<br>`Audio_DecodeImaAdpcmBlock_tu22` (357 B) | `0x007E43D0–0x007E4FD0` · 16 funcs · `VehicleTransformTrail_CopyFrom`<br>`0x007E80A0–0x007E8C10` · 17 funcs · `RaceInstance_GetRacerCompletedLaps` |
| TU-23 | `MinimapMarker_CopyConstruct` (593 B)<br>`WorldMarker_ConstructAtPos` (578 B)<br>`TargetMarker_ConstructAtPos` (558 B) | `0x00806090–0x00806F10` · 19 funcs · `FelonyGetawayManager_UpdateAreaAndHud`<br>`0x0080B040–0x0080BEB0` · 18 funcs · `CheckpointTracker_UnregisterTracker` |
| TU-24 | `ImaAdpcm_DecodeStreamChunk_00826EA0` (420 B)<br>`ImaAdpcm_DecodeBlock_00826D30` (357 B)<br>`IconEntry_MedianOfThree` (276 B) | `0x00839080–0x00839FC0` · 25 funcs · `ConstReturn16_SaveTaskSuccessOrQuazalSlot2`<br>`0x00847100–0x00847FF0` · 25 funcs · `AnimClipBankPool_Init` |
| TU-25 | `LzDict12_DecompressChunk` (481 B)<br>`ImaAdpcm_DecodeStream_TU25` (420 B)<br>`ByteSwap_StructByFormat` (373 B) | `0x0084E010–0x0084EFF0` · 33 funcs · `WwiseFileLayer_InitHook_Noop`<br>`0x0085C130–0x0085CF60` · 26 funcs · `DebugFontManager_EnqueueFormattedV` |
| TU-26 | `VehicleCollisionConfigMgr_SetPrimaryRoleMultipliers` (566 B)<br>`VehicleDeformablePart_GetHingeAngleLimits` (525 B)<br>`VehicleDeformablePart_GetHingePhysicsParams` (498 B) | `0x008671B0–0x00867EF0` · 24 funcs · `QuadBatchRenderer128_Construct`<br>`0x008610F0–0x00861FB0` · 19 funcs · `AnimGraph_Update` |
| TU-27 | `DynamicVehicleTrajectoryInput_Reset` (442 B)<br>`GameVehicle_BuildRenderBoundingBoxMatrix` (424 B)<br>`ImaAdpcm_DecodeStreamChunk_TU27` (420 B) | `0x008E5560–0x008E5FC0` · 19 funcs · `VehicleSystem_lights_LightPattern`<br>`0x008CE060–0x008CEF70` · 15 funcs · `GameVehicle_AdjustSimBudgetDistanceSq` |
| TU-28 | `VehicleTrajectoryBuffer_ComputeLinearAccelAtIndex` (656 B)<br>`ZLib_TreesGenBitlen` (531 B)<br>`ZLib_LongestMatch` (344 B) | `0x008F9090–0x008F9F50` · 15 funcs · `Pair8_MakeHeapPred`<br>`0x00909030–0x00909F40` · 13 funcs · `RoadSegment_GetLateralOffsetAtDistance_00909160` |
| TU-35 | `Quat_PackSmallestThree32` (460 B)<br>`DDS_CalcTotalFileSize` (440 B)<br>`FastMath_Exp` (352 B) | `0x00BB8070–0x00BB8F90` · 22 funcs · `GpuQueryTracker_Construct`<br>`0x00BB5080–0x00BB5FD0` · 24 funcs · `ResourceObjectPoolOwner_Shutdown` |

## Subsystems and translation units

Counts show `SIZE` annotations and C++ token occurrences in source files. Log references point to lines in [REMATCH.md](../docs/REMATCH.md).

| Subsystem / source | Functions | Bytes | SIZE | volatile | _ReadWriteBarrier | noinline | Log |
|---|---:|---:|---:|---:|---:|---:|---|
| **ai** | 249 | 17,907 | 25 | 7 | 8 | 0 |  |
| `ai_dynamic_planner.cpp` | 2 | 48 | 0 | 0 | 0 | 0 | [863](../docs/REMATCH.md#L863) |
| `ai_path_manager_stuck.cpp` | 48 | 4,378 | 2 | 3 | 0 | 0 | [91](../docs/REMATCH.md#L91), [110](../docs/REMATCH.md#L110), [191](../docs/REMATCH.md#L191), [222](../docs/REMATCH.md#L222), [265](../docs/REMATCH.md#L265), [275](../docs/REMATCH.md#L275), [640](../docs/REMATCH.md#L640), [654](../docs/REMATCH.md#L654), [672](../docs/REMATCH.md#L672), [708](../docs/REMATCH.md#L708), [815](../docs/REMATCH.md#L815) |
| `ai_road_routing.cpp` | 2 | 89 | 0 | 0 | 0 | 0 | [863](../docs/REMATCH.md#L863) |
| `ai_shuffle.cpp` | 1 | 75 | 0 | 0 | 0 | 0 | [863](../docs/REMATCH.md#L863) |
| `ai_small_leaves.cpp` | 96 | 6,309 | 15 | 0 | 3 | 0 | [379](../docs/REMATCH.md#L379), [381](../docs/REMATCH.md#L381), [405](../docs/REMATCH.md#L405), [446](../docs/REMATCH.md#L446), [453](../docs/REMATCH.md#L453), [551](../docs/REMATCH.md#L551), [576](../docs/REMATCH.md#L576), [582](../docs/REMATCH.md#L582), [594](../docs/REMATCH.md#L594), [634](../docs/REMATCH.md#L634), [646](../docs/REMATCH.md#L646), [655](../docs/REMATCH.md#L655), [673](../docs/REMATCH.md#L673), [816](../docs/REMATCH.md#L816), [829](../docs/REMATCH.md#L829) |
| `ai_spline_target.cpp` | 1 | 17 | 0 | 0 | 0 | 0 | [863](../docs/REMATCH.md#L863) |
| `ai_vehicle_pathfinder.cpp` | 88 | 6,230 | 2 | 4 | 5 | 0 | [71](../docs/REMATCH.md#L71), [127](../docs/REMATCH.md#L127), [188](../docs/REMATCH.md#L188), [204](../docs/REMATCH.md#L204), [229](../docs/REMATCH.md#L229), [253](../docs/REMATCH.md#L253), [275](../docs/REMATCH.md#L275), [276](../docs/REMATCH.md#L276), [292](../docs/REMATCH.md#L292), [324](../docs/REMATCH.md#L324), [552](../docs/REMATCH.md#L552), [565](../docs/REMATCH.md#L565), [577](../docs/REMATCH.md#L577), [583](../docs/REMATCH.md#L583), [604](../docs/REMATCH.md#L604), [611](../docs/REMATCH.md#L611), [635](../docs/REMATCH.md#L635), [641](../docs/REMATCH.md#L641), [656](../docs/REMATCH.md#L656), [691](../docs/REMATCH.md#L691), [817](../docs/REMATCH.md#L817) |
| `ai_vehicle_traffic_leaves.cpp` | 11 | 761 | 6 | 0 | 0 | 0 | [347](../docs/REMATCH.md#L347), [674](../docs/REMATCH.md#L674), [830](../docs/REMATCH.md#L830) |
| **audio** | 516 | 67,011 | 154 | 3 | 4 | 3 |  |
| `audio_manager.cpp` | 49 | 3,366 | 1 | 0 | 0 | 0 | [35](../docs/REMATCH.md#L35), [124](../docs/REMATCH.md#L124), [198](../docs/REMATCH.md#L198), [245](../docs/REMATCH.md#L245) |
| `audio_small_leaves.cpp` | 170 | 39,900 | 115 | 0 | 0 | 0 | [499](../docs/REMATCH.md#L499), [519](../docs/REMATCH.md#L519), [530](../docs/REMATCH.md#L530), [578](../docs/REMATCH.md#L578), [584](../docs/REMATCH.md#L584), [595](../docs/REMATCH.md#L595), [605](../docs/REMATCH.md#L605), [625](../docs/REMATCH.md#L625), [657](../docs/REMATCH.md#L657), [675](../docs/REMATCH.md#L675), [690](../docs/REMATCH.md#L690), [692](../docs/REMATCH.md#L692), [779](../docs/REMATCH.md#L779), [783](../docs/REMATCH.md#L783), [802](../docs/REMATCH.md#L802), [839](../docs/REMATCH.md#L839) |
| `audio_subsystems.cpp` | 54 | 3,844 | 4 | 2 | 0 | 1 | [45](../docs/REMATCH.md#L45), [180](../docs/REMATCH.md#L180), [199](../docs/REMATCH.md#L199), [299](../docs/REMATCH.md#L299), [493](../docs/REMATCH.md#L493), [626](../docs/REMATCH.md#L626), [942](../docs/REMATCH.md#L942) |
| `commentary_bank_navigation.cpp` | 1 | 111 | 0 | 0 | 0 | 0 | [918](../docs/REMATCH.md#L918) |
| `commentary_event_accessors.cpp` | 15 | 284 | 10 | 0 | 0 | 0 | [157](../docs/REMATCH.md#L157), [202](../docs/REMATCH.md#L202), [725](../docs/REMATCH.md#L725) |
| `commentary_liab_leaves.cpp` | 8 | 669 | 1 | 0 | 0 | 0 | [337](../docs/REMATCH.md#L337), [566](../docs/REMATCH.md#L566), [910](../docs/REMATCH.md#L910) |
| `commentary_management.cpp` | 8 | 426 | 1 | 0 | 0 | 0 | [869](../docs/REMATCH.md#L869) |
| `commentary_manager_core.cpp` | 53 | 4,261 | 12 | 1 | 0 | 2 | [93](../docs/REMATCH.md#L93), [218](../docs/REMATCH.md#L218), [261](../docs/REMATCH.md#L261), [273](../docs/REMATCH.md#L273), [295](../docs/REMATCH.md#L295), [300](../docs/REMATCH.md#L300), [454](../docs/REMATCH.md#L454), [726](../docs/REMATCH.md#L726), [931](../docs/REMATCH.md#L931) |
| `dialogs_leaderboard_oneshot.cpp` | 45 | 4,369 | 5 | 0 | 2 | 0 | [74](../docs/REMATCH.md#L74), [129](../docs/REMATCH.md#L129), [232](../docs/REMATCH.md#L232), [253](../docs/REMATCH.md#L253), [312](../docs/REMATCH.md#L312) |
| `game_sound_teardown.cpp` | 1 | 1 | 0 | 0 | 0 | 0 | [911](../docs/REMATCH.md#L911) |
| `particle_sound_median.cpp` | 1 | 273 | 0 | 0 | 0 | 0 | [336](../docs/REMATCH.md#L336) |
| `sim120hz_audio_bridge.cpp` | 49 | 3,843 | 2 | 0 | 0 | 0 | [67](../docs/REMATCH.md#L67), [211](../docs/REMATCH.md#L211), [268](../docs/REMATCH.md#L268), [303](../docs/REMATCH.md#L303), [731](../docs/REMATCH.md#L731), [943](../docs/REMATCH.md#L943) |
| `speech_particle_commentary.cpp` | 48 | 4,777 | 3 | 0 | 2 | 0 | [84](../docs/REMATCH.md#L84), [195](../docs/REMATCH.md#L195), [205](../docs/REMATCH.md#L205), [217](../docs/REMATCH.md#L217), [273](../docs/REMATCH.md#L273), [278](../docs/REMATCH.md#L278), [407](../docs/REMATCH.md#L407), [411](../docs/REMATCH.md#L411), [818](../docs/REMATCH.md#L818) |
| `subtitle_requests.cpp` | 3 | 241 | 0 | 0 | 0 | 0 | [931](../docs/REMATCH.md#L931) |
| `transition_events.cpp` | 2 | 118 | 0 | 0 | 0 | 0 | [941](../docs/REMATCH.md#L941) |
| `world_audio_management.cpp` | 9 | 528 | 0 | 0 | 0 | 0 | [864](../docs/REMATCH.md#L864) |
| **camera** | 159 | 8,185 | 21 | 0 | 0 | 0 |  |
| `camera.cpp` | 89 | 3,600 | 17 | 0 | 0 | 0 | [62](../docs/REMATCH.md#L62), [455](../docs/REMATCH.md#L455), [520](../docs/REMATCH.md#L520), [553](../docs/REMATCH.md#L553), [585](../docs/REMATCH.md#L585), [745](../docs/REMATCH.md#L745), [756](../docs/REMATCH.md#L756), [760](../docs/REMATCH.md#L760), [803](../docs/REMATCH.md#L803), [831](../docs/REMATCH.md#L831), [840](../docs/REMATCH.md#L840), [940](../docs/REMATCH.md#L940) |
| `camera_controller_scene.cpp` | 45 | 2,713 | 4 | 0 | 0 | 0 | [48](../docs/REMATCH.md#L48), [309](../docs/REMATCH.md#L309), [746](../docs/REMATCH.md#L746) |
| `camera_scene_cross_tu.cpp` | 2 | 176 | 0 | 0 | 0 | 0 | [48](../docs/REMATCH.md#L48) |
| `camera_system.cpp` | 23 | 1,696 | 0 | 0 | 0 | 0 | [62](../docs/REMATCH.md#L62), [314](../docs/REMATCH.md#L314), [521](../docs/REMATCH.md#L521) |
| **citylock** | 139 | 10,964 | 11 | 3 | 1 | 2 |  |
| `citylock_active_barrier.cpp` | 2 | 60 | 0 | 0 | 0 | 0 | [178](../docs/REMATCH.md#L178), [849](../docs/REMATCH.md#L849) |
| `citylock_barrier_builder.cpp` | 1 | 38 | 0 | 0 | 0 | 0 | [166](../docs/REMATCH.md#L166) |
| `citylock_barriers.cpp` | 71 | 5,706 | 4 | 0 | 1 | 1 | [39](../docs/REMATCH.md#L39), [226](../docs/REMATCH.md#L226), [279](../docs/REMATCH.md#L279), [315](../docs/REMATCH.md#L315), [404](../docs/REMATCH.md#L404), [463](../docs/REMATCH.md#L463), [586](../docs/REMATCH.md#L586), [819](../docs/REMATCH.md#L819), [848](../docs/REMATCH.md#L848) |
| `road_spawn_finder.cpp` | 4 | 224 | 1 | 0 | 0 | 0 | [860](../docs/REMATCH.md#L860) |
| `route_arrow_array.cpp` | 2 | 182 | 0 | 0 | 0 | 0 | [146](../docs/REMATCH.md#L146) |
| `route_arrows_tracking.cpp` | 59 | 4,754 | 6 | 3 | 0 | 1 | [46](../docs/REMATCH.md#L46), [205](../docs/REMATCH.md#L205), [308](../docs/REMATCH.md#L308), [399](../docs/REMATCH.md#L399), [444](../docs/REMATCH.md#L444), [658](../docs/REMATCH.md#L658), [732](../docs/REMATCH.md#L732), [747](../docs/REMATCH.md#L747), [832](../docs/REMATCH.md#L832), [850](../docs/REMATCH.md#L850) |
| **cockpit** | 95 | 8,294 | 18 | 0 | 0 | 0 |  |
| `character_update_slices.cpp` | 10 | 1,007 | 0 | 0 | 0 | 0 | [856](../docs/REMATCH.md#L856) |
| `cockpit_occupant.cpp` | 64 | 6,662 | 17 | 0 | 0 | 0 | [49](../docs/REMATCH.md#L49), [168](../docs/REMATCH.md#L168), [170](../docs/REMATCH.md#L170), [422](../docs/REMATCH.md#L422), [433](../docs/REMATCH.md#L433), [587](../docs/REMATCH.md#L587), [717](../docs/REMATCH.md#L717), [748](../docs/REMATCH.md#L748), [761](../docs/REMATCH.md#L761), [833](../docs/REMATCH.md#L833), [841](../docs/REMATCH.md#L841), [873](../docs/REMATCH.md#L873) |
| `pedestrian_accessories.cpp` | 15 | 380 | 1 | 0 | 0 | 0 | [183](../docs/REMATCH.md#L183), [494](../docs/REMATCH.md#L494), [612](../docs/REMATCH.md#L612), [841](../docs/REMATCH.md#L841) |
| `pedestrian_replay.cpp` | 6 | 245 | 0 | 0 | 0 | 0 | [908](../docs/REMATCH.md#L908) |
| **common** | 361 | 26,670 | 39 | 4 | 2 | 15 |  |
| `active_viewport.cpp` | 1 | 30 | 0 | 0 | 0 | 0 | [867](../docs/REMATCH.md#L867) |
| `chunk_rng_str_leaves.cpp` | 18 | 1,059 | 1 | 1 | 0 | 0 | [348](../docs/REMATCH.md#L348), [531](../docs/REMATCH.md#L531) |
| `chunk_str_math_leaves.cpp` | 34 | 2,686 | 4 | 2 | 2 | 0 | [338](../docs/REMATCH.md#L338), [481](../docs/REMATCH.md#L481), [554](../docs/REMATCH.md#L554), [676](../docs/REMATCH.md#L676), [693](../docs/REMATCH.md#L693), [784](../docs/REMATCH.md#L784), [842](../docs/REMATCH.md#L842) |
| `core_flow_cutscene_leaves.cpp` | 42 | 3,309 | 7 | 0 | 0 | 0 | [349](../docs/REMATCH.md#L349), [522](../docs/REMATCH.md#L522), [555](../docs/REMATCH.md#L555), [588](../docs/REMATCH.md#L588), [613](../docs/REMATCH.md#L613), [642](../docs/REMATCH.md#L642), [647](../docs/REMATCH.md#L647), [659](../docs/REMATCH.md#L659) |
| `core_math_1hop.cpp` | 4 | 439 | 1 | 0 | 0 | 0 | [364](../docs/REMATCH.md#L364), [462](../docs/REMATCH.md#L462) |
| `core_math_band_leaves.cpp` | 36 | 3,218 | 0 | 0 | 0 | 0 | [365](../docs/REMATCH.md#L365) |
| `core_math_leaves.cpp` | 20 | 3,972 | 0 | 0 | 0 | 0 | [327](../docs/REMATCH.md#L327), [392](../docs/REMATCH.md#L392), [420](../docs/REMATCH.md#L420), [532](../docs/REMATCH.md#L532), [677](../docs/REMATCH.md#L677), [708](../docs/REMATCH.md#L708), [733](../docs/REMATCH.md#L733) |
| `core_utils_leaves.cpp` | 48 | 2,172 | 6 | 1 | 0 | 0 | [339](../docs/REMATCH.md#L339), [471](../docs/REMATCH.md#L471), [533](../docs/REMATCH.md#L533), [606](../docs/REMATCH.md#L606), [614](../docs/REMATCH.md#L614), [757](../docs/REMATCH.md#L757), [791](../docs/REMATCH.md#L791) |
| `input_codes.cpp` | 6 | 126 | 6 | 0 | 0 | 0 | [868](../docs/REMATCH.md#L868) |
| `input_evaluator.cpp` | 2 | 27 | 2 | 0 | 0 | 0 | [868](../docs/REMATCH.md#L868) |
| `input_factory_leaves.cpp` | 22 | 1,453 | 0 | 0 | 0 | 0 | [855](../docs/REMATCH.md#L855) |
| `lua_cb_race_infra_leaves.cpp` | 34 | 1,757 | 3 | 0 | 0 | 0 | [350](../docs/REMATCH.md#L350), [437](../docs/REMATCH.md#L437), [439](../docs/REMATCH.md#L439), [472](../docs/REMATCH.md#L472), [523](../docs/REMATCH.md#L523), [820](../docs/REMATCH.md#L820) |
| `mat4_identity_leaf.cpp` | 1 | 115 | 0 | 0 | 0 | 0 | [366](../docs/REMATCH.md#L366) |
| `misc_high_fanin_leaves.cpp` | 27 | 2,061 | 3 | 0 | 0 | 0 | [351](../docs/REMATCH.md#L351), [406](../docs/REMATCH.md#L406), [445](../docs/REMATCH.md#L445), [464](../docs/REMATCH.md#L464), [485](../docs/REMATCH.md#L485), [821](../docs/REMATCH.md#L821) |
| `non_icf_stubs_leaves.cpp` | 15 | 40 | 1 | 0 | 0 | 0 | [470](../docs/REMATCH.md#L470), [473](../docs/REMATCH.md#L473), [785](../docs/REMATCH.md#L785) |
| `object_pool_factory.cpp` | 7 | 298 | 3 | 0 | 0 | 3 | [912](../docs/REMATCH.md#L912) |
| `road_geometry.cpp` | 9 | 261 | 0 | 0 | 0 | 0 | [863](../docs/REMATCH.md#L863) |
| `road_spline_endpoints.cpp` | 2 | 198 | 0 | 0 | 0 | 0 | [906](../docs/REMATCH.md#L906) |
| `vcall_two_hop_leaves.cpp` | 14 | 517 | 1 | 0 | 0 | 0 | [367](../docs/REMATCH.md#L367), [443](../docs/REMATCH.md#L443), [596](../docs/REMATCH.md#L596) |
| `zlib_core_leaves.cpp` | 19 | 2,932 | 1 | 0 | 0 | 12 | [340](../docs/REMATCH.md#L340), [524](../docs/REMATCH.md#L524), [853](../docs/REMATCH.md#L853) |
| **core** | 275 | 15,441 | 38 | 3 | 1 | 14 |  |
| `calibration_core.cpp` | 11 | 761 | 0 | 0 | 0 | 0 | [285](../docs/REMATCH.md#L285), [678](../docs/REMATCH.md#L678), [749](../docs/REMATCH.md#L749) |
| `core_input_scheduler_leaves.cpp` | 61 | 2,418 | 14 | 0 | 0 | 0 | [352](../docs/REMATCH.md#L352), [426](../docs/REMATCH.md#L426), [525](../docs/REMATCH.md#L525), [679](../docs/REMATCH.md#L679), [727](../docs/REMATCH.md#L727), [775](../docs/REMATCH.md#L775) |
| `engine_service_trivial_dtors.cpp` | 13 | 17 | 0 | 0 | 0 | 0 | [421](../docs/REMATCH.md#L421) |
| `engine_singleton.cpp` | 3 | 216 | 3 | 3 | 0 | 1 | [902](../docs/REMATCH.md#L902) |
| `file_layer_io.cpp` | 15 | 872 | 0 | 0 | 0 | 0 | [854](../docs/REMATCH.md#L854), [919](../docs/REMATCH.md#L919) |
| `file_service_completion.cpp` | 3 | 184 | 0 | 0 | 0 | 0 | [929](../docs/REMATCH.md#L929) |
| `file_service_queue.cpp` | 8 | 333 | 1 | 0 | 0 | 0 | [919](../docs/REMATCH.md#L919) |
| `gear_core.cpp` | 71 | 2,924 | 6 | 0 | 0 | 11 | [59](../docs/REMATCH.md#L59), [109](../docs/REMATCH.md#L109), [410](../docs/REMATCH.md#L410), [462](../docs/REMATCH.md#L462), [567](../docs/REMATCH.md#L567), [607](../docs/REMATCH.md#L607), [627](../docs/REMATCH.md#L627), [636](../docs/REMATCH.md#L636), [680](../docs/REMATCH.md#L680), [762](../docs/REMATCH.md#L762), [804](../docs/REMATCH.md#L804) |
| `legal_screen.cpp` | 1 | 37 | 0 | 0 | 0 | 0 | [909](../docs/REMATCH.md#L909) |
| `main_flow_services.cpp` | 12 | 1,206 | 0 | 0 | 0 | 0 | [904](../docs/REMATCH.md#L904) |
| `stdio_file.cpp` | 3 | 61 | 0 | 0 | 0 | 0 | [929](../docs/REMATCH.md#L929) |
| `vehicle_shadow_engine_slots.cpp` | 74 | 6,412 | 14 | 0 | 1 | 2 | [56](../docs/REMATCH.md#L56), [174](../docs/REMATCH.md#L174), [181](../docs/REMATCH.md#L181), [304](../docs/REMATCH.md#L304), [384](../docs/REMATCH.md#L384), [556](../docs/REMATCH.md#L556), [615](../docs/REMATCH.md#L615), [628](../docs/REMATCH.md#L628), [637](../docs/REMATCH.md#L637), [776](../docs/REMATCH.md#L776), [792](../docs/REMATCH.md#L792), [822](../docs/REMATCH.md#L822) |
| **cutscene** | 177 | 13,476 | 22 | 1 | 5 | 14 |  |
| `channel_activation.cpp` | 4 | 56 | 4 | 0 | 0 | 0 | [924](../docs/REMATCH.md#L924) |
| `cutscene_director_audio.cpp` | 46 | 4,570 | 5 | 1 | 1 | 7 | [88](../docs/REMATCH.md#L88), [115](../docs/REMATCH.md#L115), [240](../docs/REMATCH.md#L240), [303](../docs/REMATCH.md#L303), [310](../docs/REMATCH.md#L310), [660](../docs/REMATCH.md#L660), [805](../docs/REMATCH.md#L805) |
| `cutscene_track_core.cpp` | 58 | 3,739 | 2 | 0 | 1 | 3 | [65](../docs/REMATCH.md#L65), [114](../docs/REMATCH.md#L114), [425](../docs/REMATCH.md#L425), [495](../docs/REMATCH.md#L495), [638](../docs/REMATCH.md#L638), [850](../docs/REMATCH.md#L850) |
| `cutscene_track_types.cpp` | 61 | 4,728 | 11 | 0 | 3 | 4 | [98](../docs/REMATCH.md#L98), [133](../docs/REMATCH.md#L133), [274](../docs/REMATCH.md#L274), [293](../docs/REMATCH.md#L293), [734](../docs/REMATCH.md#L734), [750](../docs/REMATCH.md#L750), [843](../docs/REMATCH.md#L843) |
| `vehicle_track_control.cpp` | 8 | 383 | 0 | 0 | 0 | 0 | [914](../docs/REMATCH.md#L914), [924](../docs/REMATCH.md#L924) |
| **fx** | 232 | 12,913 | 132 | 0 | 1 | 18 |  |
| `dynamic_light_pool.cpp` | 42 | 4,584 | 2 | 0 | 0 | 18 | [52](../docs/REMATCH.md#L52), [154](../docs/REMATCH.md#L154), [508](../docs/REMATCH.md#L508) |
| `particle_explosions.cpp` | 180 | 7,991 | 128 | 0 | 1 | 0 | [50](../docs/REMATCH.md#L50), [111](../docs/REMATCH.md#L111), [128](../docs/REMATCH.md#L128), [158](../docs/REMATCH.md#L158), [175](../docs/REMATCH.md#L175), [210](../docs/REMATCH.md#L210), [597](../docs/REMATCH.md#L597), [648](../docs/REMATCH.md#L648), [661](../docs/REMATCH.md#L661), [709](../docs/REMATCH.md#L709), [710](../docs/REMATCH.md#L710), [711](../docs/REMATCH.md#L711), [712](../docs/REMATCH.md#L712), [713](../docs/REMATCH.md#L713), [714](../docs/REMATCH.md#L714), [715](../docs/REMATCH.md#L715), [716](../docs/REMATCH.md#L716) |
| `shift_input_particle_leaves.cpp` | 10 | 338 | 2 | 0 | 0 | 0 | [353](../docs/REMATCH.md#L353), [786](../docs/REMATCH.md#L786), [834](../docs/REMATCH.md#L834) |
| **lua** | 944 | 93,354 | 335 | 8 | 3 | 4 |  |
| `lua_ability_settings.cpp` | 56 | 4,178 | 56 | 0 | 0 | 0 | [890](../docs/REMATCH.md#L890) |
| `lua_camera_player.cpp` | 28 | 1,782 | 28 | 0 | 0 | 0 | [897](../docs/REMATCH.md#L897) |
| `lua_civilian_traffic.cpp` | 7 | 347 | 7 | 0 | 0 | 0 | [898](../docs/REMATCH.md#L898) |
| `lua_controller_manager.cpp` | 14 | 720 | 0 | 0 | 0 | 0 | [935](../docs/REMATCH.md#L935), [936](../docs/REMATCH.md#L936) |
| `lua_game_tracking.cpp` | 12 | 540 | 12 | 0 | 0 | 0 | [892](../docs/REMATCH.md#L892) |
| `lua_handling_assists.cpp` | 26 | 910 | 13 | 0 | 0 | 0 | [885](../docs/REMATCH.md#L885) |
| `lua_host.cpp` | 52 | 4,871 | 4 | 0 | 0 | 1 | [36](../docs/REMATCH.md#L36), [171](../docs/REMATCH.md#L171), [899](../docs/REMATCH.md#L899), [936](../docs/REMATCH.md#L936) |
| `lua_markers_props.cpp` | 48 | 5,722 | 4 | 1 | 0 | 2 | [70](../docs/REMATCH.md#L70), [125](../docs/REMATCH.md#L125), [159](../docs/REMATCH.md#L159) |
| `lua_minimap_settings.cpp` | 41 | 4,409 | 41 | 0 | 0 | 0 | [891](../docs/REMATCH.md#L891), [896](../docs/REMATCH.md#L896) |
| `lua_module_name.cpp` | 1 | 4 | 0 | 0 | 0 | 0 | [876](../docs/REMATCH.md#L876) |
| `lua_module_unbind.cpp` | 64 | 5,760 | 0 | 0 | 0 | 0 | [884](../docs/REMATCH.md#L884) |
| `lua_modules_felony_shop.cpp` | 48 | 5,331 | 0 | 0 | 0 | 1 | [54](../docs/REMATCH.md#L54), [125](../docs/REMATCH.md#L125) |
| `lua_particle_blend.cpp` | 4 | 1,754 | 2 | 0 | 0 | 0 | [878](../docs/REMATCH.md#L878) |
| `lua_particle_flags.cpp` | 34 | 3,349 | 0 | 0 | 0 | 0 | [875](../docs/REMATCH.md#L875), [880](../docs/REMATCH.md#L880) |
| `lua_particle_getters.cpp` | 43 | 4,300 | 0 | 0 | 0 | 0 | [871](../docs/REMATCH.md#L871), [880](../docs/REMATCH.md#L880) |
| `lua_particle_pool.cpp` | 3 | 256 | 0 | 0 | 0 | 0 | [871](../docs/REMATCH.md#L871), [874](../docs/REMATCH.md#L874) |
| `lua_particle_setters.cpp` | 79 | 9,669 | 3 | 0 | 0 | 0 | [874](../docs/REMATCH.md#L874), [879](../docs/REMATCH.md#L879), [880](../docs/REMATCH.md#L880) |
| `lua_particle_vectors.cpp` | 56 | 10,920 | 0 | 0 | 0 | 0 | [875](../docs/REMATCH.md#L875), [880](../docs/REMATCH.md#L880) |
| `lua_player_vehicles.cpp` | 11 | 726 | 11 | 1 | 0 | 0 | [900](../docs/REMATCH.md#L900) |
| `lua_race_atlas_modules.cpp` | 199 | 15,071 | 140 | 6 | 0 | 0 | [100](../docs/REMATCH.md#L100), [474](../docs/REMATCH.md#L474), [877](../docs/REMATCH.md#L877), [889](../docs/REMATCH.md#L889), [895](../docs/REMATCH.md#L895) |
| `lua_registry.cpp` | 9 | 751 | 0 | 0 | 0 | 0 | [913](../docs/REMATCH.md#L913) |
| `lua_spawn_routes_modules.cpp` | 48 | 5,208 | 0 | 0 | 3 | 0 | [89](../docs/REMATCH.md#L89), [883](../docs/REMATCH.md#L883) |
| `lua_spool_props_modules.cpp` | 47 | 5,572 | 0 | 0 | 0 | 0 | [81](../docs/REMATCH.md#L81) |
| `lua_vehicle_fx.cpp` | 14 | 1,204 | 14 | 0 | 0 | 0 | [893](../docs/REMATCH.md#L893) |
| **minimap** | 432 | 32,281 | 98 | 4 | 1 | 15 |  |
| `minimap_citylock_zap_small_leaves.cpp` | 19 | 1,090 | 0 | 0 | 0 | 0 | [354](../docs/REMATCH.md#L354), [475](../docs/REMATCH.md#L475) |
| `minimap_marker_manager.cpp` | 100 | 10,142 | 12 | 2 | 0 | 0 | [326](../docs/REMATCH.md#L326), [735](../docs/REMATCH.md#L735) |
| `minimap_mspace.cpp` | 81 | 4,104 | 36 | 1 | 0 | 2 | [61](../docs/REMATCH.md#L61), [148](../docs/REMATCH.md#L148), [244](../docs/REMATCH.md#L244), [482](../docs/REMATCH.md#L482), [780](../docs/REMATCH.md#L780), [806](../docs/REMATCH.md#L806), [844](../docs/REMATCH.md#L844) |
| `pip_civilian_traffic.cpp` | 52 | 5,302 | 5 | 0 | 0 | 0 | [87](../docs/REMATCH.md#L87), [192](../docs/REMATCH.md#L192), [214](../docs/REMATCH.md#L214), [234](../docs/REMATCH.md#L234), [266](../docs/REMATCH.md#L266), [282](../docs/REMATCH.md#L282), [295](../docs/REMATCH.md#L295), [433](../docs/REMATCH.md#L433), [509](../docs/REMATCH.md#L509), [945](../docs/REMATCH.md#L945) |
| `quad_batcher.cpp` | 1 | 88 | 0 | 0 | 0 | 0 | [916](../docs/REMATCH.md#L916) |
| `traffic_lane_movie.cpp` | 67 | 3,836 | 9 | 1 | 1 | 1 | [75](../docs/REMATCH.md#L75), [235](../docs/REMATCH.md#L235), [238](../docs/REMATCH.md#L238), [266](../docs/REMATCH.md#L266), [287](../docs/REMATCH.md#L287), [300](../docs/REMATCH.md#L300), [408](../docs/REMATCH.md#L408), [510](../docs/REMATCH.md#L510), [681](../docs/REMATCH.md#L681), [787](../docs/REMATCH.md#L787) |
| `traffic_lane_reset.cpp` | 59 | 2,216 | 28 | 0 | 0 | 0 | [543](../docs/REMATCH.md#L543), [598](../docs/REMATCH.md#L598), [788](../docs/REMATCH.md#L788), [793](../docs/REMATCH.md#L793), [853](../docs/REMATCH.md#L853) |
| `traffic_road_selector.cpp` | 53 | 5,503 | 8 | 0 | 0 | 12 | [95](../docs/REMATCH.md#L95), [206](../docs/REMATCH.md#L206), [231](../docs/REMATCH.md#L231), [236](../docs/REMATCH.md#L236), [250](../docs/REMATCH.md#L250), [253](../docs/REMATCH.md#L253), [259](../docs/REMATCH.md#L259), [261](../docs/REMATCH.md#L261), [282](../docs/REMATCH.md#L282), [599](../docs/REMATCH.md#L599), [794](../docs/REMATCH.md#L794), [835](../docs/REMATCH.md#L835), [853](../docs/REMATCH.md#L853), [888](../docs/REMATCH.md#L888) |
| **network** | 405 | 27,100 | 34 | 8 | 3 | 11 |  |
| `async_net_ui_replay_1hop.cpp` | 6 | 392 | 0 | 0 | 0 | 0 | [368](../docs/REMATCH.md#L368) |
| `mood_loading_online_error.cpp` | 49 | 5,004 | 6 | 0 | 0 | 11 | [73](../docs/REMATCH.md#L73), [108](../docs/REMATCH.md#L108), [197](../docs/REMATCH.md#L197), [219](../docs/REMATCH.md#L219), [237](../docs/REMATCH.md#L237), [247](../docs/REMATCH.md#L247), [322](../docs/REMATCH.md#L322), [682](../docs/REMATCH.md#L682) |
| `network_event_sno.cpp` | 61 | 5,219 | 3 | 3 | 0 | 0 | [57](../docs/REMATCH.md#L57), [160](../docs/REMATCH.md#L160), [608](../docs/REMATCH.md#L608), [616](../docs/REMATCH.md#L616), [629](../docs/REMATCH.md#L629), [926](../docs/REMATCH.md#L926) |
| `network_small_leaves.cpp` | 66 | 2,052 | 2 | 0 | 0 | 0 | [355](../docs/REMATCH.md#L355), [500](../docs/REMATCH.md#L500), [541](../docs/REMATCH.md#L541), [544](../docs/REMATCH.md#L544), [617](../docs/REMATCH.md#L617) |
| `online_session_base.cpp` | 63 | 3,750 | 1 | 2 | 2 | 0 | [99](../docs/REMATCH.md#L99), [260](../docs/REMATCH.md#L260), [269](../docs/REMATCH.md#L269), [281](../docs/REMATCH.md#L281), [320](../docs/REMATCH.md#L320), [465](../docs/REMATCH.md#L465), [542](../docs/REMATCH.md#L542), [618](../docs/REMATCH.md#L618), [731](../docs/REMATCH.md#L731) |
| `orbit_string_online_access.cpp` | 49 | 4,712 | 13 | 1 | 1 | 0 | [86](../docs/REMATCH.md#L86), [130](../docs/REMATCH.md#L130), [152](../docs/REMATCH.md#L152), [163](../docs/REMATCH.md#L163), [186](../docs/REMATCH.md#L186), [313](../docs/REMATCH.md#L313), [320](../docs/REMATCH.md#L320) |
| `party_bus_manager.cpp` | 44 | 1,428 | 5 | 0 | 0 | 0 | [393](../docs/REMATCH.md#L393), [486](../docs/REMATCH.md#L486), [534](../docs/REMATCH.md#L534), [882](../docs/REMATCH.md#L882) |
| `sno_snv_managers.cpp` | 50 | 3,531 | 2 | 2 | 0 | 0 | [66](../docs/REMATCH.md#L66), [288](../docs/REMATCH.md#L288), [294](../docs/REMATCH.md#L294) |
| `snv_mgr_leaves.cpp` | 13 | 935 | 2 | 0 | 0 | 0 | [369](../docs/REMATCH.md#L369), [851](../docs/REMATCH.md#L851) |
| `snv_vehicle.cpp` | 1 | 12 | 0 | 0 | 0 | 0 | [144](../docs/REMATCH.md#L144) |
| `traffic_event_ids.cpp` | 3 | 65 | 0 | 0 | 0 | 0 | [143](../docs/REMATCH.md#L143) |
| **profile** | 175 | 16,040 | 22 | 0 | 0 | 3 |  |
| `input_control_sets.cpp` | 40 | 4,896 | 14 | 0 | 0 | 2 | [103](../docs/REMATCH.md#L103), [106](../docs/REMATCH.md#L106), [246](../docs/REMATCH.md#L246), [256](../docs/REMATCH.md#L256), [296](../docs/REMATCH.md#L296), [456](../docs/REMATCH.md#L456), [644](../docs/REMATCH.md#L644), [662](../docs/REMATCH.md#L662), [807](../docs/REMATCH.md#L807), [911](../docs/REMATCH.md#L911) |
| `profile_device_task.cpp` | 1 | 43 | 0 | 0 | 0 | 0 | [394](../docs/REMATCH.md#L394) |
| `profile_ext.cpp` | 68 | 5,753 | 1 | 0 | 0 | 0 | [35](../docs/REMATCH.md#L35), [38](../docs/REMATCH.md#L38), [151](../docs/REMATCH.md#L151), [187](../docs/REMATCH.md#L187), [200](../docs/REMATCH.md#L200), [203](../docs/REMATCH.md#L203), [208](../docs/REMATCH.md#L208), [209](../docs/REMATCH.md#L209), [228](../docs/REMATCH.md#L228), [299](../docs/REMATCH.md#L299), [452](../docs/REMATCH.md#L452), [501](../docs/REMATCH.md#L501), [694](../docs/REMATCH.md#L694), [845](../docs/REMATCH.md#L845), [851](../docs/REMATCH.md#L851) |
| `profile_manager.cpp` | 55 | 4,337 | 7 | 0 | 0 | 0 | [239](../docs/REMATCH.md#L239), [285](../docs/REMATCH.md#L285), [476](../docs/REMATCH.md#L476), [630](../docs/REMATCH.md#L630), [663](../docs/REMATCH.md#L663), [736](../docs/REMATCH.md#L736), [894](../docs/REMATCH.md#L894), [937](../docs/REMATCH.md#L937) |
| `profile_task_leaves.cpp` | 6 | 410 | 0 | 0 | 0 | 0 | [395](../docs/REMATCH.md#L395), [535](../docs/REMATCH.md#L535) |
| `profile_usage.cpp` | 5 | 601 | 0 | 0 | 0 | 1 | [873](../docs/REMATCH.md#L873) |
| **render** | 412 | 31,811 | 35 | 18 | 6 | 24 |  |
| `d3d9_adapter_device.cpp` | 11 | 439 | 0 | 0 | 0 | 0 | [861](../docs/REMATCH.md#L861) |
| `d3d9_adapter_info.cpp` | 1 | 17 | 0 | 0 | 0 | 0 | [861](../docs/REMATCH.md#L861) |
| `d3d9_primitive_type.cpp` | 1 | 76 | 1 | 0 | 0 | 0 | [409](../docs/REMATCH.md#L409) |
| `d3d9_profiler.cpp` | 4 | 460 | 1 | 0 | 0 | 0 | [388](../docs/REMATCH.md#L388) |
| `d3d9_recycle_pool_ops.cpp` | 20 | 1,294 | 2 | 0 | 0 | 3 | [397](../docs/REMATCH.md#L397), [853](../docs/REMATCH.md#L853) |
| `d3d9_state_and_display_modes.cpp` | 17 | 923 | 0 | 0 | 0 | 0 | [396](../docs/REMATCH.md#L396) |
| `d3d9_texture_and_vertex_decl.cpp` | 7 | 1,080 | 0 | 0 | 0 | 0 | [398](../docs/REMATCH.md#L398), [853](../docs/REMATCH.md#L853) |
| `graphics_manager_core.cpp` | 75 | 5,230 | 9 | 7 | 3 | 0 | [77](../docs/REMATCH.md#L77), [131](../docs/REMATCH.md#L131), [263](../docs/REMATCH.md#L263), [446](../docs/REMATCH.md#L446), [457](../docs/REMATCH.md#L457), [477](../docs/REMATCH.md#L477), [718](../docs/REMATCH.md#L718), [849](../docs/REMATCH.md#L849) |
| `graphics_resource_mgr.cpp` | 49 | 5,546 | 5 | 2 | 2 | 20 | [92](../docs/REMATCH.md#L92), [134](../docs/REMATCH.md#L134), [204](../docs/REMATCH.md#L204), [224](../docs/REMATCH.md#L224), [243](../docs/REMATCH.md#L243), [413](../docs/REMATCH.md#L413), [487](../docs/REMATCH.md#L487) |
| `lighting_state_init.cpp` | 5 | 222 | 0 | 0 | 0 | 0 | [934](../docs/REMATCH.md#L934) |
| `queue_arena.cpp` | 10 | 248 | 0 | 0 | 0 | 0 | [907](../docs/REMATCH.md#L907), [911](../docs/REMATCH.md#L911) |
| `queue_filter.cpp` | 3 | 133 | 0 | 0 | 0 | 0 | [907](../docs/REMATCH.md#L907) |
| `render_d3d_leaves.cpp` | 20 | 927 | 2 | 0 | 0 | 0 | [356](../docs/REMATCH.md#L356), [419](../docs/REMATCH.md#L419), [536](../docs/REMATCH.md#L536), [719](../docs/REMATCH.md#L719) |
| `render_small_leaves.cpp` | 70 | 3,993 | 10 | 3 | 0 | 0 | [380](../docs/REMATCH.md#L380), [450](../docs/REMATCH.md#L450), [488](../docs/REMATCH.md#L488), [537](../docs/REMATCH.md#L537), [568](../docs/REMATCH.md#L568), [619](../docs/REMATCH.md#L619), [649](../docs/REMATCH.md#L649), [664](../docs/REMATCH.md#L664), [683](../docs/REMATCH.md#L683), [695](../docs/REMATCH.md#L695), [720](../docs/REMATCH.md#L720), [795](../docs/REMATCH.md#L795) |
| `renderer_math_params.cpp` | 64 | 7,394 | 2 | 6 | 0 | 1 | [68](../docs/REMATCH.md#L68), [131](../docs/REMATCH.md#L131), [316](../docs/REMATCH.md#L316), [526](../docs/REMATCH.md#L526), [545](../docs/REMATCH.md#L545), [600](../docs/REMATCH.md#L600), [853](../docs/REMATCH.md#L853), [870](../docs/REMATCH.md#L870) |
| `scene_render_view.cpp` | 45 | 3,249 | 1 | 0 | 1 | 0 | [76](../docs/REMATCH.md#L76), [126](../docs/REMATCH.md#L126), [251](../docs/REMATCH.md#L251), [271](../docs/REMATCH.md#L271), [665](../docs/REMATCH.md#L665), [872](../docs/REMATCH.md#L872) |
| `screen_quad_tint.cpp` | 1 | 90 | 0 | 0 | 0 | 0 | [865](../docs/REMATCH.md#L865) |
| `skidmark_ribbon_pool.cpp` | 4 | 186 | 0 | 0 | 0 | 0 | [858](../docs/REMATCH.md#L858) |
| `skidmark_selection.cpp` | 1 | 85 | 0 | 0 | 0 | 0 | [916](../docs/REMATCH.md#L916) |
| `terrain_marker_update.cpp` | 2 | 74 | 0 | 0 | 0 | 0 | [858](../docs/REMATCH.md#L858) |
| `viewport_camera.cpp` | 2 | 145 | 2 | 0 | 0 | 0 | [872](../docs/REMATCH.md#L872) |
| **replay** | 329 | 25,499 | 17 | 1 | 4 | 1 |  |
| `film_director_ui.cpp` | 42 | 5,067 | 1 | 0 | 0 | 0 | [41](../docs/REMATCH.md#L41), [185](../docs/REMATCH.md#L185), [269](../docs/REMATCH.md#L269), [731](../docs/REMATCH.md#L731) |
| `replay_core.cpp` | 5 | 98 | 0 | 0 | 0 | 0 | [855](../docs/REMATCH.md#L855) |
| `replay_director_leaves.cpp` | 24 | 1,949 | 2 | 0 | 3 | 0 | [341](../docs/REMATCH.md#L341), [414](../docs/REMATCH.md#L414), [631](../docs/REMATCH.md#L631), [857](../docs/REMATCH.md#L857) |
| `replay_game_state.cpp` | 64 | 3,232 | 3 | 0 | 0 | 0 | [40](../docs/REMATCH.md#L40), [176](../docs/REMATCH.md#L176), [223](../docs/REMATCH.md#L223), [225](../docs/REMATCH.md#L225), [248](../docs/REMATCH.md#L248), [418](../docs/REMATCH.md#L418), [496](../docs/REMATCH.md#L496), [527](../docs/REMATCH.md#L527), [579](../docs/REMATCH.md#L579), [589](../docs/REMATCH.md#L589), [601](../docs/REMATCH.md#L601), [796](../docs/REMATCH.md#L796), [823](../docs/REMATCH.md#L823) |
| `replay_gameplay_leaves.cpp` | 40 | 2,360 | 5 | 0 | 0 | 0 | [357](../docs/REMATCH.md#L357), [430](../docs/REMATCH.md#L430), [447](../docs/REMATCH.md#L447), [609](../docs/REMATCH.md#L609), [666](../docs/REMATCH.md#L666), [696](../docs/REMATCH.md#L696), [836](../docs/REMATCH.md#L836) |
| `replay_memory.cpp` | 12 | 925 | 0 | 0 | 0 | 0 | [903](../docs/REMATCH.md#L903) |
| `replay_spooler_snap.cpp` | 35 | 1,103 | 0 | 0 | 0 | 0 | [28](../docs/REMATCH.md#L28), [182](../docs/REMATCH.md#L182), [851](../docs/REMATCH.md#L851) |
| `replay_stream.cpp` | 29 | 2,618 | 1 | 0 | 0 | 0 | [29](../docs/REMATCH.md#L29), [257](../docs/REMATCH.md#L257), [416](../docs/REMATCH.md#L416), [643](../docs/REMATCH.md#L643), [848](../docs/REMATCH.md#L848), [857](../docs/REMATCH.md#L857) |
| `replay_system.cpp` | 35 | 3,626 | 0 | 1 | 0 | 0 | [138](../docs/REMATCH.md#L138), [262](../docs/REMATCH.md#L262), [851](../docs/REMATCH.md#L851), [857](../docs/REMATCH.md#L857), [887](../docs/REMATCH.md#L887) |
| `replay_system_leaves.cpp` | 6 | 291 | 1 | 0 | 1 | 0 | [342](../docs/REMATCH.md#L342) |
| `replay_ui_player_leaves.cpp` | 7 | 808 | 3 | 0 | 0 | 0 | [343](../docs/REMATCH.md#L343) |
| `replay_vehicle.cpp` | 24 | 2,326 | 1 | 0 | 0 | 1 | [104](../docs/REMATCH.md#L104), [105](../docs/REMATCH.md#L105), [164](../docs/REMATCH.md#L164), [248](../docs/REMATCH.md#L248), [259](../docs/REMATCH.md#L259), [415](../docs/REMATCH.md#L415) |
| `replay_vehicle_leaves.cpp` | 6 | 1,096 | 0 | 0 | 0 | 0 | [344](../docs/REMATCH.md#L344), [684](../docs/REMATCH.md#L684) |
| **scoring** | 274 | 16,850 | 37 | 7 | 0 | 18 |  |
| `flow_states_scoring.cpp` | 117 | 6,327 | 16 | 3 | 0 | 13 | [35](../docs/REMATCH.md#L35), [37](../docs/REMATCH.md#L37), [270](../docs/REMATCH.md#L270), [299](../docs/REMATCH.md#L299), [449](../docs/REMATCH.md#L449), [458](../docs/REMATCH.md#L458), [466](../docs/REMATCH.md#L466), [483](../docs/REMATCH.md#L483), [511](../docs/REMATCH.md#L511), [546](../docs/REMATCH.md#L546), [667](../docs/REMATCH.md#L667), [808](../docs/REMATCH.md#L808), [900](../docs/REMATCH.md#L900), [901](../docs/REMATCH.md#L901) |
| `flow_states_tail.cpp` | 55 | 4,510 | 4 | 0 | 0 | 2 | [51](../docs/REMATCH.md#L51), [184](../docs/REMATCH.md#L184), [267](../docs/REMATCH.md#L267), [417](../docs/REMATCH.md#L417), [639](../docs/REMATCH.md#L639), [797](../docs/REMATCH.md#L797) |
| `jump_and_overtaking.cpp` | 7 | 226 | 0 | 0 | 0 | 1 | [867](../docs/REMATCH.md#L867) |
| `player_gameplay.cpp` | 49 | 2,744 | 3 | 0 | 0 | 0 | [42](../docs/REMATCH.md#L42), [227](../docs/REMATCH.md#L227), [547](../docs/REMATCH.md#L547), [824](../docs/REMATCH.md#L824) |
| `scoring_profile_replay_small_leaves.cpp` | 2 | 55 | 0 | 0 | 0 | 0 | [358](../docs/REMATCH.md#L358) |
| `scoring_system_lua.cpp` | 33 | 2,342 | 14 | 4 | 0 | 0 | [886](../docs/REMATCH.md#L886), [939](../docs/REMATCH.md#L939) |
| `simulation_callbacks.cpp` | 2 | 60 | 0 | 0 | 0 | 0 | [867](../docs/REMATCH.md#L867) |
| `stunt_callbacks.cpp` | 9 | 586 | 0 | 0 | 0 | 2 | [856](../docs/REMATCH.md#L856) |
| **ui** | 597 | 37,620 | 92 | 19 | 10 | 5 |  |
| `frontend_singleplayer_hud.cpp` | 56 | 3,494 | 6 | 0 | 1 | 0 | [85](../docs/REMATCH.md#L85), [207](../docs/REMATCH.md#L207), [320](../docs/REMATCH.md#L320), [650](../docs/REMATCH.md#L650), [751](../docs/REMATCH.md#L751) |
| `garage_frontend.cpp` | 98 | 4,972 | 43 | 3 | 2 | 1 | [78](../docs/REMATCH.md#L78), [215](../docs/REMATCH.md#L215), [258](../docs/REMATCH.md#L258), [271](../docs/REMATCH.md#L271), [489](../docs/REMATCH.md#L489), [512](../docs/REMATCH.md#L512), [569](../docs/REMATCH.md#L569), [731](../docs/REMATCH.md#L731), [758](../docs/REMATCH.md#L758), [768](../docs/REMATCH.md#L768), [773](../docs/REMATCH.md#L773), [777](../docs/REMATCH.md#L777), [789](../docs/REMATCH.md#L789) |
| `menu_background_movie_update.cpp` | 1 | 86 | 0 | 0 | 0 | 0 | [865](../docs/REMATCH.md#L865) |
| `menu_controller_ops.cpp` | 52 | 4,517 | 5 | 0 | 3 | 0 | [82](../docs/REMATCH.md#L82), [196](../docs/REMATCH.md#L196), [302](../docs/REMATCH.md#L302), [570](../docs/REMATCH.md#L570), [809](../docs/REMATCH.md#L809) |
| `mmdk_math.cpp` | 42 | 2,175 | 0 | 0 | 0 | 0 | [359](../docs/REMATCH.md#L359), [497](../docs/REMATCH.md#L497), [548](../docs/REMATCH.md#L548) |
| `mmdk_menu_controller.cpp` | 64 | 2,235 | 17 | 6 | 2 | 1 | [80](../docs/REMATCH.md#L80), [742](../docs/REMATCH.md#L742), [759](../docs/REMATCH.md#L759), [769](../docs/REMATCH.md#L769) |
| `mmdk_ui_helpers.cpp` | 50 | 1,327 | 12 | 0 | 0 | 0 | [360](../docs/REMATCH.md#L360), [445](../docs/REMATCH.md#L445), [549](../docs/REMATCH.md#L549), [571](../docs/REMATCH.md#L571), [668](../docs/REMATCH.md#L668), [697](../docs/REMATCH.md#L697), [770](../docs/REMATCH.md#L770) |
| `multiplayer_online_hud.cpp` | 54 | 3,238 | 1 | 9 | 0 | 0 | [96](../docs/REMATCH.md#L96), [264](../docs/REMATCH.md#L264), [281](../docs/REMATCH.md#L281), [302](../docs/REMATCH.md#L302), [490](../docs/REMATCH.md#L490) |
| `replay_director_controls.cpp` | 5 | 182 | 0 | 0 | 0 | 0 | [865](../docs/REMATCH.md#L865) |
| `singleplayer_hud_online.cpp` | 49 | 4,831 | 3 | 1 | 1 | 0 | [101](../docs/REMATCH.md#L101), [132](../docs/REMATCH.md#L132), [207](../docs/REMATCH.md#L207), [267](../docs/REMATCH.md#L267), [289](../docs/REMATCH.md#L289), [302](../docs/REMATCH.md#L302), [731](../docs/REMATCH.md#L731), [881](../docs/REMATCH.md#L881) |
| `string_table_loading.cpp` | 4 | 289 | 0 | 0 | 0 | 0 | [933](../docs/REMATCH.md#L933), [937](../docs/REMATCH.md#L937) |
| `ui_font_dialog.cpp` | 56 | 4,173 | 1 | 0 | 1 | 3 | [60](../docs/REMATCH.md#L60), [129](../docs/REMATCH.md#L129), [233](../docs/REMATCH.md#L233), [254](../docs/REMATCH.md#L254), [538](../docs/REMATCH.md#L538), [572](../docs/REMATCH.md#L572), [620](../docs/REMATCH.md#L620) |
| `ui_hud_leaves.cpp` | 20 | 1,872 | 1 | 0 | 0 | 0 | [345](../docs/REMATCH.md#L345) |
| `ui_hud_leaves_w8b.cpp` | 7 | 239 | 0 | 0 | 0 | 0 | [573](../docs/REMATCH.md#L573), [602](../docs/REMATCH.md#L602) |
| `ui_screens_leaves.cpp` | 20 | 1,658 | 3 | 0 | 0 | 0 | [346](../docs/REMATCH.md#L346), [574](../docs/REMATCH.md#L574) |
| `ui_text_and_atlas.cpp` | 19 | 2,332 | 0 | 0 | 0 | 0 | [361](../docs/REMATCH.md#L361), [478](../docs/REMATCH.md#L478) |
| **vehicle** | 937 | 63,015 | 136 | 10 | 6 | 28 |  |
| `actor_physics_dispatch.cpp` | 4 | 40 | 0 | 0 | 1 | 0 | [915](../docs/REMATCH.md#L915), [923](../docs/REMATCH.md#L923) |
| `collision_tiers.cpp` | 5 | 295 | 0 | 0 | 0 | 0 | [922](../docs/REMATCH.md#L922) |
| `driving_scores.cpp` | 4 | 184 | 1 | 0 | 0 | 0 | [932](../docs/REMATCH.md#L932) |
| `dynamic_vehicle_actor_leaves_p2.cpp` | 25 | 2,259 | 1 | 0 | 2 | 0 | [335](../docs/REMATCH.md#L335), [428](../docs/REMATCH.md#L428), [429](../docs/REMATCH.md#L429), [502](../docs/REMATCH.md#L502), [590](../docs/REMATCH.md#L590), [685](../docs/REMATCH.md#L685), [698](../docs/REMATCH.md#L698) |
| `felony_events_lists.cpp` | 60 | 2,208 | 28 | 0 | 0 | 0 | [107](../docs/REMATCH.md#L107), [119](../docs/REMATCH.md#L119), [272](../docs/REMATCH.md#L272), [491](../docs/REMATCH.md#L491), [557](../docs/REMATCH.md#L557), [669](../docs/REMATCH.md#L669), [728](../docs/REMATCH.md#L728), [778](../docs/REMATCH.md#L778), [810](../docs/REMATCH.md#L810) |
| `felony_spawn_manager.cpp` | 2 | 128 | 0 | 0 | 0 | 0 | [860](../docs/REMATCH.md#L860) |
| `felony_vehicle_core.cpp` | 7 | 155 | 0 | 0 | 0 | 0 | [272](../docs/REMATCH.md#L272), [432](../docs/REMATCH.md#L432), [840](../docs/REMATCH.md#L840) |
| `game_vehicle_core.cpp` | 63 | 1,706 | 0 | 0 | 0 | 1 | [117](../docs/REMATCH.md#L117), [161](../docs/REMATCH.md#L161), [438](../docs/REMATCH.md#L438), [440](../docs/REMATCH.md#L440), [459](../docs/REMATCH.md#L459), [515](../docs/REMATCH.md#L515), [699](../docs/REMATCH.md#L699), [825](../docs/REMATCH.md#L825) |
| `game_vehicle_ext.cpp` | 75 | 5,636 | 6 | 0 | 0 | 1 | [43](../docs/REMATCH.md#L43), [142](../docs/REMATCH.md#L142), [148](../docs/REMATCH.md#L148), [177](../docs/REMATCH.md#L177), [264](../docs/REMATCH.md#L264), [387](../docs/REMATCH.md#L387), [442](../docs/REMATCH.md#L442), [516](../docs/REMATCH.md#L516), [558](../docs/REMATCH.md#L558), [580](../docs/REMATCH.md#L580), [651](../docs/REMATCH.md#L651), [670](../docs/REMATCH.md#L670), [686](../docs/REMATCH.md#L686), [790](../docs/REMATCH.md#L790), [837](../docs/REMATCH.md#L837) |
| `game_vehicle_kinematics.cpp` | 81 | 5,978 | 18 | 0 | 1 | 1 | [55](../docs/REMATCH.md#L55), [189](../docs/REMATCH.md#L189), [301](../docs/REMATCH.md#L301), [436](../docs/REMATCH.md#L436), [443](../docs/REMATCH.md#L443), [559](../docs/REMATCH.md#L559), [575](../docs/REMATCH.md#L575), [781](../docs/REMATCH.md#L781), [798](../docs/REMATCH.md#L798), [811](../docs/REMATCH.md#L811) |
| `game_vehicle_leaves.cpp` | 11 | 232 | 0 | 0 | 0 | 0 | [439](../docs/REMATCH.md#L439) |
| `game_vehicle_leaves_p2.cpp` | 41 | 2,067 | 0 | 0 | 0 | 0 | [333](../docs/REMATCH.md#L333), [428](../docs/REMATCH.md#L428), [429](../docs/REMATCH.md#L429), [492](../docs/REMATCH.md#L492), [563](../docs/REMATCH.md#L563), [581](../docs/REMATCH.md#L581), [591](../docs/REMATCH.md#L591) |
| `lane_track_trajectory.cpp` | 44 | 4,463 | 2 | 0 | 1 | 0 | [72](../docs/REMATCH.md#L72), [118](../docs/REMATCH.md#L118), [190](../docs/REMATCH.md#L190), [201](../docs/REMATCH.md#L201), [305](../docs/REMATCH.md#L305) |
| `lane_track_trajectory_entries.cpp` | 2 | 4 | 0 | 0 | 0 | 0 | [179](../docs/REMATCH.md#L179) |
| `player_analysis_felony.cpp` | 55 | 4,718 | 8 | 0 | 0 | 0 | [47](../docs/REMATCH.md#L47), [139](../docs/REMATCH.md#L139), [142](../docs/REMATCH.md#L142), [216](../docs/REMATCH.md#L216), [255](../docs/REMATCH.md#L255), [385](../docs/REMATCH.md#L385), [560](../docs/REMATCH.md#L560), [729](../docs/REMATCH.md#L729), [771](../docs/REMATCH.md#L771) |
| `towing_interface.cpp` | 2 | 24 | 0 | 0 | 0 | 0 | [915](../docs/REMATCH.md#L915) |
| `traffic_spooler_leaves.cpp` | 25 | 1,390 | 4 | 0 | 0 | 0 | [328](../docs/REMATCH.md#L328), [513](../docs/REMATCH.md#L513), [539](../docs/REMATCH.md#L539), [700](../docs/REMATCH.md#L700), [752](../docs/REMATCH.md#L752) |
| `vehicle_1hop.cpp` | 18 | 1,389 | 3 | 5 | 0 | 0 | [370](../docs/REMATCH.md#L370), [386](../docs/REMATCH.md#L386), [621](../docs/REMATCH.md#L621), [632](../docs/REMATCH.md#L632), [812](../docs/REMATCH.md#L812) |
| `vehicle_actors_leaves.cpp` | 27 | 1,355 | 1 | 0 | 0 | 0 | [329](../docs/REMATCH.md#L329), [400](../docs/REMATCH.md#L400), [517](../docs/REMATCH.md#L517) |
| `vehicle_body_dynamics.cpp` | 5 | 60 | 0 | 0 | 0 | 0 | [864](../docs/REMATCH.md#L864) |
| `vehicle_component_helpers.cpp` | 4 | 155 | 1 | 0 | 0 | 0 | [862](../docs/REMATCH.md#L862) |
| `vehicle_containers_leaves.cpp` | 26 | 3,313 | 7 | 0 | 0 | 0 | [331](../docs/REMATCH.md#L331), [391](../docs/REMATCH.md#L391), [610](../docs/REMATCH.md#L610), [622](../docs/REMATCH.md#L622), [701](../docs/REMATCH.md#L701) |
| `vehicle_control_queries.cpp` | 3 | 50 | 0 | 0 | 0 | 0 | [862](../docs/REMATCH.md#L862) |
| `vehicle_deform_array.cpp` | 1 | 44 | 0 | 0 | 0 | 0 | [856](../docs/REMATCH.md#L856) |
| `vehicle_deletion_listeners.cpp` | 3 | 218 | 1 | 0 | 0 | 0 | [856](../docs/REMATCH.md#L856) |
| `vehicle_impulses.cpp` | 2 | 108 | 0 | 0 | 0 | 0 | [923](../docs/REMATCH.md#L923) |
| `vehicle_manager_batch3.cpp` | 22 | 1,091 | 0 | 0 | 0 | 0 | [855](../docs/REMATCH.md#L855) |
| `vehicle_manager_leaves.cpp` | 23 | 1,058 | 1 | 0 | 1 | 0 | [330](../docs/REMATCH.md#L330), [401](../docs/REMATCH.md#L401), [702](../docs/REMATCH.md#L702), [853](../docs/REMATCH.md#L853) |
| `vehicle_pool_allocations.cpp` | 9 | 685 | 0 | 0 | 0 | 0 | [856](../docs/REMATCH.md#L856) |
| `vehicle_pool_route_leaves.cpp` | 11 | 897 | 1 | 0 | 0 | 0 | [362](../docs/REMATCH.md#L362), [623](../docs/REMATCH.md#L623), [633](../docs/REMATCH.md#L633) |
| `vehicle_sim_anchor_getters.cpp` | 3 | 34 | 0 | 0 | 0 | 3 | [147](../docs/REMATCH.md#L147) |
| `vehicle_sim_arbiter.cpp` | 43 | 4,337 | 8 | 5 | 0 | 19 | [94](../docs/REMATCH.md#L94), [220](../docs/REMATCH.md#L220), [467](../docs/REMATCH.md#L467) |
| `vehicle_small_leaves.cpp` | 120 | 6,579 | 27 | 0 | 0 | 2 | [382](../docs/REMATCH.md#L382), [403](../docs/REMATCH.md#L403), [438](../docs/REMATCH.md#L438), [440](../docs/REMATCH.md#L440), [460](../docs/REMATCH.md#L460), [479](../docs/REMATCH.md#L479), [484](../docs/REMATCH.md#L484), [561](../docs/REMATCH.md#L561), [652](../docs/REMATCH.md#L652), [721](../docs/REMATCH.md#L721), [743](../docs/REMATCH.md#L743), [799](../docs/REMATCH.md#L799), [928](../docs/REMATCH.md#L928) |
| `vehicle_spatial_grid_leaves.cpp` | 36 | 3,854 | 6 | 0 | 0 | 0 | [332](../docs/REMATCH.md#L332), [389](../docs/REMATCH.md#L389), [518](../docs/REMATCH.md#L518), [562](../docs/REMATCH.md#L562), [687](../docs/REMATCH.md#L687), [800](../docs/REMATCH.md#L800), [944](../docs/REMATCH.md#L944) |
| `vehicle_spec_vsct.cpp` | 53 | 4,818 | 9 | 0 | 0 | 1 | [58](../docs/REMATCH.md#L58), [116](../docs/REMATCH.md#L116), [213](../docs/REMATCH.md#L213), [307](../docs/REMATCH.md#L307), [383](../docs/REMATCH.md#L383), [402](../docs/REMATCH.md#L402), [514](../docs/REMATCH.md#L514) |
| `vehicle_swap_leaves.cpp` | 20 | 1,357 | 3 | 0 | 0 | 0 | [334](../docs/REMATCH.md#L334), [390](../docs/REMATCH.md#L390), [432](../docs/REMATCH.md#L432), [435](../docs/REMATCH.md#L435), [550](../docs/REMATCH.md#L550), [763](../docs/REMATCH.md#L763) |
| `vehicle_trail_transform.cpp` | 2 | 126 | 0 | 0 | 0 | 0 | [862](../docs/REMATCH.md#L862) |
| **world** | 574 | 40,666 | 85 | 12 | 10 | 27 |  |
| `assist_manager_ctor.cpp` | 1 | 75 | 0 | 0 | 0 | 0 | [149](../docs/REMATCH.md#L149) |
| `atrd_record.cpp` | 1 | 53 | 0 | 0 | 0 | 0 | [150](../docs/REMATCH.md#L150) |
| `billboard_unload.cpp` | 1 | 36 | 1 | 0 | 0 | 0 | [866](../docs/REMATCH.md#L866) |
| `chunk_payload.cpp` | 3 | 230 | 0 | 0 | 0 | 0 | [905](../docs/REMATCH.md#L905) |
| `chunk_providers_async.cpp` | 49 | 3,841 | 4 | 0 | 0 | 8 | [69](../docs/REMATCH.md#L69), [173](../docs/REMATCH.md#L173), [270](../docs/REMATCH.md#L270) |
| `chunk_providers_audio.cpp` | 43 | 3,460 | 1 | 0 | 0 | 5 | [97](../docs/REMATCH.md#L97), [135](../docs/REMATCH.md#L135), [277](../docs/REMATCH.md#L277), [311](../docs/REMATCH.md#L311), [603](../docs/REMATCH.md#L603) |
| `chunk_providers_prop_bill.cpp` | 45 | 3,942 | 2 | 0 | 0 | 11 | [83](../docs/REMATCH.md#L83), [252](../docs/REMATCH.md#L252), [297](../docs/REMATCH.md#L297), [311](../docs/REMATCH.md#L311), [564](../docs/REMATCH.md#L564) |
| `chunk_reader_lifetime.cpp` | 3 | 123 | 0 | 0 | 0 | 0 | [921](../docs/REMATCH.md#L921) |
| `chunk_spool_pool.cpp` | 25 | 2,297 | 2 | 0 | 0 | 0 | [642](../docs/REMATCH.md#L642), [855](../docs/REMATCH.md#L855), [856](../docs/REMATCH.md#L856), [901](../docs/REMATCH.md#L901) |
| `hinf_prop_system.cpp` | 48 | 4,445 | 3 | 6 | 1 | 0 | [79](../docs/REMATCH.md#L79), [112](../docs/REMATCH.md#L112), [263](../docs/REMATCH.md#L263), [283](../docs/REMATCH.md#L283), [319](../docs/REMATCH.md#L319), [450](../docs/REMATCH.md#L450), [461](../docs/REMATCH.md#L461), [480](../docs/REMATCH.md#L480), [741](../docs/REMATCH.md#L741), [753](../docs/REMATCH.md#L753), [846](../docs/REMATCH.md#L846) |
| `junction_signal_timing.cpp` | 1 | 134 | 0 | 0 | 0 | 0 | [930](../docs/REMATCH.md#L930) |
| `orphanage_assist.cpp` | 51 | 4,005 | 11 | 1 | 0 | 0 | [63](../docs/REMATCH.md#L63), [167](../docs/REMATCH.md#L167), [503](../docs/REMATCH.md#L503), [764](../docs/REMATCH.md#L764), [801](../docs/REMATCH.md#L801), [927](../docs/REMATCH.md#L927) |
| `pedestrian_grid.cpp` | 7 | 557 | 0 | 0 | 0 | 0 | [859](../docs/REMATCH.md#L859) |
| `provider_listeners.cpp` | 4 | 268 | 0 | 0 | 0 | 0 | [866](../docs/REMATCH.md#L866) |
| `resource_provider_pools.cpp` | 10 | 270 | 0 | 0 | 0 | 0 | [866](../docs/REMATCH.md#L866) |
| `runtime_prop_fragments.cpp` | 50 | 4,785 | 2 | 0 | 4 | 0 | [90](../docs/REMATCH.md#L90), [136](../docs/REMATCH.md#L136), [249](../docs/REMATCH.md#L249), [262](../docs/REMATCH.md#L262), [283](../docs/REMATCH.md#L283), [297](../docs/REMATCH.md#L297), [317](../docs/REMATCH.md#L317), [319](../docs/REMATCH.md#L319), [645](../docs/REMATCH.md#L645), [703](../docs/REMATCH.md#L703), [826](../docs/REMATCH.md#L826) |
| `scene_chunk_requests.cpp` | 1 | 100 | 0 | 0 | 0 | 0 | [921](../docs/REMATCH.md#L921) |
| `scene_model_load.cpp` | 3 | 164 | 0 | 0 | 0 | 0 | [917](../docs/REMATCH.md#L917) |
| `sector_grid.cpp` | 5 | 331 | 1 | 0 | 0 | 0 | [859](../docs/REMATCH.md#L859) |
| `skydome_animated_prop.cpp` | 46 | 3,044 | 3 | 0 | 2 | 1 | [102](../docs/REMATCH.md#L102), [162](../docs/REMATCH.md#L162), [172](../docs/REMATCH.md#L172), [221](../docs/REMATCH.md#L221), [284](../docs/REMATCH.md#L284), [321](../docs/REMATCH.md#L321), [434](../docs/REMATCH.md#L434) |
| `sound_provider_dispatch.cpp` | 1 | 81 | 0 | 0 | 0 | 0 | [866](../docs/REMATCH.md#L866) |
| `speech_chunk_data.cpp` | 2 | 26 | 0 | 0 | 0 | 2 | [145](../docs/REMATCH.md#L145) |
| `spool_package_capacity.cpp` | 15 | 702 | 0 | 0 | 0 | 0 | [424](../docs/REMATCH.md#L424), [427](../docs/REMATCH.md#L427), [540](../docs/REMATCH.md#L540), [592](../docs/REMATCH.md#L592), [704](../docs/REMATCH.md#L704), [722](../docs/REMATCH.md#L722) |
| `terrain_job_shutdown.cpp` | 2 | 54 | 0 | 0 | 0 | 0 | [920](../docs/REMATCH.md#L920) |
| `world_cutscene_fx_1hop.cpp` | 5 | 674 | 0 | 1 | 0 | 0 | [371](../docs/REMATCH.md#L371), [504](../docs/REMATCH.md#L504), [593](../docs/REMATCH.md#L593), [688](../docs/REMATCH.md#L688) |
| `world_small_leaves.cpp` | 57 | 2,121 | 11 | 0 | 0 | 0 | [363](../docs/REMATCH.md#L363), [423](../docs/REMATCH.md#L423), [427](../docs/REMATCH.md#L427), [468](../docs/REMATCH.md#L468), [505](../docs/REMATCH.md#L505), [528](../docs/REMATCH.md#L528), [653](../docs/REMATCH.md#L653), [671](../docs/REMATCH.md#L671), [689](../docs/REMATCH.md#L689), [754](../docs/REMATCH.md#L754), [765](../docs/REMATCH.md#L765), [772](../docs/REMATCH.md#L772), [813](../docs/REMATCH.md#L813), [827](../docs/REMATCH.md#L827), [838](../docs/REMATCH.md#L838), [847](../docs/REMATCH.md#L847), [851](../docs/REMATCH.md#L851) |
| `world_streaming.cpp` | 95 | 4,848 | 44 | 4 | 3 | 0 | [64](../docs/REMATCH.md#L64), [137](../docs/REMATCH.md#L137), [169](../docs/REMATCH.md#L169), [256](../docs/REMATCH.md#L256), [259](../docs/REMATCH.md#L259), [306](../docs/REMATCH.md#L306), [318](../docs/REMATCH.md#L318), [412](../docs/REMATCH.md#L412), [529](../docs/REMATCH.md#L529), [705](../docs/REMATCH.md#L705), [723](../docs/REMATCH.md#L723), [740](../docs/REMATCH.md#L740), [744](../docs/REMATCH.md#L744), [755](../docs/REMATCH.md#L755), [766](../docs/REMATCH.md#L766), [814](../docs/REMATCH.md#L814), [828](../docs/REMATCH.md#L828) |
| **zap** | 405 | 29,100 | 57 | 9 | 0 | 1 |  |
| `ability_leaves.cpp` | 10 | 567 | 0 | 1 | 0 | 0 | [372](../docs/REMATCH.md#L372), [498](../docs/REMATCH.md#L498) |
| `citylock_autopilot.cpp` | 39 | 2,122 | 14 | 0 | 0 | 0 | [120](../docs/REMATCH.md#L120), [241](../docs/REMATCH.md#L241), [325](../docs/REMATCH.md#L325), [767](../docs/REMATCH.md#L767), [774](../docs/REMATCH.md#L774) |
| `ghost_car_leaves.cpp` | 5 | 638 | 0 | 0 | 0 | 0 | [373](../docs/REMATCH.md#L373) |
| `player_vehicle_mgr_leaves.cpp` | 8 | 404 | 0 | 0 | 0 | 0 | [374](../docs/REMATCH.md#L374), [469](../docs/REMATCH.md#L469) |
| `player_zap_controller.cpp` | 41 | 967 | 11 | 0 | 0 | 0 | [27](../docs/REMATCH.md#L27), [165](../docs/REMATCH.md#L165), [286](../docs/REMATCH.md#L286), [290](../docs/REMATCH.md#L290), [782](../docs/REMATCH.md#L782) |
| `zap_attack_shield.cpp` | 23 | 1,935 | 0 | 0 | 0 | 0 | [32](../docs/REMATCH.md#L32), [33](../docs/REMATCH.md#L33), [34](../docs/REMATCH.md#L34), [212](../docs/REMATCH.md#L212), [706](../docs/REMATCH.md#L706) |
| `zap_camera_ctrls.cpp` | 27 | 1,116 | 4 | 0 | 0 | 0 | [31](../docs/REMATCH.md#L31), [140](../docs/REMATCH.md#L140), [737](../docs/REMATCH.md#L737), [925](../docs/REMATCH.md#L925) |
| `zap_controller_band_leaves.cpp` | 25 | 826 | 0 | 0 | 0 | 0 | [375](../docs/REMATCH.md#L375) |
| `zap_core.cpp` | 12 | 364 | 0 | 0 | 0 | 0 | [141](../docs/REMATCH.md#L141) |
| `zap_core_extended.cpp` | 37 | 5,879 | 4 | 0 | 0 | 0 | [53](../docs/REMATCH.md#L53), [113](../docs/REMATCH.md#L113), [298](../docs/REMATCH.md#L298), [624](../docs/REMATCH.md#L624), [730](../docs/REMATCH.md#L730) |
| `zap_events_tasks.cpp` | 25 | 1,095 | 0 | 0 | 0 | 0 | [34](../docs/REMATCH.md#L34), [280](../docs/REMATCH.md#L280) |
| `zap_facade_leaves.cpp` | 10 | 307 | 0 | 0 | 0 | 0 | [376](../docs/REMATCH.md#L376) |
| `zap_gameplay_1hop.cpp` | 11 | 1,382 | 2 | 5 | 0 | 1 | [377](../docs/REMATCH.md#L377), [431](../docs/REMATCH.md#L431), [707](../docs/REMATCH.md#L707), [938](../docs/REMATCH.md#L938) |
| `zap_input_controller.cpp` | 27 | 1,186 | 2 | 0 | 0 | 0 | [30](../docs/REMATCH.md#L30), [242](../docs/REMATCH.md#L242), [291](../docs/REMATCH.md#L291), [441](../docs/REMATCH.md#L441), [445](../docs/REMATCH.md#L445), [448](../docs/REMATCH.md#L448), [451](../docs/REMATCH.md#L451) |
| `zap_lists_settings.cpp` | 19 | 1,809 | 2 | 2 | 0 | 0 | [141](../docs/REMATCH.md#L141), [156](../docs/REMATCH.md#L156), [738](../docs/REMATCH.md#L738) |
| `zap_math_settings_leaves.cpp` | 4 | 1,298 | 0 | 1 | 0 | 0 | [378](../docs/REMATCH.md#L378) |
| `zap_selector_spawn.cpp` | 24 | 1,275 | 10 | 0 | 0 | 0 | [121](../docs/REMATCH.md#L121), [153](../docs/REMATCH.md#L153), [230](../docs/REMATCH.md#L230), [506](../docs/REMATCH.md#L506), [724](../docs/REMATCH.md#L724), [850](../docs/REMATCH.md#L850) |
| `zap_state.cpp` | 11 | 782 | 2 | 0 | 0 | 0 | [122](../docs/REMATCH.md#L122), [193](../docs/REMATCH.md#L193), [507](../docs/REMATCH.md#L507), [888](../docs/REMATCH.md#L888) |
| `zap_transition_completion.cpp` | 3 | 122 | 3 | 0 | 0 | 0 | [869](../docs/REMATCH.md#L869) |
| `zap_transition_enter_l0.cpp` | 25 | 4,055 | 0 | 0 | 0 | 0 | [44](../docs/REMATCH.md#L44), [155](../docs/REMATCH.md#L155), [850](../docs/REMATCH.md#L850) |
| `zap_transition_tasks_l5.cpp` | 4 | 160 | 0 | 0 | 0 | 0 | [34](../docs/REMATCH.md#L34) |
| `zap_visual_controller.cpp` | 15 | 811 | 3 | 0 | 0 | 0 | [123](../docs/REMATCH.md#L123), [194](../docs/REMATCH.md#L194), [739](../docs/REMATCH.md#L739) |

## Verification and integration by source file

Outcome counts cover masked-exact functions. External names and collisions may affect several files. The global counts deduplicate names.

| Source | Verified | Unproven | Failed | Unknown | CI | /W3 | LNK2005 | Unresolved |
|---|---:|---:|---:|---:|---|---:|---:|---:|
| `ai/ai_dynamic_planner.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ai/ai_path_manager_stuck.cpp` | 44 | 4 | 0 | 0 | unresolved | 0 | 0 | 13 |
| `ai/ai_road_routing.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `ai/ai_shuffle.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `ai/ai_small_leaves.cpp` | 96 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ai/ai_spline_target.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `ai/ai_vehicle_pathfinder.cpp` | 88 | 0 | 0 | 0 | unresolved | 0 | 0 | 32 |
| `ai/ai_vehicle_traffic_leaves.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `audio/audio_manager.cpp` | 47 | 2 | 0 | 0 | unresolved | 0 | 0 | 19 |
| `audio/audio_small_leaves.cpp` | 170 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `audio/audio_subsystems.cpp` | 53 | 1 | 0 | 0 | unresolved | 0 | 0 | 29 |
| `audio/commentary_bank_navigation.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/commentary_event_accessors.cpp` | 15 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/commentary_liab_leaves.cpp` | 8 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/commentary_management.cpp` | 8 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `audio/commentary_manager_core.cpp` | 50 | 3 | 0 | 0 | unresolved | 0 | 0 | 9 |
| `audio/dialogs_leaderboard_oneshot.cpp` | 42 | 3 | 0 | 0 | unresolved | 0 | 0 | 15 |
| `audio/game_sound_teardown.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/particle_sound_median.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/sim120hz_audio_bridge.cpp` | 49 | 0 | 0 | 0 | unresolved | 0 | 0 | 18 |
| `audio/speech_particle_commentary.cpp` | 46 | 2 | 0 | 0 | unresolved | 1 | 0 | 20 |
| `audio/subtitle_requests.cpp` | 3 | 0 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `audio/transition_events.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `audio/world_audio_management.cpp` | 9 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `camera/camera.cpp` | 89 | 0 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `camera/camera_controller_scene.cpp` | 42 | 3 | 0 | 0 | unresolved | 0 | 0 | 10 |
| `camera/camera_scene_cross_tu.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `camera/camera_system.cpp` | 23 | 0 | 0 | 0 | unresolved | 0 | 0 | 12 |
| `citylock/citylock_active_barrier.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/citylock_barrier_builder.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/citylock_barriers.cpp` | 71 | 0 | 0 | 0 | unresolved | 0 | 0 | 19 |
| `citylock/road_spawn_finder.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 5 |
| `citylock/route_arrow_array.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `citylock/route_arrows_tracking.cpp` | 59 | 0 | 0 | 0 | unresolved | 0 | 0 | 23 |
| `cockpit/character_update_slices.cpp` | 10 | 0 | 0 | 0 | unresolved | 0 | 0 | 9 |
| `cockpit/cockpit_occupant.cpp` | 64 | 0 | 0 | 0 | unresolved | 0 | 0 | 18 |
| `cockpit/pedestrian_accessories.cpp` | 15 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `cockpit/pedestrian_replay.cpp` | 6 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/active_viewport.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `common/chunk_rng_str_leaves.cpp` | 15 | 3 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `common/chunk_str_math_leaves.cpp` | 34 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/core_flow_cutscene_leaves.cpp` | 42 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `common/core_math_1hop.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `common/core_math_band_leaves.cpp` | 36 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/core_math_leaves.cpp` | 20 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/core_utils_leaves.cpp` | 48 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/input_codes.cpp` | 6 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `common/input_evaluator.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/input_factory_leaves.cpp` | 20 | 2 | 0 | 0 | unresolved | 0 | 0 | 16 |
| `common/lua_cb_race_infra_leaves.cpp` | 34 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/mat4_identity_leaf.cpp` | 1 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/misc_high_fanin_leaves.cpp` | 27 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `common/non_icf_stubs_leaves.cpp` | 15 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `common/object_pool_factory.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `common/road_geometry.cpp` | 9 | 0 | 0 | 0 | unresolved | 0 | 0 | 8 |
| `common/road_spline_endpoints.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `common/vcall_two_hop_leaves.cpp` | 14 | 0 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `common/zlib_core_leaves.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `core/calibration_core.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `core/core_input_scheduler_leaves.cpp` | 61 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `core/engine_service_trivial_dtors.cpp` | 13 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `core/engine_singleton.cpp` | 3 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `core/file_layer_io.cpp` | 11 | 4 | 0 | 0 | unresolved | 0 | 0 | 13 |
| `core/file_service_completion.cpp` | 3 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `core/file_service_queue.cpp` | 8 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `core/gear_core.cpp` | 55 | 16 | 0 | 0 | unresolved | 0 | 0 | 35 |
| `core/legal_screen.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `core/main_flow_services.cpp` | 12 | 0 | 0 | 0 | unresolved | 0 | 0 | 6 |
| `core/stdio_file.cpp` | 3 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `core/vehicle_shadow_engine_slots.cpp` | 73 | 1 | 0 | 0 | unresolved | 0 | 0 | 19 |
| `cutscene/channel_activation.cpp` | 4 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `cutscene/cutscene_director_audio.cpp` | 46 | 0 | 0 | 0 | unresolved | 0 | 0 | 23 |
| `cutscene/cutscene_track_core.cpp` | 49 | 9 | 0 | 0 | unresolved | 0 | 0 | 8 |
| `cutscene/cutscene_track_types.cpp` | 49 | 12 | 0 | 0 | unresolved | 0 | 0 | 39 |
| `cutscene/vehicle_track_control.cpp` | 8 | 0 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `fx/dynamic_light_pool.cpp` | 41 | 1 | 0 | 0 | unresolved | 0 | 0 | 16 |
| `fx/particle_explosions.cpp` | 179 | 1 | 0 | 0 | unresolved | 0 | 0 | 23 |
| `fx/shift_input_particle_leaves.cpp` | 10 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `lua/lua_ability_settings.cpp` | 56 | 0 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `lua/lua_camera_player.cpp` | 28 | 0 | 0 | 0 | unresolved | 0 | 0 | 9 |
| `lua/lua_civilian_traffic.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `lua/lua_controller_manager.cpp` | 14 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `lua/lua_game_tracking.cpp` | 12 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `lua/lua_handling_assists.cpp` | 26 | 0 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `lua/lua_host.cpp` | 51 | 1 | 0 | 0 | unresolved | 3 | 0 | 51 |
| `lua/lua_markers_props.cpp` | 46 | 2 | 0 | 0 | unresolved | 0 | 0 | 47 |
| `lua/lua_minimap_settings.cpp` | 41 | 0 | 0 | 0 | unresolved | 0 | 0 | 8 |
| `lua/lua_module_name.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `lua/lua_module_unbind.cpp` | 64 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `lua/lua_modules_felony_shop.cpp` | 46 | 2 | 0 | 0 | unresolved | 0 | 0 | 47 |
| `lua/lua_particle_blend.cpp` | 4 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `lua/lua_particle_flags.cpp` | 34 | 0 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `lua/lua_particle_getters.cpp` | 43 | 0 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `lua/lua_particle_pool.cpp` | 3 | 0 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `lua/lua_particle_setters.cpp` | 79 | 0 | 0 | 0 | unresolved | 0 | 0 | 6 |
| `lua/lua_particle_vectors.cpp` | 56 | 0 | 0 | 0 | unresolved | 0 | 0 | 6 |
| `lua/lua_player_vehicles.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 7 |
| `lua/lua_race_atlas_modules.cpp` | 199 | 0 | 0 | 0 | unresolved | 0 | 0 | 47 |
| `lua/lua_registry.cpp` | 9 | 0 | 0 | 0 | unresolved | 0 | 0 | 19 |
| `lua/lua_spawn_routes_modules.cpp` | 44 | 4 | 0 | 0 | unresolved | 0 | 0 | 41 |
| `lua/lua_spool_props_modules.cpp` | 46 | 1 | 0 | 0 | unresolved | 1 | 0 | 56 |
| `lua/lua_vehicle_fx.cpp` | 14 | 0 | 0 | 0 | unresolved | 0 | 0 | 6 |
| `minimap/minimap_citylock_zap_small_leaves.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `minimap/minimap_marker_manager.cpp` | 100 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `minimap/minimap_mspace.cpp` | 76 | 5 | 0 | 0 | unresolved | 0 | 0 | 24 |
| `minimap/pip_civilian_traffic.cpp` | 51 | 1 | 0 | 0 | unresolved | 0 | 0 | 18 |
| `minimap/quad_batcher.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `minimap/traffic_lane_movie.cpp` | 67 | 0 | 0 | 0 | unresolved | 0 | 0 | 19 |
| `minimap/traffic_lane_reset.cpp` | 59 | 0 | 0 | 0 | unresolved | 0 | 0 | 15 |
| `minimap/traffic_road_selector.cpp` | 51 | 2 | 0 | 0 | unresolved | 0 | 0 | 23 |
| `network/async_net_ui_replay_1hop.cpp` | 6 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `network/mood_loading_online_error.cpp` | 45 | 4 | 0 | 0 | unresolved | 0 | 0 | 25 |
| `network/network_event_sno.cpp` | 57 | 4 | 0 | 0 | unresolved | 0 | 0 | 22 |
| `network/network_small_leaves.cpp` | 66 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `network/online_session_base.cpp` | 60 | 3 | 0 | 0 | unresolved | 0 | 0 | 39 |
| `network/orbit_string_online_access.cpp` | 46 | 3 | 0 | 0 | unresolved | 0 | 0 | 34 |
| `network/party_bus_manager.cpp` | 44 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `network/sno_snv_managers.cpp` | 49 | 1 | 0 | 0 | unresolved | 0 | 0 | 27 |
| `network/snv_mgr_leaves.cpp` | 12 | 1 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `network/snv_vehicle.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `network/traffic_event_ids.cpp` | 3 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `profile/input_control_sets.cpp` | 40 | 0 | 0 | 0 | unresolved | 2 | 0 | 16 |
| `profile/profile_device_task.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `profile/profile_ext.cpp` | 66 | 2 | 0 | 0 | unresolved | 2 | 0 | 28 |
| `profile/profile_manager.cpp` | 55 | 0 | 0 | 0 | unresolved | 0 | 0 | 19 |
| `profile/profile_task_leaves.cpp` | 6 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `profile/profile_usage.cpp` | 5 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_adapter_device.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `render/d3d9_adapter_info.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_primitive_type.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_profiler.cpp` | 4 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_recycle_pool_ops.cpp` | 19 | 1 | 0 | 0 | unresolved | 0 | 0 | 20 |
| `render/d3d9_state_and_display_modes.cpp` | 17 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/d3d9_texture_and_vertex_decl.cpp` | 6 | 1 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `render/graphics_manager_core.cpp` | 75 | 0 | 0 | 0 | unresolved | 0 | 0 | 29 |
| `render/graphics_resource_mgr.cpp` | 46 | 3 | 0 | 0 | unresolved | 0 | 0 | 50 |
| `render/lighting_state_init.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `render/queue_arena.cpp` | 10 | 0 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `render/queue_filter.cpp` | 3 | 0 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `render/render_d3d_leaves.cpp` | 20 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `render/render_small_leaves.cpp` | 70 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `render/renderer_math_params.cpp` | 63 | 1 | 0 | 0 | unresolved | 0 | 0 | 13 |
| `render/scene_render_view.cpp` | 44 | 1 | 0 | 0 | unresolved | 0 | 0 | 19 |
| `render/screen_quad_tint.cpp` | 1 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `render/skidmark_ribbon_pool.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 5 |
| `render/skidmark_selection.cpp` | 1 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `render/terrain_marker_update.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `render/viewport_camera.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `replay/film_director_ui.cpp` | 42 | 0 | 0 | 0 | unresolved | 0 | 0 | 31 |
| `replay/replay_core.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `replay/replay_director_leaves.cpp` | 24 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `replay/replay_game_state.cpp` | 64 | 0 | 0 | 0 | unresolved | 0 | 0 | 9 |
| `replay/replay_gameplay_leaves.cpp` | 40 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `replay/replay_memory.cpp` | 12 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `replay/replay_spooler_snap.cpp` | 35 | 0 | 0 | 0 | unresolved | 0 | 0 | 8 |
| `replay/replay_stream.cpp` | 27 | 2 | 0 | 0 | unresolved | 0 | 0 | 8 |
| `replay/replay_system.cpp` | 33 | 2 | 0 | 0 | unresolved | 0 | 0 | 12 |
| `replay/replay_system_leaves.cpp` | 6 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `replay/replay_ui_player_leaves.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `replay/replay_vehicle.cpp` | 24 | 0 | 0 | 0 | unresolved | 0 | 0 | 7 |
| `replay/replay_vehicle_leaves.cpp` | 6 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `scoring/flow_states_scoring.cpp` | 107 | 10 | 0 | 0 | unresolved | 0 | 0 | 34 |
| `scoring/flow_states_tail.cpp` | 45 | 10 | 0 | 0 | unresolved | 0 | 0 | 30 |
| `scoring/jump_and_overtaking.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `scoring/player_gameplay.cpp` | 47 | 2 | 0 | 0 | unresolved | 0 | 0 | 29 |
| `scoring/scoring_profile_replay_small_leaves.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `scoring/scoring_system_lua.cpp` | 33 | 0 | 0 | 0 | unresolved | 0 | 0 | 11 |
| `scoring/simulation_callbacks.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `scoring/stunt_callbacks.cpp` | 9 | 0 | 0 | 0 | unresolved | 0 | 0 | 6 |
| `ui/frontend_singleplayer_hud.cpp` | 53 | 3 | 0 | 0 | unresolved | 0 | 0 | 40 |
| `ui/garage_frontend.cpp` | 98 | 0 | 0 | 0 | unresolved | 0 | 0 | 30 |
| `ui/menu_background_movie_update.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `ui/menu_controller_ops.cpp` | 48 | 4 | 0 | 0 | unresolved | 0 | 0 | 34 |
| `ui/mmdk_math.cpp` | 42 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/mmdk_menu_controller.cpp` | 58 | 6 | 0 | 0 | unresolved | 0 | 0 | 61 |
| `ui/mmdk_ui_helpers.cpp` | 50 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/multiplayer_online_hud.cpp` | 53 | 1 | 0 | 0 | unresolved | 0 | 0 | 17 |
| `ui/replay_director_controls.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 5 |
| `ui/singleplayer_hud_online.cpp` | 46 | 3 | 0 | 0 | unresolved | 0 | 0 | 31 |
| `ui/string_table_loading.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `ui/ui_font_dialog.cpp` | 55 | 1 | 0 | 0 | unresolved | 0 | 0 | 19 |
| `ui/ui_hud_leaves.cpp` | 20 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/ui_hud_leaves_w8b.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/ui_screens_leaves.cpp` | 20 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `ui/ui_text_and_atlas.cpp` | 19 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/actor_physics_dispatch.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/collision_tiers.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `vehicle/driving_scores.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `vehicle/dynamic_vehicle_actor_leaves_p2.cpp` | 25 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/felony_events_lists.cpp` | 58 | 2 | 0 | 0 | unresolved | 0 | 0 | 11 |
| `vehicle/felony_spawn_manager.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/felony_vehicle_core.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 5 |
| `vehicle/game_vehicle_core.cpp` | 63 | 0 | 0 | 0 | unresolved | 0 | 0 | 8 |
| `vehicle/game_vehicle_ext.cpp` | 75 | 0 | 0 | 0 | unresolved | 0 | 0 | 24 |
| `vehicle/game_vehicle_kinematics.cpp` | 80 | 1 | 0 | 0 | unresolved | 0 | 0 | 40 |
| `vehicle/game_vehicle_leaves.cpp` | 11 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/game_vehicle_leaves_p2.cpp` | 41 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/lane_track_trajectory.cpp` | 44 | 0 | 0 | 0 | unresolved | 0 | 0 | 26 |
| `vehicle/lane_track_trajectory_entries.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/player_analysis_felony.cpp` | 51 | 4 | 0 | 0 | unresolved | 1 | 0 | 13 |
| `vehicle/towing_interface.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/traffic_spooler_leaves.cpp` | 25 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/vehicle_1hop.cpp` | 18 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_actors_leaves.cpp` | 27 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_body_dynamics.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `vehicle/vehicle_component_helpers.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `vehicle/vehicle_containers_leaves.cpp` | 26 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_control_queries.cpp` | 3 | 0 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `vehicle/vehicle_deform_array.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/vehicle_deletion_listeners.cpp` | 3 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_impulses.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `vehicle/vehicle_manager_batch3.cpp` | 21 | 1 | 0 | 0 | unresolved | 0 | 0 | 20 |
| `vehicle/vehicle_manager_leaves.cpp` | 21 | 2 | 0 | 0 | unresolved | 0 | 0 | 7 |
| `vehicle/vehicle_pool_allocations.cpp` | 9 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/vehicle_pool_route_leaves.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_sim_anchor_getters.cpp` | 3 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `vehicle/vehicle_sim_arbiter.cpp` | 43 | 0 | 0 | 0 | unresolved | 0 | 0 | 17 |
| `vehicle/vehicle_small_leaves.cpp` | 120 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_spatial_grid_leaves.cpp` | 36 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_spec_vsct.cpp` | 53 | 0 | 0 | 0 | unresolved | 0 | 0 | 10 |
| `vehicle/vehicle_swap_leaves.cpp` | 20 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `vehicle/vehicle_trail_transform.cpp` | 2 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `world/assist_manager_ctor.cpp` | 0 | 1 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `world/atrd_record.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/billboard_unload.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/chunk_payload.cpp` | 3 | 0 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `world/chunk_providers_async.cpp` | 42 | 7 | 0 | 0 | unresolved | 0 | 0 | 14 |
| `world/chunk_providers_audio.cpp` | 38 | 5 | 0 | 0 | unresolved | 0 | 0 | 18 |
| `world/chunk_providers_prop_bill.cpp` | 40 | 5 | 0 | 0 | unresolved | 0 | 0 | 13 |
| `world/chunk_reader_lifetime.cpp` | 3 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `world/chunk_spool_pool.cpp` | 21 | 4 | 0 | 0 | unresolved | 0 | 0 | 18 |
| `world/hinf_prop_system.cpp` | 46 | 2 | 0 | 0 | unresolved | 0 | 0 | 16 |
| `world/junction_signal_timing.cpp` | 1 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `world/orphanage_assist.cpp` | 49 | 2 | 0 | 0 | unresolved | 0 | 0 | 24 |
| `world/pedestrian_grid.cpp` | 7 | 0 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `world/provider_listeners.cpp` | 4 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/resource_provider_pools.cpp` | 10 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/runtime_prop_fragments.cpp` | 45 | 5 | 0 | 0 | unresolved | 0 | 0 | 21 |
| `world/scene_chunk_requests.cpp` | 1 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `world/scene_model_load.cpp` | 3 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `world/sector_grid.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 4 |
| `world/skydome_animated_prop.cpp` | 42 | 4 | 0 | 0 | unresolved | 0 | 0 | 30 |
| `world/sound_provider_dispatch.cpp` | 1 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/speech_chunk_data.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/spool_package_capacity.cpp` | 15 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/terrain_job_shutdown.cpp` | 2 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/world_cutscene_fx_1hop.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 2 |
| `world/world_small_leaves.cpp` | 57 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `world/world_streaming.cpp` | 90 | 5 | 0 | 0 | unresolved | 0 | 0 | 27 |
| `zap/ability_leaves.cpp` | 10 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/citylock_autopilot.cpp` | 39 | 0 | 0 | 0 | unresolved | 0 | 0 | 21 |
| `zap/ghost_car_leaves.cpp` | 5 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/player_vehicle_mgr_leaves.cpp` | 8 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/player_zap_controller.cpp` | 41 | 0 | 0 | 0 | unresolved | 0 | 0 | 5 |
| `zap/zap_attack_shield.cpp` | 23 | 0 | 0 | 0 | unresolved | 0 | 0 | 11 |
| `zap/zap_camera_ctrls.cpp` | 21 | 6 | 0 | 0 | unresolved | 0 | 0 | 15 |
| `zap/zap_controller_band_leaves.cpp` | 25 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_core.cpp` | 12 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_core_extended.cpp` | 36 | 1 | 0 | 0 | unresolved | 0 | 0 | 37 |
| `zap/zap_events_tasks.cpp` | 23 | 2 | 0 | 0 | unresolved | 0 | 0 | 15 |
| `zap/zap_facade_leaves.cpp` | 10 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_gameplay_1hop.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_input_controller.cpp` | 27 | 0 | 0 | 0 | unresolved | 0 | 0 | 9 |
| `zap/zap_lists_settings.cpp` | 18 | 1 | 0 | 0 | unresolved | 0 | 0 | 5 |
| `zap/zap_math_settings_leaves.cpp` | 4 | 0 | 0 | 0 | unresolved | 0 | 0 | 1 |
| `zap/zap_selector_spawn.cpp` | 22 | 2 | 0 | 0 | unresolved | 0 | 0 | 12 |
| `zap/zap_state.cpp` | 11 | 0 | 0 | 0 | unresolved | 0 | 0 | 10 |
| `zap/zap_transition_completion.cpp` | 3 | 0 | 0 | 0 | no local blockers | 0 | 0 | 0 |
| `zap/zap_transition_enter_l0.cpp` | 22 | 3 | 0 | 0 | unresolved | 0 | 0 | 32 |
| `zap/zap_transition_tasks_l5.cpp` | 0 | 4 | 0 | 0 | unresolved | 0 | 0 | 3 |
| `zap/zap_visual_controller.cpp` | 15 | 0 | 0 | 0 | unresolved | 0 | 0 | 7 |

## Progress by commit

| Milestone | Date | Commit | Functions | Δ funcs | Bytes | Δ bytes |
|---|---|---|---:|---:|---:|---:|
| F1 | 2026-12-26 | `b967da96` | 26 | — | 858 | — |
| F2 · 1 | 2026-12-26 | `d9b764ad` | 157 | +131 | 6,552 | +5,694 |
| F2 · 2 | 2026-12-26 | `7205c23c` | 464 | +307 | 29,823 | +23,271 |
| F3 · 1 | 2026-12-26 | `dd681c13` | 730 | +266 | 51,496 | +21,673 |
| F3 · 2 | 2026-12-26 | `8c959f63` | 932 | +202 | 70,336 | +18,840 |
| F3 · 3 | 2026-12-26 | `d2e032f0` | 1,207 | +275 | 94,049 | +23,713 |
| F3 · 4 | 2026-12-26 | `110dcf4a` | 1,376 | +169 | 115,013 | +20,964 |
| F3 · 5 | 2026-12-26 | `57621fcf` | 1,512 | +136 | 127,153 | +12,140 |
| F3 · 6 | 2026-12-26 | `b374fe38` | 1,690 | +178 | 140,608 | +13,455 |
| F3 · 7 | 2026-12-26 | `e5856a80` | 1,873 | +183 | 153,941 | +13,333 |
| F3 · 8 | 2026-12-26 | `ca761e32` | 2,012 | +139 | 167,580 | +13,639 |
| F3 · 9 | 2026-12-26 | `adb69c56` | 2,241 | +229 | 187,425 | +19,845 |
| F3 · 10 | 2026-12-26 | `a43ffb43` | 2,380 | +139 | 198,513 | +11,088 |
| F3 · 11 | 2026-12-26 | `f676e811` | 2,517 | +137 | 209,721 | +11,208 |
| F3 · 12 | 2026-12-26 | `961f2919` | 2,656 | +139 | 222,966 | +13,245 |
| F3 · 13 | 2026-12-26 | `15f4b8bd` | 2,842 | +186 | 239,222 | +16,256 |
| F3 · 14 | 2026-12-26 | `3eca1e39` | 2,978 | +136 | 252,668 | +13,446 |
| F3 · 15 | 2026-12-26 | `ad832ea7` | 3,250 | +272 | 277,737 | +25,069 |
| F3 · 16 | 2026-12-26 | `e93239cb` | 3,442 | +192 | 297,012 | +19,275 |
| F3 · 17 | 2026-12-26 | `1b429702` | 3,485 | +43 | 299,951 | +2,939 |
| ce142071 | 2026-12-26 | `ce142071` | 3,491 | +6 | 300,640 | +689 |
| a4890289 | 2026-12-26 | `a4890289` | 3,503 | +12 | 302,555 | +1,915 |
| 219f1df1 | 2026-12-26 | `219f1df1` | 3,504 | +1 | 302,703 | +148 |
| a540d8a0 | 2026-12-26 | `a540d8a0` | 3,505 | +1 | 302,814 | +111 |
| 3a8a7e4c | 2026-12-27 | `3a8a7e4c` | 3,506 | +1 | 303,012 | +198 |
| bf89925a | 2026-12-27 | `bf89925a` | 3,507 | +1 | 303,165 | +153 |
| f699bd23 | 2026-12-30 | `f699bd23` | 3,586 | +79 | 310,264 | +7,099 |
| 1a265626 | 2026-12-30 | `1a265626` | 3,697 | +111 | 319,859 | +9,595 |
| b0a34774 | 2026-12-30 | `b0a34774` | 3,819 | +122 | 332,845 | +12,986 |
| e9e427e9 | 2026-12-30 | `e9e427e9` | 4,030 | +211 | 343,972 | +11,127 |
| 8c2df9fd | 2026-12-30 | `8c2df9fd` | 4,161 | +131 | 355,015 | +11,043 |
| c7e2ff65 | 2026-12-30 | `c7e2ff65` | 4,191 | +30 | 359,441 | +4,426 |
| 035e6f78 | 2026-12-30 | `035e6f78` | 4,206 | +15 | 361,624 | +2,183 |
| 0cd0d8cf | 2026-12-30 | `0cd0d8cf` | 4,229 | +23 | 363,512 | +1,888 |
| 26196cfa | 2026-12-30 | `26196cfa` | 4,251 | +22 | 366,789 | +3,277 |
| 2aca8c52 | 2026-12-30 | `2aca8c52` | 4,280 | +29 | 371,673 | +4,884 |
| 64d333a3 | 2026-12-30 | `64d333a3` | 4,377 | +97 | 378,246 | +6,573 |
| a4c29aa1 | 2026-12-30 | `a4c29aa1` | 4,450 | +73 | 386,862 | +8,616 |
| 8051a6ef | 2026-12-30 | `8051a6ef` | 4,480 | +30 | 391,438 | +4,576 |
| b1e0e63e | 2026-12-30 | `b1e0e63e` | 4,520 | +40 | 396,426 | +4,988 |
| cd0374ab | 2026-12-30 | `cd0374ab` | 4,540 | +20 | 398,627 | +2,201 |
| 363ad722 | 2026-12-30 | `363ad722` | 4,551 | +11 | 400,101 | +1,474 |
| bd5695e6 | 2026-12-30 | `bd5695e6` | 4,555 | +4 | 401,787 | +1,686 |
| ed36ee5b | 2026-12-30 | `ed36ee5b` | 4,562 | +7 | 402,058 | +271 |
| b7cb5f9c | 2026-12-30 | `b7cb5f9c` | 4,568 | +6 | 402,219 | +161 |
| 635fa7e3 | 2026-12-30 | `635fa7e3` | 4,572 | +4 | 402,599 | +380 |
| f7fcd404 | 2026-12-30 | `f7fcd404` | 4,578 | +6 | 402,782 | +183 |
| a8e25892 | 2026-12-30 | `a8e25892` | 4,579 | +1 | 402,870 | +88 |
| d069c604 | 2026-12-30 | `d069c604` | 4,582 | +3 | 403,019 | +149 |
| 40f18dc5 | 2026-12-30 | `40f18dc5` | 4,591 | +9 | 403,447 | +428 |
| a3a332cc | 2026-12-30 | `a3a332cc` | 4,596 | +5 | 403,731 | +284 |
| 14bca36f | 2026-12-30 | `14bca36f` | 4,602 | +6 | 404,151 | +420 |
| 067111a2 | 2026-12-30 | `067111a2` | 4,609 | +7 | 404,517 | +366 |
| 317db690 | 2026-12-30 | `317db690` | 4,608 | -1 | 404,492 | -25 |
| 396035bb | 2026-12-30 | `396035bb` | 4,611 | +3 | 404,628 | +136 |
| fed69a07 | 2026-12-30 | `fed69a07` | 4,624 | +13 | 404,859 | +231 |
| 84f37b07 | 2026-12-30 | `84f37b07` | 4,698 | +74 | 406,134 | +1,275 |
| f4a64876 | 2026-12-30 | `f4a64876` | 4,729 | +31 | 406,584 | +450 |
| 94ea6a7d | 2026-12-30 | `94ea6a7d` | 4,778 | +49 | 407,839 | +1,255 |
| 87ad789e | 2026-12-30 | `87ad789e` | 4,841 | +63 | 409,266 | +1,427 |
| d767344c | 2026-12-30 | `d767344c` | 4,882 | +41 | 409,656 | +390 |
| 903c9e03 | 2026-12-30 | `903c9e03` | 4,912 | +30 | 410,107 | +451 |
| 940f242c | 2026-12-30 | `940f242c` | 4,936 | +24 | 410,976 | +869 |
| 962d1059 | 2026-12-30 | `962d1059` | 4,951 | +15 | 411,269 | +293 |
| 084c19bd | 2026-12-30 | `084c19bd` | 4,960 | +9 | 411,461 | +192 |
| dcf62930 | 2026-12-30 | `dcf62930` | 5,000 | +40 | 412,672 | +1,211 |
| ffef416d | 2026-12-30 | `ffef416d` | 5,031 | +31 | 414,086 | +1,414 |
| 61a333aa | 2026-12-30 | `61a333aa` | 5,066 | +35 | 415,258 | +1,172 |
| 97f8ff22 | 2026-12-30 | `97f8ff22` | 5,096 | +30 | 416,772 | +1,514 |
| 484cb36c | 2026-12-30 | `484cb36c` | 5,133 | +37 | 417,342 | +570 |
| 5aecff0a | 2026-12-30 | `5aecff0a` | 5,166 | +33 | 417,832 | +490 |
| 5f6b7890 | 2026-12-30 | `5f6b7890` | 5,206 | +40 | 419,322 | +1,490 |
| 1605c0f9 | 2026-12-30 | `1605c0f9` | 5,236 | +30 | 420,745 | +1,423 |
| 2fda6df0 | 2026-12-30 | `2fda6df0` | 5,267 | +31 | 421,889 | +1,144 |
| 878d3aa7 | 2026-12-30 | `878d3aa7` | 5,298 | +31 | 423,498 | +1,609 |
| ec3a819e | 2026-12-30 | `ec3a819e` | 5,331 | +33 | 425,408 | +1,910 |
| 333dd9c4 | 2026-12-30 | `333dd9c4` | 5,362 | +31 | 427,297 | +1,889 |
| d5a1d70a | 2026-12-30 | `d5a1d70a` | 5,394 | +32 | 428,761 | +1,464 |
| 837a8a62 | 2026-12-30 | `837a8a62` | 5,425 | +31 | 431,765 | +3,004 |
| 7fae83d2 | 2026-12-30 | `7fae83d2` | 5,457 | +32 | 433,914 | +2,149 |
| 33baafe3 | 2026-12-30 | `33baafe3` | 5,502 | +45 | 438,440 | +4,526 |
| 4e3bd754 | 2026-12-30 | `4e3bd754` | 5,532 | +30 | 441,194 | +2,754 |
| ee22347f | 2026-12-31 | `ee22347f` | 5,623 | +91 | 476,705 | +35,511 |
| c90cd8b1 | 2026-12-31 | `c90cd8b1` | 5,655 | +32 | 481,105 | +4,400 |
| 701b61b5 | 2026-12-31 | `701b61b5` | 5,783 | +128 | 483,917 | +2,812 |
| dd69dc68 | 2026-12-31 | `dd69dc68` | 5,820 | +37 | 484,798 | +881 |
| fdc3356c | 2026-12-31 | `fdc3356c` | 5,857 | +37 | 485,630 | +832 |
| 2ae5ebcf | 2026-12-31 | `2ae5ebcf` | 5,891 | +34 | 487,970 | +2,340 |
| 3743c439 | 2026-12-31 | `3743c439` | 5,935 | +44 | 488,634 | +664 |
| 0f5fde4c | 2026-12-31 | `0f5fde4c` | 5,965 | +30 | 489,532 | +898 |
| 7f4fb684 | 2026-12-31 | `7f4fb684` | 5,996 | +31 | 490,022 | +490 |
| 6c9ba110 | 2026-12-31 | `6c9ba110` | 6,026 | +30 | 490,623 | +601 |
| ba15bc91 | 2026-12-31 | `ba15bc91` | 6,057 | +31 | 491,087 | +464 |
| c69c160a | 2026-12-31 | `c69c160a` | 6,087 | +30 | 491,380 | +293 |
| afeebfea | 2026-12-31 | `afeebfea` | 6,118 | +31 | 491,662 | +282 |
| 54e0a4be | 2026-12-31 | `54e0a4be` | 6,151 | +33 | 492,169 | +507 |
| 13380fb7 | 2026-12-31 | `13380fb7` | 6,200 | +49 | 493,074 | +905 |
| 9f13b19d | 2026-12-31 | `9f13b19d` | 6,232 | +32 | 493,459 | +385 |
| 9dbbd739 | 2026-12-31 | `9dbbd739` | 6,266 | +34 | 494,190 | +731 |
| d2a8e9a3 | 2026-12-31 | `d2a8e9a3` | 6,297 | +31 | 495,680 | +1,490 |
| 4ce71258 | 2026-12-31 | `4ce71258` | 6,329 | +32 | 496,302 | +622 |
| e0fe22da | 2026-12-31 | `e0fe22da` | 6,367 | +38 | 497,765 | +1,463 |
| 7ca2b59f | 2026-12-31 | `7ca2b59f` | 6,426 | +59 | 500,041 | +2,276 |
| 2f5d97cf | 2026-12-31 | `2f5d97cf` | 6,494 | +68 | 502,781 | +2,740 |
| 643784dd | 2026-12-31 | `643784dd` | 6,559 | +65 | 505,284 | +2,503 |
| ead4c80a | 2026-12-31 | `ead4c80a` | 6,572 | +13 | 506,024 | +740 |
| 90fc0678 | 2026-12-31 | `90fc0678` | 6,637 | +65 | 510,631 | +4,607 |
| ee1e5ac0 | 2027-01-01 | `ee1e5ac0` | 6,673 | +36 | 513,451 | +2,820 |
| 6b85096a | 2027-01-01 | `6b85096a` | 6,763 | +90 | 517,824 | +4,373 |
| e3d6735d | 2027-01-01 | `e3d6735d` | 6,808 | +45 | 519,496 | +1,672 |
| 9864094a | 2027-01-01 | `9864094a` | 6,858 | +50 | 524,479 | +4,983 |
| 64bb9415 | 2027-01-01 | `64bb9415` | 6,953 | +95 | 537,063 | +12,584 |
| 7dac5a14 | 2027-01-01 | `7dac5a14` | 7,050 | +97 | 550,930 | +13,867 |
| 7721a865 | 2027-01-01 | `7721a865` | 7,180 | +130 | 560,565 | +9,635 |
| d998962b | 2027-01-01 | `d998962b` | 7,347 | +167 | 570,800 | +10,235 |
| 6f2ab480 | 2027-01-01 | `6f2ab480` | 7,394 | +47 | 574,773 | +3,973 |
| 37b98d39 | 2027-01-01 | `37b98d39` | 7,449 | +55 | 579,397 | +4,624 |
| 94b269a3 | 2027-01-01 | `94b269a3` | 7,502 | +53 | 582,919 | +3,522 |
| 7807409f | 2027-01-01 | `7807409f` | 7,507 | +5 | 583,175 | +256 |
| f0e1d009 | 2027-01-01 | `f0e1d009` | 7,562 | +55 | 586,575 | +3,400 |
| 4ef88216 | 2027-01-01 | `4ef88216` | 7,595 | +33 | 588,384 | +1,809 |
| a857757d | 2027-01-01 | `a857757d` | 7,625 | +30 | 589,720 | +1,336 |
| d20f23d9 | 2027-01-01 | `d20f23d9` | 7,657 | +32 | 592,337 | +2,617 |
| 5ba248bd | 2027-01-01 | `5ba248bd` | 7,687 | +30 | 594,197 | +1,860 |

## Knowledge base

19,902 functions · 9,857 fields · 2,292 globals · 1,680 vtables · 2,597 lua records
