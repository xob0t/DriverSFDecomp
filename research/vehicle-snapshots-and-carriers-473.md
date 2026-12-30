# Pass 473 ? Vehicle snapshots and carrier control

The PC 1.04 landing gate matched 657 focused functions and all 4,960 tracked functions. Nine additions cover 192 bytes. All nine passed relocation verification. The replay initializer calls the snapshot constructor at 0x0089B0B0. The render reset calls Clear at 0x0089AF70 and the pause method calls SetFlag04 at 0x008E4BE0. Two external names were resolved, leaving 2,084 names and 2,858 file and name pairs.

## Snapshot boundaries

The three 32-byte part arrays, two four-byte wheel arrays and the validity byte fill 0x69 bytes. In the damage component the snapshot starts at +0x30, so the variant index at +0x99 is outside the snapshot. Replay and cutscene storage each have three following padding bytes. The cutscene flag remains at +0xB8. Its independent GetKeyPayload pointer arithmetic at line 420 is unchanged and remains recorded as debt.

The snapshot constructor returns the receiver in EAX. The previous explicit Construct declaration obscured that calling convention. Initializing the replay header before the nested snapshot preserves the call order. A four-word header with an inline constructor avoids C4351 on VC9. Keeping the damage reset separate from ResetDamageLocal avoids inlining it into its caller.

## Shared declarations

The five carrier views now agree on the trajectory handle and proxy. The sample receiver at 0x008E4C10 is a VehicleTrajectoryBuffer, as shown by the call to 0x008F3820. The nearby vehicle listener methods now share the 64-node pool and its two-link sentinel. Registration and removal use the same node layout, with the sentinel at +0x334. The field registry now records both types. The HUD queue and race checkpoint list also share checked layouts.

The registry dropped 12 errors and nine warnings. Three uncertain ABI findings cleared. The one-byte carrier destructor added one low-severity tiny-function finding. No new confirmed ABI or medium or higher UB findings appeared.

## Holds

Checked copy helpers still have unproven library call targets. The traffic abort predicate needs verified chase and getaway calls. The online error listener merge changed virtual function bindings. The felony spawn picker still requires its existing array wrapper for exact code generation.

Private evidence is in `build/spike/integration473/trial14/` and `build/spike/integration473/`.
