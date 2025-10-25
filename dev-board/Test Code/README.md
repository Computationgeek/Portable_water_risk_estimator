## OLED Display Test for Raspberry Pi Pico

## 📋 Table of Contents
- [Overview](#overview)
- [Hardware Requirements](#hardware-requirements)
- [Pin Configuration](#pin-configuration)
- [Software Setup](#software-setup)
- [Building the Project](#building-the-project)
- [Flashing to Pico](#flashing-to-pico)
- [Code Customization](#code-customization)
- [Troubleshooting](#troubleshooting)
- [Library Reference](#library-reference)

## 🚀 Overview

This test code verifies SSD1306 OLED display functionality on Raspberry Pi Pico. It displays "TEAM DISRUPTORS" using different font sizes and demonstrates basic OLED operations.

## 🔧 Hardware Requirements

### Components Needed:
- Raspberry Pi Pico/Pico W
- SSD1306 OLED Display (128x64, I2C)
- Breadboard and jumper wires
- Micro USB cable

### Specifications:
- **Display**: SSD1306, 128x64 pixels, I2C interface
- **I2C Address**: 0x3C (default) or 0x3D
- **Voltage**: 3.3V operation

## 📍 Pin Configuration

### Wiring Diagram:
```
PICO PIN → OLED PIN → DESCRIPTION
3.3V     → VCC      → Power (3.3V ONLY)
GND      → GND      → Ground
GP12     → SDA      → I2C Data line  
GP13     → SCL      → I2C Clock line
```

### Pin Details:
| Pico GPIO | Function | OLED Pin | Notes |
|-----------|----------|----------|-------|
| GP12      | I2C0 SDA | SDA      | Data line with pull-up |
| GP13      | I2C0 SCL | SCL      | Clock line with pull-up |
| 3.3V      | Power    | VCC      | **DO NOT USE 5V** |
| GND       | Ground   | GND      | Common ground |

**⚠️ Important**: Some displays need external 4.7KΩ pull-up resistors on SDA/SCL lines if they don't have built-in ones.

## 💻 Software Setup

### Prerequisites:
- Raspberry Pi Pico C/C++ SDK
- CMake (version 3.13 or higher)
- ARM GCC toolchain
- VSCode with Pico extension (recommended)

### Step-by-Step Setup:

#### 1. Clone the Repository
```bash
# Clone main repository
git clone https://github.com/TeamDisruptors/PWREUV.git
cd PWREUV/dev-board/Code/test-code/oled-display-test
```

#### 2. Initialize the OLED Library
```bash
# Method 1: Clone library manually
cd lib
git clone https://github.com/Harbys/pico-ssd1306.git
cd ..

# Method 2: If using git submodules
git submodule update --init --recursive
```

#### 3. Verify Project Structure
```bash
# Your folder should look like this:
oled-display-test/
├── CMakeLists.txt
├── README.md
├── src/
│   └── oled_test.cpp
└── lib/
    └── pico-ssd1306/
        ├── ssd1306.h
        ├── textRenderer/
        └── CMakeLists.txt
```

## 🛠️ Building the Project

### Clean Build (Recommended for first time):
```bash
# Navigate to project directory
cd oled-display-test

# Create and enter build directory
mkdir build
cd build

# Configure project with CMake
cmake ..

# Compile the code using 4 CPU cores
make -j4
```

### After Making Changes:
```bash
# If you modify the code, just run:
make -j4

# For complete rebuild:
rm -rf build
mkdir build && cd build
cmake .. && make -j4
```

### Expected Build Output:
```
[  0%] Building CXX object libs/pico-ssd1306/CMakeFiles/pico_ssd1306.dir/ssd1306.cpp.o
[ 50%] Building CXX object CMakeFiles/oled_display_test.dir/src/oled_test.cpp.o
[100%] Linking CXX executable oled_display_test.elf
[100%] Built target oled_display_test
```

## 📤 Flashing to Pico

### Method 1: UF2 File (Recommended)
```bash
# After successful build, you'll have:
ls -la *.uf2
# oled_display_test.uf2

# Flash steps:
1. Disconnect Pico from USB
2. Press and hold BOOTSEL button on Pico
3. Connect USB cable while holding BOOTSEL
4. Release BOOTSEL - Pico appears as USB drive (RPI-RP2)
5. Drag and drop oled_display_test.uf2 to the drive
6. Pico automatically reboots and runs the program
```

### Method 2: Using picotool (Advanced)
```bash
# Install picotool first
sudo apt install picotool

# Flash the binary
picotool load oled_display_test.uf2

# Or flash directly from ELF file
picotool load oled_display_test.elf
```

## 🎨 Code Customization

### Changing Display Text:
```cpp
// In src/oled_test.cpp, modify these lines:
drawText(&display, font_8x8, "YOUR TEXT HERE", 0, 0);
drawText(&display, font_12x16, "ANOTHER TEXT", 0, 16);
```

### Available Fonts:
```cpp
// Small font (5x8 pixels)
drawText(&display, font_5x8, "Small Text", x, y);

// Medium font (8x8 pixels) - DEFAULT
drawText(&display, font_8x8, "Medium Text", x, y);

// Large font (12x16 pixels)
drawText(&display, font_12x16, "Large Text", x, y);

// Extra large font (16x32 pixels)
drawText(&display, font_16x32, "X-Large Text", x, y);
```

### Changing Display Orientation:
```cpp
// Normal orientation (default)
display.setOrientation(0);

// Flipped orientation (180 degrees)
display.setOrientation(1);
```

### Changing Text Position:
```cpp
// Syntax: drawText(&display, font, "text", x, y)
// x: horizontal position (0-127)
// y: vertical position (0-63, but depends on font height)

// Examples:
drawText(&display, font_8x8, "Top Left", 0, 0);
drawText(&display, font_8x8, "Center", 40, 28);
drawText(&display, font_8x8, "Bottom", 0, 56);
```

### Changing I2C Address:
```cpp
// If display doesn't work with 0x3C, try 0x3D
SSD1306 display = SSD1306(i2c0, 0x3D, Size::W128xH64);
```

## 🐛 Troubleshooting

### Common Issues and Solutions:

#### 1. Display Not Working (Blank Screen)
```bash
# Check I2C connection
cd build
make -j4
# If no errors, hardware issue likely

# Solutions:
# - Try alternative I2C address (0x3D instead of 0x3C)
# - Check wiring: 3.3V (NOT 5V), GND, SDA, SCL
# - Add external 4.7KΩ pull-up resistors to SDA/SCL
# - Verify display power LED is on
```

#### 2. Library Not Found Error
```bash
fatal error: ssd1306.h: No such file or directory

# Solution:
# Ensure library is in correct location:
ls lib/pico-ssd1306/ssd1306.h

# Reinitialize if missing:
cd lib
rm -rf pico-ssd1306
git clone https://github.com/Harbys/pico-ssd1306.git
cd ../build
cmake .. && make -j4
```

#### 3. CMake Configuration Errors
```bash
# If CMake fails, check PICO_SDK_PATH:
echo $PICO_SDK_PATH

# If not set, export it:
export PICO_SDK_PATH=/path/to/your/pico-sdk

# Or set in CMake command:
cmake -DPICO_SDK_PATH=/path/to/pico-sdk ..
```

#### 4. I2C Communication Errors
```cpp
// Add debug code to check I2C communication:
#include <stdio.h>

// Add this after I2C initialization:
printf("Scanning I2C devices...\n");
for (int addr = 1; addr < 127; addr++) {
    if (i2c_read_blocking(i2c0, addr, NULL, 1, false) > 0) {
        printf("Found device at: 0x%02X\n", addr);
    }
}
```

#### 5. Font Too Large for Screen
```cpp
// If text doesn't fit, reduce font size or text length:
// Instead of:
drawText(&display, font_16x32, "LONG TEXT", 0, 0);

// Use:
drawText(&display, font_12x16, "SHORT", 0, 0);
// Or split text:
drawText(&display, font_8x8, "LINE 1", 0, 0);
drawText(&display, font_8x8, "LINE 2", 0, 16);
```

## 📚 Library Reference

### Key Functions:
```cpp
// Display control
display.clear();          // Clear screen
display.sendBuffer();     // Update display
display.setOrientation(0|1); // Set orientation

// Text rendering
drawText(&display, font, "text", x, y);

// Available fonts
font_5x8, font_8x8, font_12x16, font_16x32
```

### Display Sizes:
```cpp
Size::W128xH64    // 128x64 pixels (most common)
Size::W128xH32    // 128x32 pixels
Size::W64xH48     // 64x48 pixels
```

## 🎯 Quick Command Reference

```bash
# Build from scratch
mkdir build && cd build && cmake .. && make -j4

# Rebuild after changes
cd build && make -j4

# Clean build
rm -rf build && mkdir build && cd build && cmake .. && make -j4

# Check I2C devices (if debug code added)
minicom -D /dev/ttyACM0 -b 115200
```

## 📞 Support

If you encounter issues:
1. Check wiring connections
2. Verify all steps in this README
3. Check troubleshooting section
4. Ensure Pico SDK is properly installed

**Happy Coding! 🚀**
