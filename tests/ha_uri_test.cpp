#include "../components/tagreader_nfc/ha_uri.h"
#include <cassert>
#include <string>
int main() {
  using esphome::tagreader_nfc::decode_ha_uri;
  const std::string prefix = "https://www.home-assistant.io/tag/";
  std::string result;
  assert(decode_ha_uri(prefix + "roon-album%7CJohn%20Coltrane%7CA%20Love%20Supreme", result));
  assert(result == "roon-album|John Coltrane|A Love Supreme");
  assert(decode_ha_uri(prefix + "%E6%97%A5%E6%9C%AC%2F%25%2B", result));
  assert(result == "日本/%+");
  assert(!decode_ha_uri(prefix, result));
  assert(!decode_ha_uri(prefix + "%ZZ", result));
  assert(!decode_ha_uri(prefix + "abc%", result));
  assert(!decode_ha_uri(prefix + "%00", result));
  assert(!decode_ha_uri(prefix + char(0), result));
  assert(!decode_ha_uri("https://other.example/" + prefix + "id", result));
}
