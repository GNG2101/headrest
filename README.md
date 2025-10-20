# Headrest Control System

A modular Arduino-based control system for a headrest device with haptic feedback, buzzer alerts, and LCD display. The system provides multiple operating modes controlled via a joystick interface with touch sensor feedback.

## Features

- **4 Operating Modes**:
  - `NONE`: No output
  - `MOTORS`: Haptic vibration only
  - `BUZZER`: Audio alert only
  - `BOTH`: Combined haptic and audio feedback

- **Input Controls**:
  - Analog joystick for mode selection
  - 3-second button hold activation
  - Touch sensor with LED feedback

- **Output Devices**:
  - Dual DRV2605L haptic motor drivers (via I2C multiplexer)
  - Passive buzzer
  - 16x2 LCD display with I2C interface

## Hardware Requirements

### Components
- Arduino board (Uno, Nano, Mega, etc.)
- 2x DRV2605L Haptic Motor Driver boards
- TCA9548A I2C Multiplexer
- 16x2 LCD with I2C interface (address 0x27)
- Analog joystick module
- Push button
- Touch sensor
- Passive buzzer
- LRA motors (for haptic feedback)

### Pin Connections

| Component | Pin | Type |
|-----------|-----|------|
| Main Button | 2 | Digital (INPUT_PULLUP) |
| Touch Sensor | 3 | Digital Input |
| Joystick Switch | 8 | Digital (INPUT_PULLUP) |
| Buzzer | 9 | PWM Output |
| LED | 13 | Digital Output |
| Joystick X-axis | A0 | Analog Input |
| Joystick Y-axis | A1 | Analog Input |
| I2C SDA | SDA | I2C |
| I2C SCL | SCL | I2C |

### I2C Addresses
- TCA9548A Multiplexer: `0x70`
- LCD Display: `0x27`
- DRV2605L #1: Channel 0 on multiplexer
- DRV2605L #2: Channel 1 on multiplexer

## Project Structure

```
headrest/
├── README.md                       # This file
├── LICENSE                         # License file
├── src/                            # Main source code
│   ├── headrest.ino               # Main sketch
│   ├── ModeManager.h              # Mode state management
│   ├── ModeManager.cpp
│   ├── HapticController.h         # Haptic motor control
│   ├── HapticController.cpp
│   ├── DisplayManager.h           # LCD display control
│   ├── DisplayManager.cpp
│   ├── InputHandler.h             # Input processing
│   ├── InputHandler.cpp
│   ├── BuzzerController.h         # Buzzer control
│   └── PinConfig.h                # Pin definitions
│
└── modules/                        # Individual module tests
    ├── ModeManager/
    │   ├── ModeManager.h
    │   ├── ModeManager.cpp
    │   └── ModeManager.ino        # Standalone test
    ├── HapticController/
    │   ├── HapticController.h
    │   ├── HapticController.cpp
    │   └── HapticController.ino   # Standalone test
    ├── DisplayManager/
    │   ├── DisplayManager.h
    │   ├── DisplayManager.cpp
    │   └── DisplayManager.ino     # Standalone test
    ├── InputHandler/
    │   ├── InputHandler.h
    │   ├── InputHandler.cpp
    │   └── InputHandler.ino       # Standalone test
    └── BuzzerController/
        ├── BuzzerController.h
        ├── BuzzerController.cpp
        └── BuzzerController.ino   # Standalone test
```

## Dependencies

Install the following libraries before compiling:

- **Wire** (built-in)
- **Adafruit_DRV2605** - For haptic motor control
- **LiquidCrystal_I2C** - For LCD display

### Installing Libraries with Arduino CLI

```powershell
arduino-cli lib install "Adafruit DRV2605 Library"
arduino-cli lib install "LiquidCrystal I2C"
```

## Compilation and Upload

### Prerequisites

1. **Install Arduino CLI** (if not already installed):
   ```powershell
   winget install Arduino.ArduinoCLI
   ```

