#include "core/VehicleShadowEngineSlots.h"
#include "common/CoreFlowCutsceneLeaves.h"

// FUNCTION: DRIVER 0x00532740
VehicleShadowTarget::~VehicleShadowTarget() {}

// FUNCTION: DRIVER 0x0085DC70
AnimClipHandle::~AnimClipHandle() {}

// FUNCTION: DRIVER 0x0052A4C0
EngineSlot2F4Service::~EngineSlot2F4Service() {}

// FUNCTION: DRIVER 0x00801920
FelonyVehicleSpawnManager::~FelonyVehicleSpawnManager() {}

// FUNCTION: DRIVER 0x00542520
GameMusicManager::~GameMusicManager() {}

// FUNCTION: DRIVER 0x007EA470
NetworkTrafficNoMansLand::~NetworkTrafficNoMansLand() {}

// FUNCTION: DRIVER 0x0055C350
OutdoorAtrdSpawner::~OutdoorAtrdSpawner() {}

// FUNCTION: DRIVER 0x0081B130
OutdoorAudioManager::~OutdoorAudioManager() {}

// FUNCTION: DRIVER 0x0081DFA0
PauseMenuInputController::~PauseMenuInputController() {}

// FUNCTION: DRIVER 0x007FA020
RoadSpawnSearchManager::~RoadSpawnSearchManager() {}

// FUNCTION: DRIVER 0x0054CDB0
SoundEnvironmentOverrideService::~SoundEnvironmentOverrideService() {}

// FUNCTION: DRIVER 0x0072F5D0
VoiceAudioStream::~VoiceAudioStream() {}

// FUNCTION: DRIVER 0x007F66E0
Garages::~Garages() {
    ResetTimers();
}
