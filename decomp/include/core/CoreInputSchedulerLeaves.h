#ifndef DSF_COREINPUTSCHEDULERLEAVES_H
#define DSF_COREINPUTSCHEDULERLEAVES_H

#include "dsf_decomp.h"
#include "core/InputDevicesLeaves.h"
#include "network/ObjPtrHandle.h"
#include "world/AnimatedPropHandle.h"
#include <stddef.h>
#include <string.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

#ifndef DSF_LAYOUT_ASSERT
    typedef char dsf_000f07cd_core_sa_##name[(cond) ? 1 : -1]
#endif

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}

inline void __cdecl operator delete(void *, void *) {
}

// =========================================================================
// InputManager (0x00850810)
// =========================================================================

struct PadBindingInfo {
    uint32_t m_field00; // +0x00
    int32_t  m_userId;  // +0x04
};

struct InputDeviceSlot { int16_t type; int16_t index; };
DSF_LAYOUT_ASSERT(sizeof(InputDeviceSlot) == 4, input_slot_size);
DSF_LAYOUT_ASSERT(offsetof(InputDeviceSlot, index) == 2, input_slot_index);

class InputManager {
public:
    void   **m_vftable;       // +0x000
    bool8_t  m_initialized;   // +0x004
    uint8_t  m_pad_005[0x343];
    DIJoystick m_diJoysticks[1]; // +0x348
    uint8_t m_pad_4B4[0x190];
    InputDeviceSlot m_deviceSlots[4]; // +0x644
    uint16_t m_diCount;       // +0x654
    uint16_t m_xiCount;       // +0x656

    bool GetPadBindingForUser(int32_t padIndex, PadBindingInfo *outInfo);
    uint16_t GetDeviceVendorId(int32_t deviceIndex);
    uint16_t GetDeviceProductId(int32_t deviceIndex);
};

DSF_LAYOUT_ASSERT(sizeof(PadBindingInfo) == 0x08, pad_binding_size);
DSF_LAYOUT_ASSERT(offsetof(InputManager, m_initialized) == 0x004, input_mgr_init);
DSF_LAYOUT_ASSERT(offsetof(InputManager, m_diJoysticks) == 0x348, input_mgr_di_joysticks);
DSF_LAYOUT_ASSERT(offsetof(InputManager, m_deviceSlots) == 0x644, input_mgr_device_slots);
DSF_LAYOUT_ASSERT(offsetof(InputManager, m_diCount) == 0x654, input_mgr_di);

// =========================================================================
// FrameScheduler & FrameSchedulerTaskBase (0x0085D9B0)
// =========================================================================

class IFrameSchedulerTask {
public:
    virtual ~IFrameSchedulerTask() {}
};

struct FrameSchedulerTaskLink {
    FrameSchedulerTaskLink *m_prev; // +0x00
    FrameSchedulerTaskLink *m_next; // +0x04
};

class FrameSchedulerTaskBase : public IFrameSchedulerTask, public FrameSchedulerTaskLink {
public:
    uint32_t m_pad0C; // +0x0C
};

class FrameScheduler {
public:
    void UnregisterTask(FrameSchedulerTaskBase *task);
};

DSF_LAYOUT_ASSERT(sizeof(FrameSchedulerTaskLink) == 0x08, fs_link_size);
DSF_LAYOUT_ASSERT(sizeof(FrameSchedulerTaskBase) == 0x10, fs_task_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(FrameSchedulerTaskBase, m_prev) == 0x04, fs_task_prev);
DSF_LAYOUT_ASSERT(offsetof(FrameSchedulerTaskBase, m_next) == 0x08, fs_task_next);
#endif

// =========================================================================
// NetworkController (0x004E52F0)
// =========================================================================

class NetObjectMgrBase;

struct NetObjMgrListLink {
    NetObjMgrListLink *m_prev; // +0x00
    NetObjMgrListLink *m_next; // +0x04
};

struct NetObjMgrListNode : public NetObjMgrListLink {
    ObjPtrHandle<NetObjectMgrBase> m_value; // +0x08
};

struct NetObjMgrPoolList20 {
    NetObjMgrListNode *m_poolFreeHead; // +0x00
    uint32_t           m_freeCount;    // +0x04
    uint32_t           m_activeCount;  // +0x08
    NetObjMgrListNode  m_nodes[20];    // +0x0C (20 * 12 = 0xF0)
    NetObjMgrListLink  m_sentinel;     // +0xFC
};

