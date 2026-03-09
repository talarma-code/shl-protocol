#include "ShlProtocolTransport.h"
#include "ShlProtocolCodec.h"
#include <cstring>
#include <WiFi.h>
#include <esp_wifi.h>

static uint8_t MAX_ESP_NOW_FRAME = 250;

IShlProtocolReceiver* ShlProtocolTransport::userReceiver = nullptr;

bool ShlProtocolTransport::begin(const uint8_t *myMac, const uint8_t *peerMac) {
    delay(300);
    WiFi.mode(WIFI_STA);

    if (esp_wifi_set_mac(WIFI_IF_STA, myMac) != ESP_OK) {
        Serial.println("⚠ Could not set custom MAC!");
    }

    Serial.print("Local MAC set to: ");
    Serial.printf("%02X:%02X:%02X:%02X:%02X:%02X\n",
                   myMac[0], myMac[1], myMac[2],
                   myMac[3], myMac[4], myMac[5]);

    if (esp_now_init() != ESP_OK) {
        Serial.println("❌ ESP-NOW init failed!");
        return false;
    }

    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, peerMac, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;

    if (esp_now_add_peer(&peerInfo) == ESP_OK) {
        Serial.println("Peer added OK");
    } else {
        Serial.println("❌ Peer add FAILED!");
    }

    esp_now_register_recv_cb(onDataRecv);
    esp_now_register_send_cb(onDataSent);

    Serial.println("ESP-NOW initialized successfully");
    return true;
}

bool ShlProtocolTransport::send(const uint8_t *peerMac, const ShlProtocolPacket &packet) {
    if (ShlProtocolCodec::WireSize > MAX_ESP_NOW_FRAME) {
        Serial.println("Packet too large for ESP-NOW!");
        return false;
    }

    uint8_t buffer[ShlProtocolCodec::WireSize];
    ShlProtocolCodec::encode(packet, buffer);
   
    esp_err_t result = esp_now_send(peerMac, buffer, ShlProtocolCodec::WireSize);
    return (result == ESP_OK);
}

void ShlProtocolTransport::onPacketReceived(IShlProtocolReceiver *receiver) {
    userReceiver = receiver;
}

void ShlProtocolTransport::onDataRecv(const uint8_t *mac_addr, const uint8_t *data, int len) {
    Serial.println("ShlProtocolTransport::onDataRecv");
    if (!userReceiver) {
        Serial.printf("ShlProtocolTransport - userReceiver NOT REGISTERED!!!\n");
        return;
    }
 
    ShlProtocolWithMacAddress pkt;
    memcpy(pkt.mac.bytes, mac_addr, 6);

    if (!ShlProtocolCodec::decode(pkt.packet, data, len)) {
        Serial.printf("ShlProtocolTransport - Packet decode FAILED, len=%d\n", len);
        return;
    }

    userReceiver->handlePacket(pkt);
}

void ShlProtocolTransport::onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
    Serial.printf("ESP-NOW send status: %s\n",
                  status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}
