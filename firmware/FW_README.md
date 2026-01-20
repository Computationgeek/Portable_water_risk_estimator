# PWRE Firmware (Portable Water Risk Estimator)
**Firmware v2.0.9 — Bug Fix + TDS Optimized Release**

PWRE (Portable Water Risk Estimator) is an embedded firmware system built for a portable smart water testing device.
It reads key water-quality indicators, validates sensor health, applies calibration and compensation, and outputs
a final water safety decision using an event-driven State Machine (FSM).


## Firmware Overview
The firmware performs real-time water analysis using a multi-sensor approach and provides instant user feedback.

**Sensors Used**
- **TDS Sensor** (Total Dissolved Solids)
- **Turbidity Sensor**
- **Temperature Sensor** (DS18B20)

**Final Classification Output**
- ✅ **SAFE**
- ⚠️ **FILTERABLE**
- ❌ **UNSAFE**

**User Feedback**
- OLED display (SSD1306 128×64)
- Haptic vibration motor output
- Status LED indication (optional / board dependent)

## Key Features
### 1) Multi-Sensor Reading + Fusion Decision
- Measures **TDS + Turbidity + Temperature**
- Combines readings into a single final safety decision:
  - If **either** sensor reports unsafe → final = **UNSAFE**
  - Else if any sensor is filterable → final = **FILTERABLE**
  - Else → **SAFE**

### 2) Temperature Compensation (TDS Accuracy)
- Applies standard compensation to stabilize TDS readings across real-world temperature variation.

### 3) Sensor Health Validation (Fail-Safe System)
Firmware validates sensor connectivity and valid operating ranges before analysis begins:
- Detects missing temperature sensor / disconnected reading
- Rejects invalid ADC sensor ranges for Turbidity and TDS

### 4) Noise Resilience + Stable Sampling
- TDS ADC reading uses oversampling + averaging for improved stability
- Multi-sample averaging over multiple measurement cycles

### 5) Field-Optimized Behaviour
- Designed for fast user operation (single button press workflow)
- Time-bounded execution with built-in timeout recovery
- Sensor power gating support for battery-based usage


## Firmware Specifications (Industry Summary)
### Platform
- **MCU:** RP2040 (Arduino Core / Raspberry Pi Pico)
- **Programming model:** Event-driven + State Machine (FSM)
- **Firmware architecture:** Structured state transitions with fault-safe paths

### Code Metrics
- **Version:** v2.0.9
- **Total Lines of Code:** ~800+ LOC
- Logic + UI + sensor handling included in a single firmware module
- **No dynamic memory allocation** (malloc-free design)

### Memory Usage (Prototype Estimate)
- **Flash usage:** ~83 KB *(<5% of available)*
- **RAM usage:** ~10 KB *(<5% of available)*
- OLED logo bitmap stored in **PROGMEM** (Flash, not RAM)

**Why this matters**
- Demonstrates memory discipline
- Predictable performance (no heap fragmentation)
- Embedded production awareness (prototype-ready engineering practices)

---

## State Machine Workflow
The firmware operates through a deterministic FSM pipeline:

1. **BOOT**
   - Logo display + sensor pre-warm optimization
2. **IDLE**
   - Waits for RUN press ("Press RUN")
3. **SENSOR POWER-UP**
   - Stabilization delay for sensors
4. **TEMP CONVERSION**
   - DS18B20 temperature conversion timing handled
5. **ANALYSIS**
   - Collects 5 samples (TDS + turbidity + temperature updates)
6. **PROCESSING**
   - Averages values, estimates NTU range, applies fusion decision
7. **DISPLAY RESULT**
   - OLED result + haptic feedback pulses
8. **SHUTDOWN / READY**
   - Returns to IDLE for next test

**Fail-safe paths included**
- `ERROR` state (sensor validation failure)
- `TIMEOUT` state (analysis exceeded allowed time)

---

## Parameters & Thresholds
### Measured Parameters
- **TDS:** ppm
- **Turbidity:** NTU estimate (delta-based)
- **Temperature:** °C

### Valid Sensor Voltage Ranges (Diagnostics)
- **TDS Voltage:** 0.02V → 2.50V
- **Turbidity Voltage:** 0.50V → 3.20V

### Classification Thresholds
#### TDS thresholds
- ✅ SAFE: ≤ 500 ppm
- ⚠️ FILTERABLE: 500–1000 ppm
- ❌ UNSAFE: > 1000 ppm

#### Turbidity thresholds (delta from baseline)
Baseline reference: **2.16V**
- Clear → Slight → Moderate → High → Extreme  
(Final decision uses sensor fusion logic)


## Firmware Errata & Optimization Log
This section tracks known issues, fixes, and prototype tradeoffs.

## 🧪 Firmware Errata & Optimization Log

This section documents known firmware issues, prototype tradeoffs, and engineering fixes across PWRE firmware iterations.

### FW-001 — Haptic-Induced Display Distortion
**Issue:** Mechanical vibration from the haptic motor causes visible "jitter" or distortion in OLED text during high-intensity pulses.  
**Status:** Open  
**Planned Mitigation:** Use non-blocking vibration control (PWM / timed pulses) and reduce resonance overlap during OLED refresh cycles.

### FW-002 — ADC Reference Voltage Mismatch
**Issue:** Calculated sensor voltages deviated from multimeter readings due to an assumed 3.3V ADC reference.  
**Status:** Fixed  
**Fix Applied:** Firmware updated to use measured hardware ADC Vref = **3.28V**, improving TDS and turbidity accuracy.

### FW-003 — Aggressive Water Classification Thresholds
**Issue:** Initial SAFE threshold was set to **300 ppm**, causing safe municipal water to be classified as **FILTERABLE**.  
**Status:** Fixed  
**Fix Applied:** Updated SAFE threshold to **500 ppm**, aligning better with real drinking water expectations and IS 10500 guidance.

### FW-004 — Sensor Polarization & Drift
**Issue:** TDS readings drift upward over long immersion (example: **350 → 500 ppm**) due to ion accumulation / electrode polarization effects.  
**Status:** Open  
**Current Mitigation:** Active power gating is used to de-energize sensors between readings, slowing drift and improving stability.

### FW-005 — Pseudo-Sleep Implementation
**Issue:** Current "Sleep Mode" disables peripherals (OLED/Sensors) but the MCU still runs an active idle loop.  
**Status:** Acceptable for Prototype  
**Future Plan:** Implement true deep-sleep + interrupt-based wake (hardware optimization planned).

### FW-006 — Power-Speed Optimization Tradeoff
**Issue:** Sensors may remain powered post-boot to bypass physical warmup delay, increasing overall power draw.  
**Status:** Mitigated (Intentional Design Choice)  
**Rationale:** Chosen for demo phase to ensure **instant, stable readings** and better user experience during repeated tests.


## 🤝 Contributors
**Team Disruptors**  
- Aamir Ayaaz A R  
- Mohammed Shaheen K S  


## License
This repository is currently intended for academic + prototype demonstration use.

