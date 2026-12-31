#ifndef DSF_RENDER_SHIFTBUILDSCHEDULER_H
#define DSF_RENDER_SHIFTBUILDSCHEDULER_H

#include "common/dsf_base.h"

struct ShiftBuildRecord {
    uint32_t unknown00;
    uint32_t viewport;
    Mat44f viewProjection;
    Mat44f cameraWorld;
    bool8_t extra;
    uint8_t pad89[7];
    uint32_t direction;
    uint8_t pad94[4];
    bool8_t flags[4];
    uint8_t pad9C[0x2950 - 0x9C];
};

struct ShiftBuildScheduler {
    uint8_t pad00[0x10];
    ShiftBuildRecord records[40];
    uint8_t reserved[0x2300];
    int32_t cursor;

    void StoreActiveRenderConfig(uint32_t direction, Mat44f viewProjection, Mat44f cameraWorld,
                                 bool8_t flagA, bool8_t dirty, bool8_t flagB, uint32_t viewport,
                                 bool8_t flagC, bool8_t extra);
};

DSF_LAYOUT_ASSERT(sizeof(ShiftBuildRecord) == 0x2950, shift_record_stride);
DSF_LAYOUT_ASSERT(offsetof(ShiftBuildRecord, viewport) == 0x4, ShiftBuildRecord_viewport);
DSF_LAYOUT_ASSERT(offsetof(ShiftBuildRecord, viewProjection) == 0x8, ShiftBuildRecord_viewProjection);
DSF_LAYOUT_ASSERT(offsetof(ShiftBuildRecord, cameraWorld) == 0x48, ShiftBuildRecord_cameraWorld);
DSF_LAYOUT_ASSERT(offsetof(ShiftBuildRecord, extra) == 0x88, ShiftBuildRecord_extra);
DSF_LAYOUT_ASSERT(offsetof(ShiftBuildRecord, direction) == 0x90, ShiftBuildRecord_direction);
DSF_LAYOUT_ASSERT(offsetof(ShiftBuildRecord, flags) == 0x98, ShiftBuildRecord_flags);
DSF_LAYOUT_ASSERT(offsetof(ShiftBuildScheduler, records) == 0x10, ShiftBuildScheduler_records);
DSF_LAYOUT_ASSERT(offsetof(ShiftBuildScheduler, cursor) == 0x69790, ShiftBuildScheduler_cursor);

#endif
