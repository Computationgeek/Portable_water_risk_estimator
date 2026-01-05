const int turbidityPin = A2;
const int calibrateBtn = 17;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(turbidityPin, INPUT);
  pinMode(calibrateBtn, INPUT_PULLUP);
}

void loop() {
  if (digitalRead(calibrateBtn) == LOW) {
    delay(50); // debounce
    
    // Discard first 10 samples
    for (int i = 0; i < 10; i++) {
      analogRead(turbidityPin);
      delay(50);
    }
    
    // Average next 50 samples
    long sum = 0;
    for (int i = 0; i < 50; i++) {
      sum += analogRead(turbidityPin);
      delay(50);
    }
    
    float avgRaw = sum / 50.0;
    float voltage = (avgRaw / 4095.0) * 3.3;
    
    Serial.print("ADC Voltage: ");
    Serial.print(voltage, 3);
    Serial.println(" V");
    
    delay(1000); // prevent repeated triggers
  }
}

