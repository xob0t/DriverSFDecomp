#ifndef DSF_CORE_GARAGES_H
#define DSF_CORE_GARAGES_H

#include "common/dsf_base.h"
#include "dsf_decomp.h"

struct GarageEntry {
    Vec4f   m_position;            // +0x00
    int32_t m_garageId;            // +0x10
    int32_t m_ownershipState;      // +0x14
    float   m_stayInGarageTimer;   // +0x18
    float   m_repairCooldownTimer; // +0x1C
    int32_t m_price;               // +0x20
};

class Garages {
public:
    GarageEntry  m_entries[10];            // +0x000..+0x167
    int32_t      m_garageCount;            // +0x168
    float        m_enterGarageTime;        // +0x16C
    float        m_repairCooldownDuration; // +0x170
    float        reward_time_interval;
    float        willpower_per_garage_rate;
    float        willpower_per_10pct_vehicles_rate;
    float        money_bags_mult_level1;
    float        money_bags_mult_level2;
    float        money_bags_mult_level3;
    uint8_t      m_pad_18C[0x18];
    GarageEntry *m_activeGarage;           // +0x1A4
    uint8_t      m_pad_1A8[0x18];          // +0x1A8..+0x1BF

    void SetRewards(float interval, float perGarage, float perTenPercent);
    void SetMoneyBags(float level1, float level2, float level3);
    ~Garages();
    int32_t GetCount() const;
    void ResetTimers();
    int32_t GetOwnedCount() const;
    void AddGarage(int32_t garageId, Vec4f position, int32_t price, bool owned);
    int32_t GetPriceById(int32_t garageId) const;
};
DSF_LAYOUT_ASSERT(sizeof(GarageEntry) == 0x24, GarageEntry_size);
DSF_LAYOUT_ASSERT(offsetof(GarageEntry, m_garageId) == 0x10, GarageEntry_m_garageId);
DSF_LAYOUT_ASSERT(offsetof(GarageEntry, m_ownershipState) == 0x14, GarageEntry_m_ownershipState);
DSF_LAYOUT_ASSERT(offsetof(GarageEntry, m_stayInGarageTimer) == 0x18, GarageEntry_m_stayInGarageTimer);
DSF_LAYOUT_ASSERT(offsetof(GarageEntry, m_repairCooldownTimer) == 0x1C, GarageEntry_m_repairCooldownTimer);
DSF_LAYOUT_ASSERT(offsetof(GarageEntry, m_price) == 0x20, GarageEntry_m_price);
DSF_LAYOUT_ASSERT(offsetof(Garages, m_entries) == 0x000, Garages_m_entries);
DSF_LAYOUT_ASSERT(offsetof(Garages, m_garageCount) == 0x168, Garages_m_garageCount);
DSF_LAYOUT_ASSERT(offsetof(Garages, m_repairCooldownDuration) == 0x170, Garages_m_repairCooldownDuration);
DSF_LAYOUT_ASSERT(offsetof(Garages, m_activeGarage) == 0x1A4, Garages_m_activeGarage);
DSF_LAYOUT_ASSERT(offsetof(Garages, reward_time_interval) == 0x174, Garages_reward_time_interval);
DSF_LAYOUT_ASSERT(offsetof(Garages, willpower_per_garage_rate) == 0x178, Garages_willpower_per_garage_rate);
DSF_LAYOUT_ASSERT(offsetof(Garages, willpower_per_10pct_vehicles_rate) == 0x17C, Garages_willpower_per_10pct_vehicles_rate);
DSF_LAYOUT_ASSERT(offsetof(Garages, money_bags_mult_level1) == 0x180, Garages_money_bags_mult_level1);
DSF_LAYOUT_ASSERT(offsetof(Garages, money_bags_mult_level2) == 0x184, Garages_money_bags_mult_level2);
DSF_LAYOUT_ASSERT(offsetof(Garages, money_bags_mult_level3) == 0x188, Garages_money_bags_mult_level3);

#endif
