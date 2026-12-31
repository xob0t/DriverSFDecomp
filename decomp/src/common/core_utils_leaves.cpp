#include "common/CoreUtilsLeaves.h"
#include <algorithm>
#include <intrin.h>
#include <new>
#include <string.h>
#include <wchar.h>

// =========================================================================
// Factory / Input Leaves (TU-26)
// =========================================================================

// FUNCTION: DRIVER 0x008613E0
float __cdecl AnimGraph_InterpolateNormTime(
    float prevTime, float curTime, float alpha, bool8_t isNonLooping) {
    if (isNonLooping || curTime >= prevTime) {
        return (1.0f - alpha) * prevTime + curTime * alpha;
    }
    float val = (1.0f - alpha) * (prevTime - 1.0f) + curTime * alpha;
    if (val < 0.0f) {
        val += 1.0f;
    }
    return val;
}

// =========================================================================
// WinMain Wide Argv Helper (TU-26)
// =========================================================================

// FUNCTION: DRIVER 0x008651A0 SIZE 0x3C
int32_t __cdecl WinMain_SumWideArgvLengths(wchar_t **begin, wchar_t **end, int32_t initSum) {
    for (; begin != end; ++begin) {
        initSum += static_cast<int32_t>(wcslen(*begin));
    }
    return initSum;
}

// =========================================================================
// LaggedFibRng (TU-26)
// =========================================================================

static __forceinline int32_t SelectZeroMask(int32_t cond, int32_t ifZero, int32_t ifNonZero) {
    return (((cond != 0) - 1) & (ifZero - ifNonZero)) + ifNonZero;
}

static __forceinline void LaggedFibRng_Step(LaggedFibRng *self) {
    self->m_index = static_cast<uint32_t>(SelectZeroMask(
        static_cast<int32_t>(self->m_index),
        16,
        static_cast<int32_t>(self->m_index) - 1));
    self->m_state[self->m_index] += self->m_state[(static_cast<int32_t>(self->m_index) + 5) % 17];
}

// FUNCTION: DRIVER 0x008662A0
bool LaggedFibRng::NextBool() {
    LaggedFibRng_Step(this);
    return static_cast<int32_t>(m_state[m_index]) < 0;
}

// =========================================================================
// Vec3 / Vec4 Conversion Helper (TU-26)
// =========================================================================

static __forceinline float ReadVec4Lane(const Vec4f *src, int32_t lane) {
    float lanes[4];
    memcpy(lanes, src, sizeof(lanes));
    return lanes[lane];
}

// FUNCTION: DRIVER 0x00866780
void __cdecl Vec3_CopyFromVec4(Vec3f *dstVec3, const Vec4f *srcVec4) {
    dstVec3->x = ReadVec4Lane(srcVec4, 0);
    dstVec3->y = ReadVec4Lane(srcVec4, 1);
    dstVec3->z = ReadVec4Lane(srcVec4, 2);
}

// =========================================================================
// AsyncSpoolTaskQueue (TU-26)
// =========================================================================

// FUNCTION: DRIVER 0x00869090
void AsyncSpoolTaskQueue::CancelByTaskObj(AsyncSpoolObjPtr taskObj) {
    AsyncSpoolTaskNode *end = reinterpret_cast<AsyncSpoolTaskNode *>(&m_queue.sentinel);
    AsyncSpoolTaskNode *it = m_queue.sentinel.next;
    while (it != end) {
        if (it->value.m_taskObj == taskObj.m_ptr) {
            AsyncSpoolTaskNode *prev = it->prev;
            AsyncSpoolTaskNode *next = it->next;
            next->prev = prev;
            prev->next = next;
            it->prev = static_cast<AsyncSpoolTaskNode *>(m_queue.pool_free_head);
            ++m_queue.free_count;
            --m_queue.active_count;
            m_queue.pool_free_head = it;
            it = next;
        } else {
            it = it->next;
        }
    }
}

// FUNCTION: DRIVER 0x008690E0
void AsyncSpoolTaskQueue::CancelByCallbackObj(AsyncSpoolObjPtr callbackObj) {
    AsyncSpoolTaskNode *end = reinterpret_cast<AsyncSpoolTaskNode *>(&m_queue.sentinel);
    AsyncSpoolTaskNode *it = m_queue.sentinel.next;
    while (it != end) {
        if (it->value.m_callbackObj == callbackObj.m_ptr) {
            AsyncSpoolTaskNode *prev = it->prev;
            AsyncSpoolTaskNode *next = it->next;
            next->prev = prev;
            prev->next = next;
            it->prev = static_cast<AsyncSpoolTaskNode *>(m_queue.pool_free_head);
            ++m_queue.free_count;
            --m_queue.active_count;
            m_queue.pool_free_head = it;
            it = next;
        } else {
            it = it->next;
        }
    }
}

