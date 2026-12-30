#ifndef DSF_PROFILE_TASK_LEAVES_H
#define DSF_PROFILE_TASK_LEAVES_H

#include "ui/UiFontDialog.h"
#include <stddef.h>

class ProfileLoadTask {
public:
    void   **m_vftable;      // +0x00
    bool8_t  m_isFinished;   // +0x04
    uint8_t  m_pad_05[0x4B]; // +0x05..+0x4F
    int32_t  m_state;        // +0x50

    bool8_t HandleCancelEvent(int32_t dialogEvent, SystemMessageDialog *dialogObj);
    void OnRetryDialogCallback(int32_t dialogEvent, SystemMessageDialog *dialogObj);
    void OnLoadFailDialogCallback(int32_t dialogEvent, SystemMessageDialog *dialogObj);
    void OnSaveFailDialogCallback(int32_t dialogEvent, SystemMessageDialog *dialogObj);
};

class ProfileSaveTaskBase {
public:
    void   **m_vftable;      // +0x00
    bool8_t  m_isFinished;   // +0x04
    uint8_t  m_pad_05[0x77]; // +0x05..+0x7B
    int32_t  m_state;        // +0x7C
    uint32_t m_saveFlags;    // +0x80

    void OnDialogCallback(int32_t dialogEvent, SystemMessageDialog *dialogObj);
};

#define DSF_PROFILE_TASK_LEAVES_STATIC_ASSERT(cond, name) typedef char dsf_ptl_sa_##name[(cond) ? 1 : -1]
DSF_PROFILE_TASK_LEAVES_STATIC_ASSERT(offsetof(ProfileLoadTask, m_state) == 0x50, ProfileLoadTask_state);
DSF_PROFILE_TASK_LEAVES_STATIC_ASSERT(sizeof(ProfileLoadTask) == 0x54, ProfileLoadTask_size);
DSF_PROFILE_TASK_LEAVES_STATIC_ASSERT(offsetof(ProfileSaveTaskBase, m_state) == 0x7C, ProfileSaveTaskBase_state);
DSF_PROFILE_TASK_LEAVES_STATIC_ASSERT(offsetof(ProfileSaveTaskBase, m_saveFlags) == 0x80, ProfileSaveTaskBase_flags);
DSF_PROFILE_TASK_LEAVES_STATIC_ASSERT(sizeof(ProfileSaveTaskBase) == 0x84, ProfileSaveTaskBase_size);
#undef DSF_PROFILE_TASK_LEAVES_STATIC_ASSERT

#endif // DSF_PROFILE_TASK_LEAVES_H
