#pragma once

#include <string>
#include <vector>

/**
 * Platform-agnostic interface for Gemini API client.
 * Implementations exist for both Desktop (libcurl) and Arduino (WiFi).
 */
class IGeminiClient {
public:
    virtual ~IGeminiClient() = default;
    
    /**
     * Generate a text prompt using Gemini LLM.
     * @param systemPrompt The input prompt text
     * @return Generated text response
     */
    virtual std::string generatePrompt(const std::string& systemPrompt) = 0;
    
    /**
     * Generate an image using Gemini Image API.
     * @param prompt The image generation prompt
     * @param imageData Output buffer for image data (platform-specific handling)
     * @return true if successful, false otherwise
     */
    virtual bool generateImage(const std::string& prompt, std::vector<unsigned char>& imageData) = 0;
};
