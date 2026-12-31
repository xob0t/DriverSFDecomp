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

class OutdoorCharacter {
public:
    CharacterBase m_base;
    uint8_t m_pad32C[0x18];
    uint32_t m_stateFlags;
    uint8_t m_pad348[8];
    OutdoorCharUpdateSlot *m_schedulerTask;

    OutdoorCharacter();
    ~OutdoorCharacter();
    CharacterBase *GetBase();
    void SetStateFlags(uint32_t mask, bool enabled);
};

class AnimClipHandle;

class CutsceneCharacter {
public:
    CharacterBase m_base;
    void *m_archetype;
    uint32_t m_spawnParam;
    CutsceneCharUpdateSlot *m_schedulerTask;
    AnimClipHandle *m_currentClip;
    AnimClipHandle *m_previousClip;
    float m_currentTime;
    float m_previousTime;
    float m_savedTime;
    float m_blendDuration;
    bool8_t m_visible;
    bool8_t m_hidden;

    CutsceneCharacter();
    ~CutsceneCharacter();
    CharacterBase *GetBase();
};

DSF_LAYOUT_ASSERT(offsetof(OutdoorCharacter, m_base) == 0, outdoor_base);
DSF_LAYOUT_ASSERT(offsetof(OutdoorCharacter, m_stateFlags) == 0x344, outdoor_state_flags);
DSF_LAYOUT_ASSERT(offsetof(OutdoorCharacter, m_schedulerTask) == 0x350, outdoor_task);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacter, m_archetype) == 0x32C, cutscene_archetype);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacter, m_schedulerTask) == 0x334, cutscene_task);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacter, m_currentClip) == 0x338, cutscene_clip);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacter, m_previousClip) == 0x33C, cutscene_prev_clip);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacter, m_currentTime) == 0x340, cutscene_time);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacter, m_previousTime) == 0x344, cutscene_prev_time);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacter, m_savedTime) == 0x348, cutscene_saved_time);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacter, m_blendDuration) == 0x34C, cutscene_blend);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacter, m_visible) == 0x350, cutscene_visible);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacter, m_hidden) == 0x351, cutscene_hidden);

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
