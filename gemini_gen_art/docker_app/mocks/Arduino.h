#pragma once

#include <string>
#include <iostream>
#include <sstream>
#include <cstdint>

/**
 * Mock Arduino String class for PC testing.
 * Wraps std::string with Arduino-compatible API.
 */
class String {
public:
    String() : data_("") {}
    String(const char* str) : data_(str ? str : "") {}
    String(const std::string& str) : data_(str) {}
    String(int val) : data_(std::to_string(val)) {}
    String(unsigned int val) : data_(std::to_string(val)) {}
    String(long val) : data_(std::to_string(val)) {}
    String(unsigned long val) : data_(std::to_string(val)) {}
    String(float val) : data_(std::to_string(val)) {}
    String(double val) : data_(std::to_string(val)) {}
    
    // Conversion
    const char* c_str() const { return data_.c_str(); }
    operator const char*() const { return c_str(); }
    
    // Comparison
    bool operator==(const String& other) const { return data_ == other.data_; }
    bool operator==(const char* other) const { return data_ == other; }
    bool operator!=(const String& other) const { return data_ != other.data_; }
    
    // Concatenation
    String operator+(const String& other) const { return String(data_ + other.data_); }
    String operator+(const char* other) const { return String(data_ + other); }
    String& operator+=(const String& other) { data_ += other.data_; return *this; }
    String& operator+=(const char* other) { data_ += other; return *this; }
    String& operator+=(char c) { data_ += c; return *this; }
    
    // Length
    size_t length() const { return data_.length(); }
    
    // Access
    char charAt(size_t index) const { return data_[index]; }
    char operator[](size_t index) const { return data_[index]; }
    
private:
    std::string data_;
};

/**
 * Mock Serial object for PC testing.
 */
class SerialClass {
public:
    void begin(unsigned long baud) { baud_ = baud; }
    
    void print(const String& str) { std::cout << str.c_str(); }
    void print(const char* str) { std::cout << str; }
    void print(int val) { std::cout << val; }
    void print(unsigned int val) { std::cout << val; }
    void print(long val) { std::cout << val; }
    void print(unsigned long val) { std::cout << val; }
    void print(float val) { std::cout << val; }
    void print(double val) { std::cout << val; }
    
    void println(const String& str) { std::cout << str.c_str() << std::endl; }
    void println(const char* str) { std::cout << str << std::endl; }
    void println(int val) { std::cout << val << std::endl; }
    void println(unsigned int val) { std::cout << val << std::endl; }
    void println(long val) { std::cout << val << std::endl; }
    void println(unsigned long val) { std::cout << val << std::endl; }
    void println(float val) { std::cout << val << std::endl; }
    void println(double val) { std::cout << val << std::endl; }
    void println() { std::cout << std::endl; }
    
private:
    unsigned long baud_ = 0;
};

extern SerialClass Serial;

// Arduino types
typedef uint8_t byte;
typedef bool boolean;

// Arduino constants
#define HIGH 0x1
#define LOW  0x0
#define INPUT 0x0
#define OUTPUT 0x1
#define INPUT_PULLUP 0x2

// Arduino functions
inline void pinMode(uint8_t pin, uint8_t mode) {}
inline void digitalWrite(uint8_t pin, uint8_t val) {}
inline int digitalRead(uint8_t pin) { return LOW; }
inline void delay(unsigned long ms) {}
inline unsigned long millis() { return 0; }
inline unsigned long micros() { return 0; }

// Character classification (Arduino has these)
inline bool isalnum(char c) { return std::isalnum(c); }
inline bool isalpha(char c) { return std::isalpha(c); }
inline bool isdigit(char c) { return std::isdigit(c); }
