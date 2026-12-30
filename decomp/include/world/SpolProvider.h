#ifndef DSF_SPOL_PROVIDER_H
#define DSF_SPOL_PROVIDER_H

#include "common/dsf_base.h"

struct SpolPackageUid {
    uint32_t low;
    uint32_t high;
};

struct SpolProvider {
    uint8_t m_pad00[0x10];
    SpolPackageUid m_uids[30];
    uint32_t m_count;

    uint16_t FindPackageIndexByUid(uint64_t uid);
};


DSF_LAYOUT_ASSERT(sizeof(SpolPackageUid) == 8, spol_uid_size);
DSF_LAYOUT_ASSERT(offsetof(SpolProvider, m_uids) == 0x10, spol_uid_start);
DSF_LAYOUT_ASSERT(offsetof(SpolProvider, m_count) == 0x100, spol_uid_count);

#endif
