# Pass 472 ? Road links and traffic reservations

The PC 1.04 landing gate matched 656 focused functions and all 4,951 tracked functions. The 15 additions cover 293 bytes. Separate relocation verification confirmed all 15, including the call from the vehicle detail spooler to slot shutdown. The dynamic light comparator resolved one external name. The link still has 2,086 unresolved names and 2,860 file and name pairs.

## Layout and code generation

Profile display, UidlManager, minimap grid and traffic reservation users now share checked declarations. The registry reports six fewer errors and six more warnings. One uncertain request-model signature replaced one uncertain alignment finding. There are no new confirmed ABI findings. The UB audit dropped one low unchecked layout and found no change in the higher categories.

The endpoint selectors require both narrowed comparisons to be masked with one to retain the original AND instructions. The slot operations live in the vehicle specification unit. Putting them with the spooler changed register allocation or inlined shutdown, even when an attempt to prevent inlining preserved the call.

## Holds

The two UidTable declarations use different class keys. Combining them changed decorated references, and using a partial definition for shared storage caused a global-size conflict. The traffic road selector still has conflicting field evidence. The world map renderer views disagree on their full extent, so the size evidence for the minimap grid applies only to that grid.

Private evidence is in `build/spike/integration472/trial06/` and `build/spike/integration472/`.
