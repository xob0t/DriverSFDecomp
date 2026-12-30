#ifndef DSF_VEHICLE_RENDER_DAMAGE_COMPONENT_H
#define DSF_VEHICLE_RENDER_DAMAGE_COMPONENT_H

#include "vehicle/VehicleDeformSnapshot.h"

class VehicleSpec;

struct VehicleDamageVariant {
    uint8_t m_pad_00[0x2C];
    uint32_t m_defaultMask;
};

// The wire record ends at the last deformation byte. Do not copy tail padding.
#pragma pack(push, 1)
struct VehicleDamageStatePayload {
    uint64_t attached;
    uint64_t ajar;
    uint64_t detached;
    float zones[4];
    float overall;
    uint8_t deform[sizeof(VehicleDeformSnapshot)];
};

#pragma pack(pop)
DSF_LAYOUT_ASSERT(sizeof(VehicleDamageStatePayload) == 0x95, damage_payload_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleDamageStatePayload, attached) == 0, damage_payload_attached);
DSF_LAYOUT_ASSERT(offsetof(VehicleDamageStatePayload, ajar) == 8, damage_payload_ajar);
DSF_LAYOUT_ASSERT(offsetof(VehicleDamageStatePayload, detached) == 0x10, damage_payload_detached);
DSF_LAYOUT_ASSERT(offsetof(VehicleDamageStatePayload, zones) == 0x18, damage_payload_zones);
DSF_LAYOUT_ASSERT(offsetof(VehicleDamageStatePayload, overall) == 0x28, damage_payload_overall);
DSF_LAYOUT_ASSERT(offsetof(VehicleDamageStatePayload, deform) == 0x2C, damage_payload_deform);

class VehicleRenderDamageComponent {
public:
    uint64_t m_attachedPartMask;
    uint64_t m_ajarPartMask;
    uint64_t m_detachedPartMask;
    float m_zoneDamage[4];
    float m_overallDamage;
    const VehicleDamageVariant *m_modelVariantMeta;
    VehicleDeformSnapshot m_deformSnapshot;
    uint8_t m_variantIndex;

    void Init(VehicleSpec *spec, uint8_t colourIndex);
    void SetPartState(int32_t partIndex, int32_t state);
    void Reset();
    bool HasAnyVisualDamage() const;
    void SerializeState(VehicleDamageStatePayload *out) const;
    void DeserializeState(const VehicleDamageStatePayload *in);
};

DSF_LAYOUT_ASSERT(sizeof(VehicleDamageVariant) == 0x30, damage_variant_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleDamageVariant, m_defaultMask) == 0x2C, damage_variant_default);
DSF_LAYOUT_ASSERT(offsetof(VehicleRenderDamageComponent, m_attachedPartMask) == 0, damage_attached);
DSF_LAYOUT_ASSERT(offsetof(VehicleRenderDamageComponent, m_ajarPartMask) == 8, damage_ajar);
DSF_LAYOUT_ASSERT(offsetof(VehicleRenderDamageComponent, m_detachedPartMask) == 0x10, damage_detached);
DSF_LAYOUT_ASSERT(offsetof(VehicleRenderDamageComponent, m_zoneDamage) == 0x18, damage_zones);
DSF_LAYOUT_ASSERT(offsetof(VehicleRenderDamageComponent, m_overallDamage) == 0x28, damage_overall);
DSF_LAYOUT_ASSERT(offsetof(VehicleRenderDamageComponent, m_modelVariantMeta) == 0x2C, damage_variants);
DSF_LAYOUT_ASSERT(offsetof(VehicleRenderDamageComponent, m_deformSnapshot) == 0x30, damage_deform);
DSF_LAYOUT_ASSERT(offsetof(VehicleRenderDamageComponent, m_variantIndex) == 0x99, damage_index);

#endif
