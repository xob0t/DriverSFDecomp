#ifndef DSF_VEHICLE_DELETION_LISTENER_H
#define DSF_VEHICLE_DELETION_LISTENER_H

class IVehicleDeletionListener {
public:
    virtual ~IVehicleDeletionListener() {}
};

#include "common/DeletionListenerPtr.h"

#endif
