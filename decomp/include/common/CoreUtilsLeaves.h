#ifndef DSF_COREUTILSLEAVES_H
#define DSF_COREUTILSLEAVES_H

#include "common/dsf_base.h"
#include "common/ClassFactoryHandle.h"
#include "common/LaggedFibRng.h"
#include "common/Mat34f.h"
#include "common/Vec3f.h"

// =========================================================================
// AnimGraph Normalized Time Interpolation (TU-26)
// =========================================================================

// 0x008613E0
float __cdecl AnimGraph_InterpolateNormTime(
    float prevTime, float curTime, float alpha, bool8_t isNonLooping);

// =========================================================================
// WinMain Wide Argv Helper (TU-26)
// =========================================================================

// 0x008651A0 (AOT 54 B, true PE 60 B = 0x3C)
int32_t __cdecl WinMain_SumWideArgvLengths(wchar_t **begin, wchar_t **end, int32_t initSum);

// =========================================================================
// Vec3 / Vec4 Conversion Helper (TU-26)
// =========================================================================

// 0x00866780
void __cdecl Vec3_CopyFromVec4(Vec3f *dstVec3, const Vec4f *srcVec4);

// =========================================================================
// AsyncSpoolTaskQueue (TU-26) - 100-node FixedPoolList of 12-byte task entries
// =========================================================================

struct AsyncSpoolTaskEntry {
    void    *m_taskObj;     // +0x00 (node +0x08)
    void    *m_callbackObj; // +0x04 (node +0x0C)
    int32_t  m_mode;        // +0x08 (node +0x10)
};

DSF_LAYOUT_ASSERT(offsetof(AsyncSpoolTaskEntry, m_taskObj) == 0x00, spool_entry_task);
DSF_LAYOUT_ASSERT(offsetof(AsyncSpoolTaskEntry, m_callbackObj) == 0x04, spool_entry_cb);
DSF_LAYOUT_ASSERT(offsetof(AsyncSpoolTaskEntry, m_mode) == 0x08, spool_entry_mode);
DSF_LAYOUT_ASSERT(sizeof(AsyncSpoolTaskEntry) == 0x0C, spool_entry_size);

typedef IntrusiveNode<AsyncSpoolTaskEntry> AsyncSpoolTaskNode;

DSF_LAYOUT_ASSERT(offsetof(AsyncSpoolTaskNode, prev) == 0x00, spool_node_prev);
DSF_LAYOUT_ASSERT(offsetof(AsyncSpoolTaskNode, next) == 0x04, spool_node_next);
DSF_LAYOUT_ASSERT(offsetof(AsyncSpoolTaskNode, value) == 0x08, spool_node_value);
DSF_LAYOUT_ASSERT(sizeof(AsyncSpoolTaskNode) == 0x14, spool_node_size);

struct AsyncSpoolObjPtr {
    void *m_ptr;
};

DSF_LAYOUT_ASSERT(sizeof(AsyncSpoolObjPtr) == 0x04, spool_obj_ptr_size);

struct AsyncSpoolCompletion {
    virtual void Reserved00() = 0;
    virtual void Reserved04() = 0;
    virtual bool8_t IsDone() = 0;
};

class AsyncSpoolTaskQueue {
public:
    FixedPoolList<AsyncSpoolTaskEntry, 100> m_queue; // +0x000..+0x7E3

    void PruneCompleted();
    void CancelByTaskObj(AsyncSpoolObjPtr taskObj);         // 0x00869090
    void CancelByCallbackObj(AsyncSpoolObjPtr callbackObj); // 0x008690E0
};

DSF_LAYOUT_ASSERT(offsetof(AsyncSpoolTaskQueue, m_queue) == 0x000, spool_queue_member);
DSF_LAYOUT_ASSERT(sizeof(AsyncSpoolTaskQueue) == 0x7E4, spool_queue_size);

// =========================================================================
// ViewportManager (TU-26) - 8-slot FixedArray of viewport hit-test rectangles
// =========================================================================

struct ViewportRect {
    float m_width;  // +0x00
    float m_height; // +0x04
    float m_x;      // +0x08
    float m_y;      // +0x0C
};

