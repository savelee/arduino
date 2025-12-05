#include <WiFiS3.h>
#include <ArduinoJson.h>
#include <SD.h>
#include "GeminiClient.h"

// --------------------------------------------------------------------------------
// CONFIGURATION & GLOBALS
// --------------------------------------------------------------------------------
#include <NTPClient.h>
#include <WiFiUdp.h>
// Include GxEPD2 and PNGdec (Assuming libraries are installed)
// #include <GxEPD2_BW.h> // For B/W
// #include <GxEPD2_3C.h> // For 3-Color
// #include <GxEPD2_7C.h> // For 7-Color (Waveshare 7.3" usually)
// #include <PNGdec.h>

String ssid;
String password;
String apiKey;
String llmPrompt = "Generate a creative text prompt for an image generator."; 
String imageStyle = "";
int updateIntervalHours = 24;

GeminiClient* gemini = nullptr;
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org");

// Placeholder for Display Object (Uncomment based on your model)
// GxEPD2_7C<GxEPD2_730c, GxEPD2_730c::HEIGHT> display(GxEPD2_730c(/*CS=*/10, /*DC=*/9, /*RST=*/8, /*BUSY=*/7)); 

unsigned long lastUpdateEpoch = 0;

void performDailyUpdate();
void displayImageOnEInk(const char* filename);
void displayRandomImage();
void displayLatestImage();

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(100);

  // 1. Initialize SD Card
  Serial.print("Initializing SD card...");
  if (!SD.begin(CS_PIN)) { 
      Serial.println("initialization failed!");
      while (true); 
  }
  Serial.println("initialization done.");

  // 2. Load Configuration
  File configFile = SD.open("config.json");
  if (!configFile) {
    Serial.println("Failed to open config.json");
    while (true);
  }

  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, configFile);
  configFile.close();

  if (error) {
    Serial.print("Failed to parse config file: ");
    Serial.println(error.c_str());
    while (true);
  }

  ssid = doc["ssid"].as<String>();
  password = doc["password"].as<String>();
  apiKey = doc["apiKey"].as<String>();
  if (doc.containsKey("updateIntervalHours")) {
      updateIntervalHours = doc["updateIntervalHours"];
  }
  
  // Parse llmPrompt (String or Array)
  if (doc.containsKey("llmPrompt")) {
      if (doc["llmPrompt"].is<JsonArray>()) {
          llmPrompt = "";
          for (JsonVariant v : doc["llmPrompt"].as<JsonArray>()) {
              llmPrompt += v.as<String>();
          }
      } else {
          llmPrompt = doc["llmPrompt"].as<String>();
      }
  }

  // Parse imageStyle (String or Array)
  if (doc.containsKey("imageStyle")) {
      if (doc["imageStyle"].is<JsonArray>()) {
          imageStyle = "";
          for (JsonVariant v : doc["imageStyle"].as<JsonArray>()) {
              imageStyle += v.as<String>();
          }
      } else {
          imageStyle = doc["imageStyle"].as<String>();
      }
  }

  if (ssid.isEmpty() || apiKey.isEmpty()) {
      Serial.println("Config invalid: missing ssid or apiKey");
      while(true);
  }

  // Initialize Gemini Client
  gemini = new GeminiClient(apiKey.c_str());

  // 3. Connect to WiFi
  Serial.print("Connecting to WiFi SSID: ");
  Serial.println(ssid);
  
  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("Communication with WiFi module failed!");
    while (true);
  }

  WiFi.begin(ssid.c_str(), password.c_str());
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi");

  // 4. Initialize Time
  timeClient.begin();
  timeClient.update();
  Serial.print("Current Time: ");
  Serial.println(timeClient.getFormattedTime());

  // 5. Check Schedule
  bool shouldUpdate = false;
  File timeFile = SD.open("last_update.txt", FILE_READ);
  if (timeFile) {
      String lastTimeStr = timeFile.readString();
      lastUpdateEpoch = lastTimeStr.toInt();
      timeFile.close();
      
      unsigned long currentEpoch = timeClient.getEpochTime();
      unsigned long diff = currentEpoch - lastUpdateEpoch;
      Serial.print("Seconds since last update: ");
      Serial.println(diff);
      
      if (diff >= (updateIntervalHours * 3600)) {
          shouldUpdate = true;
      } else {
          Serial.println("Not time yet to update.");
      }
  } else {
      Serial.println("No last_update.txt found. First run.");
      shouldUpdate = true;
  }

  if (shouldUpdate) {
      performDailyUpdate();
      
      // Update timestamp
      File timeFileWrite = SD.open("last_update.txt", FILE_WRITE | O_TRUNC);
      if (timeFileWrite) {
          timeFileWrite.print(timeClient.getEpochTime());
          timeFileWrite.close();
      }
  } else {
      // Not time to update yet, but display the latest image
      Serial.println("Displaying latest image from SD card...");
      displayLatestImage();
  }
  
  Serial.println("--- Setup Done. Entering Loop (Sleep) ---");
}

