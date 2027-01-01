# Pass 528 camera, player and traffic bindings

The 53 new PC 1.04 Reflections wrappers add 3,522 bytes. The live gate matched 7,502 functions and 582,919 bytes. All 172 calls and 102 global references in the new functions verified against their original targets. The 7,449 earlier entries retain their sizes, byte results, targets and relocation status. The relocation audit now verifies 7,249 functions and 20,183 sites, with 253 functions still unproven and no failures.

## Call and storage checks

The 28 camera and player wrappers use the camera scene, camera controller, camera system, player vehicle manager and HeliCam service slots. The camera deletion functions share LuaModule_CameraSystem::s_aliasName at 0x01236950 with the adapter that unbinds them. A second storage definition would split those references. The two attachment setters copy the four components between the Lua and native vector types without dereferencing a pointer of the wrong type.

The road vehicle-count wrappers at 0x0062B980 and 0x0062B9D0 each return through one of two branches, both pushing zero. Each span ends after 80 bytes. The broader scan crossed the following entry, so call comparisons use only instructions inside each verified span. The lane-count wrappers read the separate bytes at road offsets 0x22 and 0x23.

The five civilian traffic wrappers read Engine +0x758, distinct from the service recorded at +0x3D0. Both model override writes use +0x5CA9F0 and then call ResetTrafficSystem at 0x0076FC50. Two additional wrappers use the spooler at +0x214. Fourteen existing PIP calls now use the shared Engine_GetSingleton declaration and still target 0x0040A690.

The other 18 wrappers cover player team queries, active and interesting vehicle settings, Zap selection and scoring callbacks. The team index exposed to Lua is one-based. The three reticle settings call the native level-one through level-three methods. The selected Zap controller uses the 0xEE4 stride. As in the original, callers must provide a valid player index. A volatile service read preserves the load order in the spawn-distance, slot-count and stunt setters.

## Layout checks and remaining work

The audio and Lua units now share the 0x1B0 RuntimeProp layout with two list links and a signed generation at +0x194. Other definitions still differ. The replay ledger now describes the two 32-bit Film Director states at +0x4EA10 and +0x4EA14. The previous row assigned the size of the entire UI object to the first state. Audio chunk and light iterator layout assertions were added. These checks establish offsets and strides only. They do not prove dynamic array bounds.

The type registry reports 1,053 errors and 2,616 warnings. The UB audit reports 63 medium and 320 low findings with none high or critical. The IntelligentCamera cast remains outside this pass because its type relationship is unproven.

The diagnostic build compiled all 612 headers and 236 translation units with 11 warnings, no duplicates and no confirmed ABI conflicts. The same 1,683 names remain unresolved. File and name pairs rose from 2,489 to 2,517 through existing Lua API, floating-point runtime and engine singleton references. A full link remains outstanding.
