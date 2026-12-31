#ifndef DSF_WORLD_SCENE_RESOURCE_BASE_H
#define DSF_WORLD_SCENE_RESOURCE_BASE_H

#include "common/dsf_integer_types.h"
#include <stddef.h>
#include <string.h>

struct GebiHeader;
struct ScndSpatialHeader;
class ShiftSectorVisibility;

union SectorIdKey {
    struct {
        uint16_t x;
        uint16_t z;
    } parts;
    int32_t packed;

    bool operator==(const SectorIdKey &rhs) const {
        return packed == rhs.packed;
    }
};

struct StagingSectorDesc {
    SectorIdKey            m_sectorId;           // +0x00
    GebiHeader            *m_gebiHeader;         // +0x04
    void                  *m_jnrPhysicsResource; // +0x08
    ScndSpatialHeader     *m_scndSpatialHeader;  // +0x0C
    ShiftSectorVisibility *m_pvsrVisOwner;       // +0x10
    void                  *m_extraResource;      // +0x14

    __forceinline StagingSectorDesc() {
        m_sectorId.packed = -1;
        m_scndSpatialHeader = 0;
        m_gebiHeader = 0;
        m_jnrPhysicsResource = 0;
        m_pvsrVisOwner = 0;
        *reinterpret_cast<void * volatile *>(&m_extraResource) = 0;
    }

    __forceinline StagingSectorDesc(const StagingSectorDesc &src)
        : m_sectorId(src.m_sectorId),
          m_gebiHeader(src.m_gebiHeader),
          m_jnrPhysicsResource(src.m_jnrPhysicsResource),
          m_scndSpatialHeader(src.m_scndSpatialHeader),
          m_pvsrVisOwner(src.m_pvsrVisOwner),
          m_extraResource(src.m_extraResource) {}

    void StageJnrResource(void *jnrRes);
    void StageScndResource(ScndSpatialHeader *scndRes);
};

struct SceneResourceHeaderBase {
    ShiftSectorVisibility *m_pvsrVisOwner;       // +0x0000
    StagingSectorDesc      m_desc;               // +0x0004..+0x001B
    uint32_t               m_isBaseLodSector;    // +0x001C

    __forceinline SceneResourceHeaderBase() {
        m_isBaseLodSector = 3;
    }

    __forceinline SceneResourceHeaderBase(const SceneResourceHeaderBase &src)
        : m_pvsrVisOwner(src.m_pvsrVisOwner),
          m_desc(src.m_desc),
          m_isBaseLodSector(src.m_isBaseLodSector) {}
};

struct SceneResourcePhysicsBase {
    virtual void OnPhysicsCallback() {}
};

struct SceneResourcePhysicsBlock : public SceneResourcePhysicsBase {
    uint32_t    m_propBitsetWords[129];   // +0x04 (0x204 bytes)
    GebiHeader *m_physicsGebiHeader;      // +0x208

    uint32_t IsPropEnabled(uint32_t index) const;

    __forceinline SceneResourcePhysicsBlock() {
        memset(m_propBitsetWords, 0, sizeof(m_propBitsetWords));
    }
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_SRB_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(SectorIdKey) == 0x04, srb_key_size);
DSF_LAYOUT_ASSERT(sizeof(StagingSectorDesc) == 0x18, srb_desc_size);
DSF_LAYOUT_ASSERT(sizeof(SceneResourceHeaderBase) == 0x20, srb_hdr_size);
DSF_LAYOUT_ASSERT(sizeof(SceneResourcePhysicsBlock) == 0x20C, srb_phys_size);
#ifdef DSF_LOCAL_SRB_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_SRB_ASSERT
#endif

#endif // DSF_WORLD_SCENE_RESOURCE_BASE_H
