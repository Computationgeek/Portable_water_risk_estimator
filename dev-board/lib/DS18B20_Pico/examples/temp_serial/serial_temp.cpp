#include <stdio.h>
#include "pico/stdlib.h"
#include "DS18B20.h"

int main() {
    // Initialize LED
    const uint LED_PIN = PICO_DEFAULT_LED_PIN;
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    
    // Blink LED to show program started
    for(int i = 0; i < 3; i++) {
        gpio_put(LED_PIN, 1);
        sleep_ms(100);
        gpio_put(LED_PIN, 0);
        sleep_ms(100);
    }
    
    // Initialize serial
    stdio_init_all();
    
    // Wait for serial
    sleep_ms(2000);
    printf("=== DS18B20 TEST STARTED ===\n");
    
    DS18B20 sensor(1);
    
    if (!sensor.begin()) {
        printf("ERROR: Sensor not found!\n");
        // Blink LED fast to indicate error
        while(true) {
            gpio_put(LED_PIN, 1);
            sleep_ms(100);
            gpio_put(LED_PIN, 0);
            sleep_ms(100);
        }
    }
    
    printf("SUCCESS: Sensor found!\n");
    
    while (true) {
        float temp = sensor.readTemperature();
        printf("Temperature: %.2f C\n", temp);
        
        // Blink LED once per reading
        gpio_put(LED_PIN, 1);
        sleep_ms(50);
        gpio_put(LED_PIN, 0);
        
        sleep_ms(1000);
    }
    
    return 0;
}
