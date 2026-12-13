#include "../components/tagreader_nfc/ha_tag.h"
#include <cassert>
int main() {
  using namespace esphome;
  nfc::NfcTag tag;
  assert(tagreader_nfc::resolve_ha_tag(tag).empty());
  tag.message = std::make_shared<nfc::Message>();
  auto add = [&](const char *type, const char *payload) { tag.message->records.push_back(std::make_shared<nfc::Record>(nfc::Record{type, payload})); };
  add("T", "https://www.home-assistant.io/tag/not-a-uri");
  add("U", "https://www.home-assistant.io/tag/%ZZ");
  assert(tagreader_nfc::resolve_ha_tag(tag).empty());
  add("U", "https://www.home-assistant.io/tag/hello%20world%7C%E6%97%A5");
  add("U", "https://www.home-assistant.io/tag/second");
  assert(tagreader_nfc::resolve_ha_tag(tag) == "hello world|日");
}
