#ifndef DSF_DECOMP_VEHICLE_DELETE_VEHICLE_LIST_H
#define DSF_DECOMP_VEHICLE_DELETE_VEHICLE_LIST_H

#include "dsf_decomp.h"

// Both list classes use VC9's scalar deleting destructor contract.
template <class T>
inline T *DeleteVehicleList(T *list, uint32_t flags) {
    list->T::~T();
    if ((flags & 1) != 0) {
        operator delete(list);
    }
    return list;
}

#endif