// =========================================================================
// ViewportManager (TU-26)
// =========================================================================

// FUNCTION: DRIVER 0x008694A0
void ViewportManager::FindContainingViewports(ViewportList8 *outList, float screenX, float screenY) {
    outList->m_count = 0;
    ViewportList8Iter it = m_viewports.Begin();
    ViewportList8Iter end = m_viewports.End();
    while (it != end) {
        ViewportRect *vp = *it++;
        float x = vp->m_x;
        float y = vp->m_y;
        if (screenX >= x && screenY >= y &&
            screenX <= vp->m_width + x && screenY <= vp->m_height + y) {
            outList->PushBack(vp);
        }
    }
}

// =========================================================================
// ObjectPoolSpecTable & CreatorTable (TU-26)
// =========================================================================

// FUNCTION: DRIVER 0x00869A90
ObjectPoolSpecIter ObjectPoolSpecTable::InsertAt(ObjectPoolSpecIter pos, const ObjectPoolSpecEntry *entry) {
    ObjectPoolSpecEntry *end = m_entries + m_count;
    ObjectPoolSpecEntry *p = pos.m_ptr;
    if (p == end) {
        new (end) ObjectPoolSpecEntry(*entry);
        ++m_count;
        return pos;
    }
    new (end) ObjectPoolSpecEntry(*(end - 1));
    ++m_count;
    ObjectPoolSpecEntry *dst = end - 1;
    ObjectPoolSpecEntry *src = dst - 1;
    ObjectPoolSpecEntry *stop = p - 1;
    while (src != stop) {
        *dst = *src;
        --src;
        --dst;
    }
    *p = *entry;
    return pos;
}

struct CompareSpecByPoolId {
    __forceinline bool operator()(const ObjectPoolSpecEntry &a, const ObjectPoolSpecEntry &b) const {
        return a.m_poolId < b.m_poolId;
    }
};

struct CompareSpecByTuple {
    __forceinline bool operator()(const ObjectPoolSpecEntry &a, const ObjectPoolSpecEntry &b) const {
        if (a.m_poolId < b.m_poolId) {
            return true;
        }
        if (a.m_poolId == b.m_poolId && a.m_classAlign < b.m_classAlign) {
            return true;
        }
        if (a.m_poolId == b.m_poolId && a.m_classAlign == b.m_classAlign && a.m_classSize < b.m_classSize) {
            return true;
        }
        return false;
    }
};

template <typename Pred>
static __forceinline ObjectPoolSpecPtr LowerBoundImpl(
    ObjectPoolSpecPtr &first, ObjectPoolSpecPtr last, const ObjectPoolSpecEntry &val, Pred pred) {
    ptrdiff_t count = last.m_ptr - first.m_ptr;
    for (; 0 < count;) {
        ptrdiff_t count2 = count / 2;
        ObjectPoolSpecPtr mid = first;
        mid.m_ptr += count2;
        if (pred(*mid.m_ptr, val)) {
            ++mid.m_ptr;
            first = mid;
            count -= count2 + 1;
        } else {
            count = count2;
        }
    }
    return first;
}

