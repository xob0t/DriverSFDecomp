#ifndef DSF_DECOMP_REPLAY_CORE_TYPES_H
#define DSF_DECOMP_REPLAY_CORE_TYPES_H

#include "dsf_decomp.h"

class Camera {
public:
    void  **m_vftable;       // +0x00
    uint8_t m_pad_04[0x1F8];
    bool8_t m_flag1FC;       // +0x1FC
    bool8_t m_flag1FD;       // +0x1FD
};

#include "replay/ReplayStreamHeader.h"

class ReplayStream {
public:
    void    **m_vftable;               // +0x00
    int32_t   m_mode;                  // +0x04
    uint32_t  m_endianFlag;            // +0x08
    uint32_t  m_validEndOffset;        // +0x0C
    ReplayStreamHeader m_header;       // +0x10
};

#include "replay/ReplayCamera.h"

class ReplaySystem {
public:
    uint8_t       m_pad_00[0x4E588];
    int32_t       m_mode;         // +0x4E588
    ReplayStream *m_activeStream; // +0x4E58C
    uint8_t       m_pad_4E590[0x414];
    ReplayStream *m_saveStream;   // +0x4E9A4

    ReplayStreamHeader *GetActiveStreamHeader() const;
    ReplayStreamHeader *GetSaveStreamHeader() const;
};

#include <stddef.h>
#define DSF_REPLAY_CORE_STATIC_ASSERT(cond, name) typedef char dsf_replay_core_sa_##name[(cond) ? 1 : -1]
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(Camera, m_flag1FC) == 0x1FC, Camera_m_flag1FC);
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(Camera, m_flag1FD) == 0x1FD, Camera_m_flag1FD);
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(ReplayStream, m_mode) == 0x04, ReplayStream_m_mode);
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(ReplayStream, m_endianFlag) == 0x08, ReplayStream_m_endianFlag);
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(ReplayStream, m_validEndOffset) == 0x0C, ReplayStream_m_validEndOffset);
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(ReplayStream, m_header) == 0x10, ReplayStream_m_header);
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(ReplaySystem, m_mode) == 0x4E588, ReplaySystem_m_mode);
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(ReplaySystem, m_activeStream) == 0x4E58C, ReplaySystem_m_activeStream);
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(ReplaySystem, m_saveStream) == 0x4E9A4, ReplaySystem_m_saveStream);
#undef DSF_REPLAY_CORE_STATIC_ASSERT

#endif // DSF_DECOMP_REPLAY_CORE_TYPES_H
