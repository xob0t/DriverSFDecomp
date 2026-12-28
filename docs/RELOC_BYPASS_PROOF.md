# What an exact masked match leaves unchecked

On PC 1.04, all five deliberately wrong C++ functions received `EXACT MATCH` with zero byte differences from the unchanged `tools/match.py`. The independent check rejected each one and accepted all five controls. A scan of all 82 landed translation units also found ten places where the literal bytes in the compiled object differ from the executable.

The baseline was `3eca1e395d44fb46a09b1d0c10e2a95be9934b13`. The worker checked the SHA-256 of the file on `dsf-build` against `builds/pc-1.04.json` before reading it. The digest was `847224A7DF8536E653A6D39C65D9A242E7A42F4E9D87F14A3D02DCABCF5DC34B`.

## Reproduce

Run from the repository root in PowerShell. The first two commands are offline. The other commands require the existing SSH alias `dsf-build`, VC9 SP1 and the PC 1.04 image there.

```powershell
python tests/test_reloc_bypass_proof.py
.\tests\run_all.ps1
python tests/test_reloc_bypass_proof.py --live
python tools/reloc_bypass_proof.py proof
python tools/reloc_bypass_proof.py scan
```

`proof` exits zero only when the controls and expected failures reproduce. `scan` exits 1 when it finds contradictions. It prints the summary, contradictory sites and mapped nonzero addends. To inspect the entire scan in memory, including unresolved records, run

```powershell
$report = python tools/reloc_bypass_proof.py scan --json | ConvertFrom-Json
$report.summary
$report.rows | Where-Object { $_.inline_addend -and $_.status -eq 'contradictory' } |
    Format-Table source, symbol_name, inline_addend, reason
```

The offline suite executes the actual `match.REMOTE_EVAL_PY` string with in-memory test inputs and temporary COFF and listing files. It substitutes compiler output, PE reads and disassembly. An unmasked opcode change fails this comparison. The live suite runs the unmodified CLI with `--json --disasm` on two temporary C++ files. Each contains the same five annotated VAs. Only the return expressions change. Since the CLI deletes its objects, the audit independently recompiles both files on `dsf-build` and requires identical instruction bytes and identical ordered relocation offsets, symbols and types before accepting the evidence.

## Five live failures

The site column gives the function VA and byte offset of the relocated word. For every row the original and mutated bodies have the same length. Both scored `EXACT MATCH (0 byte diffs)`. The verifier columns show the control and mutation separately.

| Defect | Site | Control to mutation | Masked mutation | Control verified | Mutation verified |
|---|---|---|---|---|---|
| REL32 callee | `006C2EA0+04` | `SplitScreenViewport_GetX` to `GetY` | PASS | PASS | FAIL |
| DIR32 global | `00BAAF30+01` | `g_BackbufferWidth` to `g_BackbufferHeight` | PASS | PASS | FAIL |
| DIR32 addend | `00BA9560+07` | `LayerA[depth - 1]` to `LayerA[depth - 2]` | PASS | PASS | FAIL |
| Float | `008482B0+08` | `0.8912f` to `0.70789796f` | PASS | PASS | FAIL |
| String | `0074BD80+01` | `"ttt"` to `"ttv"` | PASS | PASS | FAIL |

The call at `006C2EA0` resolves to `006C3090`. The substituted Y helper is at `006C3130`. The width load reads `016ECB1C`, four bytes before the height global. The float at `00E36BE0` is `AF 25 64 3F` in little-endian order, while the object contains `CD 38 35 3F`. The string at `00E2A78C` ends in `74 00` where the object has `76 00`.

The addend case keeps both COFF symbol names unchanged. The layer address word in the executable is `016EC877`. The object's signed inline addend changes from `FF FF FF FF` to `FE FF FF FF`. Subtracting −1 recovers the confirmed layer base `016EC878`. Subtracting −2 implies `016EC879`. The depth load still verifies. Checking only the name or masking the four bytes misses this error.

## How the audit classifies a site

`match.py` removes four bytes starting at each COFF relocation from its equality comparison. It does not compare the referent or the inline addend. The audit parses the i386 COFF section, symbol, string and relocation tables separately. It keeps the section index because many VC9 COMDATs have the same section name. The scan uses the exact symbol, VA and size in `progress/matches.json`, checks function length allowing trailing `CC` padding and checks every unmasked byte before using the mapping.

For a relocation at executable VA `P`, let `W` be the executable word and `A` the signed inline COFF word. All calculations wrap to 32 bits.

| Relocation | Executable target | Implied symbol base |
|---|---|---|
| DIR32 | `W` | `W - A` |
| REL32 | `P + 4 + W` | `P + 4 + W - A` |
| DIR32NB | `image_base + W` | `image_base + W - A` |

Each JSON record includes the source, section name and index, section-relative offset, relocation type, symbol, signed addend, function and site VAs, executable target, inferred base, status and reason. Unavailable values are null.

