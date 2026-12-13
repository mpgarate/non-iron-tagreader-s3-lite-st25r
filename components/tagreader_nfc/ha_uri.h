#pragma once
#include <string>
#include <string_view>
#include <utility>
namespace esphome { namespace tagreader_nfc {
inline bool decode_ha_uri(const std::string &uri, std::string &out) {
  constexpr std::string_view prefix = "https://www.home-assistant.io/tag/";
  if (uri.compare(0, prefix.size(), prefix) != 0 || uri.size() == prefix.size()) return false;
  auto hex = [](char c) -> int {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
  };
  std::string decoded;
  decoded.reserve(uri.size() - prefix.size());
  for (size_t i = prefix.size(); i < uri.size(); ++i) {
    char c = uri[i];
    if (c == '%') {
      if (i + 2 >= uri.size()) return false;
      int hi = hex(uri[i + 1]), lo = hex(uri[i + 2]);
      if (hi < 0 || lo < 0) return false;
      c = static_cast<char>((hi << 4) | lo);
      i += 2;
    }
    if (c == '\0') return false;
    decoded += c;
  }
  out = std::move(decoded);
  return true;
}
} }
