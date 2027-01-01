#ifndef DSF_REPLAY_SFX_CLIENT
#define DSF_REPLAY_SFX_CLIENT

#include "dsf_decomp.h"

struct GameVehicleHandle;

struct ReplaySoundReplace {
    uint32_t source;
    uint32_t replacementA;
    uint32_t replacementB;
};
typedef char assert_replay_sound_replace_size[sizeof(ReplaySoundReplace) == 12 ? 1 : -1];

class ReplaySFXClient {
public:
    void RecordDestroyBlastCloud(int32_t cloudId);
    void RecordAttachBlastCloudToVehicle(int32_t cloudId, GameVehicleHandle vehicle);
    void RecordStopBlastCloud(int32_t cloudId);
    void RecordUpdateBlastCloud(const struct BlastCloudSlot *slot);
    void RecordClearAllBlastClouds();
    void RecordSoundReplace(const ReplaySoundReplace *sound);
    void RecordSoundResetReplace(uint32_t soundId);
};

#endif
