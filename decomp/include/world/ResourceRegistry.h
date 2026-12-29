#ifndef DSF_WORLD_RESOURCE_REGISTRY_H
#define DSF_WORLD_RESOURCE_REGISTRY_H

#include "dsf_decomp.h"
#include <stddef.h>
#ifndef DSF_WORLD_HAS_PLACEMENT_NEW
#include <new>
#endif

class IResourceWrapper;
template <typename T> struct FixedArrayIter;

// Non-POD pointer handle (forces MSVC hidden sret pointer when returned by value)
template <typename T>
struct ObjectHandle {
    T *ptr;

    ObjectHandle() {}
    ObjectHandle(T *p) : ptr(p) {}
    ObjectHandle(const ObjectHandle &other) : ptr(other.ptr) {}
};

// Fixed-capacity array with raw storage (matches Game's FixedArray<T, N>)
template <typename T, uint32_t Capacity>
class FixedArray {
public:
    uint8_t  m_storage[Capacity * sizeof(T)];
    uint32_t m_size;

    __forceinline FixedArray() : m_size(0) {}

    __forceinline T *Data() {
        return reinterpret_cast<T *>(m_storage);
    }
    __forceinline const T *Data() const {
        return reinterpret_cast<const T *>(m_storage);
    }

    __forceinline T *Begin() { return Data(); }
    __forceinline T *End() { return Data() + m_size; }
    __forceinline const T *Begin() const { return Data(); }
    __forceinline const T *End() const { return Data() + m_size; }

    __forceinline void PushBack(const T &val) {
        T *slot = &Data()[m_size];
        if (slot != NULL) {
            new (slot) T(val);
        }
        ++m_size;
    }

    __forceinline T &Back() {
        return Data()[m_size - 1];
    }

    __forceinline void Erase(T *pos) {
        T *dst = pos;
        T *src = pos + 1;
        T *end = Data() + m_size;
        for (; src != end; ++src, ++dst) {
            *dst = *src;
        }
        --m_size;
    }

    FixedArrayIter<T> EraseRange(FixedArrayIter<T> first, FixedArrayIter<T> last);
};

struct ResourceEvent {
    uint32_t m_type;
    void    *m_wrapper;
};

class IResourceListener {
public:
    virtual void vslot00() = 0;
    virtual void OnResourceEvent(const ResourceEvent *ev, void *userData) = 0; // vtable +0x04
};

struct ProviderListenerPair {
    IResourceListener *m_listener;
    void              *m_userData;
};

// The four 19-wrapper registries share the same one-listener event interface.
class ResourceRegistry {
public:
    virtual ~ResourceRegistry() {}

    FixedArray<IResourceWrapper *, 19>  m_wrappers;
    FixedArray<ProviderListenerPair, 1> m_listeners;

    void DispatchAdd(ObjectHandle<IResourceWrapper> wrapper);
    void DispatchRemove(ObjectHandle<IResourceWrapper> wrapper);
};

#define REGISTRY_STATIC_ASSERT(cond, name) typedef char registry_assert_##name[(cond) ? 1 : -1]
REGISTRY_STATIC_ASSERT(sizeof(ResourceRegistry) == 0x60, size);
#undef REGISTRY_STATIC_ASSERT

#endif
