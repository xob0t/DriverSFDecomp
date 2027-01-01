#include "lua/LuaMarkersProps.h"
#include "lua/LuaReflectionAdapters.h"

static __forceinline void UnbindModule(LuaReflectionModuleBase &module, lua_State *L,
                                       const char *const &aliasName) {
    if (module.m_isBound) {
        lua_pushnil(L);
        lua_setfield(L, LUA_GLOBALSINDEX, module.m_moduleName.data);
        if (module.m_instanceMetatableRegs) {
            lua_pushnil(L);
            lua_setfield(L, LUA_GLOBALSINDEX, aliasName);
        }
        module.OnUnbindCleanup(L);
        module.m_isBound = 0;
    }
}

const char *LuaModule_CameraSystem::s_aliasName; // 0x01236950
const char *LuaModule_VehicleCameraDev::s_aliasName; // 0x01236B50
const char *LuaModule_Minimap::s_aliasName; // 0x01236BF0
const char *LuaModule_GameModeManager::s_aliasName; // 0x01236D34
const char *LuaModule_Party::s_aliasName; // 0x01236DD4
const char *LuaModule_PartyBusManager::s_aliasName; // 0x01236E74
const char *LuaModule_PlayerCoreStats::s_aliasName; // 0x01236F14
const char *LuaModule_PlayerGamePlay::s_aliasName; // 0x01236FB4
const char *LuaModule_Statistics::s_aliasName; // 0x012370F4
const char *LuaModule_Presence::s_aliasName; // 0x01237194
const char *LuaReflectionModule_VEdit::s_aliasName; // 0x01237828
const char *LuaReflectionModule_VehicleManagerCore::s_aliasName; // 0x01237AA8
const char *LuaReflectionModule_SingleVehicle::s_aliasName; // 0x01237AAC
const char *LuaReflectionModule_LocalPlayerManager::s_aliasName; // 0x01237C78
const char *LuaReflectionModule_GameStatus::s_aliasName; // 0x01237C7C
const char *LuaReflectionModule_BackSeatDriver::s_aliasName; // 0x01238048
const char *LuaReflectionModule_GameplayTracking::s_aliasName; // 0x01238184
const char *LuaReflectionModule_GhostCar::s_aliasName; // 0x012382C4
const char *HeliCamReflection::s_aliasName; // 0x01238404
const char *ParkedVehiclesReflection::s_aliasName; // 0x01238544
const char *RadiusCallbackReflection::s_aliasName; // 0x01238684
const char *VehicleLauncherReflection::s_aliasName; // 0x012387C4
const char *VehiclePossessorReflection::s_aliasName; // 0x01238904
const char *ZapAIPresenceReflection::s_aliasName; // 0x01238A44
const char *MenuReflection::s_aliasName; // 0x01238F2C
const char *DocumentationReflection::s_aliasName; // 0x012394C0
const char *ActiveVehiclesReflection::s_aliasName; // 0x0123955C
const char *LuaReflectionMod0063FA20::s_aliasName; // 0x012395FC
const char *ExplosionReflection::s_aliasName; // 0x0123969C
const char *GameTrackingReflection::s_aliasName; // 0x0123973C
const char *GraphicsReflection::s_aliasName; // 0x012397DC
const char *FrameworkReflection::s_aliasName; // 0x012398EC
const char *ImpostersReflection::s_aliasName; // 0x012399D8
const char *LuaModule_Movie::s_aliasName; // 0x01239AE4
const char *LuaModule_ObjectPicker::s_aliasName; // 0x01239B84
const char *LuaModule_ParticleEditor::s_aliasName; // 0x01239C24
const char *LuaModule_Performance::s_aliasName; // 0x0123A1FC
const char *LuaModule_Renderer::s_aliasName; // 0x0123A298
const char *LuaModule_ReplaySystem::s_aliasName; // 0x0123A334
const char *LuaModule_Simulation::s_aliasName; // 0x0123A568
const char *LuaModule_TerrainMarker::s_aliasName; // 0x0123A6A4
const char *LuaModule_AbilityController::s_aliasName; // 0x0123A7E4
const char *LuaModule_CityLockManager::s_aliasName; // 0x0123A924
const char *LuaModule_AssistManager::s_aliasName; // 0x0123AA6C
const char *LuaModule_Orphanage::s_aliasName; // 0x0123ABA8
const char *LuaModule_Achievements::s_aliasName; // 0x0123ACEC
const char *LuaModule_OnlineGameConfigLua::s_aliasName; // 0x0123AD8C
const char *LuaModule_OnlinePass::s_aliasName; // 0x0123AE2C
const char *LuaModule_SocialNetworks::s_aliasName; // 0x0123AECC
const char *LuaModule_UniqueSessionID::s_aliasName; // 0x0123AF6C
const char *LuaModule_Unlockables::s_aliasName; // 0x0123B00C
const char *GameVehicleResourceLuaModule::s_aliasName; // 0x0123B1F8
const char *MoodLuaModule::s_aliasName; // 0x0123B364
const char *ZapControllerLuaModule::s_aliasName; // 0x0123B508
const char *LuaModule_TrafficEvents::s_aliasName; // 0x0123D1A8
const char *LuaModule_SelfRightVehicleList::s_aliasName; // 0x0123D2E4
const char *LuaModule_CVehicleSFX::s_aliasName; // 0x0123D424
const char *LuaModule_EffectsFlares::s_aliasName; // 0x0123D544
const char *LuaModule_PatrollingVehicleManager::s_aliasName; // 0x0123E1FC
const char *LuaModule_SuspiciousVehicleManager::s_aliasName; // 0x0123E33C
const char *LuaModule_ActiveLifeAI::s_aliasName; // 0x0123E484
const char *LuaModule_Credits::s_aliasName; // 0x0123E5D4
const char *LuaModule_InteractiveIconsManager::s_aliasName; // 0x0123E674
const char *LuaModule_CheckpointTracker::s_aliasName; // 0x0123E71C

