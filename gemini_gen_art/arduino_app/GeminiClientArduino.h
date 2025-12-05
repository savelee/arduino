#pragma once

#include <Arduino.h>
#include <WiFiS3.h>
#include <ArduinoJson.h>
#include "IGeminiClient.h"

/**
 * Arduino implementation of Gemini API client.
 * Uses WiFiSSLClient for HTTP and streams images to SD card.
 */
class GeminiClientArduino {
public:
    GeminiClientArduino(const char* key);
    
    /**
     * Generate a text prompt using Gemini LLM.
     * @param systemPrompt The input prompt text
     * @return Generated text response
     */
    String generatePrompt(String systemPrompt);
    
    /**
     * Generate an image and save to SD card.
     * @param prompt The image generation prompt
     * @param filename SD card filename to save to
     * @return true if successful, false otherwise
     */
    bool generateImage(String prompt, const char* filename);

private:
    const char* apiKey;
    const char* host = "generativelanguage.googleapis.com";
    WiFiSSLClient wifiClient;
    
    // Helper to send POST request and return body (for small text responses)
    String postRequestText(String endpoint, String payload);
};
