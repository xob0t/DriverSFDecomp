#ifndef DSF_ZAPCONTROLLERLEAVES_H
#define DSF_ZAPCONTROLLERLEAVES_H

#include "common/dsf_integer_types.h"
#include "vehicle/GameVehicleHandle.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class GameVehicle;

// Matches decomp/include/zap/CityLockAutoPilot.h (`class WeakHandle` -> `V?$WeakHandle@...`)
template <typename T>
class WeakHandle {
public:
    T *ptr;
    WeakHandle() {}
    WeakHandle(T *p) : ptr(p) {}
    WeakHandle(GameVehicleHandle h) : ptr(h.ptr) {}
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }
};

// ABI-compatible view of PlayerZapController (matching decomp/include/zap/PlayerZapController.h)
class PlayerZapController {
public:
    uint32_t m_raw[0xEE4 / 4];

    WeakHandle<GameVehicle> GetTargetedVehicle() const;
    void InjectAutoPilotInput(float panY, float panX, bool8_t actionPressed);
    bool IsInZapOrTransitioning() const;
};

class ZapController {
public:
    PlayerZapController m_players[2]; // +0x0000 (stride 0xEE4)

    bool8_t IsInZapOrTransitioning(int32_t playerIdx);
    WeakHandle<GameVehicle> GetTargetedGameVehicle(int32_t localId) const;
    void InjectAutoPilotInput(int32_t localId, float steer, float accel, uint32_t triggerZapIn);
};

DSF_LAYOUT_ASSERT(sizeof(WeakHandle<GameVehicle>) == 4, WeakHandle_size);
DSF_LAYOUT_ASSERT(sizeof(PlayerZapController) == 0xEE4, PlayerZapController_size);
DSF_LAYOUT_ASSERT(offsetof(ZapController, m_players) == 0, ZapController_players);

#endif // DSF_ZAPCONTROLLERLEAVES_H
