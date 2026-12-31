#include "vehicle/VehicleDeformLeaves.h"
#include "vehicle/VehicleContainersLeaves.h"

// FUNCTION: DRIVER 0x008CA1D0
template <>
VehicleHashMap53::Iterator VehicleHashMap53::Erase(VehicleHashMap53::Iterator it) {
    uint32_t k = it.m_node->m_entry.first;
    uint32_t bucketIdx = k % 53u;
    Node *cur = m_index.m_buckets[bucketIdx];
    if (it.m_node == cur) {
        Node *iter = m_index.m_iterHead;
        if (it.m_node != iter) {
            Node *prev = iter;
            for (cur = prev->m_iterNext; cur != it.m_node; cur = cur->m_iterNext) {
                prev = cur;
            }
            prev->m_iterNext = cur->m_iterNext;
        } else {
            m_index.m_iterHead = cur->m_iterNext;
        }
        m_index.m_buckets[bucketIdx] = cur->m_bucketNext;
    } else {
        Node *prev = cur;
        for (cur = prev->m_bucketNext; cur != it.m_node; cur = cur->m_bucketNext) {
            prev = cur;
        }
        prev->m_bucketNext = cur->m_bucketNext;
        prev->m_iterNext = cur->m_iterNext;
    }
    it.m_node = it.m_node->m_iterNext;
    cur->m_bucketNext = m_poolFreeHead;
    ++m_poolFreeCount;
    --m_activeCount;
    m_poolFreeHead = cur;
    return it;
}

// FUNCTION: DRIVER 0x008CA290 SIZE 0x45
template <>
VehicleHashMap53::Iterator VehicleHashMap53::Find(const uint32_t &key) const {
    uint32_t k = key;
    Node *cur = m_index.m_buckets[k % 53u];
    while (cur != 0 && cur->m_entry.first != k) {
        cur = cur->m_bucketNext;
    }
    return Iterator(cur);
}

// FUNCTION: DRIVER 0x008CA2E0
template <>
VehicleHashMap17::Iterator VehicleHashMap17::Erase(VehicleHashMap17::Iterator it) {
    uint32_t k = it.m_node->m_entry.first;
    uint32_t bucketIdx = k % 17u;
    Node *cur = m_index.m_buckets[bucketIdx];
    if (it.m_node == cur) {
        Node *iter = m_index.m_iterHead;
        if (it.m_node != iter) {
            Node *prev = iter;
            for (cur = prev->m_iterNext; cur != it.m_node; cur = cur->m_iterNext) {
                prev = cur;
            }
            prev->m_iterNext = cur->m_iterNext;
        } else {
            m_index.m_iterHead = cur->m_iterNext;
        }
        m_index.m_buckets[bucketIdx] = cur->m_bucketNext;
    } else {
        Node *prev = cur;
        for (cur = prev->m_bucketNext; cur != it.m_node; cur = cur->m_bucketNext) {
            prev = cur;
        }
        prev->m_bucketNext = cur->m_bucketNext;
        prev->m_iterNext = cur->m_iterNext;
    }
    it.m_node = it.m_node->m_iterNext;
    cur->m_bucketNext = m_poolFreeHead;
    ++m_poolFreeCount;
    --m_activeCount;
    m_poolFreeHead = cur;
    return it;
}

