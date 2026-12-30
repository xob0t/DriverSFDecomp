# Pass 470 ? Particle layouts and character events

The PC 1.04 landing gate matched all 559 focused functions and all 4,912 tracked functions with relocation operands masked. The 30 additions cover 451 bytes. All 30 passed separate relocation verification. The one new relocation is the physics snapshot constructor's call to Reset at 0x007A8DC0. Keeping Reset out of line preserves that call.

## Layout evidence

Particle effects and speech commentary now share the 0x490-byte particle descriptor. The emitter copy ends at the first solver field. The three solver copies start from the complete descriptor and use checked field offsets. Their lengths end at the density, gravity or render boundary. The three new layout reviews in [REMATCH](../docs/REMATCH.md#pointer-review) leave all prior verdicts intact. Vehicle pool and engine code share the 0xA8-byte shadow instance with eight-byte alignment. The shadow list head remains separate because its alternative declaration changes unresolved linkage.

## Providers and holds

The animation event method and both sound bank callbacks remove three unresolved names and three file and name pairs. This leaves 2,090 names and 2,865 pairs. Both event appenders skip self-copy but still count an accepted event. Only the animation controller checks capacity. The viewport getters preserve signed integer offsets and floating-point scale factors. The cutscene setter caps upgraded character slots at four.

Six pedestrian methods remain outside this pass because the proposed grouped fields introduced registry conflicts. The shared declarations remove 16 registry errors. Seven uncertain signature findings appeared and two uncertain alignment findings cleared. A short base accessor adds one low-severity finding. Confirmed ABI and medium or higher UB counts are unchanged.

Private evidence is in `build/spike/integration470/trial02/` and `build/spike/integration470/`.