2. **Configure Arduino CLI**:
   ```powershell
   arduino-cli config init
   arduino-cli core update-index
   ```

3. **Install Arduino AVR Core** (for Arduino Uno/Nano/Mega):
   ```powershell
   arduino-cli core install arduino:avr
   ```

### Compile the Project

Navigate to the project directory and compile:

```powershell
# Navigate to project directory
cd C:\Users\brosi\Desktop\headrest

# Compile for Arduino Uno
arduino-cli compile --fqbn arduino:avr:uno src/

# Compile for Arduino Nano
arduino-cli compile --fqbn arduino:avr:nano src/

# Compile for Arduino Mega
arduino-cli compile --fqbn arduino:avr:mega src/
```

### Upload to Arduino

1. **Find your Arduino port**:
   ```powershell
   arduino-cli board list
   ```

2. **Upload the sketch**:
   ```powershell
   # For Arduino Uno (replace COM3 with your port)
   arduino-cli upload -p COM3 --fqbn arduino:avr:uno src/

   # For Arduino Nano
   arduino-cli upload -p COM3 --fqbn arduino:avr:nano src/

   # For Arduino Mega
   arduino-cli upload -p COM3 --fqbn arduino:avr:mega src/
   ```

### One-Command Compile and Upload

```powershell
arduino-cli compile --upload -p COM3 --fqbn arduino:avr:uno src/
```

## Testing Individual Modules

Each module includes a standalone test sketch. To test a module:

```powershell
# Test ModeManager
arduino-cli compile --upload -p COM3 --fqbn arduino:avr:uno modules/ModeManager/

# Test HapticController
arduino-cli compile --upload -p COM3 --fqbn arduino:avr:uno modules/HapticController/

# Test DisplayManager
arduino-cli compile --upload -p COM3 --fqbn arduino:avr:uno modules/DisplayManager/

# Test InputHandler
arduino-cli compile --upload -p COM3 --fqbn arduino:avr:uno modules/InputHandler/

# Test BuzzerController
arduino-cli compile --upload -p COM3 --fqbn arduino:avr:uno modules/BuzzerController/
```

## Usage

### Operation

1. **Power on** - LCD displays "System Ready"
2. **Select Mode** - Move joystick:
   - **Up**: NONE
   - **Right**: MOTORS (Vibration)
   - **Down**: BUZZER
   - **Left**: BOTH (All outputs)
3. **Activate** - Hold button for 3 seconds
4. **Deactivate** - Release button

### LED Indicator
- **LED ON**: Touch sensor not touched
- **LED OFF**: Touch sensor touched

### Serial Monitor

Open the serial monitor at **115200 baud** to view debug information:

```powershell
arduino-cli monitor -p COM3 -c baudrate=115200
```

## Troubleshooting

### Compilation Errors

**Problem**: `fatal error: Adafruit_DRV2605.h: No such file or directory`

**Solution**: Install missing libraries:
```powershell
arduino-cli lib install "Adafruit DRV2605 Library"
```

**Problem**: `fatal error: LiquidCrystal_I2C.h: No such file or directory`

**Solution**:
```powershell
arduino-cli lib install "LiquidCrystal I2C"
```

### Upload Issues

**Problem**: `Error opening serial port`

**Solution**:
- Check the COM port with `arduino-cli board list`
- Ensure no other program is using the serial port
- Try unplugging and reconnecting the Arduino

**Problem**: LCD shows garbled text

**Solution**:
- Check I2C address (default is 0x27, some use 0x3F)
- Run an I2C scanner to find the correct address
- Update `LCD_ADDR` in module headers if needed

**Problem**: Motors don't vibrate

**Solution**:
- Verify TCA9548A multiplexer connections
- Check DRV2605L boards are on channels 0 and 1
- Ensure LRA motors are properly connected
- Test with module test sketch: `modules/HapticController/HapticController.ino`

## License

See [LICENSE](LICENSE) file for details.

## Author

Built with modular architecture for easy testing and maintenance.
