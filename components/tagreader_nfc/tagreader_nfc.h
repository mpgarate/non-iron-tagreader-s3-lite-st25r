#pragma once
#include "esphome/components/nfc/nfc.h"
#include "esphome/core/automation.h"
#include "esphome/core/log.h"
#include "ha_tag.h"

namespace esphome { namespace tagreader_nfc {
class TagListener : public nfc::NfcTagListener {
 public:
  void add_trigger(Trigger<std::string, std::string> *trigger) { triggers_.push_back(trigger); }
  void tag_on(nfc::NfcTag &tag) override {
    char uid_buffer[nfc::FORMAT_UID_BUFFER_SIZE];
    nfc::format_uid_to(uid_buffer, tag.get_uid());
    std::string uid(uid_buffer);
    auto ndef_id = resolve_ha_tag(tag);
    ESP_LOGD("tagreader.ndef", "UID=%s NDEF ID=%s", uid.c_str(), ndef_id.c_str());
    for (auto *trigger : triggers_) trigger->trigger(uid, ndef_id);
  }
 protected:
  std::vector<Trigger<std::string, std::string> *> triggers_;
};
class TagTrigger : public Trigger<std::string, std::string> {
 public:
  explicit TagTrigger(TagListener *listener) { listener->add_trigger(this); }
};
} }
