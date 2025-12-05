#pragma once

// Mock ArduinoJson - wraps nlohmann_json for compatibility
#include <nlohmann/json.hpp>
#include "Arduino.h"

using JsonDocument = nlohmann::json;

// Serialize JSON to String
inline void serializeJson(const JsonDocument& doc, String& output) {
    std::string str = doc.dump();
    output = String(str.c_str());
}

// Deserialize JSON from String
inline void deserializeJson(JsonDocument& doc, const String& input) {
    doc = nlohmann::json::parse(input.c_str());
}
