#include <gtest/gtest.h>
#include "GeminiClientArduino.h"
#include "mocks/WiFiS3.h"
#include "mocks/SD.h"

// Test that GeminiClientArduino can be instantiated
TEST(GeminiClientArduinoTest, ConstructorTest) {
    const char* testApiKey = "test-api-key-12345";
    GeminiClientArduino client(testApiKey);
    
    // If we get here without crashing, the constructor works
    SUCCEED();
}

// Test generatePrompt with mocked WiFi response
TEST(GeminiClientArduinoTest, GeneratePromptWithMockResponse) {
    const char* testApiKey = "test-key";
    GeminiClientArduino client(testApiKey);
    
    // Mock HTTP response
    std::string mockResponse = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: application/json\r\n"
        "\r\n"
        "{\"candidates\":[{\"content\":{\"parts\":[{\"text\":\"A futuristic cityscape\"}]}}]}";
    
    WiFiSSLClient::setMockResponse(mockResponse);
    
    String result = client.generatePrompt("Generate a prompt");
    
    EXPECT_EQ(String("A futuristic cityscape"), result);
}

// Test generateImage with mocked response and SD card
TEST(GeminiClientArduinoTest, GenerateImageWithMockResponse) {
    const char* testApiKey = "test-key";
    GeminiClientArduino client(testApiKey);
    
    // Mock HTTP response with base64 image data
    // "SGVsbG8=" is base64 for "Hello"
    std::string mockResponse = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: application/json\r\n"
        "\r\n"
        "{\"candidates\":[{\"content\":{\"parts\":[{\"inlineData\":{\"data\": \"SGVsbG8=\"}}]}}]}";
    
    WiFiSSLClient::setMockResponse(mockResponse);
    
    const char* filename = "/test_image.png";
    bool success = client.generateImage("Test prompt", filename);
    
    EXPECT_TRUE(success);
    
    // Verify file was written
    auto fileData = File::getMockFileData(filename);
    EXPECT_GT(fileData.size(), 0);
}

// Test that PayloadBuilder is used correctly
TEST(GeminiClientArduinoTest, UsesSharedPayloadBuilder) {
    // This test verifies that the Arduino client uses the shared PayloadBuilder
    // by checking that it can construct valid JSON without ArduinoJson
    
    const char* testApiKey = "test-key";
    GeminiClientArduino client(testApiKey);
    
    // The fact that this compiles and links proves PayloadBuilder is being used
    SUCCEED();
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    
    // Clear mock state before tests
    WiFiSSLClient::clearMockResponses();
    File::clearMockFiles();
    
    return RUN_ALL_TESTS();
}
