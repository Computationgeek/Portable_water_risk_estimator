#include <Wire.h>
#include <microDS18B20.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_RESET -1

// I2C pins for your board
#define I2C_SDA 12  // GPIO12 from your schematic
#define I2C_SCL 13  // GPIO13 from your schematic

Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, OLED_RESET);
MicroDS18B20<1> sensor; // DS18B20 on GPIO1

void setup() {
  Serial.begin(115200);
  
  // Initialize I2C with your custom pins
  Wire.setSDA(I2C_SDA);
  Wire.setSCL(I2C_SCL);
  Wire.begin();
  
  // Initialize OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED initialization failed!");
    while(1);
  }
  
  display.clearDisplay();
  display.display();
  Serial.println("Setup complete!");
}

void loop() {
  sensor.requestTemp();
  delay(1000);
  
  float temp = sensor.getTemp();
  
  Serial.print("Temperature: ");
  Serial.println(temp);
  
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(2, 20);
  display.print("Temp:");
  display.setCursor(63, 20);
  display.print(temp, 1);
  display.print("C");
  display.display();
}
