#ifndef DSF_VEHICLEMANAGERLEAVES_H
#define DSF_VEHICLEMANAGERLEAVES_H

#define _HAS_EXCEPTIONS 0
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

// Compatible with decomp/include/vehicle/VehicleSimArbiter.h (sizeof == 0xC34)
class VehicleSimulationArbiter {
public:
    uint8_t m_pad_000[0xC34];

    __declspec(noinline) void RemoveVehicleTargetAnchor(PodVehicleHandle veh, int32_t priorityTier);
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

template <typename T, int Capacity>
struct VehiclePoolList {
    IntrusiveNode<T>         *m_freeHead;
    uint32_t                  m_freeCount;
    uint32_t                  m_activeCount;
    IntrusiveNode<T>          m_nodes[Capacity];
    IntrusiveListSentinel<T>  m_sentinel;

    IntrusiveNode<T> *End() {
        return reinterpret_cast<IntrusiveNode<T> *>(&m_sentinel);
    }

    __declspec(noinline) void PushBack(const T &val) {
        IntrusiveNode<T> *node = m_freeHead;
        T *dst = &node->value;
        if (m_freeCount != 0) {
            IntrusiveNode<T> *nextFree = node->prev;
            if (dst != 0) {
                *dst = val;
            }
            --m_freeCount;
            m_freeHead = nextFree;
        } else {
            if (dst != 0) {
                *dst = val;
            }
            ++m_freeHead;
        }
        ++m_activeCount;
        IntrusiveNode<T> *end = End();
        node->prev = end->prev;
        node->next = end;
        end->prev->next = node;
        end->prev = node;
    }

    __forceinline IntrusiveNode<T> *EraseNode(IntrusiveNode<T> *node) {
        IntrusiveNode<T> *prev = node->prev;
        IntrusiveNode<T> *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = m_freeHead;
        ++m_freeCount;
        --m_activeCount;
        m_freeHead = node;
        return next;
    }
};

// Layout-compatible view of GameVehicleManager matching symbols/fields.jsonl,
// GameVehicleKinematics.h (+0x0018 spatialGrid, +0x89B0 observer), and VehicleSimArbiter.h (+0x71A0 head).
class GameVehicleManager {
public:
    void                               *m_vtables[3];                 // +0x0000
    uint8_t                             m_pad_000C[0x7194];           // +0x000C..+0x719F
    ActiveVehicleListNode              *m_activeDynamicHead;          // +0x71A0
    uint8_t                             m_pad_71A4[0x1140];           // +0x71A4..+0x82E3
    VehiclePoolList<GameVehicle *, 16>  m_pulseOverlayVehicles;       // +0x82E4..+0x83B7 (sentinel +0x83B0)
    VehiclePoolList<GameVehicle *, 16>  m_zapFlashVehicles;           // +0x83B8..+0x848B (sentinel +0x8484)
    VehiclePoolList<GameVehicle *, 16>  m_ambientPoolVehicles;        // +0x848C..+0x855F (sentinel +0x8558)
    uint8_t                             m_pad_8560[0x430];            // +0x8560..+0x898F
    VehicleListenerArray3               m_spawnListeners;             // +0x8990..+0x899F
    VehicleListenerArray3               m_despawnListeners;           // +0x89A0..+0x89AF
    IVehicleEventObserver              *m_vehicleEventObserver;       // +0x89B0
    VehicleSimulationArbiter            m_simArbiter;                 // +0x89B4..+0x95E7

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
DSF_LAYOUT_ASSERT(sizeof(VehiclePoolList<GameVehicle *, 16>) == 0xD4, VehiclePoolList16_size);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_activeDynamicHead) == 0x71A0, GVM_activeDynamicHead);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_pulseOverlayVehicles) == 0x82E4, GVM_pulseOverlayVehicles);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_zapFlashVehicles) == 0x83B8, GVM_zapFlashVehicles);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_ambientPoolVehicles) == 0x848C, GVM_ambientPoolVehicles);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_spawnListeners) == 0x8990, GVM_spawnListeners);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_despawnListeners) == 0x89A0, GVM_despawnListeners);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_vehicleEventObserver) == 0x89B0, GVM_vehicleEventObserver);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_simArbiter) == 0x89B4, GVM_simArbiter);

void __cdecl VehiclePart_GetScrapeReferenceAxis(int32_t partId, Vec4f *outAxis);

#endif // DSF_VEHICLEMANAGERLEAVES_H
