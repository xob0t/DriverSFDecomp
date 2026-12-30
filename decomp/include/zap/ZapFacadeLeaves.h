#ifndef DSF_SPIKE_000F07DF_ZAP_FACADE_LEAVES_H
#define DSF_SPIKE_000F07DF_ZAP_FACADE_LEAVES_H

#include "common/dsf_base.h"
#include "vehicle/GameVehicleHandle.h"
#include <stddef.h>

class GameVehicle {
public:
    void *m_vftable; // +0x00

    // Existing unresolved native symbol: ?IsActive@GameVehicle@@QBE_NXZ (0x008CD230)
    bool IsActive() const;
};

// Matches class ZapLevel (VZapLevel@@) used by zap_state.cpp (0x007CBC60) & zap_transition_enter_l0.cpp (0x007CCA40)
class ZapLevel {
public:
    int32_t m_value;

    ZapLevel() {}
    ZapLevel(const ZapLevel &rhs) : m_value(rhs.m_value) {}
    explicit ZapLevel(int32_t v) : m_value(v) {}
};

class PlayerZapController;

// Matches ZapEventDispatcher (size 0x28, vtable 0x00E2DA10)
class ZapEventDispatcher {
public:
    virtual void vslot0() {} // Emits ??_7ZapEventDispatcher@@6B@ (0x00E2DA10) with 0 unresolved externals

    PlayerZapController *m_owner;          // +0x04
    uint32_t             m_callbackCtx[8]; // +0x08..+0x27

    ZapEventDispatcher();
    void OnTargetSelected();
};

// Matches ZapVehiclePreviewInfo (size 0x14, symbols/fields.jsonl dsf_ZapVehiclePreviewInfo)
struct ZapVehiclePreviewInfo {
    GameVehicle *m_vehicle;        // +0x00
    bool8_t      m_gamertagCached; // +0x04
    uint8_t      m_pad_05[3];      // +0x05..+0x07
    int32_t      m_gamertagId;     // +0x08
    bool8_t      m_gamertagFlag;   // +0x0C
    uint8_t      m_pad_0D[3];      // +0x0D..+0x0F
    float        m_previewScale;   // +0x10

    bool IsVehicleValid() const;
};

// Matches PlayerZapController (size 0xEE4) and all 8 matched delegate COFF symbols
class PlayerZapController {
public:
    uint8_t m_pad_000[0x4F8];  // +0x000..+0x4F7
    float   m_highlightParam;  // +0x4F8 (m_visualController + 0xA4)
    uint8_t m_pad_4FC[0x9E8];  // +0x4FC..+0xEE3

    // All 8 matched in player_zap_controller.cpp, zap_state.cpp, zap_transition_enter_l0.cpp
    int32_t           IsShiftVisualEffectActive() const;
    void              EnterZapLevel(ZapLevel level);
    void              ForceLevelsExact(ZapLevel currentLevel, ZapLevel requestedLevel, float progress, float cameraLevel);
    void              SetTargetedVehicle(GameVehicleHandle vehicle);
    GameVehicleHandle GetTargetedVehicle() const;
    void              SetZapSelectionColour(const Vec4f &primaryRgba, const Vec4f &secondaryRgba);
    bool              IsVehicleZappable(GameVehicleHandle vehicle);
    bool              AddChallengeVehicle(GameVehicleHandle vehicle);
};

class ZapController {
public:
    PlayerZapController m_players[2]; // +0x0000..+0x1DC7 (stride 0xEE4)

    bool8_t IsShiftVisualEffectActive(int32_t localId) const;
    void    EnterZapLevelForPlayer(int32_t localId, ZapLevel targetLevel);
    void    ForceZapLevelsExact(int32_t localId, ZapLevel currentLevel, ZapLevel requestedLevel, float progress, float cameraLevel);
    void    SetTargetedGameVehicle(int32_t localId, GameVehicleHandle vehicle);
    void    SetZapSelectionColourForPlayer(int32_t localId, const Vec4f &primaryRgba, const Vec4f &secondaryRgba);
    bool    IsTargetedVehicleZappable(int32_t localId);
    bool    IsVehicleZappable(int32_t localId, const GameVehicleHandle &vehicle);
    void    AddChallengeVehicle(int32_t localId, GameVehicleHandle vehicle);
};

DSF_LAYOUT_ASSERT(sizeof(ZapLevel) == 4, zap_fac_level_size);
DSF_LAYOUT_ASSERT(sizeof(ZapEventDispatcher) == 0x28, zap_fac_dispatcher_size);
DSF_LAYOUT_ASSERT(offsetof(ZapEventDispatcher, m_owner) == 0x04, zap_fac_dispatcher_owner);
DSF_LAYOUT_ASSERT(offsetof(ZapEventDispatcher, m_callbackCtx) == 0x08, zap_fac_dispatcher_ctx);
DSF_LAYOUT_ASSERT(sizeof(ZapVehiclePreviewInfo) == 0x14, zap_fac_preview_size);
DSF_LAYOUT_ASSERT(offsetof(ZapVehiclePreviewInfo, m_vehicle) == 0x00, zap_fac_preview_veh);
DSF_LAYOUT_ASSERT(offsetof(ZapVehiclePreviewInfo, m_previewScale) == 0x10, zap_fac_preview_scale);
DSF_LAYOUT_ASSERT(sizeof(PlayerZapController) == 0xEE4, zap_fac_player_zap_size);
DSF_LAYOUT_ASSERT(offsetof(PlayerZapController, m_highlightParam) == 0x4F8, zap_fac_highlight_param);
DSF_LAYOUT_ASSERT(sizeof(ZapController) == 0x1DC8, zap_fac_zap_ctrl_size);

#endif // DSF_SPIKE_000F07DF_ZAP_FACADE_LEAVES_H
