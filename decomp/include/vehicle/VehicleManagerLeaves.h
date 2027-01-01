#ifndef DSF_VEHICLEMANAGERLEAVES_H
#define DSF_VEHICLEMANAGERLEAVES_H

#define _HAS_EXCEPTIONS 0
#include "zap/ZapVehiclePool.h"
#include "dsf_decomp.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include <stddef.h>
#include <string.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

#include "vehicle/PodVehicleHandle.h"
#include "vehicle/VehicleHandle.h"
#include "vehicle/VehicleSimAnchorHandle.h"
#include "vehicle/VehicleDeletionCallbackMap.h"
#include "vehicle/TrackedNearbyVehicleSet.h"
#include "vehicle/VehicleControlAndCallbacks.h"

class IVehicleEventObserver;

// Minimal layout-compatible view of GameVehicle matching decomp/include/vehicle/GameVehicleKinematics.h (sizeof == 0x5F4)
class GameVehicle {
public:
    uint8_t m_pad_000[0x57C];
    float   m_lastMatrixTime;          // +0x57C
    float   m_lastVelocityTime;        // +0x580
    float   m_lastAngularVelocityTime; // +0x584
    float   m_cachedSpeed;             // +0x588
    float   m_lastSpeedTime;           // +0x58C
    uint8_t m_pad_590[0x64];           // +0x590..+0x5F3
};

#include "vehicle/ActiveVehicleListNode.h"

struct VehicleWheelContact {
    float    m_suspensionCompressionDist; // +0x00
    float    m_rayHitFraction;            // +0x04
    float    m_wheelRadius;               // +0x08
    Vec4f    m_wheelHubWorldPos;          // +0x0C..+0x1B
    Vec4f    m_contactWorldPos;           // +0x1C..+0x2B
    Vec4f    m_contactNormal;             // +0x2C..+0x3B
    int32_t  m_surfaceMaterialId;         // +0x3C
    void    *m_contactedRigidBody;        // +0x40
    Mat44f   m_surfaceBasisMat;           // +0x44..+0x83
    Vec4f    m_steeredLateralAxis;        // +0x84..+0x93
    float    m_steerAngleRad;             // +0x94
    uint32_t m_cachedBodyUid;             // +0x98
    bool8_t  m_hasDynamicBodyContact;     // +0x9C
    bool8_t  m_hasContact;                // +0x9D
    uint8_t  m_pad_9E[2];                 // +0x9E..+0x9F

    void Copy(const VehicleWheelContact *src);
    VehicleWheelContact &CopyThunk(const VehicleWheelContact &src);
};

struct VehicleDeletionCallbackNodeDeleter {
    uint32_t m_pad;
    void DestroyAndFree(VehicleDeletionCallbackNode *node);
};

struct TrailerPathBufferBase;

struct TrailerPathBufferHandle {
    TrailerPathBufferBase *ptr;
    TrailerPathBufferHandle() : ptr(0) {}
    TrailerPathBufferHandle(TrailerPathBufferBase *p) : ptr(p) {}
};
DSF_LAYOUT_ASSERT(sizeof(TrailerPathBufferHandle) == 4, tpbh_size);

struct TrailerPathBufferBase {
    virtual ~TrailerPathBufferBase();
    virtual void Init() = 0; // vt+0x04
};

class TrailerPathPoolMgr {
public:
    TrailerPathBufferHandle AllocLongBuffer();
    TrailerPathBufferHandle AllocShortBuffer();
    void CreatePools();
    void DestroyPools();
};

extern void __cdecl ObjectPool_Create(int32_t poolId, int32_t capacity);
extern void __cdecl ObjectPool_Destroy(int32_t poolId);
void __cdecl VehicleDeletionCallbackNode_DestroyByPtr(VehicleDeletionCallbackNode **nodePtr);
void __cdecl VehicleActorPool_Init();
void __cdecl VehicleActorPool_Shutdown();

// Compatible with decomp/include/vehicle/VehicleSimArbiter.h (sizeof == 0xC34)
class VehicleSimulationArbiter {
public:
    uint8_t m_pad_000[0xC34];

    __declspec(noinline) void RemoveVehicleTargetAnchor(PodVehicleHandle veh, int32_t priorityTier);
    VehicleSimAnchorHandle FindVehicleAnchor(PodVehicleHandle veh);
};

// Fixed-capacity array of listener pointers (data[3] + count = 16 bytes)
struct VehicleListenerArray3 {
    void    *m_data[3]; // +0x00
    uint32_t m_count;   // +0x0C

    __forceinline void PushBack(void *listener) {
        void **slot = m_data + m_count;
        new (slot) void *(listener);
        ++m_count;
    }

    __forceinline void **Begin() { return m_data; }
    __forceinline void **End() { return m_data + m_count; }

    __forceinline void Erase(void **pos) {
        void **src = pos + 1;
        void **end = m_data + m_count;
        if (src != end) {
            void **dst = pos;
            do {
                *dst = *src;
                ++dst;
                ++src;
            } while (src != end);
        }
        --m_count;
    }
};

