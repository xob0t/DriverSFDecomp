#ifndef DSF_ZAP_VEHICLE_DELETION_LISTENER_H
#define DSF_ZAP_VEHICLE_DELETION_LISTENER_H

#include "common/IActiveLifeBehaviour.h"
#include <stddef.h>

class GameVehicle;

class IVehicleDeletionListener : public IActiveLifeBehaviour {
public:
    virtual void OnVehicleDeleted(GameVehicle *veh) = 0;
};

#include "common/DeletionListenerPtr.h"

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_ZVDL_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(IVehicleDeletionListener) == 4, zvdl_size);
#ifdef DSF_LOCAL_ZVDL_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_ZVDL_ASSERT
#endif

#endif // DSF_ZAP_VEHICLE_DELETION_LISTENER_H
