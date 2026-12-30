#ifndef DSF_VEHICLE_TRAFFIC_SPOOLER_H
#define DSF_VEHICLE_TRAFFIC_SPOOLER_H

#include "vehicle/TrafficSpoolerLeaves.h"

// The Lua and replay queries read the counts within the two containers.
typedef FixedVector<uint32_t, 50> TrafficModelQueue;
typedef FixedPoolContainer<TrafficOp, 50> PendingTrafficOps;
DSF_LAYOUT_ASSERT(__alignof(TrafficSpooler) == 4, ts_align);
DSF_LAYOUT_ASSERT(offsetof(TrafficSpooler, m_queuedTrafficModels) + offsetof(TrafficModelQueue, m_count) == 0xC8, ts_pending_a);
DSF_LAYOUT_ASSERT(offsetof(TrafficSpooler, m_pendingOpQueue) + offsetof(PendingTrafficOps, m_count) == 0x9A8, ts_pending_count);

#endif
