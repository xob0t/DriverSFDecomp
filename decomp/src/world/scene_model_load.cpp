#include "world/SceneModelLeaves.h"
// FUNCTION: DRIVER 0x008589C0
void SceneModelType2::BeginLoad(void *slot, uint32_t entryId, uint32_t pool) {
    slotIndex = pool;
    loadPending = 1;
    spoolSlot = static_cast<ChunkReader *>(slot);
    entry = entryId;
    StartChunkRead();
}

// FUNCTION: DRIVER 0x008589F0
void SceneModelType2::BeginLoad(uint32_t argument, void *slot, uint32_t entryId, uint32_t pool) {
    slotIndex = pool;
    loadArgument = argument;
    loadPending = 1;
    spoolSlot = static_cast<ChunkReader *>(slot);
    entry = entryId;
    StartChunkRead();
}

// FUNCTION: DRIVER 0x00858C90
void SceneModelType2::BeginHardRelease() {
    wrappers.UnloadAll();
    state = 5;
    if (mdxnLoaded && !softReleasePending) {
        mdxnWrapper->UnloadAndDispatchRemove();
    }
    softReleasePending = 0;
}
