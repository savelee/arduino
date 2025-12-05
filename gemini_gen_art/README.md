# Gemini C++ App - Generative Art for Desktop & Arduino

A cross-platform application that generates AI art using Google's Gemini API. Runs on both Desktop (Docker) and Arduino R4 WiFi with E-Ink display.

## Architecture

This project uses a **shared core library** to eliminate code duplication between platforms:

- **Shared Code** (`common/`): Platform-agnostic interfaces and utilities
  - `PayloadBuilder` - JSON construction without library dependencies
  - `Base64Decoder` - Shared base64 decoding
  - `IGeminiClient` - Common interface for both platforms

- **Desktop** (`docker_app/`): Uses `GeminiClientDesktop` with libcurl
- **Arduino** (`arduino_app/`): Uses `GeminiClientArduino` with WiFiSSLClient

## 1. Docker Application

### Prerequisites
- Docker installed
- A valid Gemini API Key

### Build System
The Docker application uses **Bazel** for building and testing:
- **GoogleTest** for unit testing
- **nlohmann_json** for JSON parsing
- **libcurl** for HTTP requests
- Shared core library for common logic

### Steps to Run

#### Build and Run with Docker
1.  Navigate to the `docker_app` directory:
    ```bash
    cd gemini_gen_art/docker_app
    ```

2.  Build the Docker image (includes running tests):
    ```bash
    docker build -t gemini_art_app .
    ```
    This automatically:
    - Installs Bazel
    - Runs all unit tests (`bazel test //...`)
    - Builds the application (`bazel build //:gemini_app`)

3.  **Run the container**:
    ```bash
    docker run --rm -v ${PWD}/output:/app/output gemini_art_app
    ```
    
    *Note: The config.json is copied into the image during build. To use a different config:*
    ```bash
    docker run --rm -v ${PWD}/output:/app/output -v ${PWD}/config.json:/app/config.json gemini_art_app
    ```

4.  Check the `output` folder for generated images (e.g., `img1.png`, `img2.png`).

#### Local Build with Bazel (Optional)
If you have Bazel installed locally:

1.  **Run tests**:
    ```bash
    cd docker_app
    bazel test //... --test_output=all
    ```

2.  **Build the application**:
    ```bash
    bazel build //:gemini_app
    ```

3.  **Run the application**:
    ```bash
    ./bazel-bin/gemini_app
    ```

## 2. Arduino R4 Wifi Application

### Getting Started with Arduino

#### Required Downloads

