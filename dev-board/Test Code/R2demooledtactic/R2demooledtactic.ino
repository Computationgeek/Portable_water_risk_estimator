#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDR     0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int BTN_PIN = 17;   // GP17 to GND
const int SDA_PIN = 12;   // GP12 SDA
const int SCL_PIN = 13;   // GP13 SCL
const int VIB_PIN = 20;   // GPIO20 - Vibration Motor Control

enum UiState { IDLE, SPLASH, RESULT, ALERT };
UiState state = IDLE;

unsigned long lastDebounceMs = 0;
const unsigned long debounceDelay = 40;
bool lastStableBtn = HIGH, lastReadBtn = HIGH;

unsigned long stateStartMs = 0;
const unsigned long splashDuration = 6000;   // 6 s splash
const unsigned long sessionTimeout = 15000;  // 15 s auto-off
unsigned long sessionStartMs = 0;

float demoTempC = 0.0;

// Vibration motor parameters
const unsigned long vibrationDuration = 5000;  // total pulse time 5 sec
unsigned long vibrationStartMs = 0;
bool vibrationActive = false;

// Premium vibration pattern (ms ON, ms OFF)
const uint8_t vibPattern[] = {40, 30, 60, 20};  // tweak for feel
uint8_t patternIndex = 0;
unsigned long lastVibToggleMs = 0;

void oledOn() {
  display.ssd1306_command(SSD1306_DISPLAYON);
  display.clearDisplay();
  display.display();
}

void oledOff() {
  display.clearDisplay();
  display.display();
  display.ssd1306_command(SSD1306_DISPLAYOFF);
}

void startSplash() {
  sessionStartMs = millis();
  state = SPLASH;
  stateStartMs = millis();
  oledOn();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(40, 6);
  display.println("ELIX");
  display.setTextSize(1);
  display.setCursor(12, 28);
  display.println("Running test...");
  display.drawRect(12, 44, 104, 12, SSD1306_WHITE);
  display.display();
}

void startVibrationAlert() {
  state = ALERT;
  vibrationStartMs = millis();
  patternIndex = 0;
  lastVibToggleMs = millis();
  vibrationActive = true;
}

void handleVibrationAlert() {
  if (!vibrationActive) return;

  unsigned long now = millis();

  // Stop after total duration
  if (now - vibrationStartMs >= vibrationDuration) {
    analogWrite(VIB_PIN, 0);
    vibrationActive = false;
    state = RESULT;
    return;
  }

  // Handle patterned PWM vibration
  if (now - lastVibToggleMs >= vibPattern[patternIndex]) {
    lastVibToggleMs = now;

    if (patternIndex % 2 == 0) {
      // Ramp ON smoothly
      for (uint8_t duty = 0; duty <= 200; duty += 20) { // max 200/255 intensity
        analogWrite(VIB_PIN, duty);
        delay(5);
      }
    } else {
      // Ramp OFF smoothly
      for (int duty = 200; duty >= 0; duty -= 20) {
        analogWrite(VIB_PIN, duty);
        delay(5);
      }
    }

    patternIndex++;
    if (patternIndex >= sizeof(vibPattern)) patternIndex = 0;
  }
}

void showResult() {
  state = RESULT;
  stateStartMs = millis();
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(6, 8);
  display.println("Water Status:");
  display.setTextSize(2);
  display.setCursor(6, 24);
  display.println("SAFE");
  display.setTextSize(1);
  display.setCursor(6, 48);
  display.print("Temp: ");
  display.print(demoTempC, 1);
  display.println(" C");
  display.display();

  // start premium vibration alert
  startVibrationAlert();
}

void setup() {
  Wire.setSDA(SDA_PIN);
  Wire.setSCL(SCL_PIN);
  Wire.begin();
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(VIB_PIN, OUTPUT);
  analogWrite(VIB_PIN, 0);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    for (;;); // freeze if OLED fails
  }

  oledOff();
  randomSeed(analogRead(26));
}

void loop() {
  // Button debounce
  bool reading = digitalRead(BTN_PIN);
  if (reading != lastReadBtn) { lastDebounceMs = millis(); lastReadBtn = reading; }
  if ((millis() - lastDebounceMs) > debounceDelay) {
    if (lastStableBtn != reading) {
      lastStableBtn = reading;
      if (lastStableBtn == LOW && state == IDLE) {
        demoTempC = 20.0 + (random(0, 150) / 10.0f);
        startSplash();
      }
    }
  }

  // UI flow
  if (state == SPLASH) {
    unsigned long elapsed = millis() - stateStartMs;
    uint8_t w = (elapsed >= splashDuration) ? 104 : (uint8_t)(104UL * elapsed / splashDuration);
    display.fillRect(13, 45, w, 10, SSD1306_WHITE);
    display.display();
    if (elapsed >= splashDuration) showResult();
  }

  if (state == ALERT) {
    handleVibrationAlert();
  }

  // Auto-off after sessionTimeout
  if (state != IDLE && (millis() - sessionStartMs) >= sessionTimeout) {
    oledOff();
    analogWrite(VIB_PIN, 0);
    state = IDLE;
  }
}
