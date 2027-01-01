#include "world/SceneModelLeaves.h"
#include "world/ChunkSpoolPool.h"

// FUNCTION: DRIVER 0x00858870
void SceneModelType2::StartChunkRead() {
    if (SpoolBuffer_AcquireOwner(this)) {
        SpoolSlot_PrepareBuffer(this, spoolSlot->ReadSize(entry, 0));
        spoolSlot->ReadEntry(entry, SpoolSlot_GetBuffer(this), 0);
        state = 2;
    } else {
        state = 1;
    }
}
