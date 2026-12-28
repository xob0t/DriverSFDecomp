# Same member name, different storage

The [reconciliation](registry-reconciliation.md) found 16 `odr.layout` rows with at least one shared, non-padding field name and conflicting measured storage. These are 19 names within their respective owners. Three owners have a displaced name. The others have width differences only. This review uses declarations and source expressions at `3fb451e`. All 16 errors remain open.

## Displaced names

| Owner | What the declarations support |
|---|---|
| `LaggedFibRng` | The [72-byte block](../decomp/include/audio/CommentaryManagerCore.h#L154) starts at zero. The [indexed view](../decomp/include/vehicle/FelonyEventsLists.h#L55) uses a four-byte index and 17 words beginning at +4. Both span 72 bytes. Indexing the block as the word array would shift every read. |
| `MmDkMenu` | The [loading view](../decomp/include/network/MoodLoadingOnlineError.h#L628) embeds a method-only object at +0x50. The [menu view](../decomp/include/ui/MenuControllerOps.h#L279) holds a pointer at +0x29C and [dereferences it](../decomp/src/ui/menu_controller_ops.cpp#L194). Neither the name nor the one-byte empty class supports transferring the pointer to +0x50. Preserve the case of `MmDkMenu`. |
| `ZapRoadTracker` | The [camera view](../decomp/include/zap/ZapCameraCtrls.h#L68) names words at +0x58 and +0x5C. The [two records](../decomp/include/zap/ZapCoreExtended.h#L529) start at +0x58 and +0x88, each 0x30 bytes. The first two words coincide with distance and lateral offset in the first record. The camera's vector at +0x60 and the second vector at +0x90 fit this interpretation. [Initialization](../decomp/src/zap/zap_core_extended.cpp#L289) addresses both records. The second word cannot identify the second record. |

## Same start, different boundaries

| Owner | What the declarations support |
|---|---|
| `ErrorMessageManager` | At +0x11778 the [11 words and count](../decomp/include/ui/UiFontDialog.h#L536) exactly span the [fixed vector](../decomp/include/audio/DialogsLeaderboardOneShot.h#L359). The [count is reset](../decomp/src/audio/dialogs_leaderboard_oneshot.cpp#L207) and the next pointer is at +0x117A8. |
| `TrafficRoadSelector` | The [512 road pairs and separate count](../decomp/include/minimap/PipCivilianTraffic.h#L500) cover the [0x1004-byte wrapper](../decomp/include/minimap/TrafficRoadSelector.h#L600). [PushBack](../decomp/src/minimap/traffic_road_selector.cpp#L212) follows a count reset. |
| `PlayerGamePlay` | The [base](../decomp/include/scoring/PlayerGamePlay.h#L262) separates two IDs from eight active flags. The [HUD view](../decomp/include/ui/MultiplayerOnlineHud.h#L141) spans all ten bytes, and its [index plus two](../decomp/src/ui/multiplayer_online_hud.cpp#L59) reaches the flags. The [eight-byte view](../decomp/include/zap/ZapCoreExtended.h#L247) reads element zero. Neither length establishes a larger local player limit. |
| `CommentaryEventData` | The [16-bit union](../decomp/include/audio/CommentaryManagerCore.h#L178) and [low byte](../decomp/include/audio/SpeechParticleCommentary.h#L550) begin at +0x80. The six named bits fit in that byte. Preserve the upper byte and the other view's separate +0x85 flag. |
| `GraphicsManager` | Both [core](../decomp/include/render/GraphicsManagerCore.h#L391) and [resource](../decomp/include/render/GraphicsResourceMgr.h#L505) place the backbuffer at +0x937C8. The [0x1A8 target](../decomp/include/render/GraphicsManagerCore.h#L321) ends after a key pair. The [0x1F8 target](../decomp/include/render/GraphicsResourceMgr.h#L383) has two bases. Neither view determines the allocation boundary. |

## Embedded objects with incomplete views

| Owner | What the declarations support |
|---|---|
| `AIManager` | The [one-byte receiver](../decomp/include/zap/ZapTransitionEnterL0.h#L291) models a [cancellation call](../decomp/src/zap/zap_transition_enter_l0.cpp#L197) at +0x550. The [route manager](../decomp/include/ai/AIPathManagerStuck.h#L376) occupies 0x10200 bytes there. The pathfinder [consumes a return value](../decomp/src/ai/ai_vehicle_pathfinder.cpp#L508), so the short declaration also needs signature review. |
| `FrontendOverlayManager` | [Method-only](../decomp/include/ui/FrontendSingleplayerHud.h#L142) and [data-bearing](../decomp/include/audio/DialogsLeaderboardOneShot.h#L361) views yield 1 and 0x117B0 bytes at +4. Both `m_errorMsgMgr` and `m_errorMessageManager` recur. Preserve each spelling. |
| `ShiftRenderOwner` | The [method-only receiver](../decomp/include/cockpit/CockpitOccupant.h#L97) and [64-byte placeholder](../decomp/include/world/HinfPropSystem.h#L126) agree on +0x40. The submit parameter types also differ. |
| `ProfileManager` | [Active blob](registry-profile.md) at +0xA4, 0xA8-byte prefix versus 0x4CF8 bytes. |
| `ProfileBlob` | [Opaque head](registry-profile.md) at zero, 0x24 versus 0xA8 bytes. The complete views agree on 0x4CF8 bytes. |
| `ReplayStream` | [Header](registry-replay.md) at +0x10, four bytes versus 0x7FF8 bytes. |
| `SingleplayerHUD` | The [HUD review](registry-hud.md) separates menu variables of 0x64 and 0x68 bytes at +0x30 and marker storage of 0x2A8 and 0x2AC bytes at +0x138. |
| `PlayerZapController` | [Settings](registry-player-zap.md) at +0xB58, 0x2F4 versus 0x380 bytes. |

The [two](../decomp/include/world/RuntimePropFragments.h#L410) [padding ranges](../decomp/include/world/SkyDomeAnimatedProp.h#L344) named `m_padC0` in `PhysicsPropFragment` start at +0xC0. Their lengths still distinguish the layouts. They carry no named field claim and therefore fall outside these 16 rows.
