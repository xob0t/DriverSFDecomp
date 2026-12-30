#include "ui/UiHudLeavesW8B.h"

#pragma comment(linker, "/alternatename:?GetPlayerIconId@OnlineIconManager@@QAEHE@Z=?FindIconIdForPlayer@OnlineIconSpooler@@QAEIE@Z")
#pragma comment(linker, "/alternatename:??0ZapVehiclePreviewInfo@@QAE@XZ=?Reset@ZapVehiclePreviewInfo@@QAEXXZ")


// FUNCTION: DRIVER 0x007AD5F0
void ZapVehiclePreviewInfo::Reset() {
    m_vehicle = 0;
    m_gamertagCached = 0;
    m_gamertagFlag = 1;
    m_gamertagId = -1;
    m_previewScale = 1.0f;
}

// FUNCTION: DRIVER 0x00839C10
uint32_t OnlineIconSpooler::FindIconIdForPlayer(uint8_t playerIdx) {
    OnlineIconLink *it = m_playerIconSentinel.m_next;
    OnlineIconLink *end = &m_playerIconSentinel;
    while (it != end) {
        OnlineIconNode *node = static_cast<OnlineIconNode *>(it);
        if (node->m_value.m_playerIdx == playerIdx) {
            return node->m_value.m_iconId;
        }
        it = it->m_next;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0083E570
void EvidenceBoardScene::StartFade(float targetAlpha, float duration) {
    if (targetAlpha > 1.0f) {
        targetAlpha = 1.0f;
    } else if (targetAlpha < 0.0f) {
        targetAlpha = 0.0f;
    }

    if (duration <= 0.0f || targetAlpha == m_fadeAlpha) {
        m_fadeAlpha = targetAlpha;
        m_fadeActive = 0;
    } else {
        m_fadeStartAlpha = m_fadeAlpha;
        m_fadeTargetAlpha = targetAlpha;
        m_fadeDuration = duration;
        m_fadeElapsed = 0.0f;
        m_fadeActive = 1;
    }
}

// FUNCTION: DRIVER 0x0083E670
EvidenceBoardScene::~EvidenceBoardScene() {
}

// FUNCTION: DRIVER 0x007AD590
void ZapVehiclePreviewInfo::SetVehicle(GameVehicle *vehicle) {
    m_vehicle = vehicle;
}

// FUNCTION: DRIVER 0x007AD5D0
void ZapVehiclePreviewInfo::SetScale(float scale) {
    m_previewScale = scale;
}

// FUNCTION: DRIVER 0x007AD6B0
bool ZapVehiclePreviewInfo::IsSameVehicle(const GameVehicle *vehicle) const {
    return vehicle == m_vehicle;
}
