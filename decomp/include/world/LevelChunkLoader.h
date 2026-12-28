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

#endif
