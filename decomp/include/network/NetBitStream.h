#ifndef DSF_NETWORK_NET_BIT_STREAM_H
#define DSF_NETWORK_NET_BIT_STREAM_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

class NetBitStream {
public:
    uint32_t  m_writeBitOffset; // +0x00
    uint32_t  m_readBitOffset;  // +0x04
    uint32_t  m_timestampMs;    // +0x08
    uint32_t  m_bitCount;       // +0x0C
    uint32_t *m_cursorPtr;      // +0x10
    uint8_t   m_data[128];      // +0x14..+0x93

    NetBitStream();
    void     LoadBuffer(const void *buf, uint32_t bitCount, uint32_t timestampMs);
    bool     HasData() const;
    uint32_t GetByteSize() const;
    void     SetTimestamp(uint32_t timestampMs);
    void     RewindRead();
    void     SkipReadBits(uint32_t bitCount);
    uint8_t  ReadUInt8();
    uint16_t ReadUInt16();
    int32_t  ReadInt32();
    uint32_t ReadUInt32();
    void     WriteUInt16(uint16_t val);
    uint32_t CopyToBuffer(void *outBuf);
};

#define NET_BIT_STREAM_STATIC_ASSERT(cond, name) typedef char assert_NetBitStream_##name[(cond) ? 1 : -1]
NET_BIT_STREAM_STATIC_ASSERT(offsetof(NetBitStream, m_writeBitOffset) == 0x00, writeBitOffset);
NET_BIT_STREAM_STATIC_ASSERT(offsetof(NetBitStream, m_readBitOffset) == 0x04, readBitOffset);
NET_BIT_STREAM_STATIC_ASSERT(offsetof(NetBitStream, m_timestampMs) == 0x08, timestampMs);
NET_BIT_STREAM_STATIC_ASSERT(offsetof(NetBitStream, m_bitCount) == 0x0C, bitCount);
NET_BIT_STREAM_STATIC_ASSERT(offsetof(NetBitStream, m_cursorPtr) == 0x10, cursorPtr);
NET_BIT_STREAM_STATIC_ASSERT(offsetof(NetBitStream, m_data) == 0x14, data);
NET_BIT_STREAM_STATIC_ASSERT(sizeof(NetBitStream) == 0x94, size);
#undef NET_BIT_STREAM_STATIC_ASSERT

#endif
