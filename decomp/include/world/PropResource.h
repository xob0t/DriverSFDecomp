#ifndef DSF_WORLD_PROP_RESOURCE_H
#define DSF_WORLD_PROP_RESOURCE_H

#include "dsf_decomp.h"
#include <stddef.h>

struct Vec3f {
    float x;
    float y;
    float z;

    __forceinline Vec3f operator*(float s) const {
        Vec3f r;
        r.x = x * s;
        r.y = y * s;
        r.z = z * s;
        return r;
    }
};

struct PropTypeRecord {
    Mat44f   m_localMat;        // +0x00
    uint64_t m_uid64;           // +0x40
    Vec3f    m_inertia;         // +0x48
    float    m_customMass;      // +0x54
    uint32_t m_shapeId;         // +0x58
    uint8_t  m_pad5C[0x0A];     // +0x5C
    uint16_t m_firstChildIndex; // +0x66
    uint8_t  m_childCount;      // +0x68
    uint8_t  m_pad69[7];        // +0x69 (total 0x70)
};

struct PropFragmentMassEntry;

// The version 3 PROP loader fixes up both tables. UID lookup uses +0x08,
// while CountAttachableChildren indexes +0x0C with m_firstChildIndex.
struct PropResourceHeader {
    int32_t  m_resourceId; // +0x00
    uint32_t m_typeCount;  // +0x04
    union {
        uint32_t        m_lookupTypesOffset; // +0x08
        PropTypeRecord *m_lookupTypes;
    };
    union {
        uint32_t        m_offset0C; // +0x0C
        PropTypeRecord *m_types;
    };
    uint32_t m_offset10; // +0x10
    uint32_t m_offset14; // +0x14
    union {
        uint32_t               m_offset18; // +0x18
        PropFragmentMassEntry *m_fragmentMasses;
    };
};

typedef char assert_prop_type_uid[offsetof(PropTypeRecord, m_uid64) == 0x40 ? 1 : -1];
typedef char assert_prop_type_stride[sizeof(PropTypeRecord) == 0x70 ? 1 : -1];
typedef char assert_prop_lookup_table[offsetof(PropResourceHeader, m_lookupTypes) == 0x08 ? 1 : -1];
typedef char assert_prop_child_table[offsetof(PropResourceHeader, m_types) == 0x0C ? 1 : -1];
typedef char assert_prop_fragment_masses[offsetof(PropResourceHeader, m_fragmentMasses) == 0x18 ? 1 : -1];

#define DSF_PROP_RESOURCE_STATIC_ASSERT(cond, name) typedef char dsf_prop_resource_sa_##name[(cond) ? 1 : -1]
DSF_PROP_RESOURCE_STATIC_ASSERT(sizeof(PropTypeRecord) == 0x70, PropTypeRecord_size);
DSF_PROP_RESOURCE_STATIC_ASSERT(offsetof(PropTypeRecord, m_localMat) == 0, PropTypeRecord_m_localMat);
DSF_PROP_RESOURCE_STATIC_ASSERT(offsetof(PropTypeRecord, m_uid64) == 0x40, PropTypeRecord_m_uid64);
DSF_PROP_RESOURCE_STATIC_ASSERT(offsetof(PropTypeRecord, m_inertia) == 0x48, PropTypeRecord_m_inertia);
DSF_PROP_RESOURCE_STATIC_ASSERT(offsetof(PropTypeRecord, m_shapeId) == 0x58, PropTypeRecord_m_shapeId);
DSF_PROP_RESOURCE_STATIC_ASSERT(offsetof(PropTypeRecord, m_firstChildIndex) == 0x66, PropTypeRecord_m_firstChildIndex);
DSF_PROP_RESOURCE_STATIC_ASSERT(offsetof(PropTypeRecord, m_childCount) == 0x68, PropTypeRecord_m_childCount);
DSF_PROP_RESOURCE_STATIC_ASSERT(offsetof(PropResourceHeader, m_resourceId) == 0, PropResourceHeader_m_resourceId);
DSF_PROP_RESOURCE_STATIC_ASSERT(offsetof(PropResourceHeader, m_typeCount) == 0x04, PropResourceHeader_m_typeCount);
DSF_PROP_RESOURCE_STATIC_ASSERT(offsetof(PropResourceHeader, m_lookupTypes) == 0x08, PropResourceHeader_m_lookupTypes);
DSF_PROP_RESOURCE_STATIC_ASSERT(offsetof(PropResourceHeader, m_types) == 0x0C, PropResourceHeader_m_types);
DSF_PROP_RESOURCE_STATIC_ASSERT(offsetof(PropResourceHeader, m_offset10) == 0x10, PropResourceHeader_m_offset10);
DSF_PROP_RESOURCE_STATIC_ASSERT(offsetof(PropResourceHeader, m_offset14) == 0x14, PropResourceHeader_m_offset14);
DSF_PROP_RESOURCE_STATIC_ASSERT(offsetof(PropResourceHeader, m_fragmentMasses) == 0x18, PropResourceHeader_m_fragmentMasses);
#undef DSF_PROP_RESOURCE_STATIC_ASSERT

#endif