DSF_LAYOUT_ASSERT(offsetof(ViewportRect, m_width) == 0x00, vp_rect_w);
DSF_LAYOUT_ASSERT(offsetof(ViewportRect, m_height) == 0x04, vp_rect_h);
DSF_LAYOUT_ASSERT(offsetof(ViewportRect, m_x) == 0x08, vp_rect_x);
DSF_LAYOUT_ASSERT(offsetof(ViewportRect, m_y) == 0x0C, vp_rect_y);
DSF_LAYOUT_ASSERT(sizeof(ViewportRect) == 0x10, vp_rect_size);

struct ViewportList8Iter {
    ViewportRect **m_ptr;

    __forceinline ViewportList8Iter() {}
    __forceinline ViewportList8Iter(ViewportRect **p) : m_ptr(p) {}
    __forceinline ViewportList8Iter(const ViewportList8Iter &o) : m_ptr(o.m_ptr) {}
    __forceinline ViewportRect *operator*() const { return *m_ptr; }
    __forceinline ViewportList8Iter &operator++() { ++m_ptr; return *this; }
    __forceinline ViewportList8Iter operator++(int) { ViewportList8Iter tmp(*this); ++m_ptr; return tmp; }
    __forceinline bool operator!=(const ViewportList8Iter &o) const { return m_ptr != o.m_ptr; }
};

struct ViewportList8 {
    ViewportRect *m_data[8]; // +0x00..+0x1F
    uint32_t      m_count;   // +0x20

    __forceinline ViewportList8Iter Begin() { return ViewportList8Iter(m_data); }
    __forceinline ViewportList8Iter End() { return ViewportList8Iter(m_data + m_count); }
    __forceinline void PushBack(ViewportRect *vp) {
        ViewportRect **slot = m_data + m_count;
        if (slot != 0) {
            *slot = vp;
        }
        ++m_count;
    }
};

DSF_LAYOUT_ASSERT(offsetof(ViewportList8, m_data) == 0x00, vp_list_data);
DSF_LAYOUT_ASSERT(offsetof(ViewportList8, m_count) == 0x20, vp_list_count);
DSF_LAYOUT_ASSERT(sizeof(ViewportList8) == 0x24, vp_list_size);

class ViewportManager {
public:
    uint32_t      m_header;    // +0x00
    ViewportList8 m_viewports; // +0x04..+0x27

    void FindContainingViewports(ViewportList8 *outList, float screenX, float screenY); // 0x008694A0
};

DSF_LAYOUT_ASSERT(offsetof(ViewportManager, m_header) == 0x00, vp_mgr_header);
DSF_LAYOUT_ASSERT(offsetof(ViewportManager, m_viewports) == 0x04, vp_mgr_viewports);
DSF_LAYOUT_ASSERT(sizeof(ViewportManager) == 0x28, vp_mgr_size);

// =========================================================================
// ObjectPoolSpecTable & CreatorTable (TU-26 ClassFactory)
// =========================================================================

struct ObjectPoolSpecEntry {
    uint32_t m_classSize;      // +0x00
    uint32_t m_classAlign;     // +0x04
    uint32_t m_poolId;         // +0x08
    uint32_t m_duplicateCount; // +0x0C
};

DSF_LAYOUT_ASSERT(offsetof(ObjectPoolSpecEntry, m_classSize) == 0x00, spec_entry_size_field);
DSF_LAYOUT_ASSERT(offsetof(ObjectPoolSpecEntry, m_classAlign) == 0x04, spec_entry_align);
DSF_LAYOUT_ASSERT(offsetof(ObjectPoolSpecEntry, m_poolId) == 0x08, spec_entry_pool_id);
DSF_LAYOUT_ASSERT(offsetof(ObjectPoolSpecEntry, m_duplicateCount) == 0x0C, spec_entry_dup_count);
DSF_LAYOUT_ASSERT(sizeof(ObjectPoolSpecEntry) == 0x10, spec_entry_sizeof);

struct ObjectPoolSpecPtr {
    ObjectPoolSpecEntry *m_ptr;
};

DSF_LAYOUT_ASSERT(sizeof(ObjectPoolSpecPtr) == 0x04, spec_ptr_size);

struct ObjectPoolSpecIter {
    ObjectPoolSpecEntry *m_ptr;

    ObjectPoolSpecIter() {}
    ObjectPoolSpecIter(ObjectPoolSpecEntry *p) : m_ptr(p) {}
    ObjectPoolSpecIter(const ObjectPoolSpecIter &o) : m_ptr(o.m_ptr) {}
};

