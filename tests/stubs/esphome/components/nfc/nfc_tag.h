#pragma once
#include <memory>
#include <string>
#include <vector>
namespace esphome { namespace nfc {
struct Record { std::string type, payload; const std::string &get_type() const { return type; } const std::string &get_payload() const { return payload; } };
struct Message { std::vector<std::shared_ptr<Record>> records; const auto &get_records() const { return records; } };
struct NfcTag { std::string uid = "04-AB"; const std::string &get_uid() const { return uid; } std::shared_ptr<Message> message; bool has_ndef_message() const { return bool(message); } const auto &get_ndef_message() const { return message; } };
} }
