#pragma once

#include <string>

/**
 * Helper class to build JSON payloads for Gemini API requests.
 * Works with both nlohmann_json (Desktop) and ArduinoJson (Arduino).
 */
class PayloadBuilder {
public:
    /**
     * Build JSON payload for text generation (LLM).
     * Returns JSON string in format:
     * {"contents":[{"parts":[{"text":"..."}]}]}
     */
    static std::string buildPromptPayload(const std::string& text) {
        // Simple JSON construction without library dependency
        std::string escaped = escapeJson(text);
        return "{\"contents\":[{\"parts\":[{\"text\":\"" + escaped + "\"}]}]}";
    }
    
    /**
     * Build JSON payload for image generation.
     * Returns JSON string in same format as prompt payload.
     */
    static std::string buildImagePayload(const std::string& prompt) {
        return buildPromptPayload(prompt);
    }
    
private:
    /**
     * Escape special characters for JSON string.
     */
    static std::string escapeJson(const std::string& input) {
        std::string output;
        output.reserve(input.length());
        
        for (char c : input) {
            switch (c) {
                case '"':  output += "\\\""; break;
                case '\\': output += "\\\\"; break;
                case '\b': output += "\\b"; break;
                case '\f': output += "\\f"; break;
                case '\n': output += "\\n"; break;
                case '\r': output += "\\r"; break;
                case '\t': output += "\\t"; break;
                default:
                    if (c < 0x20) {
                        // Control character - use unicode escape
                        char buf[7];
                        snprintf(buf, sizeof(buf), "\\u%04x", c);
                        output += buf;
                    } else {
                        output += c;
                    }
            }
        }
        
        return output;
    }
};
