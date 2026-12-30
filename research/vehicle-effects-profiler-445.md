# Pass 445 | Vehicle effects, collisions and profiling

The accepted build adds 22 functions and 3,277 bytes. All 66 relocation observations verified, including 15 switch entries, six switch bases, 43 floating-point constants and two calls. There are no new unresolved names or file/name pairs.

* The three render profiling functions from `000F07F9` cover map copying, lookup and allocation. The unresolved allocator in the other metric insertion path stays out.
* The vector mask from `000F07FD` uses the existing selector. The input and vertex batches exposed incompatible array descriptions and unchecked count accesses. The wider trial with 61 matches was not accepted.
* The vehicle consolidation from `000F07FC` contributes 18 functions across trails, deformation, shader defaults and collision scaling. The calibration unit still compiles and matches with the expanded collision layout.

All 209 explicit sizes and 159 steering rows were checked. Three additional low findings identify verified jump tables. The three new registry warnings cover the secondary damage scale and two deformation flags absent from the field map. The registry reports 1,374 errors and 2,532 warnings. ABI findings are 40 confirmed, 9 safe and 821 uncertain. Whole-corpus relocation verification still exits 1 due to existing failures. Private evidence is in `build/spike/integration445/`.
