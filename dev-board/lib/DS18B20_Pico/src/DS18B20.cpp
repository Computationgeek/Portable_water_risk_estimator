#include <cstdint>  //This line was added to for uint8_t definition
#include "DS18B20.h" //This line was added to include the header file for the D18B20 Class
#include "hardware/gpio.h" //header is added to use the GPIO fucntions of the RP2040

DS18B20::DS18B20(uint pin) : gpio_pin(pin) {} //This line was added to initialize the gpio_pin member variable with the provided pin number

bool DS18B20::begin() { // This line helps to intialise the GPIO pin & check if the sensor is connected
    gpio_init(gpio_pin); // Line initializes the specified GPIO pin for use
    gpio_pull_up(gpio_pin); // This line enables the pull_up for the preffered GPIO pin for sensor
    
    // Configure for 9-bit resolution during initialization
    onewire_reset();
    onewire_write(0xCC); // Skip ROM command to address all devices on bus
    onewire_write(0x4E); // Write scratchpad command to configure sensor
    
    // Write configuration for 9-bit resolution (R1=0, R0=0)
    onewire_write(0x00); // TH register (High alarm threshold - set to 0)
    onewire_write(0x00); // TL register (Low alarm threshold - set to 0)
    onewire_write(0x1F); // Configuration register: 9-bit (0x1F = 00011111)
    
    return onewire_reset(); /* This line checks if the sensor is connected by performing one wire reset which is necessary for 
    sensor to start communication where if the sensor is connected it returns 0 else 1 */
}

bool DS18B20::isConnected() { // This line checks if sensor is connected by performing one wire reset
    return onewire_reset(); // This line returns the value of one wire reset function which is 0 if connected or 1 if not connected
}

bool DS18B20::onewire_reset() { // This lines helps to perform one wire reset
    gpio_set_dir(gpio_pin, GPIO_OUT); // Sets the GPIO pin as output
    gpio_put(gpio_pin, 0); // Sets the GPIO pin low to initiate reset pulse
    sleep_us(480); // This delay for 480 microseconds is to ensure that sensor detects the reset signal
    
    gpio_set_dir(gpio_pin, GPIO_IN); // sets the gpio_pin as input for detecting return presence pulse from the sensor 
    sleep_us(70); // Which makes the GPIO pin to wait for 70us to read the pulse
    
    bool presence = !gpio_get(gpio_pin); // If the presence pulse is detected it returns as 1 (sensor pulls line low) meaning sensor is connected
    sleep_us(410); // This process waits for 410us to complete the reset sequence
    
    return presence; // Returns the presence value to the calling function 
}

void DS18B20::onewire_write(uint8_t data) { // This line helps to write a byte(8-bits) of data to sensor for starting communication & scratchpad read/write

    /* Scratch pad RAM in DS18B20 sensor is used to store temperature data & config settings which is 9 bytes long (8x9 = 72 bits) 
    also this scratchpad ram is temporary storage area for data being transferred to/from sensor */

    /* Scratchpad is 9-byte temporary storage in DS18B20 containing:
   - Bytes 0-1: Temperature reading (9-bit for our configuration)
   - Byte 2: High alarm
   - Byte 3: Low alarm  
   - Byte 4: Configuration (set to 0x1F for 9-bit resolution)
   - Bytes 5-7: Reserved
   - Byte 8: CRC */
    
    for (int i = 0; i < 8; i++) { // For loop to iterate through each bit of the byte to be written to scratchpad RAM and i < 8 is based on 8-bits in a byte
        gpio_set_dir(gpio_pin, GPIO_OUT); // sets the GPIO pin as O/P to start the write process to scratchpad
        gpio_put(gpio_pin, 0); // Sets GPIO pin low to start write time slot
        sleep_us(1); // This delay is to ensure that the write process has initiated
        
        if (data & 1) {/* This condition checks if the Least significant bit(LSB) of the data byte is 1 or 0 
            (LSB endian is used here so first bit written is LSB either 0 or 1) */
            gpio_set_dir(gpio_pin, GPIO_IN); // Sets the gpio pin as input to write logic 1 (releases bus for pull-up)
        }
        
        sleep_us(60); // Delay is added to ensure that the bit write operation is completed
        gpio_set_dir(gpio_pin, GPIO_IN); // Sets the GPIO_pin as I/P to end the write process and release bus
        sleep_us(1); // This short delay was to ensure recovery time between bits
        data >>= 1; // >>= is the a bitwise right shift operator which shifts write data by 1 bit to write the next bit in the next iteration where LSB is written first
    }
}

uint8_t DS18B20::onewire_read() { // This line helps to read the byte of data from the sensor to get the temperature value where it is sent to RP2040
    uint8_t data = 0; // This line initializes data variable to store the read byte from the sensor
    
    for (int i = 0; i < 8; i++) { // For loop to iterate between 8-bits to read the complete byte from the sensor
        gpio_set_dir(gpio_pin, GPIO_OUT); // Sets the GPIO pin as O/P to start the read process from the sensor
        gpio_put(gpio_pin, 0); // Pulls bus low to initiate read time slot
        sleep_us(1); // This small delay is to ensure that read process has started
        
        gpio_set_dir(gpio_pin, GPIO_IN); // Sets the GPIO pin as I/P to read the bit from the sensor
        sleep_us(14); // This delay is to ensure that pico waits for 14us before reading the bit from sensor (allows sensor to drive bus)
        
        if (gpio_get(gpio_pin)) { // This condition checks if the read bit from the sensor is 1 or 0 that is used to determine the temperature value
            data |= (1 << i); // if the read bit is 1 it sets the corresponding bit in the data variable using bitwise OR & left shift operation
        }
        
        sleep_us(45); // This delay ensures that the read time slot completes (total 60us per bit)
    }
    
    return data; // Returns the read byte to the calling function
}

float DS18B20::readTemperature() { // This line helps to read the temperature value from the sensor
    // Start conversion
    onewire_reset(); // Reset the bus to initiate communication
    onewire_write(0xCC); // Skip ROM command (address all devices on bus)
    onewire_write(0x44); // Convert temperature command (start temperature conversion)
    
    // Wait for conversion - SIGNIFICANTLY REDUCED for 9-bit resolution
    sleep_ms(94); // 9-bit conversion takes maximum 93.75ms (vs 750ms for 12-bit) - 88% faster!
    
    // Read scratchpad to get temperature data
    onewire_reset(); // Reset bus again for read operation
    onewire_write(0xCC); // Skip ROM command
    onewire_write(0xBE); // Read scratchpad command
    
    // Read temperature data (2 bytes)
    uint8_t data[2];
    data[0] = onewire_read(); // LSB (Least Significant Byte)
    data[1] = onewire_read(); // MSB (Most Significant Byte)
    
    // Convert to temperature - MODIFIED for 9-bit resolution
    int16_t temp = (data[1] << 8) | data[0]; // Combine bytes into 16-bit temperature value
    
    // For 9-bit resolution, divide by 2.0 instead of 16.0
    // Resolution is 0.5°C for 9-bit vs 0.0625°C for 12-bit
    return temp / 2.0f;
}

float DS18B20::readCelsius() { // Returns temperature in Celsius (same as readTemperature)
    return readTemperature();
}

float DS18B20::readFahrenheit() { // Converts Celsius to Fahrenheit
    return (readTemperature() * 9.0f / 5.0f) + 32.0f;
}
