#ifndef DSF_CITYLOCK_MANAGER_H
#define DSF_CITYLOCK_MANAGER_H

#include "dsf_decomp.h"
#include <stddef.h>

struct CityLockBarrierSegment;
struct Mat44fInit;
struct RoadMaskRange;
struct ShaderParamBlock;

extern void __cdecl PhysicsWall_InitInlineStorage(void *buf, uint32_t size);

struct CityLockBarrierVisualSlot {
    uint32_t m_lowerMarkerId; // +0x00
    uint32_t m_upperMarkerId; // +0x04
    bool8_t  m_isFree;        // +0x08
    uint8_t  m_pad_09[3];     // +0x09

    CityLockBarrierVisualSlot();
};

struct PhysicsWallInlineStorage {
    uint8_t        m_buf[0x70]; // +0x00
    void *volatile m_ptr;       // +0x70

    PhysicsWallInlineStorage() : m_ptr(0) {
        m_ptr = m_buf;
        PhysicsWall_InitInlineStorage(m_buf, 0x70);
    }
};

class __declspec(align(16)) CityLockPhysicsWall {
public:
    void                    *m_physicsBody; // +0x00
    uint8_t                  m_pad_04[0x0C];// +0x04
    PhysicsWallInlineStorage m_storage;     // +0x10..+0x83
    uint8_t                  m_pad_84[0x0C];// +0x84..+0x8F

    __declspec(noinline) CityLockPhysicsWall();
    __declspec(noinline) void Destroy();
    void Create(Vec4f pos, Vec4f dir, float width);
};

class __declspec(align(16)) CityLockActiveBarrier {
public:
    CityLockBarrierSegment *m_segment;         // +0x00
    uint8_t                 m_pad_04[0x0C];    // +0x04
    CityLockPhysicsWall     m_physicsWall;     // +0x10..+0x9F
    bool8_t                 m_hasVisualSlot;   // +0xA0
    uint8_t                 m_pad_A1[3];       // +0xA1
    uint32_t                m_visualSlotIndex; // +0xA4
    uint8_t                 m_pad_A8[8];       // +0xA8..+0xAF

    CityLockActiveBarrier();
    __declspec(noinline) CityLockActiveBarrier(const CityLockActiveBarrier &src);
    ~CityLockActiveBarrier();

    __declspec(noinline) void  Reset();
    void  SpawnPhysicsWall();
    __declspec(noinline) void  DestroyPhysicsWall();
    float GetDistanceToNearestPlayer() const;
};

struct CityLockActiveBarrierNode {
    CityLockActiveBarrierNode *prev;         // +0x00
    CityLockActiveBarrierNode *next;         // +0x04
    uint8_t                    pad_08[8];    // +0x08
    uint8_t                    storage[0xB0];// +0x10..+0xBF (raw storage for CityLockActiveBarrier)

    CityLockActiveBarrier *ValuePtr() {
        return reinterpret_cast<CityLockActiveBarrier *>(storage);
    }
};

struct CityLockActiveBarrierSentinel {
    CityLockActiveBarrierNode *prev; // +0x00
    CityLockActiveBarrierNode *next; // +0x04
};

struct CityLockActiveBarrierList {
    CityLockActiveBarrierNode     *pool_free_head; // +0x00
    uint32_t                       free_count;     // +0x04
    uint32_t                       active_count;   // +0x08
    uint32_t                       pad_0C;         // +0x0C
    CityLockActiveBarrierNode      nodes[12];      // +0x10..+0x90F (12 * 0xC0 = 0x900)
    CityLockActiveBarrierSentinel  sentinel;       // +0x910..+0x917 (total 0x918)

    struct Iterator {
        CityLockActiveBarrierNode *node;
        Iterator() : node(0) {}
        Iterator(CityLockActiveBarrierNode *n) : node(n) {}
    };

    ~CityLockActiveBarrierList() {
        for (CityLockActiveBarrierNode *it = sentinel.next;
             it != reinterpret_cast<CityLockActiveBarrierNode *>(&sentinel);
             it = it->next) {
            it->ValuePtr()->~CityLockActiveBarrier();
        }
    }

    void Clear() {
        CityLockActiveBarrierNode *end = reinterpret_cast<CityLockActiveBarrierNode *>(&sentinel);
        for (CityLockActiveBarrierNode *it = sentinel.next; it != end; it = it->next) {
            it->ValuePtr()->~CityLockActiveBarrier();
        }
        sentinel.next = end;
        sentinel.prev = end;
        pool_free_head = nodes;
        free_count = 0;
        active_count = 0;
    }

    Iterator EraseNode(Iterator it);
    void     PushBack(const CityLockActiveBarrier &src);
    Iterator InsertBefore(Iterator beforeIt, const CityLockActiveBarrier &src);
};

