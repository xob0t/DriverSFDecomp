#ifndef DSF_WORLD_LEVEL_CHUNK_LOADER_H
#define DSF_WORLD_LEVEL_CHUNK_LOADER_H

class ChunkBatchLoader;

class LevelChunkLoader {
public:
    ChunkBatchLoader *m_coreRequest; // +0x00

    LevelChunkLoader();
    ~LevelChunkLoader();
    void MountCoreArchives();
    void UnloadCoreArchives();
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(LevelChunkLoader) == 4, level_chunk_loader_size);
DSF_LAYOUT_ASSERT(offsetof(LevelChunkLoader, m_coreRequest) == 0, level_chunk_loader_core_req);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
