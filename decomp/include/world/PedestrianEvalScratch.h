#ifndef DSF_WORLD_PEDESTRIANEVALSCRATCH_H
#define DSF_WORLD_PEDESTRIANEVALSCRATCH_H

#include "common/dsf_base.h"

struct PedestrianEventId {
    uint32_t value;

    PedestrianEventId &operator=(const PedestrianEventId &rhs) {
        if (this != &rhs)
            value = rhs.value;
        return *this;
    }
};

struct PedestrianEvalScratch {
    Vec4f pos;
    Vec4f dir;
    Vec4f right;
    Vec4f steer;
    float turnAngle;
    PedestrianEventId eventHash;
    PedestrianEventId stateHash;
    int32_t collidedLayer;

    PedestrianEvalScratch *Reset();
};

DSF_LAYOUT_ASSERT(sizeof(PedestrianEventId) == 4, pedestrian_id_size);
DSF_LAYOUT_ASSERT(offsetof(PedestrianEvalScratch, pos) == 0x0, PedestrianEvalScratch_pos);
DSF_LAYOUT_ASSERT(offsetof(PedestrianEvalScratch, dir) == 0x10, PedestrianEvalScratch_dir);
DSF_LAYOUT_ASSERT(offsetof(PedestrianEvalScratch, right) == 0x20, PedestrianEvalScratch_right);
DSF_LAYOUT_ASSERT(offsetof(PedestrianEvalScratch, steer) == 0x30, PedestrianEvalScratch_steer);
DSF_LAYOUT_ASSERT(offsetof(PedestrianEvalScratch, turnAngle) == 0x40, PedestrianEvalScratch_turnAngle);
DSF_LAYOUT_ASSERT(offsetof(PedestrianEvalScratch, eventHash) == 0x44, PedestrianEvalScratch_eventHash);
DSF_LAYOUT_ASSERT(offsetof(PedestrianEvalScratch, stateHash) == 0x48, PedestrianEvalScratch_stateHash);
DSF_LAYOUT_ASSERT(offsetof(PedestrianEvalScratch, collidedLayer) == 0x4C, PedestrianEvalScratch_collidedLayer);

#endif