class NetworkController {
public:
    uint8_t            m_pad_00000[0x20D8C];
    NetObjMgrPoolList20 m_objectManagers; // +0x20D8C (sentinel @ +0x20E88)

    void RegisterObjectManager(ObjPtrHandle<NetObjectMgrBase> mgr);
};

DSF_LAYOUT_ASSERT(sizeof(NetObjMgrListNode) == 0x0C, net_obj_node_size);
DSF_LAYOUT_ASSERT(offsetof(NetObjMgrPoolList20, m_sentinel) == 0xFC, net_obj_sentinel);
DSF_LAYOUT_ASSERT(offsetof(NetworkController, m_objectManagers) == 0x20D8C, net_ctrl_mgrs);

// =========================================================================
// UidlManager (0x004945F0)
// =========================================================================

struct UidlHashNode {
    UidlHashNode *m_next;   // +0x00
    uint32_t      m_pad04;  // +0x04
    uint32_t      m_hash;   // +0x08
    uint32_t      m_pad0C;  // +0x0C
    uint64_t      m_uid;    // +0x10
};

struct UidlHashTable {
    static const uint32_t kBucketCount = 2411;

    uint8_t       m_pad_0000[0xE110];
    UidlHashNode *m_buckets[kBucketCount]; // +0xE110

    __forceinline UidlHashNode *Find(uint32_t hash) const {
        UidlHashNode *node = m_buckets[hash % kBucketCount];
        while (node != 0 && node->m_hash != hash) {
            node = node->m_next;
        }
        return node;
    }
};

struct UidlTableSlot {
    uint32_t       m_key;   // +0x00
    UidlHashTable *m_table; // +0x04
};

class UidlManager {
public:
    uint8_t       m_pad_00[0x10];
    UidlTableSlot m_tables[26];  // +0x10..+0xDF
    uint32_t      m_tableCount;  // +0xE0

    uint64_t LookupUidByHash(const uint32_t *hash);
};

DSF_LAYOUT_ASSERT(offsetof(UidlHashNode, m_hash) == 0x08, uidl_node_hash);
DSF_LAYOUT_ASSERT(offsetof(UidlHashNode, m_uid) == 0x10, uidl_node_uid);
DSF_LAYOUT_ASSERT(offsetof(UidlHashTable, m_buckets) == 0xE110, uidl_table_buckets);
DSF_LAYOUT_ASSERT(sizeof(UidlTableSlot) == 0x08, uidl_slot_size);
DSF_LAYOUT_ASSERT(offsetof(UidlManager, m_tables) == 0x10, uidl_mgr_tables);
DSF_LAYOUT_ASSERT(offsetof(UidlManager, m_tableCount) == 0xE0, uidl_mgr_count);

// =========================================================================
// CameraClipPreset_GetNearPlane (0x0049A2D0)
// =========================================================================

float __cdecl CameraClipPreset_GetNearPlane(int32_t level);

// =========================================================================
// SceneResource Copy Constructor (0x005840F0)
// Matches layout of decomp/include/world/WorldSectorPool.h (0x2C2C bytes),
// typing +0x2C14 and +0x2C18 as floats per binary fld/fstp copy semantics.
// =========================================================================

struct GebiHeader;
struct ScndSpatialHeader;
class ShiftSectorVisibility;

union SectorIdKey {
    struct {
        uint16_t x;
        uint16_t z;
    } parts;
    int32_t packed;
};

struct StagingSectorDesc {
    SectorIdKey            m_sectorId;           // +0x00
    GebiHeader            *m_gebiHeader;         // +0x04
    void                  *m_jnrPhysicsResource; // +0x08
    ScndSpatialHeader     *m_scndSpatialHeader;  // +0x0C
    ShiftSectorVisibility *m_pvsrVisOwner;       // +0x10
    void                  *m_extraResource;      // +0x14

    __forceinline StagingSectorDesc(const StagingSectorDesc &src)
        : m_sectorId(src.m_sectorId),
          m_gebiHeader(src.m_gebiHeader),
          m_jnrPhysicsResource(src.m_jnrPhysicsResource),
          m_scndSpatialHeader(src.m_scndSpatialHeader),
          m_pvsrVisOwner(src.m_pvsrVisOwner),
          m_extraResource(src.m_extraResource) {}
};

