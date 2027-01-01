#ifndef DSF_NETWORKSMALLLEAVES_H
#define DSF_NETWORKSMALLLEAVES_H

#include "network/ScriptedBuffer.h"
#include "common/dsf_integer_types.h"
#include "network/NetReplicatedBase.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct ReadyListSentinel {
    ReadyListSentinel *m_next; // +0x00
    ReadyListSentinel *m_prev; // +0x04
};

struct PartyReadyPool {
    void Reset();

    void              *m_freeHead;      // +0x00 (+0x04 in PartySessionService)
    uint32_t           m_freeCount;     // +0x04 (+0x08)
    uint32_t           m_activeCount;   // +0x08 (+0x0C)
    uint8_t            m_storage[0xA0]; // +0x0C (+0x10..+0xAF)
    ReadyListSentinel  m_sentinel;      // +0xAC (+0xB0..+0xB7)

    __forceinline void Clear() {
        m_freeHead = m_storage;
        m_freeCount = 0;
        m_activeCount = 0;
        m_sentinel.m_prev = &m_sentinel;
        m_sentinel.m_next = &m_sentinel;
    }
};

struct PartySessionDescriptor {
    void     **m_vftable;
    uint32_t   m_sessionKey;
    uint32_t   m_sessionId;
};

struct PartyHermesSession {
    uint8_t                m_pad_000[0x2A0];
    PartySessionDescriptor m_sessionDescriptor;
};
DSF_LAYOUT_ASSERT(offsetof(PartyHermesSession, m_sessionDescriptor) == 0x2A0, PartyHermesSession_desc);

struct HermesInvitationVector {
    void     *m_data;
    uint32_t  m_field04;
    uint32_t  m_count;
};

class PartySessionService {
public:
    uint32_t               m_pad_000;            // +0x000
    PartyReadyPool         m_readyPool;          // +0x004..+0x0B7
    uint8_t                m_pad_0B8[0xB4];      // +0x0B8..+0x16B
    int32_t                m_partyState;         // +0x16C
    uint8_t                m_pad_170[0x30C];     // +0x170..+0x47B
    PartyHermesSession    *m_hermesSessionBase;  // +0x47C
    uint8_t                m_pad_480[0x50];      // +0x480..+0x4CF
    bool8_t                m_memberDirtyFlag4D0; // +0x4D0
    uint8_t                m_pad_4D1[0x48];      // +0x4D1..+0x518
    bool8_t                m_memberDirtyFlag519; // +0x519
    bool8_t                m_isPartyLeader;      // +0x51A
    uint8_t                m_pad_51B[0x03];      // +0x51B..+0x51D
    bool8_t                m_readyListActive;    // +0x51E
    uint8_t                m_pad_51F[0x89];      // +0x51F..+0x5A7
    HermesInvitationVector m_invitations;        // +0x5A8..+0x5B3

    void ResetReadyList();
    PartySessionDescriptor *GetSessionDescriptor();
    uint32_t GetSessionId();
    void ClearMemberDirtyFlags();
    bool HasPendingInvitations() const;
};

struct ProfileTaskSlot {
    void    *m_activeTask;   // +0x00
    uint8_t  m_pad_04[0x94]; // +0x04..+0x97
};

class ProfileTaskManager {
public:
    void ShutdownAndCancelAll();
    uint8_t         m_pad_000[0x50C]; // +0x000..+0x50B
    ProfileTaskSlot m_taskSlots[5];   // +0x50C..+0x803

    bool8_t HasPendingTasks();
};


class OnlineAccountService {
public:
    uint8_t m_pad_000[0x1B0]; // +0x000..+0x1AF
    int32_t m_loginState;     // +0x1B0

    int32_t GetLoginState();
};

DSF_LAYOUT_ASSERT(sizeof(PartyReadyPool) == 0xB4, PartyReadyPool_size);
DSF_LAYOUT_ASSERT(offsetof(PartyReadyPool, m_sentinel) == 0xAC, PartyReadyPool_sentinel);
DSF_LAYOUT_ASSERT(offsetof(PartySessionService, m_readyPool) == 0x004, PartySessionService_readyPool);
DSF_LAYOUT_ASSERT(offsetof(PartySessionService, m_readyPool.m_storage) == 0x010, PartySessionService_storage);
DSF_LAYOUT_ASSERT(offsetof(PartySessionService, m_readyPool.m_sentinel) == 0x0B0, PartySessionService_sentinel);
DSF_LAYOUT_ASSERT(offsetof(PartySessionService, m_partyState) == 0x16C, PartySessionService_partyState);
DSF_LAYOUT_ASSERT(offsetof(PartySessionService, m_isPartyLeader) == 0x51A, PartySessionService_isLeader);
DSF_LAYOUT_ASSERT(offsetof(PartySessionService, m_readyListActive) == 0x51E, PartySessionService_readyActive);
DSF_LAYOUT_ASSERT(sizeof(ProfileTaskSlot) == 0x98, ProfileTaskSlot_size);
DSF_LAYOUT_ASSERT(offsetof(ProfileTaskManager, m_taskSlots) == 0x50C, ProfileTaskManager_slots);
DSF_LAYOUT_ASSERT(sizeof(ScriptedBuffer) == 0xE8, ScriptedBuffer_size);
DSF_LAYOUT_ASSERT(offsetof(ScriptedBuffer, m_mode) == 0x04, ScriptedBuffer_mode);
DSF_LAYOUT_ASSERT(offsetof(OnlineAccountService, m_loginState) == 0x1B0, OnlineAccountService_loginState);

class OnlineFriendsService {
public:
    uint8_t m_pad_000[0x270];
    void   *m_friendsListCallback;

    void SetFriendsCallback(void *callback);
};
DSF_LAYOUT_ASSERT(offsetof(OnlineFriendsService, m_friendsListCallback) == 0x270, OnlineFriendsService_cb);

struct HermesPairUint32 {
    uint32_t m_first;
    uint32_t m_second;

    HermesPairUint32(uint32_t value);
};
DSF_LAYOUT_ASSERT(sizeof(HermesPairUint32) == 8, HermesPairUint32_size);

namespace Quazal {
class SystemComponent {
public:
    bool IsAKindOf(const char *typeName) const;
};
}

DSF_LAYOUT_ASSERT(offsetof(PartySessionService, m_hermesSessionBase) == 0x47C, PartySessionService_session);
DSF_LAYOUT_ASSERT(offsetof(PartySessionService, m_memberDirtyFlag4D0) == 0x4D0, PartySessionService_dirty4D0);
DSF_LAYOUT_ASSERT(offsetof(PartySessionService, m_memberDirtyFlag519) == 0x519, PartySessionService_dirty519);
DSF_LAYOUT_ASSERT(offsetof(PartySessionService, m_invitations) == 0x5A8, PartySessionService_invitations);

#endif // DSF_NETWORKSMALLLEAVES_H
