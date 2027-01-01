#ifndef DSF_COMMON_I_ACTIVE_LIFE_BEHAVIOUR_H
#define DSF_COMMON_I_ACTIVE_LIFE_BEHAVIOUR_H

class IActiveLifeBehaviour {
public:
    virtual ~IActiveLifeBehaviour() = 0;
};

inline IActiveLifeBehaviour::~IActiveLifeBehaviour() {}

#endif
