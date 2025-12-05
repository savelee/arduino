#pragma once

#include "Arduino.h"
#include <map>
#include <string>
#include <vector>

/**
 * Mock File class for SD card operations.
 */
class File {
public:
    File() : open_(false) {}
    File(const std::string& filename, bool write) 
        : filename_(filename), open_(true), writeMode_(write) {}
    
    operator bool() const { return open_; }
    
    size_t write(const uint8_t* buf, size_t size) {
        if (!open_ || !writeMode_) return 0;
        data_.insert(data_.end(), buf, buf + size);
        return size;
    }
    
    size_t write(uint8_t byte) {
        if (!open_ || !writeMode_) return 0;
        data_.push_back(byte);
        return 1;
    }
    
    void close() {
        if (open_ && writeMode_) {
            // Save to mock filesystem
            mockFiles_[filename_] = data_;
        }
        open_ = false;
    }
    
    // Test helpers
    static std::vector<uint8_t> getMockFileData(const std::string& filename) {
        return mockFiles_[filename];
    }
    
    static void clearMockFiles() {
        mockFiles_.clear();
    }
    
private:
    std::string filename_;
    bool open_;
    bool writeMode_;
    std::vector<uint8_t> data_;
    static std::map<std::string, std::vector<uint8_t>> mockFiles_;
};

std::map<std::string, std::vector<uint8_t>> File::mockFiles_;

/**
 * Mock SD card class.
 */
class SDClass {
public:
    bool begin(uint8_t csPin) { return true; }
    
    bool exists(const char* filename) {
        return File::getMockFileData(filename).size() > 0;
    }
    
    bool remove(const char* filename) {
        auto& files = File::mockFiles_;
        files.erase(filename);
        return true;
    }
    
    File open(const char* filename, uint8_t mode) {
        bool writeMode = (mode == FILE_WRITE);
        return File(filename, writeMode);
    }
};

extern SDClass SD;

// File modes
#define FILE_READ 0
#define FILE_WRITE 1
