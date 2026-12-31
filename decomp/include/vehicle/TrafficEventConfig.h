#ifndef DSF_VEHICLE_TRAFFICEVENTCONFIG_H
#define DSF_VEHICLE_TRAFFICEVENTCONFIG_H

#include "common/dsf_base.h"

#include "common/FixedContainerOperations.h"

// Only the type query at virtual offset 0x10 is used here.
class TrafficEventTypeSource {
public:
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual void Slot0C() = 0;
    virtual int32_t Type() const = 0;
};

struct TrafficEventParameters {
    uint32_t indexed[5];
    int32_t scalar;
};

struct TrafficEventWeightNode : TrafficEventWeightIndex::Node {
    TrafficEventParameters params;
};

struct TrafficEventParameterMap : TrafficEventWeightIndex {
    uint32_t reserved;
    TrafficEventParameters fallback;
};

struct TrafficEventConfig {
    uint8_t pad00[0xA4];
    TrafficEventParameterMap map;

    uint32_t GetIndexedParamForEvent(int32_t index, const TrafficEventTypeSource *event);
    int32_t GetScalarParamForEvent(const TrafficEventTypeSource *event);
};

DSF_LAYOUT_ASSERT(offsetof(TrafficEventParameters, scalar) == 0x14, event_scalar);
DSF_LAYOUT_ASSERT(offsetof(TrafficEventWeightNode, params) == 0x0C, event_params);
DSF_LAYOUT_ASSERT(sizeof(TrafficEventWeightNode) == 0x24, event_node);
DSF_LAYOUT_ASSERT(offsetof(TrafficEventConfig, map) == 0xA4, event_map);
DSF_LAYOUT_ASSERT(offsetof(TrafficEventParameterMap, fallback) == 0xF0, event_fallback);

#endif
