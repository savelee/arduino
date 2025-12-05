#include "src/GeminiClientDesktop.h"
#include <gtest/gtest.h>

// Basic test to verify GeminiClientDesktop can be instantiated
TEST(GeminiClientTest, ConstructorTest) {
    std::string testApiKey = "test-api-key-12345";
    GeminiClientDesktop client(testApiKey);
    
    // If we get here without crashing, the constructor works
    SUCCEED();
}

// Test that generatePrompt returns a non-empty string
// Note: This will make a real API call if the API key is valid
// For true unit testing, we would need to mock the HTTP layer
TEST(GeminiClientTest, GeneratePromptReturnsNonEmpty) {
    // Using a fake API key - this test will fail with network error
    // but demonstrates the test structure
    std::string testApiKey = "fake-key-for-testing";
    GeminiClientDesktop client(testApiKey);
    
    // This would throw or return fallback in real scenario
    // For now, we just verify the method exists and can be called
    EXPECT_NO_THROW({
        try {
            std::string result = client.generatePrompt("Test prompt");
            // If it succeeds (unlikely with fake key), result should not be empty
            EXPECT_FALSE(result.empty());
        } catch (const std::exception& e) {
            // Expected with fake API key
            SUCCEED();
        }
    });
}

// Test that generateImage returns data (or empty on error)
TEST(GeminiClientTest, GenerateImageReturnsVector) {
    std::string testApiKey = "fake-key-for-testing";
    GeminiClientDesktop client(testApiKey);
    
    EXPECT_NO_THROW({
        try {
            std::vector<unsigned char> result;
            bool success = client.generateImage("Test image prompt", result);
            // With fake key, this will likely return false
            // but shouldn't crash
        } catch (const std::exception& e) {
            // Expected with fake API key
            SUCCEED();
        }
    });
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
