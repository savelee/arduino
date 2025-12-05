#include "GeminiClientDesktop.h"
#include "common/Base64Decoder.h"
#include "common/PayloadBuilder.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <stdexcept>

const std::string GeminiClientDesktop::GEMINI_HOST = "https://generativelanguage.googleapis.com";
const std::string GeminiClientDesktop::LLM_MODEL = "gemini-3-pro-preview";
const std::string GeminiClientDesktop::IMAGE_MODEL = "gemini-3-pro-image-preview";

GeminiClientDesktop::GeminiClientDesktop(const std::string& key) 
    : apiKey(key), httpClient(std::make_unique<CurlHttpClient>()) {
}

std::string GeminiClientDesktop::generatePrompt(const std::string& systemPrompt) {
    std::string url = GEMINI_HOST + "/v1beta/models/" + LLM_MODEL + ":generateContent?key=" + apiKey;
    
    std::string payload = PayloadBuilder::buildPromptPayload(systemPrompt);
    
    std::map<std::string, std::string> headers = {
        {"Content-Type", "application/json"}
    };
    
    std::string response;
    if (!httpClient->post(url, headers, payload, response)) {
        throw std::runtime_error("HTTP request failed");
    }
    
    // Parse JSON response
    auto jsonResponse = nlohmann::json::parse(response);
    
    try {
        return jsonResponse["candidates"][0]["content"]["parts"][0]["text"];
    } catch (...) {
        std::cerr << "Error parsing LLM response: " << response << std::endl;
        return "A futuristic city with neon lights and flying cars"; // Fallback
    }
}

bool GeminiClientDesktop::generateImage(const std::string& prompt, std::vector<unsigned char>& imageData) {
    std::string url = GEMINI_HOST + "/v1beta/models/" + IMAGE_MODEL + ":generateContent?key=" + apiKey;
    
    std::string payload = PayloadBuilder::buildImagePayload(prompt);
    
    std::map<std::string, std::string> headers = {
        {"Content-Type", "application/json"}
    };
    
    std::string response;
    if (!httpClient->post(url, headers, payload, response)) {
        return false;
    }
    
    // Parse response to find Base64 image in inlineData
    auto jsonResponse = nlohmann::json::parse(response);
    std::string base64Data;
    
    try {
        auto part = jsonResponse["candidates"][0]["content"]["parts"][0];
        if (part.contains("inlineData")) {
            base64Data = part["inlineData"]["data"];
        } else {
            std::cerr << "No inlineData found in response: " << response << std::endl;
            return false;
        }
    } catch (...) {
        std::cerr << "Error parsing Image response: " << response << std::endl;
        return false;
    }
    
    // Decode Base64
    return Base64Decoder::decode(base64Data, imageData);
}
