#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "Packet.h"

constexpr uint8_t CHANNEL = 1;
constexpr uint32_t DEVICE_ID = 1;
uint8_t broadcastAddress[] = {255,255,255,255,255,255};

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, broadcastAddress, 6);
  peer.channel = CHANNEL;
  peer.ifidx = WIFI_IF_STA;
  if (esp_wifi_set_channel(CHANNEL, WIFI_SECOND_CHAN_NONE) != ESP_OK ||
      esp_now_init() != ESP_OK || esp_now_add_peer(&peer) != ESP_OK) {
    Serial.println("Check channel and radio setup");
    while (true) delay(1000);
  }
}

void loop() {
  Packet demo{1, DEVICE_ID, 2200 + int32_t((millis()/1000)%120), 5500};
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t*)&demo, sizeof(demo));
  Serial.println(result == ESP_OK ? "Demo queued" : "Queue failed");
  delay(5000);
}
