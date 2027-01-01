#include "zap/ZapEventsTasks.h"

int32_t g_ZapTransitionPool0x2ARefCount; // 0x01437DBC

template <typename T>
inline T *ClassFactory_CreateTask(uint32_t classId) {
    ClassFactoryHandle factoryHandle = ClassFactory_MakeObject(classId);
    void *raw = static_cast<void *>(factoryHandle.m_ptr);
    T *obj = static_cast<T *>(raw);
    ClassFactory_GetClassInfo(classId);
    return obj;
}

template <typename T>
inline void ClassFactory_DestroyTask(T *obj) {
    int32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~T();
        ClassFactory_FreeObject(classId, obj);
    } else {
        delete obj;
    }
}

// FUNCTION: DRIVER 0x007C18C0
PlayerZapTransitionMgr::PlayerZapTransitionMgr()
    : m_state(0)
    , m_activeTask(0)
    , m_attachedVehicle(0) {
    if (g_ZapTransitionPool0x2ARefCount == 0) {
        ObjectPool_Create(0x2A, 2);
    }
    ++g_ZapTransitionPool0x2ARefCount;
}

// FUNCTION: DRIVER 0x007C1970
void PlayerZapTransitionMgr::DestroyActiveTask() {
    if (m_activeTask != 0) {
        ClassFactory_DestroyTask(m_activeTask);
        m_activeTask = 0;
    }
}

// FUNCTION: DRIVER 0x007C1D70
void PlayerZapTransitionMgr::ResetForNewTask() {
    m_state = 1;
    if (m_activeTask != 0) {
        ClassFactory_DestroyTask(m_activeTask);
        m_activeTask = 0;
    }
}

// FUNCTION: DRIVER 0x007C1F00
void PlayerZapTransitionMgr::CreateStandardTask() {
    ResetForNewTask();
    IZapTransitionTask *task = ClassFactory_CreateTask<IZapTransitionTask>(0xBE);
    task->Init(m_owner);
    m_activeTask = task;
}

// TODO(match): DRIVER 0x007C1F40 (currently fz=100.0% in spike)

// FUNCTION: DRIVER 0x007C1FA0
void PlayerZapTransitionMgr::CreateLeaveLevel5Task() {
    ResetForNewTask();
    IZapTransitionTask *task = ClassFactory_CreateTask<IZapTransitionTask>(0xC1);
    task->Init(m_owner);
    m_activeTask = task;
}

// FUNCTION: DRIVER 0x007C1FE0
void PlayerZapTransitionMgr::CreateEnterLevel5Task() {
    ResetForNewTask();
    IZapTransitionTask *task = ClassFactory_CreateTask<IZapTransitionTask>(0xC0);
    task->Init(m_owner);
    m_activeTask = task;
}

// FUNCTION: DRIVER 0x007C20D0
void PlayerZapTransitionMgr::AbortActiveTask() {
    if (m_activeTask != 0) {
        m_owner->m_eventDispatcher.EmitTransitionCompleted();
        m_activeTask->Abort();
        ResetForNewTask();
        m_state = 0;
    }
}

// FUNCTION: DRIVER 0x007C2110
PlayerZapTransitionMgr::~PlayerZapTransitionMgr() {
    DestroyActiveTask();
    if (--g_ZapTransitionPool0x2ARefCount == 0) {
        ObjectPool_Destroy(0x2A);
    }
}

