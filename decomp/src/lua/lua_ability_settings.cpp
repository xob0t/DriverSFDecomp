#include "lua/LuaRaceAtlasModules.h"
#include "zap/AbilityLeaves.h"

// FUNCTION: DRIVER 0x00648420 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetNitroThrust(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_nitroThrust);
    return 1;
}

// FUNCTION: DRIVER 0x00648460 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetNitroThrust(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_nitroThrust = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006484C0 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetTopSpeedIncrement(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_topSpeedIncrement);
    return 1;
}

// FUNCTION: DRIVER 0x00648500 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetTopSpeedIncrement(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_topSpeedIncrement = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648560 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetHeatUpTime(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_heatUpTime);
    return 1;
}

// FUNCTION: DRIVER 0x006485A0 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetHeatUpTime(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_heatUpTime = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648600 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetAttackTime(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_attackTime);
    return 1;
}

// FUNCTION: DRIVER 0x00648640 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetAttackTime(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_attackTime = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006486A0 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetDecayTime(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_decayTime);
    return 1;
}

// FUNCTION: DRIVER 0x006486E0 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetDecayTime(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_decayTime = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648740 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetReleaseTime(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_releaseTime);
    return 1;
}

// FUNCTION: DRIVER 0x00648780 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetReleaseTime(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_releaseTime = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006487E0 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetCoolDownTime(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_coolDownTime);
    return 1;
}

// FUNCTION: DRIVER 0x00648820 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetCoolDownTime(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_coolDownTime = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648880 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetNitroTemperature(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_nitroTemperature);
    return 1;
}

// FUNCTION: DRIVER 0x006488C0 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetNitroTemperature(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_nitroTemperature = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648920 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetPressureMax(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_pressureMax);
    return 1;
}

// FUNCTION: DRIVER 0x00648960 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetPressureMax(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_pressureMax = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006489C0 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetTractionTweak(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_tractionTweak);
    return 1;
}

// FUNCTION: DRIVER 0x00648A00 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetTractionTweak(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_tractionTweak = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648A60 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetCameraDistanceMax(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_cameraDistanceMax);
    return 1;
}

// FUNCTION: DRIVER 0x00648AA0 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetCameraDistanceMax(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_cameraDistanceMax = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648B00 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetCameraDistanceSustain(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_cameraDistanceSustain);
    return 1;
}

// FUNCTION: DRIVER 0x00648B40 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetCameraDistanceSustain(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_cameraDistanceSustain = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648BA0 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetCameraFovMax(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_cameraFovMax);
    return 1;
}

// FUNCTION: DRIVER 0x00648BE0 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetCameraFovMax(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_cameraFovMax = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648C40 SIZE 58
int __cdecl LuaWrap_AbilityController_NitroSettings_GetCameraShakeScale(lua_State *L) {
    const NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(0);
    lua_pushnumber(L, ability->m_settings.m_cameraShakeScale);
    return 1;
}

// FUNCTION: DRIVER 0x00648C80 SIZE 91
int __cdecl LuaWrap_AbilityController_NitroSettings_SetCameraShakeScale(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            NitroAbility *ability = GetEngine()->m_playerController->GetNitroSettings(player);
            ability->m_settings.m_cameraShakeScale = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648CE0 SIZE 58
int __cdecl LuaWrap_AbilityController_RamSettings_GetMinimumCharge(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_minimumCharge);
    return 1;
}

// FUNCTION: DRIVER 0x00648D20 SIZE 91
int __cdecl LuaWrap_AbilityController_RamSettings_SetMinimumCharge(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_minimumCharge = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648D80 SIZE 58
int __cdecl LuaWrap_AbilityController_RamSettings_GetMaxRamChargeTime(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_maxRamChargeTime);
    return 1;
}

// FUNCTION: DRIVER 0x00648DC0 SIZE 91
int __cdecl LuaWrap_AbilityController_RamSettings_SetMaxRamChargeTime(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_maxRamChargeTime = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648E20 SIZE 58
int __cdecl LuaWrap_AbilityController_RamSettings_GetTargetDamageScale(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_targetDamageScale);
    return 1;
}

