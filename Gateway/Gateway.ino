#include <WiFi.h>
#include <HTTPClient.h>
#include <esp_now.h>
#include "Packet.h"
#include "secrets.h"

QueueHandle_t inbox;

void receivePacket(const esp_now_recv_info_t *info, const uint8_t *data, int length) {
  Packet packet;
  if (decode(data, length, packet)) xQueueSend(inbox, &packet, 0);
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.printf("Set node channel to %d\n", WiFi.channel());
  inbox = xQueueCreate(16, sizeof(Packet));
  if (!inbox || esp_now_init() != ESP_OK ||
      esp_now_register_recv_cb(receivePacket) != ESP_OK) {
    Serial.println("Gateway startup failed");
    while (true) delay(1000);
  }
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(5000);
    return;
  }
  Packet packet;
  if (xQueueReceive(inbox, &packet, pdMS_TO_TICKS(250)) != pdTRUE) return;
  char body[160];
  encodeJson(packet, body);
  Serial.println(body);
  HTTPClient http;
  http.setTimeout(4000);
  if (http.begin(API_URL)) {
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Authorization", String("Bearer ") + API_TOKEN);
    int status = http.POST(String(body));
    Serial.printf("HTTP status %d\n", status);
    http.end();
  } else Serial.println("Cannot open endpoint");
}
