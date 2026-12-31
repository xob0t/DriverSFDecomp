#ifndef DSF_COMMON_I_PLATFORM_USER_LISTENER_H
#define DSF_COMMON_I_PLATFORM_USER_LISTENER_H

#include "common/IActiveLifeBehaviour.h"
#include "common/dsf_integer_types.h"

class IPlatformUserListener : public IActiveLifeBehaviour {
public:
    virtual ~IPlatformUserListener() {}
    virtual void OnPlatformUserEvent(uint32_t p1, uint32_t p2, int32_t userId, uint32_t p4, uint32_t p5, bool isActiveUser) = 0;
};

#endif // DSF_COMMON_I_PLATFORM_USER_LISTENER_H
