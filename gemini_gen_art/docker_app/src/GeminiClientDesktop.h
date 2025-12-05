#pragma once

#include "common/IGeminiClient.h"
#include "CurlHttpClient.h"
#include <string>
#include <memory>

/**
 * Desktop implementation of Gemini API client using libcurl.
 */
class GeminiClientDesktop : public IGeminiClient {
public:
    GeminiClientDesktop(const std::string& apiKey);
    ~GeminiClientDesktop() override = default;
    
    std::string generatePrompt(const std::string& systemPrompt) override;
    bool generateImage(const std::string& prompt, std::vector<unsigned char>& imageData) override;
    
private:
    std::string apiKey;
    std::unique_ptr<IHttpClient> httpClient;
    
    static const std::string GEMINI_HOST;
    static const std::string LLM_MODEL;
    static const std::string IMAGE_MODEL;
};
