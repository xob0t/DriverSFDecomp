#ifndef DSF_WORLD_SCENE_MODEL_LEAVES_H
#define DSF_WORLD_SCENE_MODEL_LEAVES_H

#include "common/dsf_base.h"
#include <stddef.h>
#include <new>
#include "world/ChunkResourceInterfaces.h"

struct SceneModelWrapperList {
    uint8_t entries[0x200];
    uint32_t count;

    void UnloadAll();
};

struct AlignedByteBuffer {
    void    *m_allocator; // +0x00
    uint8_t *m_data;      // +0x04
    uint32_t m_capacity;  // +0x08
    uint32_t m_size;      // +0x0C

    void Resize(uint32_t newSize);
    explicit AlignedByteBuffer(void *allocator);
};

DSF_LAYOUT_ASSERT(offsetof(AlignedByteBuffer, m_data) == 0x04, AlignedByteBuffer_data);
DSF_LAYOUT_ASSERT(offsetof(AlignedByteBuffer, m_capacity) == 0x08, AlignedByteBuffer_capacity);
DSF_LAYOUT_ASSERT(offsetof(AlignedByteBuffer, m_size) == 0x0C, AlignedByteBuffer_size);
DSF_LAYOUT_ASSERT(sizeof(AlignedByteBuffer) == 0x10, AlignedByteBuffer_size_total);

struct SceneModelType2 {
    virtual void Reserved00() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved0C() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved14() = 0;
    virtual void Reserved18() = 0;
    virtual void Reserved1C() = 0;
    virtual void Reserved20() = 0;
    virtual void Reserved24() = 0;
    virtual bool HasStreamingWork() = 0;

    // The state query and pending flag occupy slots 12 and 16 of
    // 0x00E37118. Keep the untyped intermediate calls out of this view.
    uint8_t pad04[0x1C];
    AlignedByteBuffer *buffer;
    uint8_t pad24[0x31c];
    SceneModelWrapperList wrappers; // +0x340
    int32_t state;
    ChunkReader *spoolSlot; // +0x548
    uint32_t entry; // +0x54c
    uint32_t loadArgument; // +0x550
    uint32_t subchunkCount;
    uint32_t subchunkIndex;
    IResourceWrapper *mdxnWrapper; // +0x55c
    uint32_t slotIndex; // +0x560
    uint8_t pad564[6];
    bool8_t mdxnLoaded;
    uint8_t pad56B[2];
    bool8_t softReleasePending;
    bool8_t loadPending;
    void BeginHardRelease();
    void StartChunkRead();
    void BeginLoad(void *slot, uint32_t entryId, uint32_t pool);
    void BeginLoad(uint32_t argument, void *slot, uint32_t entryId, uint32_t pool);

    uint32_t HasActiveResources();
    uint8_t *GetBufferData() const;
    bool IsStateFive();
    bool8_t GetSoftReleasePending();
};

// The model using table 0x00E370E0 keeps its state next to the vptr.
struct SceneModelType1 {
    const void *vftable;
    int32_t state;

    uint8_t pad08[0x538];
    AlignedByteBuffer *buffer;

    uint8_t *GetBufferData() const;
    bool IsStateFour();
};

// Slot 8 in both model tables returns the payload of the aligned buffer.
DSF_LAYOUT_ASSERT(offsetof(SceneModelType1, buffer) == 0x540, scene_type1_buffer);
DSF_LAYOUT_ASSERT(sizeof(SceneModelWrapperList) == 0x204, scene_type2_wrapper_list_size);
DSF_LAYOUT_ASSERT(offsetof(SceneModelType2, wrappers) == 0x340, scene_type2_wrappers);
DSF_LAYOUT_ASSERT(offsetof(SceneModelType2, spoolSlot) == 0x548, scene_type2_spool);
DSF_LAYOUT_ASSERT(offsetof(SceneModelType2, entry) == 0x54c, scene_type2_entry);
DSF_LAYOUT_ASSERT(offsetof(SceneModelType2, loadArgument) == 0x550, scene_type2_load_arg);
DSF_LAYOUT_ASSERT(offsetof(SceneModelType2, mdxnWrapper) == 0x55c, scene_type2_mdxn_wrapper);
DSF_LAYOUT_ASSERT(offsetof(SceneModelType2, slotIndex) == 0x560, scene_type2_slot_index);
DSF_LAYOUT_ASSERT(offsetof(SceneModelType2, loadPending) == 0x56e, scene_type2_load_pending);
DSF_LAYOUT_ASSERT(offsetof(SceneModelType2, buffer) == 0x20, scene_type2_buffer);
DSF_LAYOUT_ASSERT(offsetof(SceneModelType1, state) == 4, scene_type1_state);
DSF_LAYOUT_ASSERT(offsetof(SceneModelType2, state) == 0x544, scene_type2_state);
DSF_LAYOUT_ASSERT(offsetof(SceneModelType2, mdxnLoaded) == 0x56A, SceneModelType2_mdxnLoaded);
DSF_LAYOUT_ASSERT(offsetof(SceneModelType2, softReleasePending) == 0x56D, SceneModelType2_softReleasePending);

#endif // DSF_WORLD_SCENE_MODEL_LEAVES_H
