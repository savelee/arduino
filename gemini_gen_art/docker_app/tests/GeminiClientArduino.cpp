#include "GeminiClientArduino.h"
#include "PayloadBuilder.h"
#include <SD.h>
#include <cstring>

GeminiClientArduino::GeminiClientArduino(const char* key) : apiKey(key) {}

String GeminiClientArduino::postRequestText(String endpoint, String payload) {
    WiFiSSLClient client;
    String response = "";

    if (client.connect(host, 443)) {
        client.println("POST " + endpoint + "?key=" + String(apiKey) + " HTTP/1.1");
        client.println("Host: " + String(host));
        client.println("Content-Type: application/json");
        client.println("Content-Length: " + String(payload.length()));
        client.println("Connection: close");
        client.println();
        client.println(payload);

        // Skip headers
        bool headerEnded = false;
        while (client.connected()) {
            String line = client.readStringUntil('\n');
            if (line == "\r") {
                headerEnded = true;
                break;
            }
        }

        if (headerEnded) {
            // Read body
            while (client.available()) {
                response += (char)client.read();
            }
        }
        client.stop();
    } else {
        Serial.println("Connection failed");
    }
    return response;
}

String GeminiClientArduino::generatePrompt(String systemPrompt) {
    String endpoint = "/v1beta/models/gemini-3-pro-preview:generateContent";
    
    // Use shared PayloadBuilder instead of ArduinoJson!
    std::string promptStr = String(systemPrompt).c_str();
    std::string payloadStd = PayloadBuilder::buildPromptPayload(promptStr);
    String payload = String(payloadStd.c_str());

    String response = postRequestText(endpoint, payload);
    
    // Parse JSON response
    JsonDocument respDoc;
    deserializeJson(respDoc, response);
    return respDoc["candidates"][0]["content"]["parts"][0]["text"].as<String>();
}

bool GeminiClientArduino::generateImage(String prompt, const char* filename) {
    String endpoint = "/v1beta/models/gemini-3-pro-image-preview:generateContent";
    
    // Use shared PayloadBuilder
    std::string promptStr = String(prompt).c_str();
    std::string payloadStd = PayloadBuilder::buildImagePayload(promptStr);
    String payload = String(payloadStd.c_str());

    if (wifiClient.connect("generativelanguage.googleapis.com", 443)) {
        wifiClient.println("POST " + endpoint + "?key=" + apiKey + " HTTP/1.1");
        wifiClient.println("Host: generativelanguage.googleapis.com");
        wifiClient.println("Content-Type: application/json");
        wifiClient.print("Content-Length: ");
        wifiClient.println(payload.length());
        wifiClient.println();
        wifiClient.print(payload);
        
        // Wait for response
        while (wifiClient.connected()) {
            String line = wifiClient.readStringUntil('\n');
            if (line == "\r") {
                break; // Headers finished
            }
        }
        
        // Find "data": " in the JSON response
        if (SD.exists(filename)) SD.remove(filename);
        File file = SD.open(filename, FILE_WRITE);
        if (!file) return false;

        // State machine for finding "data": "
        const char* target = "\"data\": \"";
        int targetLen = strlen(target);
        int matched = 0;
        bool foundData = false;
        
        // Base64 buffer
        char b64[4];
        int b64Idx = 0;
        
        // Helper to decode 4 chars to 3 bytes
        auto decodeBlock = [&](char* in, uint8_t* out) {
             int v = 0;
             for(int i=0; i<4; i++) {
                 char c = in[i];
                 int val = 0;
                 if(c>='A' && c<='Z') val=c-'A';
                 else if(c>='a' && c<='z') val=c-'a'+26;
                 else if(c>='0' && c<='9') val=c-'0'+52;
                 else if(c=='+') val=62;
                 else if(c=='/') val=63;
                 v = (v << 6) | val;
             }
             out[0] = (v >> 16) & 0xFF;
             out[1] = (v >> 8) & 0xFF;
             out[2] = v & 0xFF;
        };

        while (wifiClient.connected() || wifiClient.available()) {
            if (wifiClient.available()) {
                char c = wifiClient.read();
                
                if (!foundData) {
                    if (c == target[matched]) {
                        matched++;
                        if (matched == targetLen) {
                            foundData = true;
                        }
                    } else {
                        matched = 0;
                    }
                } else {
                    // We are inside the data string
                    if (c == '"') {
                        // End of data
                        break;
                    }
                    
                    // Collect base64 chars
                    if (isalnum(c) || c == '+' || c == '/' || c == '=') {
                        b64[b64Idx++] = c;
                        if (b64Idx == 4) {
                            uint8_t out[3];
                            decodeBlock(b64, out);
                            file.write(out, 3); 
                            b64Idx = 0;
                        }
                    }
                }
            }
        }
        
        file.close();
        wifiClient.stop();
        return foundData;
    }
    return false;
}
