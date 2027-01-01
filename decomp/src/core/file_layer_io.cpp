#include "core/FileLayerIO.h"
#include "audio/AudioManager.h"
#include "core/InputDevicesLeaves.h"

class ProfileManager {
public:
    void LoadForceFeedbackIni(bool8_t loadFfbParams, bool8_t loadTuningParams);
};

// =========================================================================
// 1. Wwise Low-Level IO Layer (0x0084D820, 0x0084DBC0, 0x0084DFA0)
// =========================================================================

// FUNCTION: DRIVER 0x0084D820
CAkFilePackage *CAkFilePackage::ScalarDeletingDtor(uint32_t flags) {
    this->CAkFilePackage::~CAkFilePackage();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0084DBC0
CAkDefaultIOHookBlocking::~CAkDefaultIOHookBlocking() {
}

// FUNCTION: DRIVER 0x0084DFA0
CAkDefaultIOHookBlocking *CAkDefaultIOHookBlocking::ScalarDeletingDtor(uint32_t flags) {
    this->CAkDefaultIOHookBlocking::~CAkDefaultIOHookBlocking();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// =========================================================================
// 2. ForceFeedbackMgr (0x008522A0)
// =========================================================================

// FUNCTION: DRIVER 0x008522A0
void ForceFeedbackMgr::ResetFromIni() {
    GetEngine()->m_profileManager->LoadForceFeedbackIni(1, 0);
    StopAndReleaseAllEffects();
    BuildAndUploadEffects();
}

// =========================================================================
// 3. FileLayer (0x00857370..0x008575D0)
// =========================================================================

static __forceinline FileLayerSlotTable *GetFileLayerSlotTable() {
    if (g_FileLayerSlotTable == 0) {
        g_FileLayerSlotTable = new FileLayerSlotTable();
    }
    return g_FileLayerSlotTable;
}

// FUNCTION: DRIVER 0x00857370
int32_t __cdecl FileLayer_Open(const char *path, int32_t mode) {
    return GetFileLayerSlotTable()->Open(path, mode);
}

// FUNCTION: DRIVER 0x008573B0
void __cdecl FileLayer_Read(int32_t handle, void *dst, uint32_t size) {
    FileLayerSlotTable *table = GetFileLayerSlotTable();
    if (handle >= 0 && handle < 32) {
        table->m_slots[handle]->BeginRead(dst, static_cast<int32_t>(size));
    }
}

// FUNCTION: DRIVER 0x00857450
uint32_t __cdecl FileLayer_GetSize(int32_t handle) {
    FileLayerSlotTable *table = GetFileLayerSlotTable();
    if (handle >= 0 && handle < 32) {
        return table->m_slots[handle]->GetAlignedSize();
    }
    return 0;
}

// FUNCTION: DRIVER 0x008574E0
bool8_t __cdecl FileLayer_IsBusy(int32_t handle) {
    return GetFileLayerSlotTable()->IsSlotIdle(handle) ? 0 : 1;
}

// FUNCTION: DRIVER 0x00857540
bool __cdecl FileLayer_IsHandleInvalid(int32_t handle) {
    GetFileLayerSlotTable();
    if (handle >= 0 && handle < 32) {
        return false;
    }
    return true;
}

// FUNCTION: DRIVER 0x008575D0
void __cdecl FileLayer_Close(int32_t handle) {
    GetFileLayerSlotTable()->Close(handle);
}

// =========================================================================
// 4. AsyncSpoolJobManager & ApplicationBase / Win32Application
// =========================================================================

// FUNCTION: DRIVER 0x0085A8B0
void __cdecl AsyncSpoolJobManager_FlushAll() {
    EnterCriticalSection(&g_AsyncSpoolCriticalSection);
    if (g_AsyncSpoolJobManager != 0 && !g_AsyncSpoolInUpdateGuard) {
        g_AsyncSpoolInUpdateGuard = 1;
        g_AsyncSpoolJobManager->FlushAllJobs();
        g_AsyncSpoolInUpdateGuard = 0;
    }
    LeaveCriticalSection(&g_AsyncSpoolCriticalSection);
}

// FUNCTION: DRIVER 0x0085D770
ApplicationBase *ApplicationBase::ScalarDeletingDtor(uint32_t flags) {
    this->ApplicationBase::~ApplicationBase();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0085DA60
Win32Application *Win32Application::ScalarDeletingDtor(uint32_t flags) {
    this->Win32Application::~Win32Application();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

FileLayerSlotTable *g_FileLayerSlotTable;           // 0x0143D1C4
AsyncSpoolJobManager *g_AsyncSpoolJobManager;       // 0x01447498
bool8_t g_AsyncSpoolInUpdateGuard;                  // 0x014474A0
CriticalSection g_AsyncSpoolCriticalSection;        // 0x014474A4

// FUNCTION: DRIVER 0x00857590
bool __cdecl FileLayer_WaitOrCancelIo(unsigned int handle) {
    FileLayerSlotTable *table = GetFileLayerSlotTable();
    if (handle <= 31) return table->m_slots[handle]->CancelPendingIO();
    return true;
}

// FUNCTION: DRIVER 0x00857400
void __cdecl FileLayer_Write(unsigned int handle, void *buffer, int size) {
    FileLayerSlotTable *table = GetFileLayerSlotTable();
    if (handle <= 31) table->m_slots[handle]->BeginWrite(buffer, size);
}