void performDailyUpdate() {
  Serial.println("--- Starting Daily Update ---");

  // Ensure images directory exists
  if (!SD.exists("/images")) {
    SD.mkdir("/images");
  }

  // Find next available filename and count existing images
  int fileIndex = 1;
  int maxIndex = 0;
  String filename = "";
  
  // Scan directory to find highest index
  File dir = SD.open("/images");
  if (dir) {
    while (true) {
      File entry = dir.openNextFile();
      if (!entry) break;
      
      if (!entry.isDirectory()) {
        String name = String(entry.name());
        if (name.startsWith("img") && name.endsWith(".png")) {
          int startIdx = 3;
          int endIdx = name.indexOf(".png");
          String numStr = name.substring(startIdx, endIdx);
          int num = numStr.toInt();
          if (num > maxIndex) {
            maxIndex = num;
          }
        }
      }
      entry.close();
    }
    dir.close();
  }
  
  // Use next index
  fileIndex = maxIndex + 1;
  filename = "/images/img" + String(fileIndex) + ".png";
  
  Serial.print("Next image will be saved to: ");
  Serial.println(filename);

  bool updateSuccess = false;

  // Check WiFi before attempting generation
  if (WiFi.status() == WL_CONNECTED) {
      // A. Generate Prompt
      Serial.println("Step 1: Generating Prompt...");
      String generatedDescription = gemini->generatePrompt(llmPrompt); 
      Serial.println("Generated Description: " + generatedDescription);
      
      String finalImagePrompt = generatedDescription + " " + imageStyle;
      Serial.println("Final Image Prompt: " + finalImagePrompt);

      if (generatedDescription.length() > 0) {
          // B. Generate Image
          Serial.println("Step 2: Generating Image...");
          bool success = gemini->generateImage(finalImagePrompt, filename.c_str());
          
          // If write failed (possibly SD card full), delete oldest and retry
          if (!success) {
              Serial.println("Image save failed. Checking if SD card is full...");
              
              // Try to delete oldest image to free space
              int lowestIndex = fileIndex;
              File dir2 = SD.open("/images");
              if (dir2) {
                while (true) {
                  File entry = dir2.openNextFile();
                  if (!entry) break;
                  
                  if (!entry.isDirectory()) {
                    String name = String(entry.name());
                    if (name.startsWith("img") && name.endsWith(".png")) {
                      int startIdx = 3;
                      int endIdx = name.indexOf(".png");
                      String numStr = name.substring(startIdx, endIdx);
                      int num = numStr.toInt();
                      if (num < lowestIndex && num > 0) {
                        lowestIndex = num;
                      }
                    }
                  }
                  entry.close();
                }
                dir2.close();
                
                // Delete oldest and retry
                if (lowestIndex < fileIndex) {
                  String oldestFile = "/images/img" + String(lowestIndex) + ".png";
                  Serial.println("Deleting oldest image to free space: " + oldestFile);
                  SD.remove(oldestFile);
                  
                  // Retry save
                  Serial.println("Retrying image save...");
                  success = gemini->generateImage(finalImagePrompt, filename.c_str());
                }
              }
          }
          
          if (success) {
              Serial.println("Success! Image saved to " + filename);
              
              // C. Display Image
              displayImageOnEInk(filename.c_str());
              updateSuccess = true;
          } else {
              Serial.println("Failed to generate/save image.");
          }
      } else {
          Serial.println("Failed to generate prompt.");
      }
  } else {
      Serial.println("WiFi not connected. Skipping generation.");
  }

  if (!updateSuccess) {
      Serial.println("Update failed or offline. Displaying random previous image...");
      displayRandomImage();
  }
}