class CityLockManager {
public:
    uint8_t                   m_pad_000[0x10];
    uint32_t                  m_defaultRoadMaskPtr;        // +0x10
    bool8_t                   m_minimapMaskEnabled;        // +0x14
    uint8_t                   m_pad_015[3];                // +0x15
    Vec4f                     m_maskUvTransform;           // +0x18
    Vec4f                     m_lastPushbackPos;           // +0x28
    int32_t                   m_lastPushbackLocalId;       // +0x38
    CityLockBarrierVisualSlot m_barrierVisualSlots[12];    // +0x3C..+0xCB
    uint8_t                   m_pad_0CC[4];                // +0xCC
    CityLockActiveBarrierList m_activeBarrierList;         // +0xD0..+0x9E7
    uint8_t                   m_pad_9E8[0x0C];             // +0x9E8..+0x9F3
    int32_t                   m_maxBarrierVisibleZapLevel; // +0x9F4
    uint8_t                   m_pad_9F8[0x40];             // +0x9F8..+0xA37
    Vec4f                     m_shaderFocusPos;            // +0xA38
    int32_t                   m_worldOverlayMode;          // +0xA48
    bool8_t                   m_trackFocusFromCamera;      // +0xA4C
    uint8_t                   m_pad_A4D;                   // +0xA4D
    bool8_t                   m_barrierQueryEnabled;       // +0xA4E
    bool8_t                   m_suppressWorldMask;         // +0xA4F
    float                     m_barrierFadeInnerRadius;    // +0xA50
    float                     m_barrierActivateDistParam;  // +0xA54
    float                     m_barrierCullDistParam;      // +0xA58
    float                     m_upperBarrierHeightOffset;  // +0xA5C
    bool8_t                   m_spawnPhysicsWalls;         // +0xA60
    bool8_t                   m_pushbackEnabled;           // +0xA61
    uint8_t                   m_pad_A62;                   // +0xA62
    bool8_t                   m_cityLockEnabled;           // +0xA63
    int32_t                   m_spoolState;                // +0xA64
    uint16_t                  m_pad_A68;                   // +0xA68
    uint16_t                  m_pendingPackageId;          // +0xA6A
    float                     m_pushbackThresholdDistance; // +0xA6C
    float                     m_boundaryParamA70;          // +0xA70
    float                     m_worldGridExtents[4];       // +0xA74
    bool8_t                   m_boundaryActive;            // +0xA84
    uint8_t                   m_pad_A85[3];                // +0xA85
    uint64_t                  m_activeMaskTextureId;       // +0xA88
    uint16_t                  m_loadedPackageId;           // +0xA90
    uint8_t                   m_pad_A92[2];                // +0xA92
    int32_t                   m_luaLoadCallbackRef;        // +0xA94
    Vec4f                     m_closestBoundaryPoint;      // +0xA98
    float                     m_boundaryDistanceMetric;    // +0xAA8
    Vec4f                     m_cachedEdgeTangent;         // +0xAAC

    void       BindBoundaryShaderParams(ShaderParamBlock *block, bool8_t isMinimap);
    void       ComputeClosestBoundaryPoint(const Vec4f *queryPos);
    Mat44fInit BuildBoundaryTransformAtPoint(const Vec4f *queryPos);

    void          TriggerProgressionBoundaryPushback(Vec4f pos, int32_t localId);
    void          BindWorldOverlayShaderParams(ShaderParamBlock *block);
    void          BindMinimapShaderParams(ShaderParamBlock *block);
    RoadMaskRange GetLockedRoadMaskRange();
    bool          IsRoadAllowed(uint32_t roadId);
    void          HideBarrierVisualSlot(CityLockBarrierVisualSlot *slot);
    __declspec(noinline) float GetSignedDistanceToBoundary(const Vec4f &queryPos);
    float         GetSignedDistanceAndClosestPoint(const Vec4f *queryPos, Vec4f *outClosestPoint);
    __declspec(noinline) void UnrequestSpooledLockPackage();
    ~CityLockManager();
    void          ShutdownActiveBarriers();
    __declspec(noinline) void ClearActiveBarriers();
    bool          InsideLockedArea(Vec4f pos);
    void          RequestLockPackage(uint32_t packageEntityId);
    void          OnLockPackageSpoolEvent(int32_t resourceKind);

    const int32_t *GetMaxBarrierVisibleZapLevel() const;
    void SetUpperBarrierHeightOffset(float value);
    float GetBarrierCullDistance() const;
    float GetBarrierActivationDistance() const;
    float GetBarrierFadeInnerRadius() const;
    void SetBarrierCullDistance(float value);
    void SetBarrierActivationDistance(float value);
    void SetBarrierFadeInnerRadius(float value);
    bool8_t GetSuppressWorldMask() const;
    void SetSuppressWorldMask(bool8_t value);
    void SetPushbackThresholdDistance(float value);
    float GetMinZapCameraVelocityMultiplier() const;
    void SetMinZapCameraVelocityMultiplier(float value);
    bool8_t  IsBoundaryActive() const;
    void     SetBoundaryActive(bool active);
    float    GetPushbackThresholdDistance() const;
    void     SetShaderFocusOverride(Vec4f focusPos);
    void     RestoreCameraFocusTracking();
    void     SetActiveMaskTextureId(const uint64_t &textureId);
    void     OnPackageUnloadStageComplete(int32_t stageId);
    bool8_t  IsPushbackEnabled() const;
    uint16_t GetPendingPackageId() const;
    uint64_t GetActiveMaskTextureId() const;
    Vec4f    GetActiveFocusOrDefault() const;
};

