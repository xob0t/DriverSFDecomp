#ifndef DSF_BINKMANAGER_H
#define DSF_BINKMANAGER_H

#include "common/dsf_base.h"

class BinkPlayer;

class BinkManager {
public:
    void Shutdown();
    void DestroyPlayer(BinkPlayer **playerPtr);
};

#endif
