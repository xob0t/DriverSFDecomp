#ifndef DSF_COMMON_LOADING_SCREEN_MANAGER_H
#define DSF_COMMON_LOADING_SCREEN_MANAGER_H

#include <stddef.h>
#include "common/dsf_integer_types.h"

class LoadingScreenManager {
public:
    void    *m_vtable;             // +0x00
    int32_t  m_loadingStatus;      // +0x04
    void    *m_fchunkRequest;      // +0x08
    bool8_t  m_isActive;           // +0x0C
    bool8_t  m_menuLoadingFlagSet; // +0x0D
    uint8_t  m_pad_0E[2];
    int32_t *m_iLoadingVarPtr;     // +0x10

    void UnloadGuiPermanentChunk();
    void MarkMenuLoadingActive(int32_t unused);
    __declspec(noinline) void SuspendGameplaySystems();
    __declspec(noinline) void ResumeGameplaySystems();
    __declspec(noinline) void SetStatus(int32_t status);
    void Begin();
    void Deactivate();
    void SetStatusComplete();
};

#define LOADINGSCREENMANAGER_STATIC_ASSERT(cond, field) typedef char assert_LoadingScreenManager_##field[(cond) ? 1 : -1]
LOADINGSCREENMANAGER_STATIC_ASSERT(sizeof(LoadingScreenManager) == 0x14, size);
LOADINGSCREENMANAGER_STATIC_ASSERT(offsetof(LoadingScreenManager, m_loadingStatus) == 4, m_loadingStatus);
LOADINGSCREENMANAGER_STATIC_ASSERT(offsetof(LoadingScreenManager, m_menuLoadingFlagSet) == 0x0D, m_menuLoadingFlagSet);
LOADINGSCREENMANAGER_STATIC_ASSERT(offsetof(LoadingScreenManager, m_iLoadingVarPtr) == 0x10, m_iLoadingVarPtr);
#undef LOADINGSCREENMANAGER_STATIC_ASSERT

#endif // DSF_COMMON_LOADING_SCREEN_MANAGER_H
