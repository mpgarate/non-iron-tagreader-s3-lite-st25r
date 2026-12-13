#include "../components/tagreader_nfc/tagreader_nfc.h"
#include <cassert>
using namespace esphome;
struct Capture : Trigger<std::string, std::string> {
  int count = 0;
  std::string uid, id;
  void trigger(std::string u, std::string i) override { ++count; uid = u; id = i; }
};
int main() {
  tagreader_nfc::TagListener listener;
  Capture capture;
  listener.add_trigger(&capture);
  nfc::NfcTag tag;
  listener.tag_on(tag);
  assert(capture.count == 1 && capture.uid == "04-AB" && capture.id.empty());
  tag.message = std::make_shared<nfc::Message>();
  tag.message->records.push_back(std::make_shared<nfc::Record>(nfc::Record{"U", "https://www.home-assistant.io/tag/a%20b%7Cc"}));
  listener.tag_on(tag);
  assert(capture.count == 2 && capture.uid == "04-AB" && capture.id == "a b|c");
  tag.message->records.front()->payload = "https://www.home-assistant.io/tag/04-AB";
  listener.tag_on(tag);
  assert(capture.count == 3 && capture.id == "04-AB");
}
