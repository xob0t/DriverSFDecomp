#include "core/EngineServiceDirectory.h"
#include "common/EngineServiceSlot.h"
#include "common/ObjectPool.h"
#include "core/InputDevicesLeaves.h"
#include "minimap/BinkManager.h"
#include "audio/GameSoundManager.h"
#include "network/NetworkSmallLeaves.h"
#include "profile/ControlRemapper.h"
#include "replay/TransitionsManager.h"
#include "replay/ReplayMemoryManager.h"
#include "scoring/StatisticsManager.h"
#include <new>

class SfxMiscChunkService {
public:
    void Shutdown();
};

static __forceinline void CleanupService(ForceFeedbackMgr *obj) { obj->StopAndReleaseAllEffects_ThunkB(); }
static __forceinline void CleanupService(TransitionsManager *obj) { obj->ReleaseBuffers_Thunk(); }
static __forceinline void CleanupService(ReplayMemoryManager *obj) { obj->~ReplayMemoryManager(); }
static __forceinline void CleanupService(StatisticsManager *obj) { obj->Dtor(); }
static __forceinline void CleanupService(BinkManager *obj) { obj->Shutdown(); }
static __forceinline void CleanupService(GameSoundManager *obj) { obj->Dtor(); }
static __forceinline void CleanupService(SfxMiscChunkService *obj) { obj->Shutdown(); }
static __forceinline void CleanupService(ProfileTaskManager *obj) { obj->ShutdownAndCancelAll(); }
static __forceinline void CleanupService(ControlRemapper *obj) { obj->NoOpDtor(); }

// Both allocation paths invoke the same concrete cleanup. Cleanup may
// change the cached directory, so fetch it again before clearing the slot.
template <class T>
static __forceinline void ReleaseMainFlowService(int32_t index) {
    T *obj = static_cast<T *>(GetServiceDirectory()->m_serviceSlots[index]);
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        CleanupService(obj);
        ClassFactory_FreeObject(classId, obj);
    } else if (obj) {
        CleanupService(obj);
        operator delete(obj);
    }
    GetServiceDirectory()->m_serviceSlots[index] = 0;
}

// FUNCTION: DRIVER 0x0079B900
void __cdecl Engine_DestroyServiceSlot_ForceFeedbackMgr(int32_t index) {
    ReleaseMainFlowService<ForceFeedbackMgr>(index);
}

// FUNCTION: DRIVER 0x0079BA00
void __cdecl Engine_DestroyServiceSlot_TransitionsManager(int32_t index) {
    ReleaseMainFlowService<TransitionsManager>(index);
}

// FUNCTION: DRIVER 0x0079BA80
void __cdecl Engine_DestroyServiceSlot_ReplayMemoryManager(int32_t index) {
    ReleaseMainFlowService<ReplayMemoryManager>(index);
}

// FUNCTION: DRIVER 0x0079BB00
void __cdecl Engine_DestroyServiceSlot_StatisticsManager(int32_t index) {
    ReleaseMainFlowService<StatisticsManager>(index);
}

// FUNCTION: DRIVER 0x0079BB80
void __cdecl Engine_DestroyServiceSlot_BinkManager(int32_t index) {
    ReleaseMainFlowService<BinkManager>(index);
}

// FUNCTION: DRIVER 0x0079BC00
void __cdecl Engine_DestroyServiceSlot_GameSoundManager(int32_t index) {
    ReleaseMainFlowService<GameSoundManager>(index);
}

// FUNCTION: DRIVER 0x0079BC80
void __cdecl Engine_DestroyServiceSlot_SfxMiscChunkService(int32_t index) {
    ReleaseMainFlowService<SfxMiscChunkService>(index);
}

// FUNCTION: DRIVER 0x0079BD50
void __cdecl Engine_DestroyServiceSlot_ProfileTaskManager(int32_t index) {
    ReleaseMainFlowService<ProfileTaskManager>(index);
}

// FUNCTION: DRIVER 0x0079BE50
void __cdecl Engine_DestroyServiceSlot_ControlRemapper(int32_t index) {
    ReleaseMainFlowService<ControlRemapper>(index);
}

// FUNCTION: DRIVER 0x004D1910
EngineServiceHandle __cdecl Engine_GetSlot(int32_t index) {
    return EngineServiceHandle(GetServiceDirectory()->m_serviceSlots[index]);
}

class EngineService {
public:
    virtual ~EngineService();
};

// FUNCTION: DRIVER 0x0085D6A0
void __cdecl Engine_DestroyServiceSlot(int32_t index) {
    EngineService *obj = static_cast<EngineService *>(GetServiceDirectory()->m_serviceSlots[index]);
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~EngineService();
        ClassFactory_FreeObject(classId, obj);
    } else {
        delete obj;
    }
    GetServiceDirectory()->m_serviceSlots[index] = 0;
}

// FUNCTION: DRIVER 0x00869E80
uint32_t __cdecl ObjectPool_GetFreeCount(int32_t poolId) {
    if (!g_ObjectPoolTable)
        g_ObjectPoolTable = ObjectPoolTable_Create();
    const ObjectPoolSlot &slot = g_ObjectPoolTable[poolId];
    return slot.m_capacity - slot.m_activeCount;
}
