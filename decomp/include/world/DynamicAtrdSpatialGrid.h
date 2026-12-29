#ifndef DSF_DECOMP_WORLD_DYNAMIC_ATRD_SPATIAL_GRID_H
#define DSF_DECOMP_WORLD_DYNAMIC_ATRD_SPATIAL_GRID_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

// The destructor at 0x00488DC0 destroys 19 individual embedded handlers.
// OrphanageAssist.h models the separate virtual calls used by Clear().
class IAtrdTypeHandler {
public:
    virtual void PureSlot() = 0;
    ~IAtrdTypeHandler() {}
};

class DefaultAtrdTypeHandler : public IAtrdTypeHandler {
public:
    virtual void PureSlot() {}
};

class DynamicAtrdSpatialGrid {
public:
    uint8_t                m_recordPool[0x8CB4];        // +0x0000
    void                  *m_cellBuckets[257];          // +0x8CB4
    uint32_t               m_nextInstanceId;            // +0x90B8
    IAtrdTypeHandler      *m_typeHandlers[19];          // +0x90BC
    DefaultAtrdTypeHandler m_defaultHandler0;           // +0x9108
    DefaultAtrdTypeHandler m_defaultHandler1;           // +0x910C
    DefaultAtrdTypeHandler m_defaultHandler2;           // +0x9110
    DefaultAtrdTypeHandler m_defaultHandler3;           // +0x9114
    DefaultAtrdTypeHandler m_defaultHandler4;           // +0x9118
    DefaultAtrdTypeHandler m_defaultHandler5;           // +0x911C
    DefaultAtrdTypeHandler m_defaultHandler6;           // +0x9120
    DefaultAtrdTypeHandler m_defaultHandler7;           // +0x9124
    DefaultAtrdTypeHandler m_defaultHandler8;           // +0x9128
    DefaultAtrdTypeHandler m_defaultHandler9;           // +0x912C
    DefaultAtrdTypeHandler m_defaultHandler10;          // +0x9130
    DefaultAtrdTypeHandler m_defaultHandler11;          // +0x9134
    DefaultAtrdTypeHandler m_defaultHandler12;          // +0x9138
    DefaultAtrdTypeHandler m_defaultHandler13;          // +0x913C
    DefaultAtrdTypeHandler m_defaultHandler14;          // +0x9140
    DefaultAtrdTypeHandler m_defaultHandler15;          // +0x9144
    DefaultAtrdTypeHandler m_defaultHandler16;          // +0x9148
    DefaultAtrdTypeHandler m_defaultHandler17;          // +0x914C
    DefaultAtrdTypeHandler m_defaultHandler18;          // +0x9150

    ~DynamicAtrdSpatialGrid();
    void Clear();
};

#define ATRD_GRID_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
#if defined(_MSC_VER) && !defined(__clang__)
ATRD_GRID_STATIC_ASSERT(offsetof(DynamicAtrdSpatialGrid, m_cellBuckets) == 0x8CB4, assert_atrd_grid_buckets);
ATRD_GRID_STATIC_ASSERT(offsetof(DynamicAtrdSpatialGrid, m_nextInstanceId) == 0x90B8, assert_atrd_grid_next_id);
ATRD_GRID_STATIC_ASSERT(offsetof(DynamicAtrdSpatialGrid, m_typeHandlers) == 0x90BC, assert_atrd_grid_handlers);
ATRD_GRID_STATIC_ASSERT(offsetof(DynamicAtrdSpatialGrid, m_defaultHandler0) == 0x9108, assert_atrd_grid_first_default);
ATRD_GRID_STATIC_ASSERT(offsetof(DynamicAtrdSpatialGrid, m_defaultHandler18) == 0x9150, assert_atrd_grid_last_default);
#endif
ATRD_GRID_STATIC_ASSERT(sizeof(DynamicAtrdSpatialGrid) == 0x9154, assert_atrd_grid_size);
#undef ATRD_GRID_STATIC_ASSERT

#endif // DSF_DECOMP_WORLD_DYNAMIC_ATRD_SPATIAL_GRID_H
