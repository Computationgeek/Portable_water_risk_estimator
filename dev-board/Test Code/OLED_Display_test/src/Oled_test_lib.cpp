
/**
 * @file Oled_test_lib.cpp
 * @author Aamir Ayaaz A R
 * @date October 2025
 * @brief SSD1306 OLED Display Test for Raspberry Pi Pico
 * 
 * This program demonstrates how to interface with an SSD1306 OLED display
 * using the pico-ssd1306 library on Raspberry Pi Pico RP2040.
 * Displays "TEAM DISRUPTORS" on the OLED screen.
 */

#include "pico/stdlib.h"   // Standard library for Pico
#include "hardware/i2c.h"  // I2C library for Pico
#include "ssd1306.h"       // SSD1306 OLED library
#include "textRenderer/TextRenderer.h" // Text rendering library
#include <stdio.h>         // Standard C library for input/output functions

using namespace pico_ssd1306; // Using pico_ssd1306 namespace to avoid typing it repeatedly

/**
 * @brief Main function
 * 
 * Initializes I2C communication with SSD1306 OLED display and
 * displays text on the screen.
 * 
 * @return int Program exit status (never returns due to while loop)
 */
int main() {
    stdio_init_all(); // Standard input/output functions initialization
    
    i2c_init(i2c0, 400000); // Initialization of I2C0 controller in Pico with baud rate of 400 kHz
    gpio_set_function(12, GPIO_FUNC_I2C); // Setting GPIO12 as SDA pin 
    gpio_set_function(13, GPIO_FUNC_I2C); // Setting GPIO13 as SCL pin
    gpio_pull_up(12); // GPIO12 pull-up enabled to avoid floating state of SDA line
    gpio_pull_up(13); // GPIO13 pull-up enabled to avoid floating state of SCL line
    
    sleep_ms(250); // Artificial delay to stabilize the I2C bus before communication
    
    // Creating SSD1306 object named display with I2C0, I2C address 0x3C and size 128x64
    SSD1306 display = SSD1306(i2c0, 0x3C, Size::W128xH64);
    
    display.setOrientation(0); // Set the orientation of display to normal (0 = normal, 1 = flipped)
    
    display.clear(); // Clear the display buffer before writing any data to it
    
    drawText(&display, font_8x8, "TEAM", 0, 0);      // Drawing text "TEAM" with 8x8 font
    drawText(&display, font_12x16, "DISRUPTORS", 0, 16); // Drawing text "DISRUPTORS" with 12x16 font
    
    display.sendBuffer(); // Send the buffer to the display to update the screen with new data
    
    while(1) { // Infinite loop to keep the program running indefinitely
        sleep_ms(1000); // Loop delay for 1 second
    }
    
    return 0; // This line is never reached due to the infinite while loop
}