* **Verified** means the implied base agrees with a unique address or the literal payload agrees byte for byte. Address evidence comes from landed decorated symbols and confirmed PC 1.04 names in the function, global and vtable ledgers. The lookup also recognizes simple x86 C names, unqualified MSVC functions and globals, and primary vtable names. For `__real@` it checks 32 or 64 bits. For VC9 `/GF` strings it reads the symbol's COMDAT payload including the terminator.
* **Contradictory** means a literal differs, a known address disagrees, or an unanchored external symbol requires multiple bases. For an anchored symbol only disagreeing uses are flagged. For an unanchored conflict all uses are flagged. Pooled literals and TU-local symbols are excluded from cross-object name grouping.
* **Unresolved** includes consistent references without independent evidence, unmapped sites, unreadable payloads and section-relative TLS references whose linked target section is unknown. No base is guessed from a first occurrence. An unplaced vtable's slots remain unresolved even if a reference to that vtable can be checked.

## Landed scan

The scan used one SSH session and compiled serially with `/opt/dsf-re/bin/cl9.sh`, the manifest flags and `/FAsc`. Both direct SSH status 255 and the CLI's wrapped 255 error get up to three retries. All 2,978 landed functions in 82 files mapped successfully. Of 21,095 COFF records, 10,500 had sites in these functions.

| Mapped sites | Verified | Unresolved | Contradictory | Total |
|---|---:|---:|---:|---:|
| DIR32 | 2,496 | 2,102 | 139 | 4,737 |
| REL32 | 2,628 | 2,940 | 193 | 5,761 |
| SECREL | 0 | 2 | 0 | 2 |
| **All mapped** | **5,124** | **5,044** | **332** | **10,500** |
| Of those, nonzero addends | 52 | 54 | 3 | 109 |

The other 10,595 records are unresolved by placement. They comprise 5,774 in `.debug$F`, 3,442 in unplaced `.text`, 1,349 in `.rdata` and 30 in `.data`. This brings the full JSON unresolved count to 15,639.

### Addends worth inspecting

All 109 mapped nonzero addends are DIR32, with 105 positive and four negative. Two clear positive controls are the `g_CameraRegistry` count in `005ABC90` at offsets `+19` and `+2C` (`016ED73C - 200 = 016ED53C` in hex), and the teardown node link in `007907E0+3B` (`01435B9C - 4 = 01435B98`).

| Contradictory site | Symbol | A | EXE target | Implied base | Named address |
|---|---|---:|---|---|---|
| `00412970+58` | `g_AIRouteDifficultyWeight2Lut` | +4 | `00DD68E8` | `00DD68E4` | `00DD68A4` |
| `00412970+71` | `g_AIRouteDifficultyWeight1Lut` | +4 | `00DD68E8` | `00DD68E4` | `00DD6904` |
| `006C2F20+55` | `g_SplitScreenViewportRects` | +8 | `00F0862C` | `00F08624` | `00F0862C` |

The AI constructor inlines the preset-1 loads in `decomp/include/ai/AIVehiclePathfinder.h`. The indexed setter at `004126A0` uses the two named bases with zero addends. The constructor points both loads at the weight-3 entry. File reads at `00DD68A8`, `00DD6908` and `00DD68E8` all gave `250.0f`. The addresses disagree but the initial values coincide.

The width getter in `decomp/src/render/scene_render_view.cpp` and the X getter at `006C3090+55` independently imply `00F08624`. The ledger also names this address `g_SplitScreenViewportRectTable`. Its first four floats are `0, 0, 0.5, 1`. The separate `g_SplitScreenViewportRects` entry points at the width field. This looks like a naming or type discrepancy. Changing the C++ field offset would break agreement with the X getter.

### What the 332 flags mean

There were 69 distinct flagged symbols across 244 functions. **Ten sites have directly different literal bytes**. These deserve review first.

| Function and operand offsets (hex) | Object | Executable |
|---|---|---|
| `0089E9B0+1C` collision damage | `2.2369363f` | `0.074568f` at `00E3A020` |
| `007B6860+15,+28` yaw transition | `6.283185307179586` | `6.2831854820251465` at `00DE3008` |
| `007D6590+0C,+13` telemetry | `"YES"`, `"NO"` | `"Yes"`, `"No"` at `00E2ED24`, `00E2ED20` |
| `0072F5E0+04` audio registration | `"VoiceChat"` | `"VOIP"` at `00E29524` |
| `00824900+41`, `005E4A70+19`, `00505A10+6D`, `00504C60+46` | `""` | `">"` at `00DDB730` |

Eight sites disagree with independent address records, including the three nonzero cases above. The remaining 314 belong to conflicting external-symbol groups. These include 179 uses of allocation or deletion functions, 96 Lua instance table references, 29 vtable references and ten other calls. A single conflict can flag many callers. Thunks, shared implementations, class naming and stale symbol records all merit investigation before changing source.

For example, `GamerTagLuaModule::InitMetadata` at `00661F50` uses one decorated `s_instanceMethods` symbol with addend zero at both `+4D` and `+68`. The respective targets are `0123B6EC` and `0123B774`. The listener call at `007D6930+04` targets `007D7430`, which itself jumps at `+01` to `007D8490` using the same compiled callee name. Those two destinations form a thunk chain.

Of 549 mapped MSVC vtable references, 169 verified, 351 were unresolved and 29 conflicted. For example, `??_7GearSocketDerivedA@@6B@` at `004014A0+0E` has addend `+0x48` and target `00EE1B28`. The implied base `00EE1AE0` lacks an independent anchor. The audit leaves it unresolved. No landing records or source functions were changed.
