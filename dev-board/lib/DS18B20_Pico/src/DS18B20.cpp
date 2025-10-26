#include <cstdint>  
#include "DS18B20.h"
#include "hardware/gpio.h"


DS18B20::DS18B20(uint pin) : gpio_pin(pin) {}

bool DS18B20::begin() {
    gpio_init(gpio_pin);
    gpio_pull_up(gpio_pin);
    return onewire_reset();
}

bool DS18B20::isConnected() {
    return onewire_reset();
}

bool DS18B20::onewire_reset() {
    gpio_set_dir(gpio_pin, GPIO_OUT);
    gpio_put(gpio_pin, 0);
    sleep_us(480);
    
    gpio_set_dir(gpio_pin, GPIO_IN);
    sleep_us(70);
    
    bool presence = !gpio_get(gpio_pin);
    sleep_us(410);
    
    return presence;
}

void DS18B20::onewire_write(uint8_t data) {
    for (int i = 0; i < 8; i++) {
        gpio_set_dir(gpio_pin, GPIO_OUT);
        gpio_put(gpio_pin, 0);
        sleep_us(1);
        
        if (data & 1) {
            gpio_set_dir(gpio_pin, GPIO_IN);
        }
        
        sleep_us(60);
        gpio_set_dir(gpio_pin, GPIO_IN);
        sleep_us(1);
        data >>= 1;
    }
}

uint8_t DS18B20::onewire_read() {
    uint8_t data = 0;
    
    for (int i = 0; i < 8; i++) {
        gpio_set_dir(gpio_pin, GPIO_OUT);
        gpio_put(gpio_pin, 0);
        sleep_us(1);
        
        gpio_set_dir(gpio_pin, GPIO_IN);
        sleep_us(14);
        
        if (gpio_get(gpio_pin)) {
            data |= (1 << i);
        }
        
        sleep_us(45);
    }
    
    return data;
}

float DS18B20::readTemperature() {
    // Start conversion
    onewire_reset();
    onewire_write(0xCC); // Skip ROM
    onewire_write(0x44); // Convert temperature
    
    // Wait for conversion
    sleep_ms(750);
    
    // Read scratchpad
    onewire_reset();
    onewire_write(0xCC); // Skip ROM
    onewire_write(0xBE); // Read scratchpad
    
    // Read temperature data
    uint8_t data[2];
    data[0] = onewire_read(); // LSB
    data[1] = onewire_read(); // MSB
    
    // Convert to temperature
    int16_t temp = (data[1] << 8) | data[0];
    return temp / 16.0f;
}

float DS18B20::readCelsius() {
    return readTemperature();
}

float DS18B20::readFahrenheit() {
    return (readTemperature() * 9.0f / 5.0f) + 32.0f;
}
