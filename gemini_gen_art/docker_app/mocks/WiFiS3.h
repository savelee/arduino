#pragma once

#include "Arduino.h"
#include <string>
#include <vector>
#include <queue>

/**
 * Mock WiFiSSLClient for PC testing.
 * Simulates WiFi SSL connections with configurable responses.
 */
class WiFiSSLClient {
public:
    WiFiSSLClient() : connected_(false), responseIndex_(0) {}
    
    /**
     * Simulate connection to host.
     */
    bool connect(const char* host, uint16_t port) {
        host_ = host;
        port_ = port;
        connected_ = !mockResponses_.empty();
        responseIndex_ = 0;
        return connected_;
    }
    
    /**
     * Check if connected.
     */
    bool connected() const { return connected_; }
    
    /**
     * Write data (simulated).
     */
    size_t print(const String& str) { requestData_ += str.c_str(); return str.length(); }
    size_t println(const String& str) { requestData_ += str.c_str(); requestData_ += "\n"; return str.length() + 1; }
    size_t println() { requestData_ += "\n"; return 1; }
    
    /**
     * Read a line from mock response.
     */
    String readStringUntil(char terminator) {
        if (responseIndex_ >= mockResponses_.size()) {
            return "";
        }
        
        std::string& currentResponse = mockResponses_[responseIndex_];
        size_t pos = currentResponse.find(terminator);
        
        if (pos == std::string::npos) {
            String result = currentResponse.c_str();
            currentResponse.clear();
            responseIndex_++;
            return result;
        }
        
        String result = currentResponse.substr(0, pos).c_str();
        currentResponse = currentResponse.substr(pos + 1);
        return result;
    }
    
    /**
     * Check if data available.
     */
    int available() {
        if (responseIndex_ >= mockResponses_.size()) return 0;
        return mockResponses_[responseIndex_].length();
    }
    
    /**
     * Read a single character.
     */
    int read() {
        if (responseIndex_ >= mockResponses_.size()) return -1;
        if (mockResponses_[responseIndex_].empty()) {
            responseIndex_++;
            return read();
        }
        
        char c = mockResponses_[responseIndex_][0];
        mockResponses_[responseIndex_] = mockResponses_[responseIndex_].substr(1);
        return c;
    }
    
    /**
     * Stop connection.
     */
    void stop() {
        connected_ = false;
        requestData_.clear();
    }
    
    // Test helpers
    static void setMockResponse(const std::string& response) {
        mockResponses_.clear();
        mockResponses_.push_back(response);
    }
    
    static void addMockResponseLine(const std::string& line) {
        mockResponses_.push_back(line);
    }
    
    static void clearMockResponses() {
        mockResponses_.clear();
    }
    
    std::string getRequestData() const { return requestData_; }
    
private:
    bool connected_;
    std::string host_;
    uint16_t port_;
    std::string requestData_;
    size_t responseIndex_;
    static std::vector<std::string> mockResponses_;
};

// Static member definition
std::vector<std::string> WiFiSSLClient::mockResponses_;