DSF_LAYOUT_ASSERT(sizeof(ObjectPoolSpecIter) == 0x04, spec_iter_size);

struct ObjectPoolSpecTable {
    ObjectPoolSpecEntry m_entries[192]; // +0x000..+0xBFF
    uint32_t            m_count;        // +0xC00

    // 0x00869A90
    ObjectPoolSpecIter InsertAt(ObjectPoolSpecIter pos, const ObjectPoolSpecEntry *entry);
};

DSF_LAYOUT_ASSERT(offsetof(ObjectPoolSpecTable, m_entries) == 0x000, spec_table_entries);
DSF_LAYOUT_ASSERT(offsetof(ObjectPoolSpecTable, m_count) == 0xC00, spec_table_count);
DSF_LAYOUT_ASSERT(sizeof(ObjectPoolSpecTable) == 0xC04, spec_table_size);

// 0x00869B90 (AOT 76 B, true PE 79 B = 0x4F)
ObjectPoolSpecPtr __cdecl ObjectPoolSpecTable_LowerBoundByPoolId(
    ObjectPoolSpecPtr first, ObjectPoolSpecPtr last, const ObjectPoolSpecEntry *key);

// 0x00869BE0 (AOT 76 B, true PE 79 B = 0x4F)
ObjectPoolSpecPtr __cdecl ObjectPoolSpecTable_UpperBoundByPoolId(
    ObjectPoolSpecPtr first, ObjectPoolSpecPtr last, const ObjectPoolSpecEntry *key);

// 0x00869C30
ObjectPoolSpecPtr __cdecl ObjectPoolSpecTable_LowerBoundByTuple(
    ObjectPoolSpecPtr first, ObjectPoolSpecPtr last, const ObjectPoolSpecEntry *key);

// 0x00869CB0
ObjectPoolSpecPtr __cdecl ObjectPoolSpecTable_UpperBoundByTuple(
    ObjectPoolSpecPtr first, ObjectPoolSpecPtr last, const ObjectPoolSpecEntry *key);

// 0x0086A280
typedef ClassFactoryHandle (__cdecl *ClassCreator)();
struct ClassCreatorTable { ClassCreator entries[0x112]; };
DSF_LAYOUT_ASSERT(sizeof(ClassCreatorTable) == 0x448, creator_table_size);
DSF_LAYOUT_ASSERT(offsetof(ClassCreatorTable, entries) == 0, creator_table_entries);
void __cdecl CreatorTable_SetSlot(ClassCreatorTable *table, ClassCreator creatorFn, uint32_t index);
ClassFactoryHandle __cdecl CreatorTable_InvokeSlot(ClassCreatorTable *table, uint32_t index);

// =========================================================================
// VehicleDynamicsSnapshot (TU-26 FactoryInputPhys)
// =========================================================================


class VehicleDynamicsSnapshot {
public:
    float GetSteerInput() const;
    float GetInitialSpeed() const;
    float GetEngineRpm() const;
    float GetSmoothedLoad() const;
    int32_t GetGearIndex() const;
    float GetThrottleInput() const;
    float GetBrakeInput() const;
    bool8_t GetHandbrakeFlag() const;
    bool8_t GetBoostStateFlag() const;
    bool8_t GetHornSirenInputFlag() const;

    Vec4f    m_position;         // +0x00 (valid_mask bit 0)
    Mat34f   m_rotation3x4;      // +0x10 (valid_mask bit 1)
    Vec4f    m_linearVelocity;   // +0x40 (valid_mask bit 2)
    Vec4f    m_angularVelocity;  // +0x50 (valid_mask bit 3)
    float    m_steerInput;       // +0x60 (valid_mask bit 4)
    float    m_initialSpeed;     // +0x64 (valid_mask bit 5)
    float    m_engineRpm;        // +0x68 (valid_mask bit 6)
    float    m_smoothedLoad;     // +0x6C (valid_mask bit 7)
    int32_t  m_gearIndex;        // +0x70 (valid_mask bit 8)
    float    m_throttleInput;    // +0x74 (valid_mask bit 9)
    float    m_brakeInput;       // +0x78 (valid_mask bit 10)
    bool8_t  m_handbrakeActive;  // +0x7C (valid_mask bit 11)
    bool8_t  m_boostStateActive; // +0x7D (valid_mask bit 12)
    bool8_t  m_hornSirenButton;  // +0x7E (valid_mask bit 13)
    uint8_t  m_pad_7F;           // +0x7F
    uint32_t m_validMask;        // +0x80

