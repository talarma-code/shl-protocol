// Utility builders for ShlProtocolPacket frames
#pragma once

#include "ShlProtocolPacket.h"

class ShlProtocol {
public:
	// Build command to set relay states (booleans mapped to 0/1)
	static ShlProtocolPacket createOnOffPayload(uint8_t messageCounter, bool relay1On, bool relay2On) {
		return makePacket(
			SHL_PROTOCOL_CMD_SET_RELAYS,
			messageCounter,
			relay1On ? 1 : 0,
			relay2On ? 1 : 0,
			0,
			0);
	}

	// Build telemetry with both relays and measurements
	static ShlProtocolPacket createReportAll(uint8_t messageCounter, uint16_t totalPower, uint16_t voltage, uint8_t relay1State, uint8_t relay2State) {
		return makePacket(
			SHL_PROTOCOL_CMD_REPORT_ALL,
			messageCounter,
			relay1State,
			relay2State,
			totalPower,
			voltage);
	}

	// Build telemetry with power only
	static ShlProtocolPacket createReportPower(uint8_t messageCounter, uint16_t totalPower, uint8_t relay1State, uint8_t relay2State) {
		return makePacket(
			SHL_PROTOCOL_CMD_REPORT_POWER,
			messageCounter,
			relay1State,
			relay2State,
			totalPower,
			0);
	}

	// Build telemetry with voltage only
	static ShlProtocolPacket createReportVoltage(uint8_t messageCounter, uint16_t voltage, uint8_t relay1State, uint8_t relay2State) {
		return makePacket(
			SHL_PROTOCOL_CMD_REPORT_VOLTAGE,
			messageCounter,
			relay1State,
			relay2State,
			0,
			voltage);
	}
    private:
    // Shared builder used by all factory helpers
	static ShlProtocolPacket makePacket(uint8_t commandId, uint8_t messageCounter, uint8_t relay1, uint8_t relay2, uint16_t totalPower, uint16_t voltage) {
		ShlProtocolPacket pkt{};
		pkt.commandId = commandId;
		pkt.messageCounter = messageCounter;
		pkt.relay1 = relay1;
		pkt.relay2 = relay2;
		pkt.totalPower = totalPower;
		pkt.voltage = voltage;
		return pkt;
	}
};
