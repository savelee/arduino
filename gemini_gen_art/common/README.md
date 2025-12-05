# Shared Code Architecture

## Overview
The Gemini client code is now structured to share core logic between Docker (Desktop) and Arduino platforms while maintaining platform-specific implementations.

## Directory Structure

```
gemini_gen_art/
├── common/                          # Original shared headers (reference)
│   ├── IGeminiClient.h             # Platform-agnostic client interface
│   ├── IHttpClient.h               # HTTP client interface
│   ├── Base64Decoder.h             # Shared base64 decoder
│   └── PayloadBuilder.h            # JSON payload builder
├── docker_app/
│   └── src/
│       ├── common/                  # Shared headers (copied for Bazel)
│       │   ├── IGeminiClient.h
│       │   ├── IHttpClient.h
│       │   ├── Base64Decoder.h
│       │   └── PayloadBuilder.h
│       ├── GeminiClientDesktop.h/cpp  # Desktop implementation
│       └── CurlHttpClient.h/cpp       # libcurl HTTP client
└── arduino_app/
    ├── GeminiClient.h/cpp           # TO BE REFACTORED
    └── (future) GeminiClientArduino.h/cpp
```

## For Arduino Development

### Using Shared Headers

The shared headers are already copied to the Arduino project and ready to use:

1. **Shared headers in `arduino_app/`**:
   - `IGeminiClient.h`
   - `IHttpClient.h`
   - `PayloadBuilder.h`
   - `Base64Decoder.h`

2. **Arduino implementation** (`GeminiClientArduino.h/cpp`):
   ```cpp
   #include "PayloadBuilder.h"
   
   // Use shared PayloadBuilder instead of ArduinoJson for payloads
   std::string promptStr = String(systemPrompt).c_str();
   std::string payloadStd = PayloadBuilder::buildPromptPayload(promptStr);
   String payload = String(payloadStd.c_str());
   ```

3. **Benefits**:
   - ✅ No code duplication for JSON payload construction
   - ✅ Same base64 decoder on both platforms
   - ✅ Consistent API structure
   - ✅ Easy testing - Test shared logic once

### Current Status

- ✅ **Docker implementation** - Complete with shared code
- ✅ **Arduino implementation** - Refactored to use `GeminiClientArduino` with shared `PayloadBuilder`
- ✅ **Arduino mock infrastructure** - Complete (Arduino.h, WiFiS3.h, SD.h, ArduinoJson.h)
- ⚠️ **Arduino mock tests** - Infrastructure ready, Bazel integration needs refinement

### Build Files

- **`common/BUILD`** - Not actively used; kept for reference
- **`docker_app/BUILD`** - Main Bazel configuration with all targets
- **Shared headers** - Copied to `docker_app/src/common/` for Bazel simplicity

## Testing

### Desktop
```bash
cd docker_app
bazel test //:gemini_client_desktop_test --test_output=all
```

### Arduino
- **Hardware**: Upload `arduino_app.ino` to Arduino R4 WiFi and test
- **Compilation**: Verify sketch compiles in Arduino IDE
- **Mocks**: Available in `docker_app/mocks/` for PC-based unit testing
