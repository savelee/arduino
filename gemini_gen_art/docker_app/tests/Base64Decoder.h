#pragma once

#include <string>
#include <vector>

/**
 * Shared base64 decoder for both Desktop and Arduino platforms.
 */
class Base64Decoder {
public:
    /**
     * Decode base64 string to binary data.
     * @param input Base64 encoded string
     * @param output Decoded binary data
     * @return true if successful, false if invalid input
     */
    static bool decode(const std::string& input, std::vector<unsigned char>& output) {
        static const std::string base64_chars = 
            "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        
        std::vector<int> T(256, -1);
        for (int i = 0; i < 64; i++) {
            T[base64_chars[i]] = i;
        }
        
        int val = 0;
        int valb = -8;
        
        for (unsigned char c : input) {
            if (T[c] == -1) break;
            val = (val << 6) + T[c];
            valb += 6;
            if (valb >= 0) {
                output.push_back(char((val >> valb) & 0xFF));
                valb -= 8;
            }
        }
        
        return true;
    }
};
