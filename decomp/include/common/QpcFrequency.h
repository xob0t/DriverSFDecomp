#ifndef DSF_COMMON_QPC_FREQUENCY_H
#define DSF_COMMON_QPC_FREQUENCY_H

#include "common/dsf_integer_types.h"

// The application timers use one cached frequency and bit 0 of its guard.
extern float g_QpcFreqFloat;
extern uint32_t g_QpcFreqInitGuard;

#endif
