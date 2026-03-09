#pragma once

#include <cstddef>
#include <cstdint>

#include "ShlProtocolPacket.h"

/**
 * @brief Little-endian codec for ShlProtocolPacket.
 */
class ShlProtocolCodec {
public:
    static constexpr size_t WireSize =
        sizeof(uint8_t) * 4 + // commandId, messageCounter, relay1, relay2
        sizeof(uint16_t) * 2; // totalPower, voltage

    static bool decode(ShlProtocolPacket& out, const uint8_t* data, size_t len);
    static size_t encode(const ShlProtocolPacket& pkt, uint8_t* out);

private:
    static uint16_t readU16(const uint8_t* p);
    static void writeU16(uint8_t* p, uint16_t v);
};
