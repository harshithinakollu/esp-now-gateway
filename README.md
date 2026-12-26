# ESP-NOW Gateway

Bridge ESP32 broadcasts to a local HTTP collector. Two sketches support a bench demo with two ESP32 boards and no physical sensors. The node generates synthetic temperature and humidity every five seconds.

## Setup

1. Use Arduino IDE with Espressif's ESP32 board package. Target version 3.0.7 and the ESP32 Dev Module board for classic ESP32 hardware.
2. Copy `Gateway/secrets.example.h` to `Gateway/secrets.h`. Enter 2.4 GHz Wi-Fi credentials, the full POST endpoint and its bearer token. Keep this local file out of all uploads.
3. Open `Gateway/Gateway.ino`, flash board one and open Serial Monitor at 115200 baud. Note the Wi-Fi channel it prints after connecting.
4. Set CHANNEL in `DemoNode/DemoNode.ino` to that number. Assign each node a unique positive DEVICE_ID. Flash board two.
5. Look for JSON on the gateway serial port and HTTP 201 with Termux IoT Server. For other collectors expect their normal success response. A queued send alone does not confirm delivery.

Example body sent to a collector such as `http://PHONE_IP:8080/api/readings` with Bearer authentication

```json
{"device":"node-1","metrics":{"temperature_c":22.00,"humidity_pct":55.00}}
```

## Protocol and limitations

Both sketches include identical Packet.h headers so Arduino can compile them independently. Keep both in sync. Each 16-byte little-endian frame contains version 1 and device ID (unsigned 32-bit), followed by temperature and relative humidity in hundredths (signed 32-bit). Replace the synthetic generator to use real sensors.

Use an isolated lab network. Broadcasts are unauthenticated and HTTP is unencrypted. The 16-frame queue drops overflow and failed uploads are not retried. Check the Wi-Fi channel after router changes. For HTTP 401 check the token. For connection errors check phone IP, port and client isolation.

## Test without hardware

```sh
cmp Gateway/Packet.h DemoNode/Packet.h
g++ -std=c++11 tests/packet.cpp -o /tmp/packet-test && /tmp/packet-test
```

These tests cover frame validation and JSON formatting. The Arduino build and physical radio path require separate checks.

## Verification status

Prototype. Host packet tests passed. The Arduino build workflow is included and awaits a run. No physical ESP32 test has been completed. To verify the bench setup, follow the setup section, check for consecutive 201 responses and confirm the device ID and changing temperature in the collector. Unplug the node and confirm new arrivals stop after the queue drains.
