PWREUV Development Board


Introduction

This development board is a custom, modular platform that consolidates sensors, user interfaces, and power management for real-time water quality analysis. It is designed for rapid prototyping, sensor validation, firmware testing, and future expansion — all in a compact, plug‑and‑play format.

Why We Built It

Traditional water quality testing is often slow, expensive, or inaccessible for active lifestyles. We aimed to create a portable, easy-to-use device integrated into a bottle cap, enabling consumers to instantly verify water safety on the go. The system simplifies sensor integration, accelerates development, and supports field testing, addressing the lack of user-friendly, real-time tools for everyday users.

What It Contains
    
    1. Raspberry Pi Pico microcontroller with integrated I2C, ADC, and GPIOs.

    2. Modular JST-XH connectors for sensors (TDS, turbidity, temperature) and expansion.

    3. OLED display (SSD1306) for real-time water quality display.

    4. green, yellow, and red LEDs for status indication.

    5. User buttons for control, menu navigation, and testing.

    6. Vibration motor for haptic feedback.

    7. Power input (USB or battery).

Features
    
    1. Modular Sensor Interface: Plug-and-play with JST-XH connectors for easy sensor swaps.

    2. Battery Power: Supports LiPo (3.7V) for portability.

    3. Expansion Headers: Future sensors and peripherals.

    4. Test Points: For oscilloscope/diagnostics.

    5. Integrated UI: OLED + LEDs + buttons.

    6. Firmware & Hardware Testing: Designed for rapid testing and debugging in the field.

Problems Solved
    
    1. Eliminates messy breadboard wiring, reducing errors and testing time.

    2. Provides a standardized, portable platform for sensor validation.

    3. Simplifies real-time water safety verification for the consumer-level.

    4. Accelerates prototype development for embedded water quality systems.

    5. Offers modular upgrades for filters, UV sterilizers, or additional sensors in future versions.

Usage & Development
    
    1. Connect sensors via JST headers, supply power, and initialize firmware.

    2. Use buttons to start water quality scans and view results on the OLED.

    3. Validate the system with sensor calibration, test scripts, and real water samples.

    4. Expand or customize hardware by adding new modules through headers.
