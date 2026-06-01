# Touch & Wireless Motor Controller - Flashing & Connections Guide

## Flashing Firmware to Arduino Nano 33 BLE

### Prerequisites
- Arduino Nano 33 BLE board
- USB cable (USB-C for Nano 33 BLE)
- PlatformIO CLI installed (`platformio` command available)
- J-Link debugger (optional, for faster uploads via jlink protocol)

### Flashing Methods

#### Method 1: Using PlatformIO CLI (Recommended)
```powershell
cd c:\ArduinoWorkspace\TouchAndWireLessMotorController

# Build the firmware
platformio run -e nano33ble

# Upload to board (connect via USB)
platformio run -e nano33ble -t upload

# Monitor serial output (optional, at 115200 baud)
platformio device monitor -e nano33ble
```

#### Method 2: Using VS Code
1. Open the project in VS Code
2. Click **PlatformIO** icon in left sidebar
3. Expand **nano33ble** environment
4. Click **Upload** or **Build & Upload**
5. Optionally click **Monitor** to view serial output

#### Method 3: Using J-Link Programmer (Fastest)
```powershell
# Connect J-Link to SWD pins on the board, then run:
platformio run -e nano33ble -t upload
```

---

## Hardware Connections

### Pin Mapping (from `include/config.h`)

| Component | Pin(s) | Type | Notes |
|-----------|--------|------|-------|
| Motor PWM | 3 | PWM Output | Speed control (0-255) |
| Motor IN1 | 5 | Digital Output | Direction control (forward) |
| Motor IN2 | 6 | Digital Output | Direction control (backward) |
| Motor STBY | 9 | Digital Output | Motor standby/enable |
| Touch Sensor | 2 | Digital Input | TTP223 capacitive touch module |
| OLED Display | SDA/SCL | I2C | 128x64 SSD1306 via I2C (pins 12/13) |
| BLE | Built-in | Wireless | Arduino Nano 33 BLE (integrated) |

### Wiring Diagram

```
Arduino Nano 33 BLE
┌─────────────────────────────┐
│  USB-C                      │
│  GND ━━━━━━━━ Motor GND     │
│  5V  ━━━━━━━━ Motor +5V     │
│                             │
│  Pin 3  ━━━ Motor PWM       │
│  Pin 5  ━━━ Motor IN1       │
│  Pin 6  ━━━ Motor IN2       │
│  Pin 9  ━━━ Motor STBY      │
│                             │
│  Pin 2  ━━━ Touch Sensor    │
│  GND    ━━━ Touch GND       │
│  3.3V   ━━━ Touch +3.3V     │
│                             │
│  Pin 12 (SDA) ━━ OLED SDA   │
│  Pin 13 (SCL) ━━ OLED SCL   │
│  GND         ━━ OLED GND    │
│  3.3V        ━━ OLED +3.3V  │
└─────────────────────────────┘
```

### Component Details

#### 1. Motor Driver (TB6612FNG)
```
TB6612FNG Motor Driver
┌───────────────────────┐
│                       │
│ A01 → Motor lead 1    │
│ A02 → Motor lead 2    │
│                       │
│ VCC ← 3.3V            │
│ GND ← Arduino GND     │
│ VM  ← 6V motor supply │
│ STBY ← Pin 9          │
│ PWMA ← Pin 3          │
│ AIN1 ← Pin 5          │
│ AIN2 ← Pin 6          │
└───────────────────────┘
```

- Motor leads: connect the two motor wires to `A01` and `A02`.
- `VM` is the motor battery/supply (6V for your N20 gear motor).
- `VCC` is logic supply from the Nano 33 BLE `3.3V` pin.
- `GND` must be common with the Nano and motor supply ground.

#### 2. Motor (N20 DC Gear Motor)
```
N20 Motor
┌──────────────┐
│              │
│ Wire 1 ← A01 │
│ Wire 2 ← A02 │
│              │
└──────────────┘
```

- Your motor is powered by the TB6612 `VM` pin and controlled through `PWMA`/`AIN1`/`AIN2`.
- For forward/reverse, `AIN1` and `AIN2` are switched by the Nano.

#### 3. Touch Sensor (TTP223)
```
TTP223 Touch Module
┌──────────────┐
│              │
│ VCC ← 3.3V   │
│ GND ← GND    │
│ OUT ← Pin 2  │
└──────────────┘
```

- `OUT` goes to Nano pin `D2`.
- `VCC` is `3.3V`; do not power the module from 5V when using Nano 33 BLE.

#### 4. OLED Display (SSD1306)
```
SSD1306 OLED Display
┌──────────────┐
│              │
│ VCC ← 3.3V   │
│ GND ← GND    │
│ SDA ← Pin 12 │
│ SCL ← Pin 13 │
└──────────────┘
```

- Use I2C lines `SDA` and `SCL` on the Nano 33 BLE.
- If your display has address jumpers, leave default `0x3C`.

#### 5. BLE (Built-in)
- The Arduino Nano 33 BLE has BLE built into the board.
- No external wiring needed.
- Your code advertises the board as `Motor`.

---

## Testing Checklist

After flashing, verify the following:

### Serial Output Test
```powershell
platformio device monitor -e nano33ble
```
**Expected**: You should see startup messages and debug logs (115200 baud)

### Touch Sensor Test
1. Connect the touch module to Pin 2
2. Touch the module pad
3. **Expected**: Serial output shows touch events or motor responds

### Motor Test
1. Apply 5V+ and GND to motor driver
2. Ensure motor is connected to OUT1 and OUT2
3. Open serial monitor
4. **Expected**: Motor spins at variable speeds or in response to commands

### OLED Display Test
1. Connect OLED via I2C (Pin 12=SDA, Pin 13=SCL)
2. Flash the firmware
3. **Expected**: Display shows status, speed level, and connection info

### BLE Test
1. Use a phone BLE scanner app (e.g., "BLE Scanner" on Android)
2. Look for `MotorController` device
3. **Expected**: Device appears and is connectable

---

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Upload fails with "Unknown upload protocol" | ✅ Already fixed (`upload_protocol = jlink` in platformio.ini) |
| "uint8_t does not name a type" | ✅ Already fixed (`#include <Arduino.h>` in config.h) |
| Serial monitor shows no output | Verify USB cable, check serial port in Device Manager |
| Motor doesn't respond | Check motor power supply, verify pins 3/5/6/9 connections |
| Touch sensor not responding | Verify Pin 2 connection, check TTP223 module has power |
| OLED displays nothing | Verify I2C pins (12/13), check address (usually 0x3C) |
| BLE doesn't advertise | Check battery/power, verify USB connection to reset board |

---

## Build & Upload Example (Full Workflow)

```powershell
# Navigate to project
cd c:\ArduinoWorkspace\TouchAndWireLessMotorController

# Clean previous build (optional)
platformio run -e nano33ble -t clean

# Build project
platformio run -e nano33ble

# Upload to board
platformio run -e nano33ble -t upload

# Monitor device
platformio device monitor -e nano33ble

# Press Ctrl+C to exit monitor
```

---

## Useful Links
- [Arduino Nano 33 BLE Datasheet](https://docs.arduino.cc/hardware/nano-33-ble)
- [SSD1306 OLED Library](https://github.com/adafruit/Adafruit_SSD1306)
- [ArduinoBLE Library](https://github.com/arduino-libraries/ArduinoBLE)
- [PlatformIO Docs](https://docs.platformio.org)
