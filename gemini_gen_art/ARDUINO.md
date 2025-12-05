# Arduino Hardware Assembly Guide

Complete guide for assembling the Gemini Generative Art E-Ink Display with Arduino R4 WiFi.

## Components List

### Required Hardware

| Component | Specification | Purpose |
|-----------|--------------|---------|
| **Arduino UNO R4 WiFi** | Official board | Main controller with WiFi |
| **Waveshare 7" E-Ink Display** | 800x480, 7-color (ACeP) | Image display |
| **TF/Micro SD Card Module** | SPI interface | Image storage |
| **Micro SD Card** | 4GB+ (FAT32) | Store images and config |
| **18650 Battery** | 3.7V Li-ion | Power source |
| **18650 Battery Holder** | Single cell | Battery mounting |
| **MT3608 DC-DC Boost Converter** | Step-up to 5V | Power regulation |
| **Jumper Wires** | Male-to-Female | Connections |
| **Breadboard** (optional) | For prototyping | Testing connections |

### Tools Needed
- Soldering iron (if permanent connections needed)
- Multimeter (for voltage testing)
- Wire strippers
- Small screwdriver

---

## Power System Wiring

### MT3608 DC-DC Boost Converter Setup

The MT3608 steps up the 18650 battery voltage (3.7V) to 5V for the Arduino.

**MT3608 Connections:**
```
Battery Holder → MT3608 → Arduino
```

**Detailed Wiring:**

1. **Battery to MT3608:**
   - Battery Holder `+` (positive) → MT3608 `IN+`
   - Battery Holder `-` (negative) → MT3608 `IN-`

2. **MT3608 Output Adjustment:**
   - **IMPORTANT**: Adjust output voltage to 5V BEFORE connecting to Arduino
   - Use a multimeter to measure voltage between `OUT+` and `OUT-`
   - Turn the potentiometer (small screw) clockwise to increase voltage
   - Set to exactly **5.0V** (Arduino safe range: 4.5-5.5V)

3. **MT3608 to Arduino:**
   - MT3608 `OUT+` → Arduino `5V` pin
   - MT3608 `OUT-` → Arduino `GND` pin

**Power System Diagram:**
```
┌─────────────┐
│  18650      │
│  Battery    │ 3.7V
│  (3.7V)     │
└──────┬──────┘
       │
       │ + / -
       │
┌──────▼──────┐
│   MT3608    │
│  DC-DC      │ Boost to 5V
│  Converter  │
└──────┬──────┘
       │
       │ 5V / GND
       │
┌──────▼──────┐
│  Arduino    │
│  R4 WiFi    │
└─────────────┘
```

**⚠️ Safety Notes:**
- Always check voltage with multimeter before connecting to Arduino
- Never exceed 5.5V - this can damage the Arduino
- Ensure correct polarity (+ to +, - to -)
- Use a battery with protection circuit to prevent over-discharge

---

## SD Card Module Wiring

The TF/Micro SD card module uses SPI interface.

**SD Card Module Pins:**

| SD Module Pin | Arduino Pin | Description |
|--------------|-------------|-------------|
| VCC | 5V | Power (5V) |
| GND | GND | Ground |
| MISO | Pin 12 | Master In Slave Out |
| MOSI | Pin 11 | Master Out Slave In |
| SCK | Pin 13 | Serial Clock |
| CS | Pin 4 | Chip Select |

**Wiring Diagram:**
```
SD Card Module          Arduino R4 WiFi
┌─────────────┐         ┌─────────────┐
│ VCC         │────────→│ 5V          │
│ GND         │────────→│ GND         │
│ MISO        │────────→│ Pin 12      │
│ MOSI        │←────────│ Pin 11      │
│ SCK         │←────────│ Pin 13      │
│ CS          │←────────│ Pin 4       │
└─────────────┘         └─────────────┘
```

**SD Card Preparation:**
1. Format SD card as **FAT32**
2. Create `config.json` file on root
3. Insert card into module before powering on

---

## Waveshare E-Ink Display Wiring

The 7-inch E-Ink display connects via SPI with additional control pins.

**E-Ink Display Pins:**

| Display Pin | Arduino Pin | Description |
|------------|-------------|-------------|
| VCC | 5V | Power (5V) |
| GND | GND | Ground |
| DIN (MOSI) | Pin 11 | Data In (shared with SD) |
| CLK (SCK) | Pin 13 | Clock (shared with SD) |
| CS | Pin 10 | Chip Select |
| DC | Pin 9 | Data/Command |
| RST | Pin 8 | Reset |
| BUSY | Pin 7 | Busy Signal |

