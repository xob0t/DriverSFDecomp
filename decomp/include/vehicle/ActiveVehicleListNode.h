#ifndef DSF_ACTIVE_VEHICLE_LIST_NODE_H
#define DSF_ACTIVE_VEHICLE_LIST_NODE_H

#include "dsf_decomp.h"
#include <stddef.h>

class GameVehicle;

struct ActiveVehicleListNode {
    ActiveVehicleListNode *m_prev;    // +0x00
    ActiveVehicleListNode *m_next;    // +0x04
    uint32_t               m_key;     // +0x08
    GameVehicle           *m_vehicle; // +0x0C
};

typedef char dsf_avln_size[(sizeof(ActiveVehicleListNode) == 0x10) ? 1 : -1];
typedef char dsf_avln_prev[(offsetof(ActiveVehicleListNode, m_prev) == 0x00) ? 1 : -1];
typedef char dsf_avln_next[(offsetof(ActiveVehicleListNode, m_next) == 0x04) ? 1 : -1];
typedef char dsf_avln_key[(offsetof(ActiveVehicleListNode, m_key) == 0x08) ? 1 : -1];
typedef char dsf_avln_vehicle[(offsetof(ActiveVehicleListNode, m_vehicle) == 0x0C) ? 1 : -1];

#endif // DSF_ACTIVE_VEHICLE_LIST_NODE_H
