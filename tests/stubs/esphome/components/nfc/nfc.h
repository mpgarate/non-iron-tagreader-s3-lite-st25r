#pragma once
#include "nfc_tag.h"
#include <cstring>
namespace esphome { namespace nfc {
constexpr size_t FORMAT_UID_BUFFER_SIZE = 32;
inline void format_uid_to(char *buffer, const std::string &uid) { std::strcpy(buffer, uid.c_str()); }
class NfcTagListener { public: virtual ~NfcTagListener() = default; virtual void tag_on(NfcTag &) {} };
} }
