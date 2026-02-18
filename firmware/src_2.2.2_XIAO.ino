// Adapted firmware for XIAO RP2040
// Updated pin assignments based on prototype schematic

#include <Arduino.h>

// Define pin assignments
#define LED_PIN 12 // Built-in RGB LED on GPIO 12

void setup() {
    pinMode(LED_PIN, OUTPUT);
}

void loop() {
    // Example code to blink the RGB LED
    digitalWrite(LED_PIN, HIGH);
    delay(500);
    digitalWrite(LED_PIN, LOW);
    delay(500);
}