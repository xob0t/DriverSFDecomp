#ifndef DSF_COMMON_ENGINE_SLOTS_H
#define DSF_COMMON_ENGINE_SLOTS_H

#include "dsf_base.h"

namespace dsf {
namespace engine {

// Byte offsets in dsf_Engine. Keep the spellings from types/include/Engine.h.
// The directory contains both pointers and values (e.g. localPlayerCount).
enum Offset {
    filesystem_io_service = 0x000,
    graphics_manager      = 0x00C,
    shift_render_owner    = 0x014,
    frame_scheduler       = 0x02C,
    audio_manager         = 0x050,
    inputMgr              = 0x068,
    ai_manager            = 0x138,
    spoolsystem           = 0x204,
    replayMgr             = 0x22C,
    camera_system         = 0x348,
    profileManager        = 0x36C,
    network_clock         = 0x584,
    zapController         = 0x678,
    playerVehicleMgr      = 0x684,
    localPlayerCount      = 0x744,
    vehicle_spec_manager  = 0x778,
    game_vehicle_manager  = 0x794
};

} // namespace engine
} // namespace dsf

// For a typed partial view, check both the member position and its width.
#define DSF_ENGINE_SLOT_ASSERT(View, member, slot) \
    DSF_LAYOUT_ASSERT(offsetof(View, member) == ::dsf::engine::slot && \
                      sizeof(((View *)0)->member) == 4, View##_##member)

#endif