template <typename Pred>
static __forceinline ObjectPoolSpecPtr UpperBoundImpl(
    ObjectPoolSpecPtr &first, ObjectPoolSpecPtr last, const ObjectPoolSpecEntry &val, Pred pred) {
    ptrdiff_t count = last.m_ptr - first.m_ptr;
    for (; 0 < count;) {
        ptrdiff_t count2 = count / 2;
        ObjectPoolSpecPtr mid = first;
        mid.m_ptr += count2;
        if (!pred(val, *mid.m_ptr)) {
            ++mid.m_ptr;
            first = mid;
            count -= count2 + 1;
        } else {
            count = count2;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x00869B90 SIZE 0x4F
ObjectPoolSpecPtr __cdecl ObjectPoolSpecTable_LowerBoundByPoolId(
    ObjectPoolSpecPtr first, ObjectPoolSpecPtr last, const ObjectPoolSpecEntry *key) {
    return LowerBoundImpl(first, last, *key, CompareSpecByPoolId());
}

// FUNCTION: DRIVER 0x00869BE0 SIZE 0x4F
ObjectPoolSpecPtr __cdecl ObjectPoolSpecTable_UpperBoundByPoolId(
    ObjectPoolSpecPtr first, ObjectPoolSpecPtr last, const ObjectPoolSpecEntry *key) {
    return UpperBoundImpl(first, last, *key, CompareSpecByPoolId());
}

// FUNCTION: DRIVER 0x00869C30
ObjectPoolSpecPtr __cdecl ObjectPoolSpecTable_LowerBoundByTuple(
    ObjectPoolSpecPtr first, ObjectPoolSpecPtr last, const ObjectPoolSpecEntry *key) {
    return LowerBoundImpl(first, last, *key, CompareSpecByTuple());
}

// FUNCTION: DRIVER 0x00869CB0
ObjectPoolSpecPtr __cdecl ObjectPoolSpecTable_UpperBoundByTuple(
    ObjectPoolSpecPtr first, ObjectPoolSpecPtr last, const ObjectPoolSpecEntry *key) {
    return UpperBoundImpl(first, last, *key, CompareSpecByTuple());
}

// FUNCTION: DRIVER 0x0086A280
void __cdecl CreatorTable_SetSlot(ClassCreatorTable *table, ClassCreator creatorFn, uint32_t index) {
    table->entries[index] = creatorFn;
}

// FUNCTION: DRIVER 0x0086A2A0
ClassFactoryHandle __cdecl CreatorTable_InvokeSlot(ClassCreatorTable *table, uint32_t index) {
    return table->entries[index]();
}

// =========================================================================
// VehicleDynamicsSnapshot (TU-26)
// =========================================================================

// FUNCTION: DRIVER 0x0086AEB0
void VehicleDynamicsSnapshot::SetPosition(const Vec4f *pos) {
    m_position = *pos;
    m_validMask |= 0x1u;
}

// FUNCTION: DRIVER 0x0086AEE0
void VehicleDynamicsSnapshot::SetRotationMatrix(const Mat34f *rot3x4) {
    m_rotation3x4 = *rot3x4;
    m_validMask |= 0x2u;
}

// FUNCTION: DRIVER 0x0086AF00
void VehicleDynamicsSnapshot::SetLinearVelocity(const Vec4f *vel) {
    m_linearVelocity = *vel;
    m_validMask |= 0x4u;
}

// FUNCTION: DRIVER 0x0086AF30
void VehicleDynamicsSnapshot::SetAngularVelocity(const Vec4f *angVel) {
    m_angularVelocity = *angVel;
    m_validMask |= 0x8u;
}

// FUNCTION: DRIVER 0x0086AF60
void VehicleDynamicsSnapshot::SetSteerInput(float steer) {
    m_steerInput = steer;
    m_validMask |= 0x10u;
}

// FUNCTION: DRIVER 0x0086AF80
void VehicleDynamicsSnapshot::SetInitialSpeed(float speed) {
    m_initialSpeed = speed;
    m_validMask |= 0x20u;
}

// FUNCTION: DRIVER 0x0086AFA0
void VehicleDynamicsSnapshot::SetEngineRpm(float rpm) {
    m_engineRpm = rpm;
    m_validMask |= 0x40u;
}

// FUNCTION: DRIVER 0x0086AFC0
void VehicleDynamicsSnapshot::SetSmoothedLoad(float smoothedLoad) {
    m_smoothedLoad = smoothedLoad;
    m_validMask |= 0x80u;
}

// FUNCTION: DRIVER 0x0086AFE0
void VehicleDynamicsSnapshot::SetGearIndex(int32_t gear) {
    m_gearIndex = gear;
    m_validMask |= 0x100u;
}

// FUNCTION: DRIVER 0x0086B000
void VehicleDynamicsSnapshot::SetThrottleInput(float throttle) {
    m_throttleInput = throttle;
    m_validMask |= 0x200u;
}

// FUNCTION: DRIVER 0x0086B020
void VehicleDynamicsSnapshot::SetBrakeInput(float brake) {
    m_brakeInput = brake;
    m_validMask |= 0x400u;
}

// FUNCTION: DRIVER 0x0086B040
void VehicleDynamicsSnapshot::SetHandbrakeFlag(bool8_t active) {
    m_handbrakeActive = active;
    m_validMask |= 0x800u;
}

// FUNCTION: DRIVER 0x0086B060
void VehicleDynamicsSnapshot::SetBoostStateFlag(bool8_t active) {
    m_boostStateActive = active;
    m_validMask |= 0x1000u;
}

// FUNCTION: DRIVER 0x0086B080
void VehicleDynamicsSnapshot::SetHornSirenInputFlag(bool8_t active) {
    m_hornSirenButton = active;
    m_validMask |= 0x2000u;
}

// FUNCTION: DRIVER 0x0086B1C0
void VehicleDynamicsSnapshot::SetRotationFromMat44(const Mat44f *mat) {
    Mat34f rot;
    rot.row0 = mat->row0;
    rot.row1 = mat->row1;
    rot.row2 = mat->row2;
    m_rotation3x4 = rot;
    m_validMask |= 0x2u;
}

// =========================================================================
// Imposters Lua Binding Helper (TU-13)
// =========================================================================

// FUNCTION: DRIVER 0x00641540
int32_t __cdecl Imposters_ParseSystemIndex(const char *systemName) {
    if (strcmp(systemName, "main") == 0) {
        return 0;
    }
    return strcmp(systemName, "second") == 0 ? 1 : 0;
}

// FUNCTION: DRIVER 0x005A56A0
void **__cdecl Std_FindPtr(void **first, void **last, void *const *value) {
    while (first != last && *first != *value) ++first;
    return first;
}

// FUNCTION: DRIVER 0x0086B0A0
Vec4f VehicleDynamicsSnapshot::GetPosition() const {
    return m_position;
}

// FUNCTION: DRIVER 0x0086B0C0
Mat34f *VehicleDynamicsSnapshot::GetRotationMatrix(Mat34f *out) const {
    *out = m_rotation3x4;
    return out;
}

// FUNCTION: DRIVER 0x00868F90
void AsyncSpoolTaskQueue::PruneCompleted() {
    AsyncSpoolTaskNode *it = m_queue.sentinel.next;
    while (static_cast<void *>(it) != &m_queue.sentinel) {
        void *obj = it->value.m_taskObj;
        if (!obj) obj = it->value.m_callbackObj;
        if (static_cast<AsyncSpoolCompletion *>(obj)->IsDone()) {
            AsyncSpoolTaskNode *prev = it->prev;
            AsyncSpoolTaskNode *next = it->next;
            prev->next = next;
            next->prev = prev;
            it->prev = static_cast<AsyncSpoolTaskNode *>(m_queue.pool_free_head);
            ++m_queue.free_count;
            --m_queue.active_count;
            m_queue.pool_free_head = it;
            it = next;
        } else {
            it = it->next;
        }
    }
}

// FUNCTION: DRIVER 0x00599000
void AsyncSpoolJobManager::ReturnJobToIdle(void *job) {
    IntrusivePtrList16::Node *node = idle_job_list.freeHead;
    if (idle_job_list.freeCount) {
        IntrusivePtrList16::Node *nextFree = node->nextFree;
        if (&node->value) node->value = job;
        --idle_job_list.freeCount;
        idle_job_list.freeHead = nextFree;
    } else {
        if (&node->value) node->value = job;
        ++idle_job_list.freeHead;
    }
    ++idle_job_list.activeCount;
    node->prev = idle_job_list.sentinel.prev;
    node->next = &idle_job_list.sentinel;
    idle_job_list.sentinel.prev->next = node;
    idle_job_list.sentinel.prev = node;
}

// FUNCTION: DRIVER 0x0086B120
float VehicleDynamicsSnapshot::GetSteerInput() const {
    return m_steerInput;
}

// FUNCTION: DRIVER 0x0086B130
float VehicleDynamicsSnapshot::GetInitialSpeed() const {
    return m_initialSpeed;
}

// FUNCTION: DRIVER 0x0086B140
float VehicleDynamicsSnapshot::GetEngineRpm() const {
    return m_engineRpm;
}

// FUNCTION: DRIVER 0x0086B150
float VehicleDynamicsSnapshot::GetSmoothedLoad() const {
    return m_smoothedLoad;
}

// FUNCTION: DRIVER 0x0086B160
int32_t VehicleDynamicsSnapshot::GetGearIndex() const {
    return m_gearIndex;
}

// FUNCTION: DRIVER 0x0086B170
float VehicleDynamicsSnapshot::GetThrottleInput() const {
    return m_throttleInput;
}

// FUNCTION: DRIVER 0x0086B180
float VehicleDynamicsSnapshot::GetBrakeInput() const {
    return m_brakeInput;
}

// FUNCTION: DRIVER 0x0086B190
bool8_t VehicleDynamicsSnapshot::GetHandbrakeFlag() const {
    return m_handbrakeActive;
}

// FUNCTION: DRIVER 0x0086B1A0
bool8_t VehicleDynamicsSnapshot::GetBoostStateFlag() const {
    return m_boostStateActive;
}

// FUNCTION: DRIVER 0x0086B1B0
bool8_t VehicleDynamicsSnapshot::GetHornSirenInputFlag() const {
    return m_hornSirenButton;
}

#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement, _InterlockedDecrement)
volatile long g_AsyncSpoolPendingCount = 0; // 0x0144749C

// FUNCTION: DRIVER 0x0085A930 SIZE 0xF
void __cdecl AsyncSpoolJobManager_IncrementPendingCount() {
    _InterlockedIncrement(&g_AsyncSpoolPendingCount);
}

// FUNCTION: DRIVER 0x0085A940 SIZE 0xD
void __cdecl AsyncSpoolJobManager_DecrementPendingCount() {
    _InterlockedDecrement(&g_AsyncSpoolPendingCount);
}

// FUNCTION: DRIVER 0x0085A950 SIZE 0xC
int32_t __cdecl AsyncSpoolJobManager_GetPendingCount() {
    return _InterlockedExchangeAdd(&g_AsyncSpoolPendingCount, 0);
}
