#pragma once
#include <Arduino.h>

#define SHL_PROTOCOL_CMD_SET_RELAYS 0x01
#define SHL_PROTOCOL_CMD_REPORT_ALL 0x02
#define SHL_PROTOCOL_CMD_REPORT_POWER 0x03
#define SHL_PROTOCOL_CMD_REPORT_VOLTAGE 0x04


struct ShlProtocolPacket {
    uint8_t commandId;  
    uint8_t messageCounter;
    uint8_t  relay1;
    uint8_t  relay2;
    uint16_t totalPower;
    uint16_t voltage;
};

struct MacAddress {
    uint8_t bytes[6];
};

struct ShlProtocolWithMacAddress {
    MacAddress mac;
    ShlProtocolPacket packet;
};