struct VehiclePoolListIter {
    IntrusiveNode<GameVehicle *> *m_node;
};

// Layout-compatible view of GameVehicleManager matching symbols/fields.jsonl,
// GameVehicleKinematics.h (+0x0018 spatialGrid, +0x89B0 observer), and VehicleSimArbiter.h (+0x71A0 head).
class GameVehicleManager {
public:
    void                               *m_vtables[3];                 // +0x0000
    uint8_t                             m_pad_000C[0x7194];           // +0x000C..+0x719F
    ActiveVehicleListNode              *m_activeDynamicHead;          // +0x71A0
    uint8_t                             m_pad_71A4[0x1140];           // +0x71A4..+0x82E3
    FixedPoolList<GameVehicle *, 16>  m_pulseOverlayVehicles;       // +0x82E4..+0x83B7 (sentinel +0x83B0)
    FixedPoolList<GameVehicle *, 16>  m_zapFlashVehicles;           // +0x83B8..+0x848B (sentinel +0x8484)
    FixedPoolList<GameVehicle *, 16>  m_ambientPoolVehicles;        // +0x848C..+0x855F (sentinel +0x8558)
    uint8_t                             m_pad_8560[0x430];            // +0x8560..+0x898F
    VehicleListenerArray3               m_spawnListeners;             // +0x8990..+0x899F
    VehicleListenerArray3               m_despawnListeners;           // +0x89A0..+0x89AF
    IVehicleEventObserver              *m_vehicleEventObserver;       // +0x89B0
    VehicleSimulationArbiter            m_simArbiter;                 // +0x89B4..+0x95E7
    VehicleDeletionCallbackMap          m_deletionCallbacks;          // +0x95E8..+0xC1C3

    void RemoveVehicleSimAnchor(PodVehicleHandle vehicle, int32_t anchorType);
    void InvalidateDynamicVehicleCaches();
    void AddSpawnListener(void *listener);
    void AddDespawnListener(void *listener);
    void RemoveSpawnListener(void *listener);
    void RemoveDespawnListener(void *listener);
    VehiclePoolListIter RemovePulseOverlayVehicle(GameVehicle *vehicle);
    VehiclePoolListIter RemoveZapFlashVehicle(GameVehicle *vehicle);
    bool8_t RemoveFromAmbientPoolList(GameVehicle *vehicle);
    void AddZapFlashVehicle(GameVehicle *vehicle);
    VehicleSimAnchorHandle FindVehicleSimAnchor(PodVehicleHandle vehicle);
    void DispatchDeletionListeners(VehicleHandle vehicle);
};

DSF_LAYOUT_ASSERT(sizeof(PodVehicleHandle) == 4, PodVehicleHandle_size);
DSF_LAYOUT_ASSERT(sizeof(GameVehicle) == 0x5F4, GameVehicle_size);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_lastMatrixTime) == 0x57C, GameVehicle_lastMatrixTime);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_lastVelocityTime) == 0x580, GameVehicle_lastVelocityTime);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_lastAngularVelocityTime) == 0x584, GameVehicle_lastAngVelTime);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_lastSpeedTime) == 0x58C, GameVehicle_lastSpeedTime);
DSF_LAYOUT_ASSERT(sizeof(ActiveVehicleListNode) == 0x10, ActiveVehicleListNode_size);
DSF_LAYOUT_ASSERT(offsetof(ActiveVehicleListNode, m_next) == 0x04, ActiveVehicleListNode_next);
DSF_LAYOUT_ASSERT(offsetof(ActiveVehicleListNode, m_vehicle) == 0x0C, ActiveVehicleListNode_veh);
DSF_LAYOUT_ASSERT(sizeof(VehicleSimulationArbiter) == 0xC34, VehicleSimulationArbiter_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleListenerArray3) == 0x10, VehicleListenerArray3_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleListenerArray3, m_count) == 0x0C, VehicleListenerArray3_count);
DSF_LAYOUT_ASSERT(sizeof(FixedPoolList<GameVehicle *, 16>) == 0xD4, VehiclePoolList16_size);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_activeDynamicHead) == 0x71A0, GVM_activeDynamicHead);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_pulseOverlayVehicles) == 0x82E4, GVM_pulseOverlayVehicles);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_zapFlashVehicles) == 0x83B8, GVM_zapFlashVehicles);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_ambientPoolVehicles) == 0x848C, GVM_ambientPoolVehicles);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_spawnListeners) == 0x8990, GVM_spawnListeners);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_despawnListeners) == 0x89A0, GVM_despawnListeners);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_vehicleEventObserver) == 0x89B0, GVM_vehicleEventObserver);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_simArbiter) == 0x89B4, GVM_simArbiter);

void __cdecl VehiclePart_GetScrapeReferenceAxis(int32_t partId, Vec4f *outAxis);

DSF_LAYOUT_ASSERT(sizeof(VehicleWheelContact) == 0xA0, vwc_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheelContact, m_surfaceBasisMat) == 0x44, vwc_basis);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_deletionCallbacks) == 0x95E8, gvm_del_cbs);

#endif // DSF_VEHICLEMANAGERLEAVES_H