struct SectorCallbackPalette {
    uint8_t m_storage[0x2824];

    SectorCallbackPalette();
    SectorCallbackPalette(const SectorCallbackPalette &src);
};

struct SceneResourceHeaderBase {
    ShiftSectorVisibility *m_pvsrVisOwner;    // +0x0000
    StagingSectorDesc      m_desc;            // +0x0004..+0x001B
    uint32_t               m_isBaseLodSector; // +0x001C

    __forceinline SceneResourceHeaderBase(const SceneResourceHeaderBase &src)
        : m_pvsrVisOwner(src.m_pvsrVisOwner),
          m_desc(src.m_desc),
          m_isBaseLodSector(src.m_isBaseLodSector) {}
};

struct SceneResourcePhysicsBase {
    virtual void OnPhysicsCallback() {}
};

struct SceneResourcePhysicsBlock : public SceneResourcePhysicsBase {
    uint32_t    m_propBitsetWords[129]; // +0x04 (0x204 bytes)
    GebiHeader *m_physicsGebiHeader;    // +0x208
};

struct SectorWorldAabb {
    float m_v[8];
};

struct SectorAnimatedPropHandlePod {
    uint32_t m_id;
    uint32_t m_pad;
};
DSF_LAYOUT_ASSERT(sizeof(SectorAnimatedPropHandlePod) == 0x08, sap_handle_size);

struct SectorAnimatedPropArray {
    SectorAnimatedPropHandlePod m_items[50];
};

class SceneResource : public SceneResourceHeaderBase {
public:
    SceneResourcePhysicsBlock m_physics;                 // +0x0020 (ends at +0x022C)
    SectorCallbackPalette     m_callbackPalette;         // +0x022C (0x2824 bytes -> +0x2A50)
    SectorWorldAabb           m_worldAabbMinMax;         // +0x2A50
    SectorAnimatedPropArray   m_animatedPropHandles;     // +0x2A70 (0x190 bytes -> +0x2C00)
    int32_t                   m_animatedPropCount;       // +0x2C00
    uint32_t                  m_quadtreeNodeCount;       // +0x2C04
    void                     *m_quadtreeNodes;           // +0x2C08
    uint16_t                 *m_quadtreeInstanceIndices; // +0x2C0C
    float                     m_sectorWorldSpan;         // +0x2C10
    float                     m_sectorOriginPadX;        // +0x2C14
    float                     m_sectorOriginPadZ;        // +0x2C18
    Vec4f                     m_sectorOriginVec4;        // +0x2C1C (ends at +0x2C2C)

    SceneResource(const SceneResource &src);
};

DSF_LAYOUT_ASSERT(sizeof(StagingSectorDesc) == 0x18, sr_desc_size);
DSF_LAYOUT_ASSERT(sizeof(SceneResourceHeaderBase) == 0x20, sr_hdr_size);
DSF_LAYOUT_ASSERT(sizeof(SceneResourcePhysicsBlock) == 0x20C, sr_phys_size);
DSF_LAYOUT_ASSERT(sizeof(SectorCallbackPalette) == 0x2824, sr_palette_size);
DSF_LAYOUT_ASSERT(sizeof(SceneResource) == 0x2C2C, sr_total_size);
DSF_LAYOUT_ASSERT(offsetof(SceneResource, m_physics) == 0x0020, sr_phys_off);
DSF_LAYOUT_ASSERT(offsetof(SceneResource, m_callbackPalette) == 0x022C, sr_pal_off);
DSF_LAYOUT_ASSERT(offsetof(SceneResource, m_worldAabbMinMax) == 0x2A50, sr_aabb_off);
DSF_LAYOUT_ASSERT(offsetof(SceneResource, m_animatedPropHandles) == 0x2A70, sr_anim_off);
DSF_LAYOUT_ASSERT(offsetof(SceneResource, m_sectorWorldSpan) == 0x2C10, sr_span_off);
DSF_LAYOUT_ASSERT(offsetof(SceneResource, m_sectorOriginVec4) == 0x2C1C, sr_orig_off);

#endif // DSF_COREINPUTSCHEDULERLEAVES_H
