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

// Vibration motor control
const unsigned long vibrationDuration = 5000;  // total pulse time 5 sec
const unsigned long vibrationPulseMs = 100;    // pulse on time (100 ms)
const unsigned long vibrationGapMs = 100;      // off time (100 ms)
unsigned long vibrationStartMs = 0;
bool vibrationState = false;
unsigned long lastVibrationToggleMs = 0;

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
  lastVibrationToggleMs = millis();
  vibrationState = true;
  digitalWrite(VIB_PIN, HIGH);
}

void handleVibrationAlert() {
  unsigned long now = millis();
  if (now - vibrationStartMs >= vibrationDuration) {
    digitalWrite(VIB_PIN, LOW);
    state = RESULT;
    return;
  }

  if (vibrationState && (now - lastVibrationToggleMs >= vibrationPulseMs)) {
    vibrationState = false;
    digitalWrite(VIB_PIN, LOW);
    lastVibrationToggleMs = now;
  } else if (!vibrationState && (now - lastVibrationToggleMs >= vibrationGapMs)) {
    vibrationState = true;
    digitalWrite(VIB_PIN, HIGH);
    lastVibrationToggleMs = now;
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

  // start vibration alert for tactile feedback
  startVibrationAlert();
}

void setup() {
  Wire.setSDA(SDA_PIN);
  Wire.setSCL(SCL_PIN);
  Wire.begin();
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(VIB_PIN, OUTPUT);
  digitalWrite(VIB_PIN, LOW);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    for (;;);
  }

  oledOff();
  randomSeed(analogRead(26));
}

void loop() {
  // Debounce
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

  // Auto-off after 15 s
  if (state != IDLE && (millis() - sessionStartMs) >= sessionTimeout) {
    oledOff();
    digitalWrite(VIB_PIN, LOW);
    state = IDLE;
  }
}
