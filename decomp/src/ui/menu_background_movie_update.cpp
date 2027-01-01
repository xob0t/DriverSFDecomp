#include "ui/FrontendSingleplayerHud.h"
#include "minimap/MoviePlayer.h"

// FUNCTION: DRIVER 0x006DDB00
void MenuBackgroundMovie::Update() {
    if (m_pendingPlay != 0 && m_bufferLoaded != 0) {
        MoviePlayer *mp = Engine::Get()->m_moviePlayer;
        if (mp->OpenFromHandle(m_fileBuffer)) {
            mp->Play(1, 0);
        }
        m_pendingPlay = 0;
    }
}
