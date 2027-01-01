#ifndef DSF_DECOMP_REPLAY_CORE_TYPES_H
#define DSF_DECOMP_REPLAY_CORE_TYPES_H

#include "replay/ReplaySystem.h"

#include <stddef.h>
#define DSF_REPLAY_CORE_STATIC_ASSERT(cond, name) typedef char dsf_replay_core_sa_##name[(cond) ? 1 : -1]
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(Camera, m_flag1FC) == 0x1FC, Camera_m_flag1FC);
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(Camera, m_flag1FD) == 0x1FD, Camera_m_flag1FD);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(ReplayStream, m_mode) == 0x04, ReplayStream_m_mode);
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(ReplayStream, m_headerPage) == 0x08, ReplayStream_m_headerPage);
#endif
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(ReplaySystem, m_mode) == 0x4E588, ReplaySystem_m_mode);
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(ReplaySystem, m_activeStream) == 0x4E58C, ReplaySystem_m_activeStream);
DSF_REPLAY_CORE_STATIC_ASSERT(offsetof(ReplaySystem, m_saveStream) == 0x4E9A4, ReplaySystem_m_saveStream);
#undef DSF_REPLAY_CORE_STATIC_ASSERT

#endif // DSF_DECOMP_REPLAY_CORE_TYPES_H
