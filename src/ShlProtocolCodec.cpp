#include "ShlProtocolCodec.h"

bool ShlProtocolCodec::decode(
    ShlProtocolPacket& out,
    const uint8_t* data,
    size_t len)
{
    if (!data || len < WireSize) {
        return false;
    }

    size_t off = 0;
    out.commandId      = data[off++];
    out.messageCounter = data[off++];
    out.relay1         = data[off++];
    out.relay2         = data[off++];
    out.totalPower     = readU16(data + off); off += 2;
    out.voltage        = readU16(data + off); off += 2;

    return true;
}

size_t ShlProtocolCodec::encode(
    const ShlProtocolPacket& pkt,
    uint8_t* out)
{
    if (!out) {
        return 0;
    }

    size_t off = 0;
    out[off++] = pkt.commandId;
    out[off++] = pkt.messageCounter;
    out[off++] = pkt.relay1;
    out[off++] = pkt.relay2;
    writeU16(out + off, pkt.totalPower); off += 2;
    writeU16(out + off, pkt.voltage);    off += 2;

    return off;
}

uint16_t ShlProtocolCodec::readU16(const uint8_t* p)
{
    return static_cast<uint16_t>(p[0])
         | static_cast<uint16_t>(p[1]) << 8;
}

void ShlProtocolCodec::writeU16(uint8_t* p, uint16_t v)
{
    p[0] = static_cast<uint8_t>(v);
    p[1] = static_cast<uint8_t>(v >> 8);
}