#define CITY_LOCK_STATIC_ASSERT(cond, name) typedef char assert_citylock_##name[(cond) ? 1 : -1]
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_maskUvTransform) == 0x18, mask_uv);
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_barrierVisualSlots) == 0x3C, visual_slots);
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_activeBarrierList) == 0xD0, active_list);
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_maxBarrierVisibleZapLevel) == 0x9F4, maxBarrierVisibleZapLevel);
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_suppressWorldMask) == 0xA4F, suppressWorldMask);
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_barrierFadeInnerRadius) == 0xA50, barrierFadeInnerRadius);
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_barrierActivateDistParam) == 0xA54, barrierActivateDistParam);
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_barrierCullDistParam) == 0xA58, barrierCullDistParam);
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_upperBarrierHeightOffset) == 0xA5C, upperBarrierHeightOffset);
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_pushbackThresholdDistance) == 0xA6C, pushbackThresholdDistance);
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_boundaryParamA70) == 0xA70, boundaryParamA70);
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_shaderFocusPos) == 0xA38, focus);
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_activeMaskTextureId) == 0xA88, mask_texture);
CITY_LOCK_STATIC_ASSERT(offsetof(CityLockManager, m_closestBoundaryPoint) == 0xA98, closest_point);
CITY_LOCK_STATIC_ASSERT(sizeof(CityLockManager) == 0xAC0, manager_size);
#if defined(_MSC_VER)
CITY_LOCK_STATIC_ASSERT(__alignof(CityLockManager) == 8, manager_alignment);
#endif
#undef CITY_LOCK_STATIC_ASSERT

#define DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(cond, name) typedef char dsf_city_lock_mgr_sub_sa_##name[(cond) ? 1 : -1]
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(sizeof(CityLockBarrierVisualSlot) == 12, CityLockBarrierVisualSlot_size);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockBarrierVisualSlot, m_lowerMarkerId) == 0, CityLockBarrierVisualSlot_m_lowerMarkerId);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockBarrierVisualSlot, m_upperMarkerId) == 4, CityLockBarrierVisualSlot_m_upperMarkerId);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockBarrierVisualSlot, m_isFree) == 8, CityLockBarrierVisualSlot_m_isFree);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(sizeof(PhysicsWallInlineStorage) == 0x74, PhysicsWallInlineStorage_size);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(PhysicsWallInlineStorage, m_buf) == 0, PhysicsWallInlineStorage_m_buf);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(PhysicsWallInlineStorage, m_ptr) == 0x70, PhysicsWallInlineStorage_m_ptr);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(sizeof(CityLockPhysicsWall) == 0x90, CityLockPhysicsWall_size);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockPhysicsWall, m_physicsBody) == 0, CityLockPhysicsWall_m_physicsBody);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockPhysicsWall, m_storage) == 0x10, CityLockPhysicsWall_m_storage);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(sizeof(CityLockActiveBarrier) == 0xB0, CityLockActiveBarrier_size);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockActiveBarrier, m_segment) == 0, CityLockActiveBarrier_m_segment);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockActiveBarrier, m_physicsWall) == 0x10, CityLockActiveBarrier_m_physicsWall);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockActiveBarrier, m_hasVisualSlot) == 0xA0, CityLockActiveBarrier_m_hasVisualSlot);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockActiveBarrier, m_visualSlotIndex) == 0xA4, CityLockActiveBarrier_m_visualSlotIndex);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(sizeof(CityLockActiveBarrierNode) == 0xC0, CityLockActiveBarrierNode_size);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockActiveBarrierNode, prev) == 0, CityLockActiveBarrierNode_prev);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockActiveBarrierNode, next) == 4, CityLockActiveBarrierNode_next);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockActiveBarrierNode, storage) == 0x10, CityLockActiveBarrierNode_storage);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(sizeof(CityLockActiveBarrierList) == 0x918, CityLockActiveBarrierList_size);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockActiveBarrierList, nodes) == 0x10, CityLockActiveBarrierList_nodes);
DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT(offsetof(CityLockActiveBarrierList, sentinel) == 0x910, CityLockActiveBarrierList_sentinel);
#undef DSF_CITY_LOCK_MGR_SUB_STATIC_ASSERT

#endif // DSF_CITYLOCK_MANAGER_H
