#ifndef DSF_VEHICLE_SHADOW_INSTANCE_H
#define DSF_VEHICLE_SHADOW_INSTANCE_H
#include "common/dsf_base.h"

class GameVehicle;
struct VehicleShadowTarget;

class VehicleShadowInstance {
public:
    uint8_t              m_pad_00[0x40];
    Vec4f                m_aabbMin;           // +0x40
    Vec4f                m_aabbMax;           // +0x50
    Vec4f                m_footprintExtents;  // +0x60
    uint8_t              m_pad_70[0x10];
    uint64_t             m_atlasHandle;       // +0x80
    VehicleShadowTarget *m_heightGridTarget;  // +0x88
    GameVehicle         *m_vehicle;           // +0x8C
    uint8_t              m_pad_90[0x04];
    float                m_terrainError;      // +0x94
    float                m_zCenterOffset;     // +0x98
    float                m_minGroundY;        // +0x9C
    int8_t               m_evalCooldownTicks; // +0xA0
    bool8_t              m_flagA1;            // +0xA1
    bool8_t              m_boundsValid;       // +0xA2
    bool8_t              m_airborneOrFlipped; // +0xA3
    bool8_t              m_forceDynamicGrid;  // +0xA4
    uint8_t              m_pad_A5[3];

    ~VehicleShadowInstance();
    void Init(uint64_t atlasHandle, GameVehicle *vehicle);
};

DSF_LAYOUT_ASSERT(sizeof(VehicleShadowInstance) == 0xA8, shadow_instance_extent);
DSF_LAYOUT_ASSERT(offsetof(VehicleShadowInstance, m_atlasHandle) == 0x80, shadow_instance_atlas);
DSF_LAYOUT_ASSERT(offsetof(VehicleShadowInstance, m_vehicle) == 0x8C, shadow_instance_owner);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(VehicleShadowInstance) == 8, shadow_instance_alignment);
#endif

#endif
