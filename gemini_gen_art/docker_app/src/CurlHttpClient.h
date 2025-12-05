#pragma once

#include "common/IHttpClient.h"
#include <string>
#include <map>

/**
 * HTTP client implementation using libcurl.
 */
class CurlHttpClient : public IHttpClient {
public:
    CurlHttpClient();
    ~CurlHttpClient() override;
    
    bool post(
        const std::string& url,
        const std::map<std::string, std::string>& headers,
        const std::string& body,
        std::string& response
    ) override;
    
private:
    static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp);
};
