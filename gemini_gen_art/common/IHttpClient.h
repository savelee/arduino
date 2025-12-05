#pragma once

#include <string>
#include <map>

/**
 * Platform-agnostic HTTP client interface.
 * Implementations exist for libcurl (Desktop) and WiFiSSLClient (Arduino).
 */
class IHttpClient {
public:
    virtual ~IHttpClient() = default;
    
    /**
     * Perform an HTTP POST request.
     * @param url Full URL including protocol
     * @param headers Map of HTTP headers
     * @param body Request body
     * @param response Output parameter for response body
     * @return true if successful, false otherwise
     */
    virtual bool post(
        const std::string& url,
        const std::map<std::string, std::string>& headers,
        const std::string& body,
        std::string& response
    ) = 0;
};
