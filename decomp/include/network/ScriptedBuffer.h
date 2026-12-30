#ifndef DSF_SCRIPTED_BUFFER_H
#define DSF_SCRIPTED_BUFFER_H

#include "common/dsf_base.h"
#include "network/NetBitStream.h"

class ScriptedBufferContainer;

struct ScriptedBufferPeerAck {
    int32_t station;
    uint32_t revision;
};

class ScriptedBuffer {
public:
    uint8_t m_slot;
    uint8_t m_pad01[3];
    int32_t m_mode;
    uint32_t m_maxSize;
    uint32_t m_revision;
    NetBitStream m_stream;
    ScriptedBufferContainer *m_ownerContainer;
    ScriptedBufferPeerAck m_peers[8];

    ~ScriptedBuffer();
    int32_t GetPeerAckRevision(int32_t station);
    void MarkPeerAcked(int32_t station);
    void RegisterPeer(int32_t station);
    void UnregisterPeer(int32_t station);
    uint32_t GetByteLength();
    void StopWriting();
    void StartReading();
    void StopReading();
    void PopBytes(char *outBuf, uint32_t maxLen);
    bool8_t PopBoolean();
    float PopFloat();
    int8_t PopInt8();
    int16_t PopInt16();
    int32_t PopInt32();
    uint8_t PopUInt8();
    uint16_t PopUInt16();
    uint32_t PopUInt32();
};

DSF_LAYOUT_ASSERT(sizeof(ScriptedBufferPeerAck) == 8, scripted_peer_size);
DSF_LAYOUT_ASSERT(offsetof(ScriptedBufferPeerAck, revision) == 4, scripted_peer_revision);
DSF_LAYOUT_ASSERT(sizeof(ScriptedBuffer) == 0xE8, scripted_buffer_size);
DSF_LAYOUT_ASSERT(offsetof(ScriptedBuffer, m_slot) == 0, scripted_slot);
DSF_LAYOUT_ASSERT(offsetof(ScriptedBuffer, m_mode) == 4, scripted_mode);
DSF_LAYOUT_ASSERT(offsetof(ScriptedBuffer, m_maxSize) == 8, scripted_max_size);
DSF_LAYOUT_ASSERT(offsetof(ScriptedBuffer, m_revision) == 0xC, scripted_revision);
DSF_LAYOUT_ASSERT(offsetof(ScriptedBuffer, m_stream) == 0x10, scripted_stream);
DSF_LAYOUT_ASSERT(offsetof(ScriptedBuffer, m_ownerContainer) == 0xA4, scripted_owner);
DSF_LAYOUT_ASSERT(offsetof(ScriptedBuffer, m_peers) == 0xA8, scripted_peers);

#endif
