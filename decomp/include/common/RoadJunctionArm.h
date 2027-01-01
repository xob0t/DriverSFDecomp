#ifndef DSF_ROAD_JUNCTION_ARM_H
#define DSF_ROAD_JUNCTION_ARM_H

#include "common/dsf_base.h"

class RoadSegment;
struct RoadJunctionArm;
extern RoadJunctionArm *g_RoadJunctionArmTable;

struct RoadJunctionArm {
    Vec4f position;                             // +0x00
    uint8_t opaque_10[0x10];                    // +0x10
    float signal_green_duration;                // +0x20
    float signal_amber_duration;                // +0x24
    float signal_red_duration;                  // +0x28
    float signal_clearance_duration;            // +0x2C
    float signal_time_offset;                     // +0x30
    uint16_t packed_road_end_ref;               // +0x34
    uint8_t opaque_36[0xA];                     // +0x36

    void SetRoadTable(RoadSegment *roads);
    RoadSegment * GetRoadSegment();
    uint16_t GetRoadEnd();
    Vec4f GetPosition() const;
    float Green() const;
    float Amber() const;
    float Red() const;
    float Clearance() const;
    float GetSignalCycleTiming(float time, float *phase, float *cycle) const;
};

DSF_LAYOUT_ASSERT(offsetof(RoadJunctionArm, signal_time_offset) == 0x30, signal_time_offset);
DSF_LAYOUT_ASSERT(offsetof(RoadJunctionArm, position) == 0x00, RoadJunctionArm_position);
DSF_LAYOUT_ASSERT(offsetof(RoadJunctionArm, signal_green_duration) == 0x20, RoadJunctionArm_signal_green_duration);
DSF_LAYOUT_ASSERT(offsetof(RoadJunctionArm, signal_amber_duration) == 0x24, RoadJunctionArm_signal_amber_duration);
DSF_LAYOUT_ASSERT(offsetof(RoadJunctionArm, signal_red_duration) == 0x28, RoadJunctionArm_signal_red_duration);
DSF_LAYOUT_ASSERT(offsetof(RoadJunctionArm, signal_clearance_duration) == 0x2C, RoadJunctionArm_signal_clearance_duration);
DSF_LAYOUT_ASSERT(offsetof(RoadJunctionArm, packed_road_end_ref) == 0x34, RoadJunctionArm_packed_road_end_ref);
DSF_LAYOUT_ASSERT(sizeof(RoadJunctionArm) == 0x40, RoadJunctionArm_size);

#endif
