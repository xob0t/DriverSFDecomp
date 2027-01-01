#ifndef DSF_CHARACTER_MANAGER_H
#define DSF_CHARACTER_MANAGER_H

#include "common/dsf_base.h"

class ReplayPedestrianClient;

class CutsceneCharacter;

class CharacterManagerSubobj {
public:
    uint8_t m_pad_00000[0x20C0];
    uint8_t player_grids[2][0x10140];
    float   m_pedDensityMultiplier; // +0x22340
    float pedestrian_density_cap;
    uint8_t m_pad_22348[5];
    bool8_t m_worldActiveFlag;
    uint8_t m_pad_2234E[0x76];
    float m_sampledZoneDensity;
    uint8_t m_pad_223C8[0x58];
    uint8_t m_pedFlag22420;         // +0x22420

    bool8_t m_pedsEnabled;          // +0x22421
    bool8_t m_pedStateFlag22422;    // +0x22422

    bool8_t GetWorldActiveFlag() const;
    uint8_t m_pad22423;
    ReplayPedestrianClient *m_replayPedestrianClient;
    uint8_t m_pad22428[8];
    void EnableFlag3();
    void DisableFlag3();
    void SetEnabled(bool8_t);
    void SetFlag4(bool8_t);
    void SetWorldActive(bool8_t);
    void SetDensity(float);

    bool8_t GetPedsEnabledFlag() const;
    bool8_t GetFreezePedsFlag() const;
    float GetPedDensityMultiplier() const;
    uint8_t GetPedFlag_22420() const;
    void SetDensityCap(float cap);
    float ScaleByEffectiveDensity(float value) const;
    float DivideByEffectiveDensity(float value) const;
    void *GetPlayerGrid(int32_t index);
};

typedef char player_grid_offset[offsetof(CharacterManagerSubobj, player_grids) == 0x20C0 ? 1 : -1];
typedef char density_cap_offset[offsetof(CharacterManagerSubobj, pedestrian_density_cap) == 0x22344 ? 1 : -1];

DSF_LAYOUT_ASSERT(offsetof(CharacterManagerSubobj, m_replayPedestrianClient) == 0x22424, ped_replay_offset);

struct PedestrianPool {
    uint16_t active_count;
    uint8_t m_pad02[6];
    uint8_t slots[600][0x3B4];
};

DSF_LAYOUT_ASSERT(sizeof(PedestrianPool) == 0x8ADE8, ped_pool_size);
DSF_LAYOUT_ASSERT(offsetof(PedestrianPool, active_count) == 0, ped_pool_count);
DSF_LAYOUT_ASSERT(offsetof(PedestrianPool, slots) == 8, ped_pool_slots);
DSF_LAYOUT_ASSERT(sizeof(CharacterManagerSubobj) == 0x22430, ped_manager_size);

struct SkinningJobInput {
    uint8_t data[0x280];
};
DSF_LAYOUT_ASSERT(sizeof(SkinningJobInput) == 0x280, skinning_job_stride);

class CharacterManager {
public:
    uint8_t m_pad00[0x758];
    PedestrianPool m_pedestrianPool;
    uint8_t m_pad8B540[0xDE5A0 - 0x8B540];
    CharacterManagerSubobj m_pedestrianManager;

    uint8_t m_pad1009D0[0x103600 - 0x1009D0];
    uint32_t m_simUpdateSliceIndex;
    uint32_t m_secondaryUpdateSliceIndex;

    uint8_t m_pad103608[8];
    uint32_t m_activeSkinningJobCount;
    uint8_t m_pad103614[12];
    SkinningJobInput m_skinningJobInputs[128];

    SkinningJobInput *GetNextSkinningJobInput();
    uint32_t GetSimUpdateSliceIndex() const;
    uint32_t GetSecondaryUpdateSliceIndex() const;
    void DespawnCutsceneCharacter(CutsceneCharacter **slot);
    CharacterManagerSubobj *GetPedestrianManager();
    uint32_t GetActivePedestrianCount() const;
};

DSF_LAYOUT_ASSERT(offsetof(CharacterManagerSubobj, m_worldActiveFlag) == 0x2234D, ped_world_active);
DSF_LAYOUT_ASSERT(offsetof(CharacterManager, m_pedestrianPool) == 0x758, ped_active_count);
DSF_LAYOUT_ASSERT(offsetof(CharacterManager, m_pedestrianManager) == 0xDE5A0, ped_manager);

DSF_LAYOUT_ASSERT(offsetof(CharacterManagerSubobj, m_sampledZoneDensity) == 0x223C4, ped_sampled_density);
DSF_LAYOUT_ASSERT(offsetof(CharacterManagerSubobj, m_pedDensityMultiplier) == 0x22340, ped_density_multiplier);

DSF_LAYOUT_ASSERT(offsetof(CharacterManager, m_simUpdateSliceIndex) == 0x103600, CharacterManager_m_simUpdateSliceIndex);
DSF_LAYOUT_ASSERT(offsetof(CharacterManager, m_secondaryUpdateSliceIndex) == 0x103604, CharacterManager_m_secondaryUpdateSliceIndex);

DSF_LAYOUT_ASSERT(offsetof(CharacterManager, m_activeSkinningJobCount) == 0x103610, CharacterManager_m_activeSkinningJobCount);
DSF_LAYOUT_ASSERT(offsetof(CharacterManager, m_skinningJobInputs) == 0x103620, CharacterManager_m_skinningJobInputs);

#endif
