#pragma once
#include <Arduino.h>
#include "IShlProtocolReceiver.h"
#include "ShlProtocolPacket.h"


class IShlProtocolTransport {
public:
  virtual ~IShlProtocolTransport() = default;

  // Initialize transport (radio, sockets, etc.)
  virtual bool begin(const uint8_t *myMac, const uint8_t *peerMac) = 0;

  // Send packet to a specific peer
  virtual bool send(const uint8_t *peerMac, const ShlProtocolPacket &packet) = 0;

  // Set user callback for received packets
  virtual void onPacketReceived(IShlProtocolReceiver *receiver) = 0;
};