// FUNCTION: DRIVER 0x00648E60 SIZE 91
int __cdecl LuaWrap_AbilityController_RamSettings_SetTargetDamageScale(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_targetDamageScale = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648EC0 SIZE 58
int __cdecl LuaWrap_AbilityController_RamSettings_GetExtraSpeed(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_extraSpeed);
    return 1;
}

// FUNCTION: DRIVER 0x00648F00 SIZE 91
int __cdecl LuaWrap_AbilityController_RamSettings_SetExtraSpeed(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_extraSpeed = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00648F60 SIZE 58
int __cdecl LuaWrap_AbilityController_RamSettings_GetRamTime(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_ramTime);
    return 1;
}

// FUNCTION: DRIVER 0x00648FA0 SIZE 91
int __cdecl LuaWrap_AbilityController_RamSettings_SetRamTime(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_ramTime = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00649000 SIZE 58
int __cdecl LuaWrap_AbilityController_RamSettings_GetDamageScale(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_damageScale);
    return 1;
}

// FUNCTION: DRIVER 0x00649040 SIZE 91
int __cdecl LuaWrap_AbilityController_RamSettings_SetDamageScale(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_damageScale = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006490A0 SIZE 58
int __cdecl LuaWrap_AbilityController_RamSettings_GetSpeedCoeficient(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_speedCoefficient);
    return 1;
}

// FUNCTION: DRIVER 0x006490E0 SIZE 91
int __cdecl LuaWrap_AbilityController_RamSettings_SetSpeedCoeficient(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_speedCoefficient = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00649140 SIZE 58
int __cdecl LuaWrap_AbilityController_RamSettings_GetCameraShakeScale(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_cameraShakeScale);
    return 1;
}

// FUNCTION: DRIVER 0x00649180 SIZE 91
int __cdecl LuaWrap_AbilityController_RamSettings_SetCameraShakeScale(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_cameraShakeScale = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006491E0 SIZE 58
int __cdecl LuaWrap_AbilityController_RamSettings_GetCameraMaxZoomOutDistance(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_cameraMaxZoomOutDistance);
    return 1;
}

// FUNCTION: DRIVER 0x00649220 SIZE 91
int __cdecl LuaWrap_AbilityController_RamSettings_SetCameraMaxZoomOutDistance(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_cameraMaxZoomOutDistance = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00649280 SIZE 58
int __cdecl LuaWrap_AbilityController_RamSettings_GetStabilityDamping(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_stabilityDamping);
    return 1;
}

// FUNCTION: DRIVER 0x006492C0 SIZE 91
int __cdecl LuaWrap_AbilityController_RamSettings_SetStabilityDamping(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_stabilityDamping = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00649320 SIZE 58
int __cdecl LuaWrap_AbilityController_RamSettings_GetAllowedHopDistance(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_allowedHopDistance);
    return 1;
}

// FUNCTION: DRIVER 0x00649360 SIZE 91
int __cdecl LuaWrap_AbilityController_RamSettings_SetAllowedHopDistance(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_allowedHopDistance = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006493C0 SIZE 58
int __cdecl LuaWrap_AbilityController_RamSettings_GetParachuteTime(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_parachuteTime);
    return 1;
}

// FUNCTION: DRIVER 0x00649400 SIZE 91
int __cdecl LuaWrap_AbilityController_RamSettings_SetParachuteTime(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_parachuteTime = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00649460 SIZE 58
int __cdecl LuaWrap_AbilityController_RamSettings_GetMinSpeedToTrigger(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_minSpeedToTrigger);
    return 1;
}

// FUNCTION: DRIVER 0x006494A0 SIZE 91
int __cdecl LuaWrap_AbilityController_RamSettings_SetMinSpeedToTrigger(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_minSpeedToTrigger = lua_tonumber(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00649500 SIZE 61
int __cdecl LuaWrap_AbilityController_RamSettings_GetChargeAcceleration(lua_State *L) {
    const RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(0);
    lua_pushnumber(L, ability->m_chargeAcceleration);
    return 1;
}

// FUNCTION: DRIVER 0x00649540 SIZE 94
int __cdecl LuaWrap_AbilityController_RamSettings_SetChargeAcceleration(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        for (int player = 0; player < 2; ++player) {
            RamAbility *ability = GetEngine()->m_playerController->GetRamSettings(player);
            ability->m_chargeAcceleration = lua_tonumber(L, 1);
        }
    }
    return 0;
}
