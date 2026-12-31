#ifndef DSF_AUDIO_AUDIOOVERRIDESETTINGS_H
#define DSF_AUDIO_AUDIOOVERRIDESETTINGS_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(cond, name) typedef char dsf_layout_assert_##name[(cond) ? 1 : -1]
#endif

class GameMusicManager {
public:
    uint8_t m_pad00[0x19];
    bool8_t m_inLoadingScreen;

    ~GameMusicManager();

    void SetLoadingScreen(uint8_t enabled);
};

DSF_LAYOUT_ASSERT(offsetof(GameMusicManager, m_inLoadingScreen) == 0x19, GameMusicManager_m_inLoadingScreen);

class SoundEnvironmentOverrideService {
public:
    bool8_t m_isInitialized;
    bool8_t m_zoneOverrideActive;
    uint8_t m_pad02[2];
    uint32_t m_zoneEnvironmentId;
    float m_zoneVolume;
    uint8_t m_pad0C[0x68C];
    uint32_t m_luaEnvironmentId;
    bool8_t m_luaOverrideActive;
    uint8_t m_pad69D[3];
    float m_luaVolume;
    int32_t m_tunnelRtpcState;

    ~SoundEnvironmentOverrideService();

    void RestoreEnvironment();
    void ClearZoneOverride();
};

DSF_LAYOUT_ASSERT(offsetof(SoundEnvironmentOverrideService, m_zoneOverrideActive) == 0x1, SoundEnvironmentOverrideService_m_zoneOverrideActive);
DSF_LAYOUT_ASSERT(offsetof(SoundEnvironmentOverrideService, m_zoneEnvironmentId) == 0x4, SoundEnvironmentOverrideService_m_zoneEnvironmentId);
DSF_LAYOUT_ASSERT(offsetof(SoundEnvironmentOverrideService, m_zoneVolume) == 0x8, SoundEnvironmentOverrideService_m_zoneVolume);
DSF_LAYOUT_ASSERT(offsetof(SoundEnvironmentOverrideService, m_luaEnvironmentId) == 0x698, SoundEnvironmentOverrideService_m_luaEnvironmentId);
DSF_LAYOUT_ASSERT(offsetof(SoundEnvironmentOverrideService, m_luaOverrideActive) == 0x69C, SoundEnvironmentOverrideService_m_luaOverrideActive);
DSF_LAYOUT_ASSERT(offsetof(SoundEnvironmentOverrideService, m_luaVolume) == 0x6A0, SoundEnvironmentOverrideService_m_luaVolume);
DSF_LAYOUT_ASSERT(offsetof(SoundEnvironmentOverrideService, m_tunnelRtpcState) == 0x6A4, SoundEnvironmentOverrideService_m_tunnelRtpcState);

#endif
