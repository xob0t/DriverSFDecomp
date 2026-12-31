#ifndef DSF_VEHICLE_DELETION_LISTENER_H
#define DSF_VEHICLE_DELETION_LISTENER_H

#include "common/IActiveLifeBehaviour.h"

class IVehicleDeletionListener : public IActiveLifeBehaviour {
public:
    virtual ~IVehicleDeletionListener() {}
};

#include "common/DeletionListenerPtr.h"

#endif
