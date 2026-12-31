#include "world/PhysicsFragmentPool.h"
#include "audio/CommentaryManagerCore.h"
#ifndef DSF_SPIKE_000F07CD_NON_ICF_STUBS_LEAVES_H
#define DSF_SPIKE_000F07CD_NON_ICF_STUBS_LEAVES_H

#include "scoring/EvidenceBoardSubB.h"
#include "scoring/EvidenceBoardPrompt.h"
#include "dsf_decomp.h"
#include "vehicle/VehicleHandle.h"

// Single-class non-ICF trivial destructors and empty method stubs.
// Each VA has 0 .rdata vtable refs, 1 canonical symbol in paired-ci/report.json,
// and sits in its own subsystem TU range (1 binary caller each, except
// ReplayFreeCamController::~ReplayFreeCamController with 2 replay-subsystem callers).

struct EvidenceBoardUI {
    ~EvidenceBoardUI();
};

class ReplayFreeCamController {
public:
    ~ReplayFreeCamController();
};

class MatchmakingSearchMgr {
public:
    void BeginConnectionTransition();
};

class D3D9Device {
public:
    void NoOpStub_00BAF500();
};

class ScriptLoaderService {
public:
    void OnInitStub();
};

class GameSoundManager {
public:
    void OnMenuExitStub();
};

class OnlineNewsService {
public:
    void OnMenuExitStub();
};

class AlleyChaser {
public:
    void AlleyChaserTweak(float a, float b, float c);
};

#include "vehicle/VehicleTrailComponent.h"

#endif // DSF_SPIKE_000F07CD_NON_ICF_STUBS_LEAVES_H


// FUNCTION: DRIVER 0x00730F40
CommentaryEvent::~CommentaryEvent() {
}

// FUNCTION: DRIVER 0x007361F0
CommentaryLIABDebugger::~CommentaryLIABDebugger() {
}

// FUNCTION: DRIVER 0x00841D20
EvidenceBoardPrompt::~EvidenceBoardPrompt() {
}

// FUNCTION: DRIVER 0x00842EF0
EvidenceBoardSubB::~EvidenceBoardSubB() {
}

// FUNCTION: DRIVER 0x00842160
EvidenceBoardUI::~EvidenceBoardUI() {
}

// FUNCTION: DRIVER 0x0073FB70
ReplayFreeCamController::~ReplayFreeCamController() {
}

// FUNCTION: DRIVER 0x004B84F0
void MatchmakingSearchMgr::BeginConnectionTransition() {
}

// FUNCTION: DRIVER 0x00BAF500
void D3D9Device::NoOpStub_00BAF500() {
}

// FUNCTION: DRIVER 0x0065A1E0
void ScriptLoaderService::OnInitStub() {
}

// FUNCTION: DRIVER 0x00543C00
void GameSoundManager::OnMenuExitStub() {
}

// FUNCTION: DRIVER 0x004C29B0
void OnlineNewsService::OnMenuExitStub() {
}

// FUNCTION: DRIVER 0x0081A4D0
void AlleyChaser::AlleyChaserTweak(float /*a*/, float /*b*/, float /*c*/) {
}

// FUNCTION: DRIVER 0x008E8920
void VehicleTrailComponent::OnAttach(VehicleHandle /*veh*/) {
}

// FUNCTION: DRIVER 0x005933E0
PhysicsPropFragment::~PhysicsPropFragment() {}

// FUNCTION: DRIVER 0x00842ED0 SIZE 0x16
EvidenceBoardSubB::EvidenceBoardSubB() {
    m_field00 = 0;
    m_field04 = 0;
    m_field08 = 0;
    m_boardIndex = g_InvalidBoardIndex;
}
