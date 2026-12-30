#ifndef DSF_NETWORK_NETZ_SESSION_MANAGER_H
#define DSF_NETWORK_NETZ_SESSION_MANAGER_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace NetZ session manager view (m_bShuttingDown @ +0x179).
class NetZSessionManager {
public:
    uint8_t m_pad_00[0x179];
    bool8_t m_bShuttingDown; // +0x179

    bool8_t LoadSyncConfigFromLua();
    void ShutdownSession();
};

DSF_LAYOUT_ASSERT(sizeof(NetZSessionManager) == 0x17A, NetZSessionManager_size);
DSF_LAYOUT_ASSERT(offsetof(NetZSessionManager, m_bShuttingDown) == 0x179, NetZSessionManager_m_bShuttingDown);

#endif // DSF_NETWORK_NETZ_SESSION_MANAGER_H
