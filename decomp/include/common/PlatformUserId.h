#ifndef DSF_PLATFORM_USER_ID_H
#define DSF_PLATFORM_USER_ID_H

#include "common/dsf_base.h"

struct UserId {
    int32_t value;
    bool operator==(const UserId &other) const { return value == other.value; }
    bool operator!=(const UserId &other) const { return value != other.value; }
};

DSF_LAYOUT_ASSERT(sizeof(UserId) == 4, platform_user_id_size);
DSF_LAYOUT_ASSERT(offsetof(UserId, value) == 0, platform_user_id_value);

extern const UserId g_InvalidPlatformUserId;

#endif