// FUNCTION: DRIVER 0x008CA3D0
template <>
void VehicleFixedPoolList12<GameVehicle *, 40>::PushBack(GameVehicle * const &val) {
    IntrusiveNode<GameVehicle *> *node = m_freeHead;
    GameVehicle **dst = &node->value;
    if (m_freeCount != 0) {
        IntrusiveNode<GameVehicle *> *nextFree = node->prev;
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
    IntrusiveNode<GameVehicle *> *end = End();
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

static __forceinline Vec4f MakeVec4(float x, float y, float z, float w) {
    Vec4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

static __forceinline Vec4f operator+(const Vec4f &a, const Vec4f &b) {
    return MakeVec4(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w);
}

static __forceinline Vec4f operator-(const Vec4f &a, const Vec4f &b) {
    return MakeVec4(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w);
}

static __forceinline Vec4f operator*(const Vec4f &a, float s) {
    return MakeVec4(a.x * s, a.y * s, a.z * s, a.w * s);
}

// FUNCTION: DRIVER 0x008CA4C0
void TowedRenderBounds::BuildBoundingCube(OBB *outBox) const {
    float len = m_length;
    Vec4f x = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f) * len;
    Vec4f y = MakeVec4(0.0f, 1.0f, 0.0f, 0.0f) * len;
    Vec4f z = MakeVec4(0.0f, 0.0f, 1.0f, 0.0f) * len;
    Vec4f center = m_renderWorldMatrix.row3;
    outBox->SetOriginAndAxes(center - ((x + y) + z) * 0.5f, x, y, z);
}

// FUNCTION: DRIVER 0x008CA660
template <>
void VehicleFixedPoolList12<GameVehicle *, 175>::PushBack(GameVehicle * const &val) {
    IntrusiveNode<GameVehicle *> *node = m_freeHead;
    GameVehicle **dst = &node->value;
    if (m_freeCount != 0) {
        IntrusiveNode<GameVehicle *> *nextFree = node->prev;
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
    IntrusiveNode<GameVehicle *> *end = End();
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// FUNCTION: DRIVER 0x008CA770
template <>
void VehicleFixedPoolList12<GameVehicle *, 700>::PushBack(GameVehicle * const &val) {
    IntrusiveNode<GameVehicle *> *node = m_freeHead;
    GameVehicle **dst = &node->value;
    if (m_freeCount != 0) {
        IntrusiveNode<GameVehicle *> *nextFree = node->prev;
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
    IntrusiveNode<GameVehicle *> *end = End();
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// FUNCTION: DRIVER 0x008CA880 SIZE 0x49
template <>
VehicleKeyedMapRange VehicleKeyedMap16<16>::EqualRange(const uint32_t &key) const {
    VehicleKeyedMapNode *first = m_sentinel.m_next;
    VehicleKeyedMapNode *end = const_cast<VehicleKeyedMapNode *>(End());
    while (first != end && first->m_entry.m_key < key) {
        first = first->m_next;
    }
    VehicleKeyedMapNode *second = first;
    while (second != end && !(key < second->m_entry.m_key)) {
        second = second->m_next;
    }
    VehicleKeyedMapRange out;
    out.first = first;
    out.second = second;
    return out;
}

// FUNCTION: DRIVER 0x008CA8D0 SIZE 0x49
template <>
VehicleKeyedMapRange VehicleKeyedMap16<32>::EqualRange(const uint32_t &key) const {
    VehicleKeyedMapNode *first = m_sentinel.m_next;
    VehicleKeyedMapNode *end = const_cast<VehicleKeyedMapNode *>(End());
    while (first != end && first->m_entry.m_key < key) {
        first = first->m_next;
    }
    VehicleKeyedMapNode *second = first;
    while (second != end && !(key < second->m_entry.m_key)) {
        second = second->m_next;
    }
    VehicleKeyedMapRange out;
    out.first = first;
    out.second = second;
    return out;
}

// FUNCTION: DRIVER 0x008CA920 SIZE 0x49
template <>
VehicleKeyedMapRange VehicleKeyedMap16<48>::EqualRange(const uint32_t &key) const {
    VehicleKeyedMapNode *first = m_sentinel.m_next;
    VehicleKeyedMapNode *end = const_cast<VehicleKeyedMapNode *>(End());
    while (first != end && first->m_entry.m_key < key) {
        first = first->m_next;
    }
    VehicleKeyedMapNode *second = first;
    while (second != end && !(key < second->m_entry.m_key)) {
        second = second->m_next;
    }
    VehicleKeyedMapRange out;
    out.first = first;
    out.second = second;
    return out;
}

// FUNCTION: DRIVER 0x008CA970
template <>
void VehicleFixedPoolList12<float, 40>::PushBack(const float &val) {
    IntrusiveNode<float> *node = m_freeHead;
    float *dst = &node->value;
    if (m_freeCount != 0) {
        IntrusiveNode<float> *nextFree = node->prev;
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
    IntrusiveNode<float> *end = End();
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// --- Consolidated from build/spike/000F07EE/resume30/vehicle_collision_config_leaves.cpp (3 safe VAs) ---
#include "vehicle/VehicleCollisionConfig.h"
#include <math.h>

// FUNCTION: DRIVER 0x0089E550
void VehicleCollisionConfigMgr::SetPrimaryRoleMultipliers(
    float p1, float p2, float p3, float d1, float d2, float d3) {
    float invP1 = 1.0f / p1;
    m_roleImpulseMatrix[1][3] = p1;
    m_roleImpulseMatrix[1][17] = p1;
    m_roleImpulseMatrix[1][18] = p1;
    m_roleImpulseMatrix[1][19] = p1;
    m_roleImpulseMatrix[13][3] = p1;
    m_roleImpulseMatrix[13][17] = p1;
    m_roleImpulseMatrix[13][18] = p1;
    m_roleImpulseMatrix[13][19] = p1;
    m_roleImpulseMatrix[4][3] = p1;
    m_roleImpulseMatrix[4][17] = p1;
    m_roleImpulseMatrix[4][18] = p1;
    m_roleImpulseMatrix[4][19] = p1;
    m_roleImpulseMatrix[3][1] = invP1;
    m_roleImpulseMatrix[17][1] = invP1;
    m_roleImpulseMatrix[18][1] = invP1;
    m_roleImpulseMatrix[19][1] = invP1;
    m_roleImpulseMatrix[3][13] = invP1;
    m_roleImpulseMatrix[17][13] = invP1;
    m_roleImpulseMatrix[18][13] = invP1;
    m_roleImpulseMatrix[19][13] = invP1;
    m_roleImpulseMatrix[3][4] = invP1;
    m_roleImpulseMatrix[17][4] = invP1;
    m_roleImpulseMatrix[18][4] = invP1;
    m_roleImpulseMatrix[19][4] = invP1;

    m_roleImpulseMatrix[17][3] = p2;
    m_roleImpulseMatrix[3][17] = 1.0f / p2;

    float invP3 = 1.0f / p3;
    m_roleImpulseMatrix[18][3] = invP3;
    m_roleImpulseMatrix[18][17] = invP3;
    m_roleImpulseMatrix[3][18] = p3;
    m_roleImpulseMatrix[17][18] = p3;

    float invD1 = 1.0f / d1;
    m_roleDamageMatrix[1][3] = d1;
    m_roleDamageMatrix[1][17] = d1;
    m_roleDamageMatrix[1][18] = d1;
    m_roleDamageMatrix[1][19] = d1;
    m_roleDamageMatrix[3][1] = invD1;
    m_roleDamageMatrix[17][1] = invD1;
    m_roleDamageMatrix[18][1] = invD1;
    m_roleDamageMatrix[19][1] = invD1;
    m_roleDamageMatrix[13][3] = d1;
    m_roleDamageMatrix[13][17] = d1;
    m_roleDamageMatrix[13][18] = d1;
    m_roleDamageMatrix[13][19] = d1;
    m_roleDamageMatrix[3][13] = invD1;
    m_roleDamageMatrix[17][13] = invD1;
    m_roleDamageMatrix[18][13] = invD1;
    m_roleDamageMatrix[19][13] = invD1;
    m_roleDamageMatrix[4][3] = d1;
    m_roleDamageMatrix[4][17] = d1;
    m_roleDamageMatrix[4][18] = d1;
    m_roleDamageMatrix[4][19] = d1;
    m_roleDamageMatrix[3][4] = invD1;
    m_roleDamageMatrix[17][4] = invD1;
    m_roleDamageMatrix[18][4] = invD1;
    m_roleDamageMatrix[19][4] = invD1;

    m_roleDamageMatrix[17][3] = d2;
    m_roleDamageMatrix[3][17] = 1.0f / d2;

    float invD3 = 1.0f / d3;
    m_roleDamageMatrix[18][3] = d3;
    m_roleDamageMatrix[18][17] = d3;
    m_roleDamageMatrix[3][18] = invD3;
    m_roleDamageMatrix[17][18] = invD3;
}

// FUNCTION: DRIVER 0x0089E8F0
void VehicleCollisionConfigMgr::SetMissionRoleMultipliers(
    float p1, float p2, float d1, float d2) {
    m_roleImpulseMatrix[1][2] = p1;
    m_roleImpulseMatrix[1][18] = p1;
    m_roleImpulseMatrix[3][2] = p2;
    m_roleImpulseMatrix[17][2] = p2;
    m_roleImpulseMatrix[3][18] = p2;
    m_roleImpulseMatrix[17][18] = p2;
    m_roleImpulseMatrix[2][1] = 1.0f / p1;
    m_roleImpulseMatrix[2][3] = 1.0f / p2;
    m_roleImpulseMatrix[2][17] = 1.0f / p2;

    m_roleDamageMatrix[1][2] = d1;
    m_roleDamageMatrix[3][2] = d2;
    m_roleDamageMatrix[17][2] = d2;
    m_roleDamageMatrix[2][1] = 1.0f / d1;
    m_roleDamageMatrix[2][3] = 1.0f / d2;
    m_roleDamageMatrix[2][17] = 1.0f / d2;
}

// FUNCTION: DRIVER 0x0089EA10
float VehicleCollisionConfigMgr::ComputeSecondaryDamage(float deltaVMps) const {
    if (deltaVMps < m_minSpeedMps) {
        return 0.0f;
    }
    float scaled = deltaVMps * 0.0745680f;
    float curved = scaled * sqrtf(scaled);
    return curved * m_secondaryDamageScale;
}

// --- Consolidated from build/spike/000F07EE/vehicle_collision_config_leaves.cpp (1 safe VA) ---

// FUNCTION: DRIVER 0x0089F5C0
void VehicleCollisionConfigMgr::RegisterListener(void *listener) {
    if (m_eventListenerCount != 2) {
        _ReadBarrier();
        void **slot = m_eventListeners + m_eventListenerCount;
        new (slot) void *(listener);
        ++m_eventListenerCount;
    }
}

// FUNCTION: DRIVER 0x008F8F30
template <>
void VehicleFixedPoolList12<GameVehicle *, 48>::PushBack(GameVehicle * const &val) {
    AppendValue(val);
}

// FUNCTION: DRIVER 0x008F8F90
template <>
void VehicleFixedPoolList12<float, 48>::PushBack(const float &val) {
    AppendValue(val);
}

// FUNCTION: DRIVER 0x005CA720
template <>
void VehicleFixedPoolList12<void *, 100>::PushBack(void * const &val) {
    AppendValue(val);
}

// FUNCTION: DRIVER 0x005CA780
template <>
void VehicleFixedPoolList12<float, 100>::PushBack(const float &val) {
    AppendValue(val);
}

// FUNCTION: DRIVER 0x0059B660
template <>
void VehicleFixedPoolList12<uint16_t, 32>::PushBack(const uint16_t &val) {
    AppendValue(val);
}

// FUNCTION: DRIVER 0x0059B610
template <>
void VehicleFixedPoolList12<uint16_t, 32>::RemoveValue(const uint16_t &val) {
    IntrusiveNode<uint16_t> *node = m_sentinel.next;
    while (node != End()) {
        if (node->value == val) {
            IntrusiveNode<uint16_t> *prev = node->prev;
            IntrusiveNode<uint16_t> *next = node->next;
            next->prev = prev;
            prev->next = next;
            node->prev = m_freeHead;
            ++m_freeCount;
            --m_activeCount;
            m_freeHead = node;
            node = next;
        } else {
            node = node->next;
        }
    }
}

// FUNCTION: DRIVER 0x0086B6B0
template <>
void VehicleFixedPoolList12<int32_t, 45>::PushBack(const int32_t &val) {
    AppendValue(val);
}

// FUNCTION: DRIVER 0x0087E900 SIZE 40
VehicleAnimatedPanel *VehicleAnimatedPanel::ResetTable() {
    if (this) {
        VehicleAnimatedPanel *panel = this;
        int remaining = 31;
        do {
            panel->Reset();
            ++panel;
        } while (--remaining >= 0);
    }
    return this;
}

// FUNCTION: DRIVER 0x0087EB40
void VehicleDeformablePart::SetUniformCrush(float left, float right) {
    m_currDeform[0] = left;
    m_prevDeform[0] = left;
    m_currDeform[1] = right;
    m_prevDeform[1] = right;
    m_avgDeform = (left + right) * 0.5f;
    SetTargetDeform(left, right);
    m_needsDeformLerp = 0;
}

// FUNCTION: DRIVER 0x0062C270 SIZE 219
template <>
void PointerPoolList64::CopyFrom(const PointerPoolList64 &source) {
    typedef IntrusiveNode<void *> Node;
    Node *dst = m_sentinel.next;
    const Node *src = source.m_sentinel.next;
    while (src != source.End() && dst != End()) {
        dst->value = src->value;
        src = src->next;
        dst = dst->next;
    }
    Node *last = dst->prev;
    if (dst != End()) {
        last->next = End();
        m_sentinel.prev = last;
        do {
            Node *next = dst->next;
            dst->prev = m_freeHead;
            ++m_freeCount;
            --m_activeCount;
            m_freeHead = dst;
            dst = next;
        } while (dst != End());
        return;
    }
    while (src != source.End()) {
        Node *node = m_freeHead;
        if (m_freeCount) {
            Node *next = node->prev;
            new (&node->value) void *(src->value);
            --m_freeCount;
            m_freeHead = next;
        } else {
            new (&node->value) void *(src->value);
            ++m_freeHead;
        }
        ++m_activeCount;
        node->prev = last;
        node->next = End();
        last->next = node;
        m_sentinel.prev = node;
        last = node;
        src = src->next;
    }
}

// FUNCTION: DRIVER 0x007EFD60 SIZE 203
template <>
void PointerPoolList5::CopyFrom(const PointerPoolList5 &source) {
    typedef IntrusiveNode<void *> Node;
    Node *dst = m_sentinel.next;
    const Node *src = source.m_sentinel.next;
    while (src != source.End() && dst != End()) {
        dst->value = src->value;
        src = src->next;
        dst = dst->next;
    }
    Node *last = dst->prev;
    if (dst != End()) {
        last->next = End();
        m_sentinel.prev = last;
        do {
            Node *next = dst->next;
            dst->prev = m_freeHead;
            ++m_freeCount;
            --m_activeCount;
            m_freeHead = dst;
            dst = next;
        } while (dst != End());
        return;
    }
    while (src != source.End()) {
        Node *node = m_freeHead;
        if (m_freeCount) {
            Node *next = node->prev;
            new (&node->value) void *(src->value);
            --m_freeCount;
            m_freeHead = next;
        } else {
            new (&node->value) void *(src->value);
            ++m_freeHead;
        }
        ++m_activeCount;
        node->prev = last;
        node->next = End();
        last->next = node;
        m_sentinel.prev = node;
        last = node;
        src = src->next;
    }
}
