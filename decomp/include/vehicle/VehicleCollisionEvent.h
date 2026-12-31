#ifndef DSF_VEHICLE_COLLISION_EVENT_H
#define DSF_VEHICLE_COLLISION_EVENT_H

#include "common/dsf_base.h"

class PhysicsVehicle;

struct ListNode {
    ListNode *prev;
    ListNode *next;

    ListNode() { Clear(); }

    void Clear() {
        next = this;
        prev = this;
    }
    ~ListNode() {
        next->prev = prev;
        prev->next = next;
        prev = this;
        next = this;
    }
};

struct VehicleCollisionEvent {
    ListNode        m_link;
    PhysicsVehicle *m_primaryVehicle; // +0x08
    PhysicsVehicle *m_otherVehicle;   // +0x0C
    uint8_t         m_pad_10[0x374];  // +0x10 .. +0x383 (matches dsf_VehicleCollisionEvent 0x384)
};

DSF_LAYOUT_ASSERT(sizeof(ListNode) == 8, event_link_size);
DSF_LAYOUT_ASSERT(offsetof(ListNode, next) == 4, event_link_next);
DSF_LAYOUT_ASSERT(offsetof(VehicleCollisionEvent, m_link) == 0, event_link);
DSF_LAYOUT_ASSERT(sizeof(VehicleCollisionEvent) == 0x384, event_pool_stride);
DSF_LAYOUT_ASSERT(offsetof(VehicleCollisionEvent, m_primaryVehicle) == 8, event_primary_vehicle);
DSF_LAYOUT_ASSERT(offsetof(VehicleCollisionEvent, m_otherVehicle) == 12, event_other_vehicle);

#endif
