load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library", "cc_test")

# Common platform-agnostic library (local to docker_app)
cc_library(
    name = "common_lib",
    hdrs = [
        "src/common/IGeminiClient.h",
        "src/common/IHttpClient.h",
        "src/common/Base64Decoder.h",
        "src/common/PayloadBuilder.h",
    ],
    visibility = ["//visibility:public"],
)

# HTTP client implementation for Desktop
cc_library(
    name = "curl_http_client",
    srcs = ["src/CurlHttpClient.cpp"],
    hdrs = ["src/CurlHttpClient.h"],
    deps = [":common_lib"],
    linkopts = ["-lcurl"],
    visibility = ["//visibility:public"],
)

# GeminiClient Desktop implementation
cc_library(
    name = "gemini_client_desktop_lib",
    srcs = ["src/GeminiClientDesktop.cpp"],
    hdrs = ["src/GeminiClientDesktop.h"],
    deps = [
        ":common_lib",
        ":curl_http_client",
        "@nlohmann_json//:json",
    ],
    linkopts = ["-lcurl"],
    visibility = ["//visibility:public"],
)

# Main application binary
cc_binary(
    name = "gemini_app",
    srcs = ["src/main.cpp"],
    deps = [
        ":gemini_client_desktop_lib",
        "@nlohmann_json//:json",
    ],
    data = ["config.json"],
)

# Unit tests for Desktop client
cc_test(
    name = "gemini_client_desktop_test",
    size = "small",
    srcs = ["tests/GeminiClientTest.cpp"],
    deps = [
        ":gemini_client_desktop_lib",
        "@com_google_googletest//:gtest_main",
    ],
)

# Arduino mocks library
cc_library(
    name = "arduino_mocks",
    srcs = [
        "mocks/Arduino.cpp",
        "mocks/SD.cpp",
    ],
    hdrs = [
        "mocks/Arduino.h",
        "mocks/WiFiS3.h",
        "mocks/SD.h",
        "mocks/ArduinoJson.h",
    ],
    deps = [
        "@nlohmann_json//:json",
    ],
    includes = ["mocks"],
    visibility = ["//visibility:public"],
)

# Arduino client library (for testing on PC)
cc_library(
    name = "gemini_client_arduino_lib",
    srcs = ["tests/GeminiClientArduino.cpp"],
    hdrs = [
        "tests/GeminiClientArduino.h",
        "tests/IGeminiClient.h",
        "tests/IHttpClient.h",
        "tests/PayloadBuilder.h",
        "tests/Base64Decoder.h",
    ],
    deps = [
        ":arduino_mocks",
        ":common_lib",
    ],
    visibility = ["//visibility:public"],
)

# Unit tests for Arduino client (using mocks)
cc_test(
    name = "gemini_client_arduino_test",
    size = "small",
    srcs = ["tests/GeminiClientArduinoTest.cpp"],
    deps = [
        ":gemini_client_arduino_lib",
        ":arduino_mocks",
        "@com_google_googletest//:gtest_main",
    ],
)