// FUNCTION: DRIVER 0x00612B60
void LuaModule_CameraSystem::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006130B0
void LuaModule_VehicleCameraDev::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006133B0
void LuaModule_Minimap::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00617370
void LuaModule_GameModeManager::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006178B0
void LuaModule_Party::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00617CC0
void LuaModule_PartyBusManager::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006182D0
void LuaModule_PlayerCoreStats::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00618950
void LuaModule_PlayerGamePlay::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00619310
void LuaModule_Statistics::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00619830
void LuaModule_Presence::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00626D40
void LuaReflectionModule_VEdit::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00629000
void LuaReflectionModule_VehicleManagerCore::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00629280
void LuaReflectionModule_SingleVehicle::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0062AEB0
void LuaReflectionModule_LocalPlayerManager::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0062B130
void LuaReflectionModule_GameStatus::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0062ED40
void LuaReflectionModule_BackSeatDriver::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0062F360
void LuaReflectionModule_GameplayTracking::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0062FE10
void LuaReflectionModule_GhostCar::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006305E0
void HeliCamReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00631040
void ParkedVehiclesReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00631430
void RadiusCallbackReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00631D10
void VehicleLauncherReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006325A0
void VehiclePossessorReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00632BD0
void ZapAIPresenceReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006357D0
void MenuReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0063F220
void DocumentationReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0063F5F0
void ActiveVehiclesReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0063FC40
void LuaReflectionMod0063FA20::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0063FFF0
void ExplosionReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006404D0
void GameTrackingReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00640AB0
void GraphicsReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00640EF0
void FrameworkReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00641490
void ImpostersReflection::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006422C0
void LuaModule_Movie::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00642AB0
void LuaModule_ObjectPicker::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00642F50
void LuaModule_ParticleEditor::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00644920
void LuaModule_Performance::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00645DF0
void LuaModule_Renderer::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006461D0
void LuaModule_ReplaySystem::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006471A0
void LuaModule_Simulation::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00647760
void LuaModule_TerrainMarker::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00647D40
void LuaModule_AbilityController::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006499B0
void LuaModule_CityLockManager::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0064AA20
void LuaModule_AssistManager::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0064AD20
void LuaModule_Orphanage::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0064B630
void LuaModule_Achievements::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0064BA60
void LuaModule_OnlineGameConfigLua::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0064BF20
void LuaModule_OnlinePass::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0064C370
void LuaModule_SocialNetworks::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0064C890
void LuaModule_UniqueSessionID::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0064CC70
void LuaModule_Unlockables::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00657210
void GameVehicleResourceLuaModule::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00657510
void MoodLuaModule::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0065AD60
void ZapControllerLuaModule::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0067D8F0
void LuaModule_TrafficEvents::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0067E6F0
void LuaModule_SelfRightVehicleList::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0067EC80
void LuaModule_CVehicleSFX::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0067F650
void LuaModule_EffectsFlares::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x00687070
void LuaModule_PatrollingVehicleManager::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006877D0
void LuaModule_SuspiciousVehicleManager::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x006895B0
void LuaModule_ActiveLifeAI::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0068B0F0
void LuaModule_Credits::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0068B6C0
void LuaModule_InteractiveIconsManager::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}

// FUNCTION: DRIVER 0x0068BF30
void LuaModule_CheckpointTracker::UnbindFromLua(lua_State *L) {
    UnbindModule(*this, L, s_aliasName);
}
