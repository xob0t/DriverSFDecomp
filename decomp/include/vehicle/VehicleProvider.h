#ifndef DSF_VEHICLE_VEHICLE_PROVIDER_H
#define DSF_VEHICLE_VEHICLE_PROVIDER_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct VsctRecord;
struct VsctTable;

class VehicleProvider {
public:
    uint8_t    m_pad_00[0x2C];
    VsctTable *m_vsct; // +0x2C

    uint32_t GetVsctCount() const;
    __declspec(noinline) bool FindModelInfoIndex(uint32_t modelId, uint16_t *outIndex) const;
    const VsctRecord *HasModelInfo(uint32_t modelId) const;
    const VsctRecord *GetVsctRecordByIndex(uint16_t index) const;
};

#define DSF_VEHICLEPROVIDER_STATIC_ASSERT(cond, name) typedef char assert_VehicleProvider_##name[(cond) ? 1 : -1]
DSF_VEHICLEPROVIDER_STATIC_ASSERT(offsetof(VehicleProvider, m_vsct) == 0x2C, m_vsct);
DSF_VEHICLEPROVIDER_STATIC_ASSERT(sizeof(VehicleProvider) == 0x30, size);
#undef DSF_VEHICLEPROVIDER_STATIC_ASSERT

#endif