1. **Arduino IDE**
   - Download: [https://www.arduino.cc/en/software](https://www.arduino.cc/en/software)
   - Get the latest version (2.x recommended)
   - Available for Windows, macOS, and Linux

2. **Arduino UNO R4 Board Package**
   - Install via Arduino IDE after installation
   - Tools → Board → Boards Manager
   - Search: **"Arduino UNO R4 Boards"** → Install

3. **Required Libraries** (Install via Tools → Manage Libraries)

   | Library | Purpose | Search Term |
   |---------|---------|-------------|
   | **ArduinoJson** | JSON parsing | "ArduinoJson" by Benoit Blanchon |
   | **NTPClient** | Time sync | "NTPClient" by Fabrice Weinberg |
   | **GxEPD2** | E-Ink display | "GxEPD2" by Jean-Marc Zingg |
   | **PNGdec** | PNG decoding | "PNGdec" by Larry Bank |

4. **Gemini API Key**
   - Get your key: [https://makersuite.google.com/app/apikey](https://makersuite.google.com/app/apikey)
   - Ensure access to preview models

### Prerequisites
-   **Software**: Arduino IDE with UNO R4 board package (see Getting Started above)
-   **Libraries**: ArduinoJson, NTPClient, GxEPD2, PNGdec (see Getting Started above)
-   **Hardware**: 
    - Arduino R4 WiFi ([Buy from Arduino Store](https://store.arduino.cc/products/uno-r4-wifi))
    - Micro SD Card (FAT32 formatted) + SD Card Shield/Module
    - Waveshare 7-inch E-Ink Display ([Waveshare Store](https://www.waveshare.com/product/displays/e-paper.htm))
    - USB-C cable for programming

### Architecture
The Arduino implementation uses the **shared core library**:
- `GeminiClientArduino` - Arduino-specific implementation
- `PayloadBuilder` - Shared JSON construction (no ArduinoJson needed for payloads!)
- `Base64Decoder` - Shared base64 decoding

### How to Upload to Arduino

#### 1. Connect Arduino to PC
- Use a **USB-C cable** to connect your Arduino R4 WiFi to your computer
- The Arduino should power on (LEDs will light up)
- Windows will automatically install drivers

#### 2. Select Board and Port in Arduino IDE
- **Board**: Tools → Board → Arduino UNO R4 Boards → **Arduino UNO R4 WiFi**
- **Port**: Tools → Port → Select the COM port (e.g., COM3, COM4)
  - Look for "Arduino UNO R4 WiFi" next to the port number
  - If no port appears, try unplugging and replugging the USB cable

#### 3. Open the Sketch
- Open `gemini_gen_art/arduino_app/arduino_app.ino` in Arduino IDE

#### 4. Upload the Code
- Click the **Upload** button (→ arrow icon) in the toolbar
- Or use **Sketch → Upload** from the menu
- Wait for compilation and upload to complete
- You'll see "Done uploading" when finished

#### 5. Monitor Serial Output
- Open **Tools → Serial Monitor**
- Set baud rate to **115200** (bottom right dropdown)
- You'll see debug output from your Arduino

**Note**: You can upload the code first, then insert the SD card with `config.json` afterward. The code runs automatically whenever the Arduino is powered on.

### Steps to Run

1.  **Prepare SD Card**:
    - Format SD card as FAT32
    - Create a `config.json` file and place it on the root of your SD card
    - Edit with your WiFi credentials and API key:
    ```json
    {
        "ssid": "YOUR_WIFI_SSID",
        "password": "YOUR_WIFI_PASSWORD",
        "apiKey": "YOUR_GEMINI_API_KEY",
        "updateIntervalHours": 24,
        "llmPrompt": [
            "Generate a creative, detailed, and safe text prompt for an AI image generator. ",
            "The prompt should describe a futuristic landscape or a cyberpunk city. ",
            "Output ONLY the prompt text, no markdown or explanations."
        ],
        "imageStyle": [
            "Create an image with EXACTLY 800x480 pixel dimensions (landscape orientation). ",
            "Use vibrant colors suitable for a 7-color E-Ink display. ",
            "Avoid fine gradients and use bold, distinct colors. ",
            "The image must fill the entire 800x480 frame with no borders or padding."
        ]
    }
    ```
    - Insert the SD card into the Arduino shield

2.  **Upload Code**:
    - Follow the "How to Upload to Arduino" steps above
    - Open Serial Monitor (115200 baud) to see progress
    
    *Note: You may need to uncomment the specific `GxEPD2` display driver line that matches your Waveshare model*

3.  **Run**:
    - The code runs automatically on power-up
    - Watch Serial Monitor for WiFi connection, API calls, and image generation status

### E-Ink Display Setup

The code includes placeholder display functions that need to be enabled when you connect the E-Ink display.

#### Hardware Configuration

**Waveshare 7-inch E-Ink Display:**
- **Resolution**: 800x480 pixels (landscape)
- **Type**: 7-color (ACeP) recommended for vibrant images
- **Connection**: SPI interface to Arduino

**Typical Wiring:**
- CS (Chip Select): Pin 10
- DC (Data/Command): Pin 9
- RST (Reset): Pin 8
- BUSY: Pin 7
- (Adjust based on your shield/wiring)

#### Code Modifications to Enable Display

Once you receive the hardware, make these changes to `arduino_app.ino`:

**1. Uncomment Display Includes** (lines 12-15):
```cpp
#include <GxEPD2_7C.h>  // For 7-color display
// OR #include <GxEPD2_3C.h>  // For 3-color
// OR #include <GxEPD2_BW.h>  // For black/white
#include <PNGdec.h>
```

**2. Uncomment Display Object** (line ~29):
```cpp
GxEPD2_7C<GxEPD2_730c, GxEPD2_730c::HEIGHT> display(GxEPD2_730c(/*CS=*/10, /*DC=*/9, /*RST=*/8, /*BUSY=*/7));
```
*Adjust pin numbers to match your wiring*

**3. Uncomment Display Code** in `displayImageOnEInk()` function:
- Find the commented block starting with `PNG png;`
- Remove the `/*` and `*/` comment markers
- This enables full-screen 800x480 PNG rendering

**4. Test Display:**
- Upload the modified code
- The display will show images at full resolution
- E-Ink displays are persistent (image stays even when powered off)

**Note**: The image generation prompt is already configured to request 800x480 dimensions for full-screen display.

### Notes
-   **Models**: Uses **Gemini 3 Pro** (`gemini-3-pro-preview`) for text and **Gemini 3 Pro Image** (`gemini-3-pro-image-preview`) for images
-   **Storage**: Images saved to `/images` folder on SD card (auto-created)
-   **Naming**: Files named sequentially (`img1.png`, `img2.png`) to avoid overwriting
-   **Offline Fallback**: If WiFi fails, displays a random existing image from SD card
-   **Shared Code**: Uses the same `PayloadBuilder` as Desktop for JSON construction

## Shared Code Benefits

Both platforms now share core logic:

✅ **No code duplication** for JSON payload construction  
✅ **Same base64 decoder** on both platforms  
✅ **Consistent API** structure  
✅ **Easy testing** - Test shared logic once  
✅ **Guaranteed compatibility** - Changes propagate to both platforms

See [`common/README.md`](common/README.md) for architecture details.

## Testing

### Desktop Tests
```bash
cd docker_app
bazel test //... --test_output=all
```

### Arduino Tests
- **Hardware testing**: Upload to Arduino and verify functionality
- **Compilation check**: Verify sketch compiles in Arduino IDE
- **Mock testing**: Arduino mocks available in `docker_app/mocks/` for PC-based testing

## Project Structure

```
gemini_gen_art/
├── common/                      # Shared core library
│   ├── IGeminiClient.h         # Platform-agnostic interface
│   ├── PayloadBuilder.h        # Shared JSON builder
│   ├── Base64Decoder.h         # Shared decoder
│   └── README.md               # Architecture docs
├── docker_app/                  # Desktop application
│   ├── src/
│   │   ├── GeminiClientDesktop.* # Desktop implementation
│   │   ├── CurlHttpClient.*     # HTTP client
│   │   └── main.cpp             # Entry point
│   ├── tests/                   # Unit tests
│   ├── mocks/                   # Arduino mocks for testing
│   ├── BUILD                    # Bazel configuration
│   └── Dockerfile               # Docker build
└── arduino_app/                 # Arduino application
    ├── GeminiClientArduino.*    # Arduino implementation
    ├── arduino_app.ino          # Main sketch
    └── config.json              # Configuration template
```

## Troubleshooting

### Docker
- Ensure Docker is running
- Check API key is valid in `config.json`
- Verify network connectivity for API calls

### Arduino
- Verify WiFi credentials in `config.json`
- Check SD card is formatted (FAT32)
- Ensure API key has access to preview models
- Monitor Serial output for error messages
