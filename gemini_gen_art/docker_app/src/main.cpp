#include <iostream>
#include <fstream>
#include <cstdlib>
#include <nlohmann/json.hpp>
#include "GeminiClientDesktop.h"

// Simple Base64 decoder for the sake of the example (if needed)
// In production, use a library.

int main() {
    // Default values
    std::string apiKey = "";
    std::string llmPrompt = "Generate a creative, detailed, and safe text prompt for an AI image generator.";
    std::string imageStyle = "";

    // 1. Try to load from config.json
    std::ifstream configFile("config.json");
    if (configFile.is_open()) {
        try {
            nlohmann::json config;
            configFile >> config;
            
            if (config.contains("apiKey")) {
                apiKey = config["apiKey"];
            }
            
            // Helper lambda to parse string or array
            auto parseStringOrArray = [](const nlohmann::json& j) -> std::string {
                if (j.is_array()) {
                    std::string res;
                    for (const auto& element : j) {
                        res += element.get<std::string>();
                    }
                    return res;
                } else if (j.is_string()) {
                    return j.get<std::string>();
                }
                return "";
            };

            if (config.contains("llmPrompt")) {
                llmPrompt = parseStringOrArray(config["llmPrompt"]);
            }
            if (config.contains("imageStyle")) {
                imageStyle = parseStringOrArray(config["imageStyle"]);
            }

            std::cout << "Loaded configuration from config.json" << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "Error parsing config.json: " << e.what() << std::endl;
        }
    } else {
        std::cout << "No config.json found, checking environment variables..." << std::endl;
    }

    // 2. Environment variable overrides (optional, but good practice)
    const char* env_key = std::getenv("GEMINI_API_KEY");
    if (env_key) {
        apiKey = env_key;
    }

    if (apiKey.empty()) {
        std::cerr << "Error: API Key not found in config.json or GEMINI_API_KEY env var." << std::endl;
        return 1;
    }

    GeminiClientDesktop client(apiKey);

    std::cout << "1. Generating Prompt..." << std::endl;
    std::string generatedDescription = client.generatePrompt(llmPrompt);
    std::cout << "Generated Description: " << generatedDescription << std::endl;

    std::string finalImagePrompt = generatedDescription + " " + imageStyle;
    std::cout << "Final Image Prompt: " << finalImagePrompt << std::endl;

    std::cout << "2. Generating Image..." << std::endl;
    std::vector<unsigned char> imageData;
    bool success = client.generateImage(finalImagePrompt, imageData);

    if (!success || imageData.empty()) {
        std::cerr << "Warning: No image data received (Check API endpoint/permissions)." << std::endl;
        // For demonstration, we'll just exit.
        // In a real app, we'd handle errors better.
    } else {
        std::cout << "3. Saving Image..." << std::endl;
        
        // Find next available filename
        int fileIndex = 1;
        std::string filename;
        while (true) {
            filename = "output/img" + std::to_string(fileIndex) + ".png";
            std::ifstream f(filename);
            if (!f.good()) {
                break;
            }
            fileIndex++;
        }
        
        std::ofstream outFile(filename, std::ios::binary);
        outFile.write(reinterpret_cast<const char*>(imageData.data()), imageData.size());
        outFile.close();
        std::cout << "Image saved to " << filename << std::endl;
    }

    return 0;
}
