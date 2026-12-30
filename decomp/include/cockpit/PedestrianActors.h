#ifndef DSF_PEDESTRIAN_ACTORS_H
#define DSF_PEDESTRIAN_ACTORS_H

#include "common/dsf_base.h"
#include "cockpit/CockpitOccupant.h"

// Only the fields accessed by these methods are exposed.
struct Pedestrian {
    Mat44f world_matrix;
    uint8_t opaque_40[0x33C - 0x40];
    Vec4f shader_tint_color;
    OBB cull_bounds_packet;
    CharacterHeldAccessory *held_accessory;
    void *model_desc;
    uint32_t player_grid_index;
    float height_and_scale_factors[2];
    uint8_t opaque_3A0[8];
    uint8_t impostor_or_hide_flag;

    void UpdateBounds();
    void SetShaderTintColor(const Vec4f *value);
    void SetImpostorOrHideFlag(uint8_t value);
};

struct CharacterUpdateResult {
    Mat44f out_world_matrix;
    uint32_t event_hashes[8];
    uint32_t event_count;

    void PushEvent(const uint32_t *eventId);
};

class CutsceneCharacter {
public:
    CharacterBase m_base;

    CharacterBase *GetBase();
};

DSF_LAYOUT_ASSERT(offsetof(Pedestrian, shader_tint_color) == 0x33C, ped_tint);
DSF_LAYOUT_ASSERT(offsetof(Pedestrian, impostor_or_hide_flag) == 0x3A8, ped_impostor);
DSF_LAYOUT_ASSERT(offsetof(CharacterUpdateResult, event_hashes) == 0x40, update_events);
DSF_LAYOUT_ASSERT(offsetof(CharacterUpdateResult, event_count) == 0x60, update_count);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacter, m_base) == 0, cutscene_base);

DSF_LAYOUT_ASSERT(offsetof(Pedestrian, world_matrix) == 0, ped_world_matrix);
DSF_LAYOUT_ASSERT(offsetof(Pedestrian, cull_bounds_packet) == 0x34C, ped_cull_bounds_packet);

uint32_t __cdecl CharacterOccupant_RandomizeFemaleVariationMask();

struct PedestrianUpdateSlice {
    uint8_t pad00[0x10];
    uint16_t count;
    uint8_t pad12[0x419E];
};

struct PedestrianUpdateChannel {
    PedestrianUpdateSlice slices[6];

    uint8_t PickLeastLoadedSlice() const;
};

DSF_LAYOUT_ASSERT(offsetof(PedestrianUpdateSlice, count) == 0x10, ped_slice_count);
DSF_LAYOUT_ASSERT(sizeof(PedestrianUpdateSlice) == 0x41B0, ped_slice_stride);
DSF_LAYOUT_ASSERT(offsetof(PedestrianUpdateChannel, slices) == 0, ped_channel_slices);

#endif
