#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// Version 1, little-endian ESP32 endpoints. Values are in hundredths.
struct Packet {
  uint32_t version;
  uint32_t device;
  int32_t temperature;
  int32_t humidity;
};
static_assert(sizeof(Packet) == 16, "Unexpected wire format");

inline bool decode(const uint8_t *bytes, int size, Packet &out) {
  if (size != sizeof(Packet)) return false;
  memcpy(&out, bytes, sizeof(out));
  return out.version == 1 && out.device > 0 && out.temperature >= -6000 &&
         out.temperature <= 12500 && out.humidity >= 0 && out.humidity <= 10000;
}

inline void encodeJson(const Packet &p, char (&body)[160]) {
  snprintf(body, sizeof(body),
    "{\"device\":\"node-%lu\",\"metrics\":{\"temperature_c\":%.2f,\"humidity_pct\":%.2f}}",
    (unsigned long)p.device, p.temperature / 100.0, p.humidity / 100.0);
}
