#include "../Gateway/Packet.h"
#include <cassert>
int main() {
  Packet p{1,7,-125,5000}, out{};
  auto bytes = reinterpret_cast<const uint8_t*>(&p);
  assert(!decode(bytes, 15, out));
  assert(decode(bytes, 16, out));
  char body[160];
  encodeJson(out, body);
  assert(!strcmp(body, R"({"device":"node-7","metrics":{"temperature_c":-1.25,"humidity_pct":50.00}})"));
  p.humidity = 10001;
  assert(!decode(bytes, 16, out));
  p = {2,7,0,0};
  assert(!decode(bytes, 16, out));
}
