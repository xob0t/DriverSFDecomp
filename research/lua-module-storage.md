# Lua module storage on PC 1.04

Pass 207 verifies 65 DIR32 operands for 48 project names in three translation units. All 65 original site records in pass 199 were still identical in pass 205. The comparison with pass 207 requires the same owner, field, decoration, base, zero addend and destination. No provider definitions were added.

## Distinguishing the data

- **33 uses of 17 alias pointers.** The constructor clears the slot and unbind reads the key. Where available, the separate bind path caches the address of a 128-byte name buffer after appending the suffix with a bounded operation. The address of the slot differs from the character buffer. For PVS diagnostics the constructor and unbind pair at 0066AF66 and 0066B164 supports only the pointer.
- **17 method entry pointers.** Outside the measured stores, binding loads the pointer, checks for null and walks 16-byte entries with callback +4 and optional keys +8. This supports a writable pointer to const entries even when the observed store clears it. It says nothing about live population.
- **12 uses of 11 registry objects.** Paired property handlers pass the same immediate receiver as registration. The [reader](lua-function-table.md) at 0063EC30 takes its first word as a signed registry reference. Marker has a second pair for instance properties at 00662570 and 00662610. Shop has two measured uses of its property receiver.
- **Three Marker arrays.** The read-only ranges 00E06CC8 to 00E06D98, 00E06D98 to 00E06E48 and 00E06E48 to 00E06F98 contain 12, 10 and 20 live entries respectively, plus a terminator each. They start with create, TargetShowDistance and radius. The existing ledger distinguishes methods, properties and instance properties.

## Replay and limits

Private evidence under build/spike uses the following pass200 folders. The independent checks use factory registration, concrete vtable slots, external references and callback paths. Historical section numbers differ in some captures. Owner and field comparisons use the paired pass 199 reports.

| Folder | Modules |
|---|---|
| 000F0195 | ScorePrompt and Transitions |
| 000F0196 | GuiSpooler and LocalisationSpooler |
| 000F0197 | GamerTag and Marker |
| 000F0198 | ZapController and PropSystem |
| 000F0199 | AlleyChaser and BillboardManager |
| 000F0200 | AbandonedVehicles, PlayerAnalysis and SplitScreen |
| 000F0201 | damageFakerVehicleList and Shop |
| 000F0202 | Chase and FelonyVehicleSpawnManager |
| 000F0203 | PvsDiagnostics |

No labels were added for shared empty tables, writable metatable arrays, uncorroborated property cache stores, receivers known only from a guarded registration or the numbered PVS statistics. The Chase enum receiver requires review of a second word. Older race and spawn storage conflicts remain. The comparison can be replayed with `python tools/check_ledger_delta.py build/spike/integration205 build/spike/integration207`.