void displayRandomImage() {
    File dir = SD.open("/images");
    if (!dir || !dir.isDirectory()) {
        Serial.println("Failed to open /images directory");
        return;
    }

    // Count files
    int fileCount = 0;
    while (true) {
        File entry = dir.openNextFile();
        if (!entry) {
            // no more files
            break;
        }
        if (!entry.isDirectory()) {
            fileCount++;
        }
        entry.close();
    }
    dir.close();

    if (fileCount == 0) {
        Serial.println("No images found to display.");
        return;
    }

    // Pick random index
    // Seed random if not already done (using micros() or analogRead() if possible)
    randomSeed(micros());
    int randomIndex = random(0, fileCount);
    Serial.print("Picking image index: ");
    Serial.println(randomIndex);

    // Find file at index
    dir = SD.open("/images");
    int currentIndex = 0;
    while (true) {
        File entry = dir.openNextFile();
        if (!entry) {
            break;
        }
        if (!entry.isDirectory()) {
            if (currentIndex == randomIndex) {
                String randomFilename = "/images/" + String(entry.name());
                Serial.println("Displaying fallback image: " + randomFilename);
                displayImageOnEInk(randomFilename.c_str());
                entry.close();
                break;
            }
            currentIndex++;
        }
        entry.close();
    }
    dir.close();
}

void displayLatestImage() {
    File dir = SD.open("/images");
    if (!dir || !dir.isDirectory()) {
        Serial.println("Failed to open /images directory");
        return;
    }

    // Find the highest numbered image file (latest)
    int maxIndex = 0;
    String latestFilename = "";
    
    while (true) {
        File entry = dir.openNextFile();
        if (!entry) {
            break;
        }
        if (!entry.isDirectory()) {
            String name = String(entry.name());
            // Extract number from imgX.png format
            if (name.startsWith("img") && name.endsWith(".png")) {
                int startIdx = 3; // after "img"
                int endIdx = name.indexOf(".png");
                String numStr = name.substring(startIdx, endIdx);
                int num = numStr.toInt();
                if (num > maxIndex) {
                    maxIndex = num;
                    latestFilename = "/images/" + name;
                }
            }
        }
        entry.close();
    }
    dir.close();

    if (latestFilename.length() > 0) {
        Serial.println("Displaying latest image: " + latestFilename);
        displayImageOnEInk(latestFilename.c_str());
    } else {
        Serial.println("No images found to display.");
    }
}

void displayImageOnEInk(const char* filename) {
    Serial.print("Displaying image on E-Ink: ");
    Serial.println(filename);
    
    // IMPORTANT: Uncomment the display initialization at the top of the file
    // and uncomment the appropriate GxEPD2 include for your specific Waveshare model
    
    /* IMPLEMENTATION GUIDE FOR WAVESHARE 7-INCH E-INK:
     * 
     * 1. At the top of this file, uncomment the appropriate GxEPD2 include:
     *    For 7-color (ACeP): #include <GxEPD2_7C.h>
     *    For 3-color: #include <GxEPD2_3C.h>
     *    For B/W: #include <GxEPD2_BW.h>
     * 
     * 2. Uncomment and configure the display object (line ~29):
     *    GxEPD2_7C<GxEPD2_730c, GxEPD2_730c::HEIGHT> display(GxEPD2_730c(CS, DC, RST, BUSY));
     *    Adjust pin numbers: CS=10, DC=9, RST=8, BUSY=7 (or your wiring)
     * 
     * 3. Add PNGdec include at top: #include <PNGdec.h>
     * 
     * 4. Use this code to display PNG files at full 800x480 resolution:
     */
    
    /*
    PNG png;
    File pngFile = SD.open(filename, FILE_READ);
    
    if (!pngFile) {
        Serial.println("Failed to open image file");
        return;
    }
    
    // Open PNG
    int rc = png.openFILE(&pngFile);
    if (rc == PNG_SUCCESS) {
        Serial.printf("Image specs: (%d x %d), %d bpp\n", 
                      png.getWidth(), png.getHeight(), png.getBpp());
        
        // Initialize display
        display.init(115200);
        display.setRotation(1); // Landscape mode for 800x480
        display.setFullWindow();
        display.firstPage();
        
        do {
            display.fillScreen(GxEPD_WHITE);
            
            // Decode and draw PNG
            // The PNG will be drawn at full resolution (800x480)
            rc = png.decode(NULL, 0);
            
        } while (display.nextPage());
        
        display.hibernate();
        png.close();
        Serial.println("Image displayed successfully");
    } else {
        Serial.println("PNG decode failed");
    }
    
    pngFile.close();
    */
    
    // For now, just log that we would display the image
    Serial.println("E-Ink display code is a placeholder. See implementation guide above.");
    Serial.println("Uncomment the GxEPD2 and PNGdec code to enable actual display.");
}

void loop() {
  // Nothing to do here
  delay(1000);
}
