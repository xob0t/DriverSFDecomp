#ifndef DSF_UI_GARAGEMANAGER_H
#define DSF_UI_GARAGEMANAGER_H

#include "common/dsf_base.h"

#include "common/IActiveLifeBehaviour.h"

struct GarageVehicleGroup;

struct GarageChallengeRecord {
    char     m_strA[16];     // +0x00
    char     m_strB[16];     // +0x10
    uint32_t m_data[8];      // +0x20
};

struct GarageVehicleGroupRecord {
    struct VehicleList {
        uint32_t m_ids[20]; // +0x00
        int32_t  m_count;   // +0x50
    };

    VehicleList m_vehicles;    // +0x00
    char     m_groupName[16];  // +0x54
    char     m_groupCode[2];   // +0x64
    uint8_t  m_pad_66[2];      // +0x66
    uint32_t m_sortOrder;      // +0x68
};

template <typename T, int Capacity>
struct GarageCollection {
    T m_entries[Capacity];
    int32_t m_count;
    GarageCollection() : m_count(0) {
        DSF_LAYOUT_ASSERT(offsetof(GarageCollection, m_count) == Capacity * sizeof(T), garage_collection_count);
    }
};

struct GarageChallengeGroup {
    GarageChallengeRecord m_entries[8];
    int32_t m_count;
};

DSF_LAYOUT_ASSERT(sizeof(GarageChallengeRecord) == 0x40, garage_challenge_record_size);
DSF_LAYOUT_ASSERT(sizeof(GarageChallengeGroup) == 0x204, garage_challenge_group_size);
DSF_LAYOUT_ASSERT(sizeof(GarageVehicleGroupRecord) == 0x6C, garage_vehicle_group_record_size);

template <int PadBytes>
struct GarageFixedVecStorage {
    uint8_t m_storage[PadBytes];
    int32_t m_count;
    GarageFixedVecStorage() : m_count(0) {}
};

class GarageManager : public IActiveLifeBehaviour {
public:
    uint8_t                       m_flag04;             // +0x0004
    uint8_t                       m_flag05;             // +0x0005
    uint8_t                       m_flag06;             // +0x0006
    uint8_t                       m_flag07;             // +0x0007
    uint8_t                       m_flag08;             // +0x0008
    uint8_t                       m_flag09;             // +0x0009
    uint8_t                       m_pad_000A[2];        // +0x000A
    uint32_t                      m_vehicleStates[305]; // +0x000C
    GarageCollection<GarageChallengeRecord, 40> m_challenges;      // +0x04D0
    GarageCollection<GarageChallengeGroup, 9> m_challengeGroups;   // +0x0ED4
    GarageCollection<GarageVehicleGroupRecord, 40> m_vehicleGroups; // +0x20FC
    GarageFixedVecStorage<0x0050> m_vec31E0;            // count at +0x3230
    uint8_t                       m_pad_3234[0x002C];   // +0x3234
    uint16_t                      m_unk3260;            // +0x3260
    uint16_t                      m_unk3262;            // +0x3262
    int32_t                       m_vehicleSortKeys[304]; // +0x3264
    uint8_t                       m_pad_3724[0x0004];     // +0x3724..+0x3727 (PC 1.04 0x006C7D90: new(0x3728))

    uint8_t GetFlag04() const;
    uint8_t GetFlag05() const;
    uint8_t GetFlag09() const;
    void SetFlag09(uint8_t value);
    uint16_t * GetWord3260();
    void ResetVehicleStates();
    uint32_t GetVehicleState(uint32_t index) const;
    int32_t GetVehicleGroupCount() const;

    uint32_t GetGroupCar(int32_t group, int32_t car) const;
    void CopyGroup(int32_t group, GarageVehicleGroupRecord *out) const;
    bool8_t CopyChallenge(GarageChallengeRecord *out, const uint32_t *index) const;
    bool8_t FindChallenge(GarageChallengeRecord *out, const uint32_t *id) const;
    bool8_t CopyGroupedChallenge(GarageChallengeRecord *out, const uint32_t *group, const uint32_t *index) const;

    GarageManager();
    virtual ~GarageManager();
    GarageManager *ScalarDeletingDtor(uint8_t flags);
    void GroupAddCar(GarageVehicleGroup &group, int32_t vehicleId);

    bool8_t IsMenuActive(uint32_t id);
    void SetMenuActive(uint32_t id, bool active);
    void SetDareProgress(uint32_t id, float progress);
    void SetHudFlagD30(bool8_t value);
};

DSF_LAYOUT_ASSERT(sizeof(GarageManager) == 0x3728, garage_manager_size);

DSF_LAYOUT_ASSERT(offsetof(GarageManager, m_vehicleStates) == 0xC, GarageManager_m_vehicleStates);
DSF_LAYOUT_ASSERT(offsetof(GarageManager, m_challenges) == 0x4D0, GarageManager_m_challenges);
DSF_LAYOUT_ASSERT(offsetof(GarageManager, m_vehicleGroups) == 0x20FC, GarageManager_m_vehicleGroups);

DSF_LAYOUT_ASSERT(offsetof(GarageManager, m_challengeGroups) == 0xED4, GarageManager_m_challengeGroups);

DSF_LAYOUT_ASSERT(sizeof(GarageVehicleGroupRecord::VehicleList) == 0x54, garage_record_list_size);
DSF_LAYOUT_ASSERT(offsetof(GarageVehicleGroupRecord::VehicleList, m_count) == 0x50, garage_record_list_count);
DSF_LAYOUT_ASSERT(offsetof(GarageChallengeRecord, m_data) == 0x20, garage_record_data);
DSF_LAYOUT_ASSERT(offsetof(GarageChallengeGroup, m_count) == 0x200, garage_group_challenge_count);
DSF_LAYOUT_ASSERT(sizeof(((GarageManager *)0)->m_challenges) == 0xA04, garage_challenges_size);
DSF_LAYOUT_ASSERT(sizeof(((GarageManager *)0)->m_challengeGroups) == 0x1228, garage_challenge_groups_size);
DSF_LAYOUT_ASSERT(sizeof(((GarageManager *)0)->m_vehicleGroups) == 0x10E4, garage_vehicle_groups_size);

DSF_LAYOUT_ASSERT(offsetof(GarageManager, m_flag04) == 0x4, GarageManager_m_flag04);
DSF_LAYOUT_ASSERT(offsetof(GarageManager, m_flag05) == 0x5, GarageManager_m_flag05);

DSF_LAYOUT_ASSERT(offsetof(GarageManager, m_flag09) == 0x9, GarageManager_m_flag09);
DSF_LAYOUT_ASSERT(offsetof(GarageManager, m_unk3260) == 0x3260, GarageManager_m_unk3260);

#endif
