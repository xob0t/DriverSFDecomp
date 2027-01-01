#ifndef DSF_STATISTICSMANAGER_H
#define DSF_STATISTICSMANAGER_H

#include "common/dsf_base.h"

class StatisticsManager {
public:
    void Dtor();
    void ReadStat(int32_t statId);
    void DispatchRead(int32_t a, int32_t b, int32_t c);
    void WriteIntStat(int32_t statId, int32_t value, int32_t flag);
};

#endif
