#ifndef DSF_DECOMP_CAMERA_CONTROLLER_H
#define DSF_DECOMP_CAMERA_CONTROLLER_H

#include <stddef.h>
#include "common/dsf_integer_types.h"
#include "camera/CameraPtr.h"

// ============================================================================
// CameraMap (KeyedMap16<uint32_t, CameraPtr, 10>, size 0xB4)
// ============================================================================

struct CameraMapPair {
    uint32_t  first;
    CameraPtr second;

    CameraMapPair() {}
    CameraMapPair(uint32_t k, Camera *v) : first(k), second(v) {}
};

struct CameraMapNode {
    CameraMapNode *prev;   // +0x00
    CameraMapNode *next;   // +0x04
    uint32_t       key;    // +0x08
    Camera        *value;  // +0x0C
};

struct CameraMapSentinel {
    CameraMapNode *prev;   // +0x00
    CameraMapNode *next;   // +0x04
};

struct CameraMapIterator {
    CameraMapNode *m_node;

    CameraMapIterator() {}
    CameraMapIterator(CameraMapNode *n) : m_node(n) {}
    CameraMapIterator(const CameraMapIterator &other) : m_node(other.m_node) {}

    bool operator!=(const CameraMapIterator &other) const { return m_node != other.m_node; }
    bool operator==(const CameraMapIterator &other) const { return m_node == other.m_node; }
};

struct CameraMapRange {
    CameraMapNode *first;
    CameraMapNode *second;
};

struct CameraMapInsertResult {
    CameraMapNode *first;
    bool8_t        second;
    uint8_t        m_pad[3];
};

struct CameraMap {
    void              *m_poolHead;       // +0x00
    uint32_t           m_freeCount;      // +0x04
    uint32_t           m_activeCount;    // +0x08
    CameraMapNode      m_inlineNodes[10];// +0x0C (160 bytes)
    CameraMapSentinel  m_sentinel;       // +0xAC (8 bytes)

    CameraMapNode *End() {
        return reinterpret_cast<CameraMapNode *>(&m_sentinel);
    }

    CameraMapIterator EndIter() {
        return CameraMapIterator(End());
    }

    // Header-defined template COMDAT (0x007EF8E0) enables VC9 escape analysis
    // for RegisterOrReplaceCamera stack-slot packing while remaining non-inlined.
    __declspec(noinline) CameraMapRange EqualRange(const uint32_t &key) {
        CameraMapNode *end = End();
        CameraMapNode *first = m_sentinel.next;
        while (first != end && first->key < key) {
            first = first->next;
        }
        CameraMapNode *last = first;
        while (last != end && !(key < last->key)) {
            last = last->next;
        }
        CameraMapRange r;
        r.first = first;
        r.second = last;
        return r;
    }

    CameraMapIterator InsertBefore(CameraMapNode *pos, const CameraMapPair &entry);
    __declspec(noinline) CameraMapInsertResult FindOrInsert(const CameraMapPair &entry);

    inline CameraMapNode *Find(const uint32_t &key) {
        CameraMapRange range = EqualRange(key);
        if (range.first == range.second) {
            return End();
        }
        return range.first;
    }

    inline CameraMapIterator FindIter(const uint32_t &key) {
        CameraMapRange range = EqualRange(key);
        if (range.first == range.second) {
            return EndIter();
        }
        return CameraMapIterator(range.first);
    }

    inline void Erase(CameraMapNode *node) {
        CameraMapNode *prev = node->prev;
        CameraMapNode *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = static_cast<CameraMapNode *>(m_poolHead);
        m_freeCount = m_freeCount + 1;
        m_activeCount = m_activeCount - 1;
        m_poolHead = node;
    }

    inline CameraMapNode *FindInlined(uint32_t key) {
        CameraMapNode *end = End();
        CameraMapNode *first = m_sentinel.next;
        while (first != end && first->key < key) {
            first = first->next;
        }
        CameraMapNode *last = first;
        if (first != end) {
            do {
                if (key < last->key) {
                    break;
                }
                last = last->next;
            } while (last != end);
            if (first != last) {
                return first;
            }
        }
        return end;
    }
};

// ============================================================================
// CameraController (size 0xCC)
// ============================================================================

class CameraController {
public:
    uint32_t  m_lastAllocatedId;      // +0x004
    CameraMap m_cameraMap;            // +0x008..+0x0BB
    uint32_t  m_pad_0BC;              // +0x0BC
    int32_t   m_luaSimTickCounter;    // +0x0C0
    int32_t   m_luaSimTickInterval;   // +0x0C4
    bool8_t   m_luaSimUpdateEnabled;  // +0x0C8
    bool8_t   m_tickDisabled;         // +0x0C9
    uint8_t   m_pad_0CA[2];           // +0x0CA

    virtual __declspec(noinline) ~CameraController();
    CameraController *ScalarDeletingDtor(uint32_t flags);

    CameraPtr FindByViewport(int32_t viewport);
    CameraPtr FindByBehaviorType(int32_t behaviourType);
    void SetAllCamerasFlag1FC(bool8_t value);
    CameraPtr FindById(uint32_t handle);
    uint32_t AllocateCameraId();
    void Initialize();
    void RegisterOrReplaceCamera(CameraPtr camera, const uint32_t &handle, int32_t copyFlag);
    void DeleteCamera(uint32_t handle);
    void DeleteBehaviour(uint32_t handle);
    void Tick(int32_t stepType);
};

#define CAMERACONTROLLER_STATIC_ASSERT(cond, name) typedef char assert_CameraController_##name[(cond) ? 1 : -1]
CAMERACONTROLLER_STATIC_ASSERT(sizeof(CameraMap) == 0xB4, CameraMap_size);
CAMERACONTROLLER_STATIC_ASSERT(sizeof(CameraMapInsertResult) == 0x8, CameraMapInsertResult_size);
CAMERACONTROLLER_STATIC_ASSERT(sizeof(CameraController) == 0xCC, size);
#if defined(_MSC_VER) && !defined(__clang__)
CAMERACONTROLLER_STATIC_ASSERT(offsetof(CameraController, m_cameraMap) == 0x08, m_cameraMap);
CAMERACONTROLLER_STATIC_ASSERT(offsetof(CameraController, m_luaSimUpdateEnabled) == 0xC8, m_luaSimUpdateEnabled);
#endif
#undef CAMERACONTROLLER_STATIC_ASSERT

#endif // DSF_DECOMP_CAMERA_CONTROLLER_H
