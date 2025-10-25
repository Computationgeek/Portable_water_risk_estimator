# 💧 PWREUV Development Board

> **Portable Water Risk Estimator with UV Inactivation**  
> *A compact, modular platform for real-time water quality analysis*

---

## 🚀 Overview

The **PWREUV Development Board** is a sophisticated, all-in-one prototyping platform designed for rapid development of water quality monitoring systems. It integrates **sensors, user interface, and power management** in a single plug-and-play solution, accelerating your path from concept to field deployment.

### 🎯 **Why This Board Matters**

| Problem | Our Solution |
|---------|-------------|
| ❌ Lab kits are slow & bulky | ✅ **Portable & instant results** |
| ❌ Breadboards fail in field | ✅ **Robust, production-ready design** |
| ❌ Complex wiring errors | ✅ **Modular plug-and-play sensors** |
| ❌ No immediate feedback | ✅ **Clear visual & haptic alerts** |

---

## ✨ Key Features

### 🔬 **Sensor Integration**
- **JST-XH connectors** for TDS, turbidity, and temperature sensors
- **Plug-and-play** modularity with repeatable wiring
- **Expansion headers** for future UV, pump, or relay modules

### 🖥️ **User Experience**
- **SSD1306 OLED display** for real-time data visualization
- **RGB status LEDs** (Green/Yellow/Red) for instant water quality feedback
- **Haptic vibration motor** for silent alerts
- **Tactile buttons** for intuitive navigation

### ⚡ **Power & Performance**
- **Dual power input**: USB-C or 3.7V Li-ion/LiPo battery
- **Raspberry Pi Pico W** (RP2040) for robust processing
- **Comprehensive interfaces**: I2C, SPI, UART, ADC, PWM

### 🛠️ **Developer Friendly**
- **Labeled test points** for easy debugging
- **Structured pinout** with clear documentation
- **Separate firmware modules** for rapid testing
---

## 🧪 Testing Framework

### 🔍 **Hardware Validation**
| Component | Test Coverage |
|-----------|---------------|
| **OLED Display** | Text rendering, graphics, orientation |
| **Sensor Inputs** | ADC accuracy, noise reduction |
| **User Interface** | Button debouncing, LED patterns |
| **Haptic Feedback** | Motor control, intensity patterns |
| **Power System** | Battery monitoring, brownout protection |

### 📊 **Integration Testing**
```cpp
// Example test flow
1. ✅ Power-on self-test
2. ✅ Sensor data acquisition  
3. ✅ OLED status display
4. ✅ LED color coding
5. ✅ Haptic alert triggers
6. ✅ Button response validation
```

---

## 🛠️ Quick Start Guide

### ⚡ **First-Time Setup**

1. **Power Up**
   ```bash
   # Connect via USB-C or 3.7V battery
   # Status LED should illuminate
   ```

2. **Sensor Connection**
   ```
   TDS Sensor      → JST-TDS Header
   Turbidity Sensor → JST-TURB Header  
   Temperature      → JST-TEMP Header
   ```

3. **Operation**
   - Press **action button** to start
   - Watch **ELIX splash screen**
   - Monitor **real-time results** on OLED
   - Check **LED indicators** for quick status

---

## 🔧 Common Issues & Solutions

### 🖥️ **OLED Display Issues**
| Symptom | Solution |
|---------|----------|
| **Blank screen** | Check I2C address (0x3C/0x3D) |
| **Garbled display** | Verify SDA/SCL pull-up resistors |
| **No communication** | Reduce I2C speed to 400kHz |

### 📡 **Sensor Problems**
| Issue | Fix |
|-------|-----|
| **Noisy ADC readings** | Add 0.1µF decoupling capacitors |
| **Inconsistent values** | Ensure clean ground reference |
| **Sensor not detected** | Check JST connector orientation |

### 🔋 **Power Management**
| Problem | Resolution |
|---------|------------|
| **Board resets with motor** | Add flyback diode, separate power returns |
| **Battery drain** | Check sleep modes, power regulation |
| **USB communication drops** | Verify cable quality, port power |

---
### 🏗️ **Development Process**
1. **Fork** the repository
2. **Create a feature branch**: `git checkout -b feature/amazing-feature`
3. **Commit changes**: `git commit -m 'Add amazing feature'`
4. **Push to branch**: `git push origin feature/amazing-feature`
5. **Open a Pull Request**

### 📋 **Contribution Guidelines**
- ✅ Update documentation for new features
- ✅ Include test cases for hardware changes  
- ✅ Maintain pinout compatibility
- ✅ Follow existing code style
- ✅ Test on actual hardware before PR

### 🐛 **Reporting Issues**
When reporting bugs, please include:
- **Hardware version** and **schematic revision**
- **Firmware commit hash**
- **Steps to reproduce**
- **Expected vs actual behavior**

### 🚀 **Built with ❤️ by Team Disruptors**

*Making water safety accessible to everyone, everywhere*

[⬆ Back to Top](#-pwreuv-development-board)

</div>
