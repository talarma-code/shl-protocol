#pragma once

#include "ShlProtocolPacket.h"

class IShlProtocolReceiver {
public:
    virtual void handlePacket(const ShlProtocolWithMacAddress &pkt) = 0;
    virtual ~IShlProtocolReceiver() = default;
};
