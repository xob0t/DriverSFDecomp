#ifndef DSF_VEHICLE_GAME_VEHICLE_HANDLE_H
#define DSF_VEHICLE_GAME_VEHICLE_HANDLE_H

class GameVehicle;

// Shared global-namespace 4-byte game vehicle handle preserving VC9 COMDAT mangling.
// No user-defined copy ctor so VC9 return/pass-by-value ABI stays identical.
struct GameVehicleHandle {
    GameVehicle *ptr;

    GameVehicleHandle() {}
    GameVehicleHandle(GameVehicle *p) : ptr(p) {}
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(GameVehicleHandle) == 4, game_vehicle_handle_size);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleHandle, ptr) == 0, game_vehicle_handle_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