**Wiring Diagram:**
```
E-Ink Display           Arduino R4 WiFi
┌─────────────┐         ┌─────────────┐
│ VCC         │────────→│ 5V          │
│ GND         │────────→│ GND         │
│ DIN (MOSI)  │←────────│ Pin 11      │ (shared with SD)
│ CLK (SCK)   │←────────│ Pin 13      │ (shared with SD)
│ CS          │←────────│ Pin 10      │
│ DC          │←────────│ Pin 9       │
│ RST         │←────────│ Pin 8       │
│ BUSY        │────────→│ Pin 7       │
└─────────────┘         └─────────────┘
```

**Notes:**
- MOSI (Pin 11) and SCK (Pin 13) are shared between SD card and E-Ink display
- Different CS (Chip Select) pins allow Arduino to address each device separately
- BUSY pin tells Arduino when display is ready for next command

---

## Complete System Wiring Diagram

```
                    ┌──────────────────────────────┐
                    │     Arduino UNO R4 WiFi      │
                    │                              │
    ┌──────────────→│ 5V                           │
    │               │ GND ←────────────────────────┼──┐
    │               │                              │  │
    │               │ Pin 4  (SD CS)               │  │
    │               │ Pin 7  (E-Ink BUSY)          │  │
    │               │ Pin 8  (E-Ink RST)           │  │
    │               │ Pin 9  (E-Ink DC)            │  │
    │               │ Pin 10 (E-Ink CS)            │  │
    │               │ Pin 11 (MOSI - shared)       │  │
    │               │ Pin 12 (MISO - SD only)      │  │
    │               │ Pin 13 (SCK - shared)        │  │
    │               └──────────────────────────────┘  │
    │                                                 │
┌───┴────┐         ┌─────────────┐    ┌──────────────┴┐
│ MT3608 │         │  SD Card    │    │   E-Ink       │
│ 5V Out │         │  Module     │    │   Display     │
└───┬────┘         └─────────────┘    └───────────────┘
    │
┌───┴────┐
│ 18650  │
│ Battery│
└────────┘
```

---

## Breadboard Layout (Recommended)

Using a breadboard makes connections cleaner and easier to troubleshoot.

### Breadboard Organization

```
Breadboard Layout (Top View)

Power Rails:
[+] ←─ MT3608 OUT+ (5V)
[-] ←─ MT3608 OUT- (GND)

Components:
┌─────────────────────────────────────────────────────┐
│  [+] Power Rail (5V from MT3608)                    │
│  [-] Ground Rail                                     │
│                                                      │
│  ┌──────────┐         ┌──────────┐                 │
│  │ SD Card  │         │ Arduino  │                  │
│  │ Module   │         │ R4 WiFi  │                  │
│  └──────────┘         └──────────┘                  │
│                                                      │
│  Jumper wires connect:                              │
│  - Power rails to all VCC/GND pins                  │
│  - SPI pins (11, 12, 13) to both SD and Display    │
│  - Individual control pins (CS, DC, RST, BUSY)     │
└─────────────────────────────────────────────────────┘
```

### Breadboard Wiring Steps

**1. Power Distribution:**
- Connect MT3608 `OUT+` to breadboard `+` rail (red)
- Connect MT3608 `OUT-` to breadboard `-` rail (blue/black)
- This provides 5V and GND to all components

**2. Arduino Placement:**
- Place Arduino next to breadboard (or use breadboard-compatible headers)
- Connect Arduino `5V` to breadboard `+` rail
- Connect Arduino `GND` to breadboard `-` rail

**3. SD Card Module:**
- Insert SD module into breadboard
- Connect module `VCC` to `+` rail
- Connect module `GND` to `-` rail
- Wire SPI pins directly to Arduino (11, 12, 13, 4)

**4. E-Ink Display:**
- Display typically has ribbon cable, not breadboard-compatible
- Use jumper wires from display board to Arduino pins
- Connect display `VCC` to breadboard `+` rail
- Connect display `GND` to breadboard `-` rail

**Benefits of Breadboard:**
- ✅ Easy to modify connections
- ✅ Cleaner power distribution
- ✅ No soldering required for testing
- ✅ Easy troubleshooting (can swap components)
- ✅ Organized layout

**Tip:** Use different colored jumper wires:
- **Red**: Power (5V)
- **Black**: Ground
- **Yellow/Orange**: SPI signals (MOSI, MISO, SCK)
- **Green/Blue**: Control signals (CS, DC, RST, BUSY)

---

## Assembly Steps

### Step 1: Power System Assembly

1. **Insert battery** into 18650 holder
2. **Connect battery to MT3608:**
   - Red wire (+) to IN+
   - Black wire (-) to IN-
3. **Adjust MT3608 voltage:**
   - Connect multimeter to OUT+ and OUT-
   - Turn potentiometer until reading shows **5.0V**
   - Disconnect multimeter
4. **Test power:**
   - Measure voltage again to confirm 5V
   - Do NOT connect to Arduino yet

### Step 2: SD Card Module

1. **Connect SD module to breadboard** (if using)
2. **Wire to Arduino:**
   - VCC → 5V
   - GND → GND
   - MISO → Pin 12
   - MOSI → Pin 11
   - SCK → Pin 13
   - CS → Pin 4
