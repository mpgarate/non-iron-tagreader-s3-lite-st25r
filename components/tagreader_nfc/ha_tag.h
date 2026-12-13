#pragma once
#include "ha_uri.h"
#include "esphome/components/nfc/nfc_tag.h"

namespace esphome::tagreader_nfc {

// An empty ID tells the reporting script to use the physical UID.
inline std::string resolve_ha_tag(const nfc::NfcTag &tag) {
  const auto &message = tag.get_ndef_message();
  if (!message) return {};

  std::string id;
  for (const auto &record : message->get_records()) {
    if (record->get_type() == "U" && decode_ha_uri(record->get_payload(), id)) return id;
  }
  return {};
}

}  // namespace esphome::tagreader_nfc
