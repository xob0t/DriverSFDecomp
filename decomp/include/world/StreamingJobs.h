#ifndef DSF_STREAMING_JOBS_H
#define DSF_STREAMING_JOBS_H

#include "common/dsf_base.h"

class IShiftGridModel {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot08() = 0;
    virtual void VSlot0C() = 0;
    virtual void Release() = 0;
    virtual void VSlot14() = 0;
    virtual void VSlot18() = 0;
    virtual void VSlot1C() = 0;
    virtual void VSlot20() = 0;
    virtual bool IsReady() = 0;
};

struct ShiftGridCell;

class ShiftGridTask {
public:
    void *model;                                // +0x00
    uint32_t state;                             // +0x04
    int32_t task_type;                          // +0x08
    uint32_t unknown_0c;                        // +0x0C
    void *owner;                                // +0x10
    uint32_t tag;                               // +0x14
    uint8_t is_destroyed;                       // +0x18
    uint8_t pending_release;                    // +0x19
    uint8_t supports_soft_release;              // +0x1A
    uint8_t opaque_1B[0x1];                     // +0x1B

    ShiftGridTask(int32_t type, void *modelArg, void *ownerArg, uint32_t tagArg, uint8_t flag);
    uint32_t MarkDestroyed();
    bool PollReleaseNoRemove();
    bool PollRelease();
    bool Start(uint32_t cellResourceId);
    void RequestRelease(uint8_t forceHardRelease);
};

DSF_LAYOUT_ASSERT(offsetof(ShiftGridTask, unknown_0c) == 0xC, ShiftGridTask_unknown_0c);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridTask, owner) == 0x10, ShiftGridTask_owner);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridTask, tag) == 0x14, ShiftGridTask_tag);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridTask, model) == 0x00, ShiftGridTask_model);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridTask, state) == 0x04, ShiftGridTask_state);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridTask, task_type) == 0x08, ShiftGridTask_task_type);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridTask, is_destroyed) == 0x18, ShiftGridTask_is_destroyed);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridTask, pending_release) == 0x19, ShiftGridTask_pending_release);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridTask, supports_soft_release) == 0x1A, ShiftGridTask_supports_soft_release);
DSF_LAYOUT_ASSERT(sizeof(ShiftGridTask) == 0x1C, ShiftGridTask_size);

class ShiftGridJob {
public:
    ShiftGridTask *task;                        // +0x00
    uint32_t channel_index;                     // +0x04
    void *assigned_cell;                        // +0x08
    uint8_t is_releasing;                       // +0x0C
    uint8_t load_failed;                        // +0x0D
    uint8_t callback_registered;                // +0x0E
    uint8_t opaque_0F[0x1];                     // +0x0F

    ShiftGridJob();
    bool IsAvailable();
    void UpdateCallbackState();
    void AssignCell(ShiftGridCell *cell);
    void Release(uint8_t force);
};

DSF_LAYOUT_ASSERT(offsetof(ShiftGridJob, task) == 0x00, ShiftGridJob_task);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridJob, channel_index) == 0x04, ShiftGridJob_channel_index);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridJob, assigned_cell) == 0x08, ShiftGridJob_assigned_cell);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridJob, is_releasing) == 0x0C, ShiftGridJob_is_releasing);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridJob, load_failed) == 0x0D, ShiftGridJob_load_failed);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridJob, callback_registered) == 0x0E, ShiftGridJob_callback_registered);
DSF_LAYOUT_ASSERT(sizeof(ShiftGridJob) == 0x10, ShiftGridJob_size);

#endif
