# Firmware Design Best Practices - PWREUV Development Board

## Power Management

### Sleep Mode
- **Use RP2040 dormant mode** (~180 µA vs 1.3 mA idle)
- **Configure GPIO interrupt wake** on button pin with pull-up
- **Disable all peripherals** before sleep: I2C, ADC, timers, UART
- **Set unused GPIOs to INPUT_PULLDOWN** (prevents 50-500 µA leakage per pin)

### Peripheral Control
- **OLED**: Send `SSD1306_DISPLAYOFF` before sleep, optional MOSFET power cut saves 5-8 mA
- **Sensors**: Use MOSFET to gate TDS/turbidity power (saves 5-15 mA each)
- **CPU clock**: Reduce to 48 MHz during sensor reads (30% power savings)
- **Avoid floating-point math**: Use fixed-point (store 25.37°C as `int16_t = 2537`)

***

## Sensor Sampling Strategy

### Intermittent Sampling (Not Continuous)
- **TDS**: 5 samples at 0s, 4.5s, 9s, 13.5s, 18s → average
- **Turbidity**: Same 5-sample schedule → average
- **DS18B20**: Read at 0s and 9s (750ms conversion time)
- **Active time**: ~2-3 seconds out of 18s window (85% power savings)

### Health Checks (1-second pre-check)
- **Poll each sensor** for presence before analysis
- **Timeout protection**: 2-second max per sensor read
- **Fail-fast**: Abort on sensor error, blink fault LED 5x, then sleep

***

## LED Usage

### Mode 1: Boot
- Single 200ms blink of all LEDs → OFF

### Mode 2: Sensor Fault
- Rapid blink (100ms ON/OFF) × 5 for faulty sensor → OFF

### Mode 3: Active Sampling
- LED ON only during active read (100-500ms) → OFF between samples

### Mode 4: Result
- Flash result LED for 1 second: Green (Safe) / Yellow (Purifiable) / Red (Unsafe) → OFF

***

## OLED Display

### Update Strategy (Milestone-Based)
- 0s: "Checking sensors..."
- 1s: "Analyzing water..."
- 7s, 13s: Progress updates (optional)
- 19s: "Processing..."
- 20s: Final result + temperature
- 30.5s: DISPLAYOFF command

### Power-Down Timing
- Display result for 10 seconds (user read time)
- Send DISPLAYOFF at 30.5s mark
- Optional: Button press to acknowledge and sleep immediately

***

## Haptic Feedback (Shortened Patterns)

- **Safe**: 1 long pulse (500ms)
- **Purifiable**: 2 medium pulses (300ms ON, 200ms OFF, 300ms ON)
- **Unsafe**: 3 short pulses (200ms ON, 150ms OFF × 3)
- **Total runtime**: 0.5-1.2s (vs original 7s = 80% savings)

***

## Firmware Timeline

**Total cycle: ~31.5 seconds (button press to sleep)**

| Phase | Duration | Notes |
|-------|----------|-------|
| Wake + init | 0.2s | Boot LED, peripheral init |
| Sensor check | 1s | Verify connections |
| Analysis | 18s | Intermittent sampling |
| Processing | 1s | Average, calibrate, classify |
| Display + haptic | 11.5s | Show result, vibrate, flash LED |
| User read | 10s | Keep OLED on |
| Shutdown | 0.5s | Sleep entry |

***

## Robustness

### Watchdog Timer
- **Enable 25-second timeout** to prevent hangs
- Display "Timeout Error" on OLED before forced sleep

### Sensor Validation
- **Check DS18B20 address** before reading
- **Verify ADC range** (0-3.3V)
- **Reject outliers** (>50% deviation from average)

### State Machine
- Use explicit enum: `SLEEP → WAKE → CHECK → ANALYZE → DISPLAY → SHUTDOWN`
- Always return to SLEEP on error or completion

***

## Power Budget Per Cycle

| Phase | Duration | Current | Energy |
|-------|----------|---------|--------|
| Sleep | Variable | 180 µA | Negligible |
| Wake + check | 1s | 25 mA | 6.9 µAh |
| Analysis | 18s | 15 mA | 75 µAh |
| Processing | 1s | 20 mA | 5.6 µAh |
| Display + haptic | 11.5s | 35 mA | 112 µAh |
| **Total** | **31.5s** | **~22 mA avg** | **~199 µAh** |

**Battery life (1000 mAh):** 10 tests/day = 60 days | 20 tests/day = 25 days | 50 tests/day = 10 days

***

## Implementation Checklist

**Power**
- [ ] Refactor LEDs to pulse-only (not continuous)
- [ ] Shorten haptic to <1.5s
- [ ] Add sensor power gating (MOSFET)
- [ ] Add OLED power cut in sleep
- [ ] Use dormant mode with GPIO wake
- [ ] Set unused GPIOs to INPUT_PULLDOWN

**Reliability**
- [ ] Add 25s watchdog timer
- [ ] Stagger sampling (5 samples over 18s)
- [ ] Add sensor health checks
- [ ] Timeout guards on all reads

**Validation**
- [ ] Measure current in each phase
- [ ] Verify sleep <200 µA
- [ ] Test sensor fault detection

***

## Hardware Recommendations

- **Use buck converter** (not LDO) for 3.3V (85-95% efficiency)
- **Add 100 µF bulk cap** near Pico for current spikes
- **0.1 µF decoupling** on each sensor VCC
- **Twisted/shielded cables** for sensors in enclosure

***

## Code Structure

**Modular functions:**
```
test_TDS(), test_Turbidity(), test_Temperature()
test_OLED(), test_LEDs(), test_Motor()
enterSleepMode(), wakeFromSleep()
```

**Documentation:**
- Comment all hardware constants (pins, timings)
- Include units in variable names (`tds_mv`, `temp_hundredths`)
- Maintain changelog for power optimizations