    Vec4f GetPosition() const;
    Mat34f *GetRotationMatrix(Mat34f *out) const;
    void SetPosition(const Vec4f *pos);           // 0x0086AEB0
    void SetRotationMatrix(const Mat34f *rot3x4); // 0x0086AEE0
    void SetLinearVelocity(const Vec4f *vel);     // 0x0086AF00
    void SetAngularVelocity(const Vec4f *angVel); // 0x0086AF30
    void SetSteerInput(float steer);              // 0x0086AF60
    void SetInitialSpeed(float speed);            // 0x0086AF80
    void SetEngineRpm(float rpm);                 // 0x0086AFA0
    void SetSmoothedLoad(float smoothedLoad);     // 0x0086AFC0
    void SetGearIndex(int32_t gear);              // 0x0086AFE0
    void SetThrottleInput(float throttle);        // 0x0086B000
    void SetBrakeInput(float brake);              // 0x0086B020
    void SetHandbrakeFlag(bool8_t active);        // 0x0086B040
    void SetBoostStateFlag(bool8_t active);       // 0x0086B060
    void SetHornSirenInputFlag(bool8_t active);   // 0x0086B080
    void SetRotationFromMat44(const Mat44f *mat); // 0x0086B1C0
};

DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_position) == 0x00, vds_position);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_rotation3x4) == 0x10, vds_rotation);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_linearVelocity) == 0x40, vds_lin_vel);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_angularVelocity) == 0x50, vds_ang_vel);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_steerInput) == 0x60, vds_steer);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_initialSpeed) == 0x64, vds_init_speed);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_engineRpm) == 0x68, vds_rpm);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_smoothedLoad) == 0x6C, vds_smoothed_load);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_gearIndex) == 0x70, vds_gear);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_throttleInput) == 0x74, vds_throttle);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_brakeInput) == 0x78, vds_brake);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_handbrakeActive) == 0x7C, vds_handbrake);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_boostStateActive) == 0x7D, vds_boost);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_hornSirenButton) == 0x7E, vds_horn);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_validMask) == 0x80, vds_valid_mask);
DSF_LAYOUT_ASSERT(sizeof(VehicleDynamicsSnapshot) == 0x84, vds_size);

// =========================================================================
// Imposters Lua Binding Helper (TU-13 ImpostersReflection)
// =========================================================================

// 0x00641540
int32_t __cdecl Imposters_ParseSystemIndex(const char *systemName);

#include "common/PoolListLink.h"

struct IntrusivePtrList16 {
    typedef dsf::PoolListNode<void *> Node;
    typedef dsf::PoolListLink<void *> Link;

    Node *freeHead;
    uint32_t freeCount;
    uint32_t activeCount;
    Node idleJobs[16];
    Link sentinel;

};

struct AsyncSpoolJobManager {
    uint8_t pad00[0x208];
    IntrusivePtrList16 idle_job_list;

    void ReturnJobToIdle(void *job);
};

DSF_LAYOUT_ASSERT(offsetof(IntrusivePtrList16, freeHead) == 0x0, IntrusivePtrList16_freeHead);
DSF_LAYOUT_ASSERT(offsetof(IntrusivePtrList16, freeCount) == 0x4, IntrusivePtrList16_freeCount);
DSF_LAYOUT_ASSERT(offsetof(IntrusivePtrList16, activeCount) == 0x8, IntrusivePtrList16_activeCount);
DSF_LAYOUT_ASSERT(offsetof(IntrusivePtrList16, idleJobs) == 0xC, IntrusivePtrList16_idleJobs);
DSF_LAYOUT_ASSERT(offsetof(IntrusivePtrList16, sentinel) == 0xCC, IntrusivePtrList16_sentinel);
DSF_LAYOUT_ASSERT(sizeof(IntrusivePtrList16) == 0xD4, idle_job_pool_size);
DSF_LAYOUT_ASSERT(offsetof(AsyncSpoolJobManager, idle_job_list) == 0x208, AsyncSpoolJobManager_idle_job_list);

void __cdecl AsyncSpoolJobManager_IncrementPendingCount();

void __cdecl AsyncSpoolJobManager_DecrementPendingCount();

int32_t __cdecl AsyncSpoolJobManager_GetPendingCount();

#endif // DSF_COREUTILSLEAVES_H