// FUNCTION: DRIVER 0x007C27F0
PlayerZapTransitionMgr *PlayerZapTransitionMgr::ScalarDeletingDtor(uint32_t flags) {
    this->PlayerZapTransitionMgr::~PlayerZapTransitionMgr();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007C40D0
ZapEvent_OnLeaveLevel::ZapEvent_OnLeaveLevel(void *callbackCtx, PlayerZapController *owner, const ZapLevel &level)
    : IZapEvent(callbackCtx, owner)
    , m_level(level) {}

// FUNCTION: DRIVER 0x007C4100
ZapEvent_OnLeaveLevel::~ZapEvent_OnLeaveLevel() {}

// TODO(match): DRIVER 0x007C4110 (currently fz=88.6% in spike)

// FUNCTION: DRIVER 0x007C41B0
ZapEvent_OnLeaveLevel *ZapEvent_OnLeaveLevel::ScalarDeletingDtor(uint32_t flags) {
    this->ZapEvent_OnLeaveLevel::~ZapEvent_OnLeaveLevel();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007C41F0
ZapEvent_OnExitZap::ZapEvent_OnExitZap(void *callbackCtx, PlayerZapController *owner, GameVehicle *targetVehicle, bool8_t skipFlag)
    : IZapEvent(callbackCtx, owner)
    , m_targetVehicle(targetVehicle)
    , m_skipFlag(skipFlag) {}

// FUNCTION: DRIVER 0x007C4220
ZapEvent_OnExitZap::~ZapEvent_OnExitZap() {}

// FUNCTION: DRIVER 0x007C4410
ZapEvent_OnExitZap *ZapEvent_OnExitZap::ScalarDeletingDtor(uint32_t flags) {
    this->ZapEvent_OnExitZap::~ZapEvent_OnExitZap();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007C4440
ZapEvent_OnLevelChanged::ZapEvent_OnLevelChanged(void *callbackCtx, PlayerZapController *owner, const ZapLevel &fromLevel, const ZapLevel &toLevel)
    : IZapEvent(callbackCtx, owner)
    , m_fromLevel(fromLevel)
    , m_toLevel(toLevel) {}

// FUNCTION: DRIVER 0x007C4470
ZapEvent_OnLevelChanged::~ZapEvent_OnLevelChanged() {}

// FUNCTION: DRIVER 0x007C4A80
ZapEvent_OnLevelChanged *ZapEvent_OnLevelChanged::ScalarDeletingDtor(uint32_t flags) {
    this->ZapEvent_OnLevelChanged::~ZapEvent_OnLevelChanged();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007C4AB0
ZapEvent_OnArriveLevel0::ZapEvent_OnArriveLevel0(void *callbackCtx, PlayerZapController *owner, const ZapLevel &level,
                                                 GameVehicle *targetVehicle, int32_t localId,
                                                 bool8_t isZapReturn, bool8_t skipVelocityBoost, bool8_t forceCallback)
    : IZapEvent(callbackCtx, owner)
    , m_targetVehicle(targetVehicle)
    , m_arrivedLevel(level)
    , m_isZapReturn(isZapReturn)
    , m_skipVelocityBoost(skipVelocityBoost)
    , m_forceCallback(forceCallback)
    , m_localId(localId) {}

// FUNCTION: DRIVER 0x007C4B00
ZapEvent_OnArriveLevel0::~ZapEvent_OnArriveLevel0() {}

// FUNCTION: DRIVER 0x007C4B10
void ZapEvent_OnArriveLevel0::EmitCallbackOnZapLevelReached(const ZapLevel &level) {
    if (Lua_PushGlobalTableFunction(g_lua_State, g_LuaZapCallbackNamespace, g_LuaCallbackOnZapLevelReachedName)) {
        lua_pushinteger(g_lua_State, level.value);
        lua_pushinteger(g_lua_State, m_localId);
        Lua_PCall(g_lua_State, 2, 0, 1);
    }
}

// FUNCTION: DRIVER 0x007C51E0
ZapEvent_OnArriveLevel0 *ZapEvent_OnArriveLevel0::ScalarDeletingDtor(uint32_t flags) {
    this->ZapEvent_OnArriveLevel0::~ZapEvent_OnArriveLevel0();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007C41E0
IZapEvent::~IZapEvent() {}

// FUNCTION: DRIVER 0x007C5CF0
IZapTransitionTask::IZapTransitionTask()
    : m_flag08(0)
    , m_flag09(0) {}

// FUNCTION: DRIVER 0x007C5D10
IZapTransitionTask::~IZapTransitionTask() {}

const char *g_LuaZapCallbackNamespace = "zap"; // 0x00F2ED24
const char *g_LuaCallbackOnZapLevelReachedName = "CallbackOnZapLevelReached"; // 0x00F2ED28