3. **Prepare SD card:**
   - Format as FAT32
   - Copy `config.json` to root
   - Insert into module

### Step 3: E-Ink Display

1. **Connect display ribbon cable** to display board
2. **Wire display to Arduino:**
   - VCC → 5V
   - GND → GND
   - DIN → Pin 11 (shared with SD)
   - CLK → Pin 13 (shared with SD)
   - CS → Pin 10
   - DC → Pin 9
   - RST → Pin 8
   - BUSY → Pin 7

### Step 4: Power Connection

1. **Double-check all connections**
2. **Verify MT3608 output is 5V**
3. **Connect power:**
   - MT3608 OUT+ → Arduino 5V
   - MT3608 OUT- → Arduino GND
4. **Power on** - Arduino should boot

### Step 5: Upload Code

1. **Connect USB-C cable** to Arduino
2. **Upload sketch** via Arduino IDE
3. **Open Serial Monitor** (115200 baud)
4. **Verify initialization:**
   - SD card detected
   - WiFi connected
   - Config loaded

---

## Troubleshooting

### Power Issues

**Arduino doesn't power on:**
- Check MT3608 output voltage (should be 5V)
- Verify battery is charged (3.7V minimum)
- Check polarity of all connections
- Ensure battery holder contacts are clean

**Arduino resets randomly:**
- Voltage may be too low - charge battery
- MT3608 may not provide enough current - check specifications
- Add capacitor (100µF) across MT3608 output for stability

### SD Card Issues

**SD card not detected:**
- Verify FAT32 format
- Check all SPI connections (MISO, MOSI, SCK, CS)
- Try different SD card (some cards are incompatible)
- Ensure CS pin is correct (Pin 4)

**Config file not found:**
- File must be named exactly `config.json`
- Must be in root directory (not in folder)
- Check file isn't corrupted

### E-Ink Display Issues

**Display doesn't update:**
- Uncomment display code in `arduino_app.ino`
- Verify all pins connected correctly
- Check BUSY pin - should go HIGH when display is working
- Ensure correct GxEPD2 library variant for your display model

**Display shows garbage:**
- Wrong display driver selected - check model number
- Incorrect pin configuration
- SPI conflict with SD card - verify CS pins are different

### WiFi Issues

**Can't connect to WiFi:**
- Verify SSID and password in `config.json`
- Check WiFi is 2.4GHz (R4 WiFi doesn't support 5GHz)
- Move closer to router
- Check Serial Monitor for error messages

---

## Power Consumption & Battery Life

**Typical Current Draw:**
- Arduino R4 WiFi: ~100mA (idle), ~200mA (WiFi active)
- E-Ink Display: ~40mA (updating), ~0mA (idle - persistent display)
- SD Card: ~50mA (reading/writing), ~1mA (idle)

**Battery Life Estimate:**
- 18650 battery: ~2500mAh typical
- Daily update (1 minute active): ~2-3 months per charge
- Hourly updates: ~1-2 weeks per charge

**Power Saving Tips:**
- E-Ink displays consume no power when idle (image persists)
- Arduino can sleep between updates (not implemented yet)
- Use higher capacity 18650 (3000-3500mAh) for longer runtime

---

## Final Checklist

Before first power-on:

- [ ] MT3608 output verified at 5.0V with multimeter
- [ ] All ground connections secure
- [ ] SD card formatted (FAT32) with `config.json`
- [ ] E-Ink display ribbon cable connected
- [ ] All SPI pins correct (Pin 11, 12, 13)
- [ ] Unique CS pins (SD=4, Display=10)
- [ ] Battery charged (>3.7V)
- [ ] Code uploaded via USB
- [ ] Serial Monitor ready (115200 baud)

**First Boot:**
1. Power on with battery
2. Watch Serial Monitor for initialization
3. Verify WiFi connection
4. Wait for first image generation
5. Check E-Ink display updates

---

## Safety Warnings

⚠️ **IMPORTANT SAFETY NOTES:**

1. **Voltage**: Never exceed 5.5V on Arduino 5V pin - can permanently damage board
2. **Polarity**: Always verify + and - connections before powering on
3. **Battery**: Use 18650 with protection circuit to prevent over-discharge
4. **Charging**: Remove battery from circuit to charge (or use charging module)
5. **Short Circuits**: Double-check all connections before applying power
6. **Heat**: MT3608 may get warm during operation - this is normal
7. **E-Ink**: Never disconnect display while updating - can damage screen

---

## Next Steps

Once hardware is assembled and tested:

1. Review [README.md](README.md) for software configuration
2. Edit `config.json` with your WiFi and API credentials
3. Test image generation and display
4. Adjust `updateIntervalHours` for your preferred schedule
5. Consider adding a power switch for easy on/off

For software setup and code modifications, see the main [README.md](README.md).
