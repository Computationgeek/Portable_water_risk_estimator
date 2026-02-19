/**
 * PWRE - Portable Water Risk Estimator
 * Firmware v2.2.3 - XIAO RP2040 PROTOTYPE
 * 
 * CHANGES FROM v2.2.2 (Dev Board → Prototype):
 * ✓ Updated all pin assignments to match XIAO RP2040 schematic
 * ✓ Replaced LED_BUILTIN with WS2812B NeoPixel RGB LED (pin 12)
 * ✓ Added NeoPixel power enable pin (pin 11)
 * ✓ White LED = R+G+B all ON for status indication
 * ✓ LED OFF = NeoPixel color set to 0,0,0
 * ✓ Removed unused pin list (different set for XIAO RP2040)
 * ✓ Updated OLED I2C pins to D4/D5 (GPIO6/GPIO7)
 * 
 * PIN MAPPING (XIAO RP2040 schematic):
 *   RUN_BUTTON  → D6  / GPIO0  (P0_D6_TX)
 *   TDS_ADC     → D0  / GPIO26 (P26_A0_D0)
 *   TURB_ADC    → D1  / GPIO27 (P27_A1_D1)
 *   TEMP_1WIRE  → D7  / GPIO1  (P1_D7_RX)
 *   MOTOR       → D9  / GPIO4  (P4_D9_MISO)
 *   OLED_SDA    → D4  / GPIO6  (P6_SDA_D4)
 *   OLED_SCL    → D5  / GPIO7  (P7_SCL_D5)
 *   RGB_DATA    → GPIO12 (onboard WS2812B)
 *   RGB_ENABLE  → GPIO11 (NeoPixel power enable, active HIGH)
 * 
 * REQUIRES: Adafruit_NeoPixel library
 */
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <hardware/watchdog.h>
#include <cmath>

/**
 * LOGO BITMAP - 128x64 monochrome (1024 bytes)
 */
static const unsigned char logo_bitmap[1024] PROGMEM = {
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00, 
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00, 
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0xF0,0x00,0x00,0x00,0x0F,0xC0,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x0F,0xFE,0x00,0x00,0x00,0x0F,0xF8,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x0F,0xFF,0x00,0x00,0x00,0x0F,0xFC,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x1F,0xFF,0x80,0x00,0x00,0x0F,0xFF,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x1F,0xFF,0x80,0x00,0x00,0x0F,0xFF,0x80,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x3F,0xFF,0xC0,0x00,0x00,0x0F,0xFF,0xC0,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x3F,0xFF,0xC0,0x00,0x00,0x0F,0xFF,0xC0,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x3F,0xFF,0xC0,0x00,0x00,0x0F,0xFF,0xE0,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x7F,0xFF,0xC0,0x00,0x00,0x0F,0xFF,0xF0,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x3F,0xFF,0xC0,0x0E,0x00,0x0F,0xFF,0xF8,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x3F,0xFF,0xC0,0x3F,0x00,0x0F,0xFF,0xF8,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x3F,0xFF,0xC0,0x7B,0x80,0x0F,0xFF,0xF8,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x1F,0xFF,0xC0,0x61,0xC0,0x0F,0xFF,0xF8,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x1F,0xFF,0x80,0xE0,0xC0,0x0F,0xFF,0xFC,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x0F,0xFF,0x00,0x40,0xC0,0x0F,0xFF,0xFC,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x07,0xFE,0x00,0xC0,0xC0,0x0F,0xFF,0xFC,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x01,0xF8,0x00,0xC0,0x60,0x0F,0xFF,0xFC,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x88,0x00,0xC0,0xE9,0x8F,0xFF,0xFC,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xC0,0x73,0x0F,0xFF,0xFC,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x03,0xE0,0xC0,0x3F,0x0F,0xFF,0xF8,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x03,0xF1,0xC0,0x1C,0x0F,0xFF,0xF8,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x07,0xBB,0x80,0x00,0x0F,0xFF,0xF8,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x06,0x1F,0x00,0x00,0x0F,0xFF,0xF0,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x06,0x0E,0x00,0x00,0x0F,0xFF,0xF0,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x0F,0xFF,0xE0,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x08,0x00,0x00,0x00,0x00,0x0F,0xFF,0xE0,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x07,0xF0,0x00,0x00,0x00,0x0F,0xFF,0xC0,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x80,0x00,0x00,0x00,0x0F,0xFF,0x80,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x80,0x00,0x00,0x00,0x0F,0xFE,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x8F,0x8F,0xBE,0xE0,0x0F,0xFC,0x18,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x98,0xD1,0x33,0x10,0x0F,0xF0,0x3C,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x90,0x40,0xA3,0x10,0x0F,0x80,0x7E,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x9F,0xCF,0xA1,0x10,0x00,0x00,0x7E,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x90,0x98,0xA3,0x10,0x00,0x00,0x7E,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x90,0x51,0x23,0x10,0x00,0x00,0x3C,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x8F,0x9B,0xA3,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x04,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x3C,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x23,0x30,0x00,0x00,0x00,0x60,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x61,0x80,0x00,0x00,0x00,0x40,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x20,0x93,0xCA,0xCE,0xBC,0xFB,0xE5,0xBC,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x60,0xD6,0x4C,0x44,0xC6,0x42,0x36,0x26,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x20,0xD6,0x28,0xC6,0x82,0x66,0x16,0x22,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x60,0xD3,0x08,0x44,0x82,0x44,0x14,0x38,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x20,0x90,0xC8,0xC6,0x82,0x6C,0x1C,0x0E,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x21,0x90,0x48,0x44,0xC2,0x44,0x14,0x02,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x2F,0x16,0x68,0x6E,0xEE,0x62,0x24,0x26,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x7C,0x11,0x88,0x34,0x98,0x11,0xC4,0x1C,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};

// ============================================================
// PIN DEFINITIONS - XIAO RP2040 PROTOTYPE
// Schematic labels → XIAO RP2040 GPIO numbers
// (earlephilhower Arduino core: Arduino pin# == GPIO#)
// ============================================================
#define RUN_BUTTON_PIN     0    // D6  / GPIO0  (P0_D6_TX)
#define TDS_ADC_PIN        26   // D0  / GPIO26 (P26_A0_D0) — ADC0
#define TURB_ADC_PIN       27   // D1  / GPIO27 (P27_A1_D1) — ADC1
#define TEMP_ONEWIRE_PIN   1    // D7  / GPIO1  (P1_D7_RX)
#define MOTOR_PIN          4    // D9  / GPIO4  (P4_D9_MISO)
#define OLED_SDA           6    // D4  / GPIO6  (P6_SDA_D4)
#define OLED_SCL           7    // D5  / GPIO7  (P7_SCL_D5)

// XIAO RP2040 onboard WS2812B NeoPixel
#define NEOPIXEL_DATA_PIN  12   // Internal WS2812B data line
#define NEOPIXEL_PWR_PIN   11   // NeoPixel power enable (HIGH = on)
#define NEOPIXEL_COUNT     1

// White colour (all channels at ~30% brightness to avoid excess current draw)
// Adjust 0–255 per channel to taste; full 255,255,255 is very bright
#define LED_WHITE_R        80
#define LED_WHITE_G        80
#define LED_WHITE_B        80

// DISPLAY
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDR     0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// NEOPIXEL
Adafruit_NeoPixel rgb_led(NEOPIXEL_COUNT, NEOPIXEL_DATA_PIN, NEO_GRB + NEO_KHZ800);

// SENSORS
OneWire oneWire(TEMP_ONEWIRE_PIN);
DallasTemperature tempSensor(&oneWire);

// CALIBRATION
#define TDS_K_FACTOR           1.78
#define ADC_VREF               3.28
#define ADC_BITS               12
#define ADC_MAX_VALUE          4096.0
#define TURB_BASELINE_V        2.16
#define TEMP_CONVERSION_TIME_MS 800
#define ONEWIRE_TIMEOUT_MS     1000

// SENSOR VALIDATION RANGES
#define TDS_MIN_VALID_V        0.02
#define TDS_MAX_VALID_V        2.50
#define TURB_MIN_VALID_V       0.50
#define TURB_MAX_VALID_V       3.20

// FOULING DETECTION THRESHOLDS
#define TDS_FOULING_MIN_V      0.05
#define TURB_FOULING_MAX_V     3.15
#define FOULING_CONFIDENCE_PCT 80

// TEMPERATURE COMPENSATION VALIDATION
#define TEMP_OPTIMAL_MIN       15.0
#define TEMP_OPTIMAL_MAX       40.0
#define TEMP_WARNING_MIN       10.0
#define TEMP_WARNING_MAX       50.0

// ADAPTIVE SAMPLING THRESHOLDS
#define ADAPTIVE_STABILITY_THRESHOLD 5.0
#define ADAPTIVE_MIN_SAMPLES   3
#define ADAPTIVE_ENABLED       true

// THRESHOLDS
#define TURB_CLEAR_MAX         0.02
#define TURB_SLIGHT_MAX        0.08
#define TURB_MODERATE_MAX      0.20
#define TURB_HIGH_MAX          0.40
#define TDS_MODERATE_MAX       500
#define TDS_HIGH_MAX           1000

// TIMING
#define LOGO_DISPLAY_MS        3000
#define SAMPLE_INTERVAL_MS     1500
#define DISPLAY_TIME_MS        15000
// HAPTIC - tuned for vibration motor module (built-in driver, direct digital signal)
// Short sharp pulses feel significantly stronger than long sustained buzz on a bottle
#define HAPTIC_TOTAL_MS        4000   // Total haptic notification duration (ms)
#define HAPTIC_ON_MS           120    // Motor ON time per pulse  — short = sharp & punchy
#define HAPTIC_OFF_MS          80     // Motor OFF time per pulse — gap keeps sensation distinct
#define TOTAL_SAMPLES          5
#define LED_BLINK_MS           500
#define BUTTON_DEBOUNCE_MS     50
#define TEMP_UPDATE_INTERVAL_MS 2000
#define SAMPLE_TIMEOUT_MS      20000
#define IDLE_TIMEOUT_MS        50000
#define WATCHDOG_TIMEOUT_MS    5000
#define STATE_DWELL_TIMEOUT_MS 5000

// WATER QUALITY STATES
enum WaterState {
  WATER_SAFE = 0,
  WATER_FILTERABLE,
  WATER_UNSAFE,
  NUM_WATER_STATES
};

struct WaterStateInfo {
  const char* label;
  const char* action;
};

const WaterStateInfo state_info[NUM_WATER_STATES] = {
  {"SAFE",       "Drink Safely"},
  {"FILTERABLE", "Filter First"},
  {"UNSAFE",     "Do Not Drink"}
};

// STATE MACHINE
enum SystemState {
  STATE_BOOT = 0,
  STATE_SLEEP,
  STATE_IDLE,
  STATE_WAKE,
  STATE_TEMP_CONVERSION,
  STATE_ANALYSIS,
  STATE_PROCESSING,
  STATE_DISPLAY_RESULT,
  STATE_SHUTDOWN,
  STATE_ERROR,
  STATE_TIMEOUT
};

SystemState currentState = STATE_BOOT;

// GLOBAL STATE TIMERS
unsigned long stateStartTime = 0;
unsigned long lastSensorSample = 0;
unsigned long hapticStartTime = 0;
unsigned long ledBlinkTime = 0;
unsigned long lastButtonCheck = 0;
unsigned long tempConversionStartTime = 0;
unsigned long lastHapticToggle = 0;
unsigned long lastActivityTime = 0;
unsigned long analysisStartTime = 0;

// GLOBAL STATE FLAGS
bool ledState = false;
bool hapticState = false;
bool tempConversionPending = false;
bool oledEnabled = false;
bool sensorsFouling = false;
bool tempOutOfRange = false;

// SENSOR DATA
struct SensorReadings {
  float tds_samples[TOTAL_SAMPLES];
  float turb_voltage_samples[TOTAL_SAMPLES];
  float turb_delta_samples[TOTAL_SAMPLES];
  float temperature;
  uint8_t sample_count;
  bool sensors_ok;
  bool adaptive_exit_early;
  char error_message[64];
} readings;

WaterState finalState = WATER_SAFE;
float finalTDS = 0;
float finalTurbDelta = 0;
float finalTurbVoltage = 0;
float finalTemp = 0;
int estimatedNTU = 0;

// ============================================================
// LED HELPER - replaces all digitalWrite(LED_BUILTIN, ...) 
// ============================================================
void set_status_led(bool on) {
  if (on) {
    rgb_led.setPixelColor(0, rgb_led.Color(LED_WHITE_R, LED_WHITE_G, LED_WHITE_B));
  } else {
    rgb_led.setPixelColor(0, 0);
  }
  rgb_led.show();
}

// FUNCTION PROTOTYPES
void init_gpio();
void init_watchdog();
void init_sensors();
bool check_button_press();
bool check_sensors();
void sample_sensors_parallel();
void process_data();
void detect_sensor_fouling();
void validate_temperature();
bool check_adaptive_stability();
void display_water_state(WaterState state);
void display_error(const char* error_msg);
void display_timeout();
void draw_dead_emoji(int x, int y);
float read_tds_voltage();
float read_turbidity_voltage();
float read_tds_and_turb_parallel(float* turb_out);
float read_temperature();
float calculate_tds(float voltage, float temp);
float calculate_turbidity_delta(float voltage);
int estimate_ntu_from_delta(float delta_v);
WaterState classify_water_fusion(float tds, float turb_delta);
int safe_center_text(const char* text, int textsize);
void show_ready_screen();

// ============================================================
// SETUP
// ============================================================
void setup() {
  init_gpio();
  init_watchdog();
  
  Wire.setSDA(OLED_SDA);
  Wire.setSCL(OLED_SCL);
  Wire.begin();
  
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) { 
    while (1) {
      watchdog_update();
      delay(100);
    }
  }
  
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  
  init_sensors();
  
  display.drawBitmap(0, 0, logo_bitmap, 128, 64, SSD1306_WHITE);
  display.display();
  watchdog_update();
  
  // Boot haptic feedback
  digitalWrite(MOTOR_PIN, HIGH);
  delay(200);
  digitalWrite(MOTOR_PIN, LOW);
  delay(100);
  digitalWrite(MOTOR_PIN, HIGH);
  delay(200);
  digitalWrite(MOTOR_PIN, LOW);
  watchdog_update();
  
  // LED startup blink (white blink × 3)
  for (int i = 0; i < 3; i++) {
    set_status_led(true);
    delay(100);
    set_status_led(false);
    delay(100);
    watchdog_update();
  }
  
  stateStartTime = millis();
  lastActivityTime = millis();
}

// ============================================================
// GPIO INITIALIZATION
// ============================================================
void init_gpio() {
  pinMode(RUN_BUTTON_PIN, INPUT_PULLUP);
  pinMode(MOTOR_PIN, OUTPUT);
  
  digitalWrite(MOTOR_PIN, LOW);
  
  analogReadResolution(ADC_BITS);

  // NeoPixel power enable
  pinMode(NEOPIXEL_PWR_PIN, OUTPUT);
  digitalWrite(NEOPIXEL_PWR_PIN, HIGH);  // Power on the onboard WS2812B

  // NeoPixel init
  rgb_led.begin();
  rgb_led.setBrightness(255);  // Brightness controlled per-color via LED_WHITE_R/G/B
  set_status_led(false);       // Off initially
}

// WATCHDOG
void init_watchdog() {
  watchdog_enable(WATCHDOG_TIMEOUT_MS, 1);
}

// SENSOR INIT
void init_sensors() {
  tempSensor.begin();
  tempSensor.setResolution(12);
  tempSensor.setWaitForConversion(false);
}

void show_ready_screen() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(40, 10);
  display.println("PWRE");
  display.setTextSize(1);
  display.setCursor(46, 30);
  display.println("v2.2.3");
  display.setCursor(35, 50);
  display.println("Press RUN");
  display.display();
  watchdog_update();
}

// ============================================================
// MAIN LOOP
// ============================================================
void loop() {
  watchdog_update();
  
  // Idle timeout → sleep
  if (currentState == STATE_IDLE && (millis() - lastActivityTime > IDLE_TIMEOUT_MS)) {
    display.clearDisplay();
    display.display();
    currentState = STATE_SLEEP;
  }
  
  // Wake from sleep
  if (currentState == STATE_SLEEP && check_button_press()) {
    show_ready_screen();
    currentState = STATE_IDLE;
    lastActivityTime = millis();
    return;
  }
  
  // LED blink during active states (white blink)
  if (currentState != STATE_IDLE && currentState != STATE_SLEEP && 
      currentState != STATE_SHUTDOWN && currentState != STATE_ERROR &&
      currentState != STATE_BOOT) {
    if (millis() - ledBlinkTime >= LED_BLINK_MS) {
      ledState = !ledState;
      set_status_led(ledState);
      ledBlinkTime = millis();
    }
  }
  
  // Sample timeout detection
  if (currentState == STATE_ANALYSIS) {
    if (millis() - analysisStartTime > SAMPLE_TIMEOUT_MS) {
      currentState = STATE_TIMEOUT;
      stateStartTime = millis();
    }
  }
  
  switch (currentState) {
    
    case STATE_BOOT:
      if (millis() - stateStartTime >= LOGO_DISPLAY_MS) {
        show_ready_screen();
        currentState = STATE_IDLE;
        lastActivityTime = millis();
      }
      break;
    
    case STATE_SLEEP:
      delay(50);
      break;
      
    case STATE_IDLE:
      if (check_button_press()) {
        currentState = STATE_WAKE;
        stateStartTime = millis();
        analysisStartTime = millis();
        lastActivityTime = millis();
      } else {
        delay(10);
      }
      break;

    case STATE_WAKE:
      readings.sample_count = 0;
      readings.sensors_ok = false;
      readings.temperature = 0;
      readings.adaptive_exit_early = false;
      tempConversionPending = false;
      memset(readings.error_message, 0, sizeof(readings.error_message));
      
      tempSensor.requestTemperatures();
      tempConversionStartTime = millis();
      tempConversionPending = true;
      currentState = STATE_TEMP_CONVERSION;
      stateStartTime = millis();
      break;
      
    case STATE_TEMP_CONVERSION:
      if (millis() - stateStartTime >= STATE_DWELL_TIMEOUT_MS) {
        strncpy(readings.error_message, "Temp Stuck", sizeof(readings.error_message) - 1);
        readings.error_message[sizeof(readings.error_message) - 1] = '\0';
        readings.sensors_ok = false;
        currentState = STATE_ERROR;
        stateStartTime = millis();
        break;
      }
      
      if (millis() - tempConversionStartTime >= ONEWIRE_TIMEOUT_MS) {
        if (tempConversionPending) {
          strncpy(readings.error_message, "Temp Timeout", sizeof(readings.error_message) - 1);
          readings.error_message[sizeof(readings.error_message) - 1] = '\0';
          readings.sensors_ok = false;
          currentState = STATE_ERROR;
          stateStartTime = millis();
          break;
        }
      }
      
      if (tempConversionPending && (millis() - tempConversionStartTime >= TEMP_CONVERSION_TIME_MS)) {
        readings.temperature = read_temperature();
        tempConversionPending = false;
        
        validate_temperature();
        readings.sensors_ok = check_sensors();
        
        if (readings.sensors_ok) {
          display.clearDisplay();
          display.setTextSize(1);
          display.setCursor(27, 10);
          display.println("Analyzing...");
          display.setCursor(25, 30);
          display.print("Temp: ");
          display.print(readings.temperature, 1);
          display.println(" C");
          if (tempOutOfRange) {
            display.setCursor(20, 42);
            display.println("! Temp Warning");
          }
          display.display();
          watchdog_update();
          
          currentState = STATE_ANALYSIS;
          stateStartTime = millis();
          lastSensorSample = millis();
          tempConversionStartTime = millis();
        } else {
          currentState = STATE_ERROR;
          stateStartTime = millis();
        }
      }
      break;
      
    case STATE_ANALYSIS:
      if (!tempConversionPending && (millis() - tempConversionStartTime >= TEMP_UPDATE_INTERVAL_MS)) {
        tempSensor.requestTemperatures();
        tempConversionPending = true;
        tempConversionStartTime = millis();
      }
      
      if (tempConversionPending && (millis() - tempConversionStartTime >= TEMP_CONVERSION_TIME_MS)) {
        readings.temperature = read_temperature();
        tempConversionPending = false;
      }
      
      if (millis() - lastSensorSample >= SAMPLE_INTERVAL_MS) {
        sample_sensors_parallel();
        lastSensorSample = millis();
        
        display.clearDisplay();
        display.setTextSize(1);
        display.setCursor(27, 5);
        display.println("Analyzing...");
        display.setCursor(27, 20);
        display.print("Sample ");
        display.print(readings.sample_count);
        display.print(" / ");
        display.print(TOTAL_SAMPLES);
        display.setCursor(25, 32);
        display.print("Temp: ");
        display.print(readings.temperature, 1);
        display.println(" C");
        
        int progress = (readings.sample_count * 100) / TOTAL_SAMPLES;
        display.drawRect(10, 48, 108, 10, SSD1306_WHITE);
        display.fillRect(12, 50, (progress * 104) / 100, 6, SSD1306_WHITE);
        display.display();
        watchdog_update();
        
        bool early_exit = ADAPTIVE_ENABLED && 
                         readings.sample_count >= ADAPTIVE_MIN_SAMPLES && 
                         check_adaptive_stability();
        
        if (early_exit) {
          readings.adaptive_exit_early = true;
          currentState = STATE_PROCESSING;
        } else if (readings.sample_count >= TOTAL_SAMPLES) {
          currentState = STATE_PROCESSING;
        }
      }
      break;
      
    case STATE_PROCESSING:
      process_data();
      detect_sensor_fouling();
      
      // Attention burst: 3 sharp thumps before settling into pulse pattern
      // Motor module accepts direct digital — no transistor delay to worry about
      for (int i = 0; i < 3; i++) {
        digitalWrite(MOTOR_PIN, HIGH); delay(80);
        digitalWrite(MOTOR_PIN, LOW);  delay(60);
        watchdog_update();
      }
      
      currentState = STATE_DISPLAY_RESULT;
      stateStartTime = millis();
      hapticStartTime = millis();
      lastHapticToggle = millis();
      hapticState = true;
      digitalWrite(MOTOR_PIN, HIGH);  // Start first pulse immediately
      break;
      
    case STATE_DISPLAY_RESULT:
      if (millis() - stateStartTime < 100) {
        display_water_state(finalState);
      }
      
      if (millis() - hapticStartTime < HAPTIC_TOTAL_MS) {
        unsigned long pulseTarget = hapticState ? HAPTIC_ON_MS : HAPTIC_OFF_MS;
        if (millis() - lastHapticToggle >= pulseTarget) {
          hapticState = !hapticState;
          digitalWrite(MOTOR_PIN, hapticState ? HIGH : LOW);
          lastHapticToggle = millis();
        }
      } else if (hapticState) {
        digitalWrite(MOTOR_PIN, LOW);
        hapticState = false;
      }
      

      
      if (millis() - stateStartTime >= DISPLAY_TIME_MS) {
        digitalWrite(MOTOR_PIN, LOW);
        currentState = STATE_SHUTDOWN;
      }
      break;
      
    case STATE_ERROR:
      display_error(readings.error_message);
      if (millis() - stateStartTime >= 5000) {
        currentState = STATE_SHUTDOWN;
      }
      break;
      
    case STATE_TIMEOUT:
      display_timeout();
      if (millis() - stateStartTime >= 3000) {
        currentState = STATE_SHUTDOWN;
      }
      break;
      
    case STATE_SHUTDOWN:
      set_status_led(false);
      digitalWrite(MOTOR_PIN, LOW);
      show_ready_screen();
      currentState = STATE_IDLE;
      lastActivityTime = millis();
      break;
  }
}

// ============================================================
// BUTTON HANDLING
// ============================================================
bool check_button_press() {
  static bool lastButtonState = HIGH;
  if (millis() - lastButtonCheck < BUTTON_DEBOUNCE_MS) return false;
  bool currentButtonState = digitalRead(RUN_BUTTON_PIN);
  if (currentButtonState == LOW && lastButtonState == HIGH) {
    lastButtonState = currentButtonState;
    lastButtonCheck = millis();
    return true;
  }
  lastButtonState = currentButtonState;
  return false;
}

// ============================================================
// SENSOR DIAGNOSTICS
// ============================================================
bool check_sensors() {
  if (tempSensor.getDeviceCount() == 0) {
    strncpy(readings.error_message, "Temp Missing", sizeof(readings.error_message) - 1);
    readings.error_message[sizeof(readings.error_message) - 1] = '\0';
    return false;
  }
  
  if (readings.temperature == DEVICE_DISCONNECTED_C || isnan(readings.temperature)) {
    strncpy(readings.error_message, "Temp Missing", sizeof(readings.error_message) - 1);
    readings.error_message[sizeof(readings.error_message) - 1] = '\0';
    return false;
  }
  
  float turb_voltage = read_turbidity_voltage();
  if (turb_voltage < TURB_MIN_VALID_V || turb_voltage > TURB_MAX_VALID_V) {
    strncpy(readings.error_message, "Turb Missing", sizeof(readings.error_message) - 1);
    readings.error_message[sizeof(readings.error_message) - 1] = '\0';
    return false;
  }
  
  float tds_voltage = read_tds_voltage();
  if (tds_voltage < TDS_MIN_VALID_V || tds_voltage > TDS_MAX_VALID_V) {
    strncpy(readings.error_message, "TDS Missing", sizeof(readings.error_message) - 1);
    readings.error_message[sizeof(readings.error_message) - 1] = '\0';
    return false;
  }
  
  return true;
}

// ============================================================
// PARALLEL ADC SAMPLING
// ============================================================
float read_tds_and_turb_parallel(float* turb_out) {
  unsigned long tds_sum = 0;
  unsigned long turb_sum = 0;
  const int parallel_samples = 8;
  
  for (int i = 0; i < parallel_samples; i++) {
    tds_sum += analogRead(TDS_ADC_PIN);
    delayMicroseconds(10);
    turb_sum += analogRead(TURB_ADC_PIN);
    delayMicroseconds(10);
  }
  
  float tds_voltage = (tds_sum / (float)parallel_samples) * ADC_VREF / ADC_MAX_VALUE;
  *turb_out = (turb_sum / (float)parallel_samples) * ADC_VREF / ADC_MAX_VALUE;
  
  return tds_voltage;
}

void sample_sensors_parallel() {
  if (readings.sample_count >= TOTAL_SAMPLES) return;
  
  uint8_t idx = readings.sample_count;
  float turb_voltage = 0;
  float tds_voltage = read_tds_and_turb_parallel(&turb_voltage);
  
  readings.tds_samples[idx] = calculate_tds(tds_voltage, readings.temperature);
  readings.turb_voltage_samples[idx] = turb_voltage;
  readings.turb_delta_samples[idx] = calculate_turbidity_delta(turb_voltage);
  
  readings.sample_count++;
}

bool check_adaptive_stability() {
  if (readings.sample_count < ADAPTIVE_MIN_SAMPLES) return false;
  
  if (readings.sample_count >= 2) {
    float delta = fabs(readings.tds_samples[readings.sample_count - 1] - 
                       readings.tds_samples[readings.sample_count - 2]);
    if (delta < ADAPTIVE_STABILITY_THRESHOLD) return true;
  }
  return false;
}

void detect_sensor_fouling() {
  if (readings.sample_count == 0) { sensorsFouling = false; return; }
  
  uint8_t tds_fouling_count = 0;
  for (int i = 0; i < readings.sample_count; i++) {
    if (readings.tds_samples[i] < 100 && readings.turb_voltage_samples[i] > TURB_FOULING_MAX_V) {
      tds_fouling_count++;
    }
  }
  
  uint8_t fouling_percentage = (tds_fouling_count * 100) / readings.sample_count;
  sensorsFouling = (fouling_percentage >= FOULING_CONFIDENCE_PCT);
}

void validate_temperature() {
  tempOutOfRange = false;
  if (readings.temperature < TEMP_OPTIMAL_MIN || readings.temperature > TEMP_OPTIMAL_MAX) {
    tempOutOfRange = true;
  }
  if (readings.temperature < TEMP_WARNING_MIN || readings.temperature > TEMP_WARNING_MAX) {
    strncpy(readings.error_message, "Temp Out Range", sizeof(readings.error_message) - 1);
    readings.error_message[sizeof(readings.error_message) - 1] = '\0';
    readings.sensors_ok = false;
  }
}

// ============================================================
// ADC READS
// ============================================================
float read_tds_voltage() {
  unsigned long sum = 0;
  const int samples = 32;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(TDS_ADC_PIN);
    delayMicroseconds(25);
  }
  return (sum / (float)samples) * ADC_VREF / ADC_MAX_VALUE;
}

float read_turbidity_voltage() {
  unsigned long sum = 0;
  const int samples = 32;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(TURB_ADC_PIN);
    delayMicroseconds(25);
  }
  return (sum / (float)samples) * ADC_VREF / ADC_MAX_VALUE;
}

float read_temperature() {
  return tempSensor.getTempCByIndex(0);
}

// ============================================================
// CALCULATIONS
// ============================================================
float calculate_tds(float voltage, float temp) {
  if (voltage < 0.05) return 0.0;
  float compensation_coeff = 1.0 + 0.02 * (temp - 25.0);
  float compensated_voltage = voltage / compensation_coeff;
  float tds_value = (133.42 * pow(compensated_voltage, 3)) 
                  - (255.86 * pow(compensated_voltage, 2)) 
                  + (857.39 * compensated_voltage);
  return tds_value * TDS_K_FACTOR;
}

float calculate_turbidity_delta(float voltage) {
  float delta = TURB_BASELINE_V - voltage;
  return (delta < 0) ? 0 : delta;
}

int estimate_ntu_from_delta(float delta_v) {
  if (delta_v <= TURB_CLEAR_MAX)    return 0;
  else if (delta_v <= TURB_SLIGHT_MAX)   return 3;
  else if (delta_v <= TURB_MODERATE_MAX) return 15;
  else if (delta_v <= TURB_HIGH_MAX)     return 60;
  else return 200;
}

void process_data() {
  if (readings.sample_count == 0) {
    readings.sample_count = 1;
    readings.tds_samples[0] = 0;
    readings.turb_voltage_samples[0] = 0;
    readings.turb_delta_samples[0] = 0;
  }
  
  float tds_sum = 0;
  for (int i = 0; i < readings.sample_count; i++) tds_sum += readings.tds_samples[i];
  float tds_avg = tds_sum / readings.sample_count;
  
  float turb_v_sum = 0, turb_delta_sum = 0;
  for (int i = 0; i < readings.sample_count; i++) {
    turb_v_sum += readings.turb_voltage_samples[i];
    turb_delta_sum += readings.turb_delta_samples[i];
  }
  float turb_v_avg = turb_v_sum / readings.sample_count;
  float turb_delta_avg = turb_delta_sum / readings.sample_count;
  
  finalTDS = tds_avg;
  finalTurbVoltage = turb_v_avg;
  finalTurbDelta = turb_delta_avg;
  finalTemp = readings.temperature;
  estimatedNTU = estimate_ntu_from_delta(turb_delta_avg);
  
  finalState = classify_water_fusion(tds_avg, turb_delta_avg);
}

WaterState classify_water_fusion(float tds, float turb_delta) {
  bool tds_unsafe    = (tds > TDS_HIGH_MAX);
  bool tds_filterable = (tds > TDS_MODERATE_MAX && tds <= TDS_HIGH_MAX);
  bool turb_unsafe   = (turb_delta > TURB_HIGH_MAX);
  bool turb_filterable = (turb_delta > TURB_SLIGHT_MAX && turb_delta <= TURB_HIGH_MAX);
  
  if (tds_unsafe || turb_unsafe)         return WATER_UNSAFE;
  else if (tds_filterable || turb_filterable) return WATER_FILTERABLE;
  else                                    return WATER_SAFE;
}

// ============================================================
// DISPLAY FUNCTIONS
// ============================================================
int safe_center_text(const char* text, int textsize) {
  int16_t x1, y1;
  uint16_t w, h;
  display.setTextSize(textsize);
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  if (w >= SCREEN_WIDTH) return 0;
  return (SCREEN_WIDTH - w) / 2;
}

void display_water_state(WaterState state) {
  if (state < 0 || state >= NUM_WATER_STATES) state = WATER_SAFE;
  
  display.clearDisplay();
  int cursor_x = safe_center_text(state_info[state].label, 2);
  display.setTextSize(2);
  display.setCursor(cursor_x, 0);
  display.println(state_info[state].label);
  
  cursor_x = safe_center_text(state_info[state].action, 1);
  display.setTextSize(1);
  display.setCursor(cursor_x, 18);
  display.println(state_info[state].action);
  
  display.setCursor(5, 32);
  display.print("TDS: "); display.print((int)finalTDS); display.println(" ppm");
  display.setCursor(5, 43);
  display.print("Turb: ~"); display.print(estimatedNTU); display.println(" NTU");
  
  if (sensorsFouling) {
    display.setCursor(5, 54);
    display.println("! Clean Probes");
  } else {
    display.setCursor(5, 54);
    display.print("Temp: ");
    display.print(finalTemp, 1);
    display.println(" C");
  }
  
  display.display();
  watchdog_update();
}

void draw_dead_emoji(int x, int y) {
  display.drawCircle(x, y, 15, SSD1306_WHITE);
  display.drawLine(x - 6, y - 5, x - 2, y - 1, SSD1306_WHITE);
  display.drawLine(x - 2, y - 5, x - 6, y - 1, SSD1306_WHITE);
  display.drawLine(x + 2, y - 5, x + 6, y - 1, SSD1306_WHITE);
  display.drawLine(x + 6, y - 5, x + 2, y - 1, SSD1306_WHITE);
  display.drawLine(x - 6, y + 5, x + 6, y + 5, SSD1306_WHITE);
}

void display_error(const char* error_msg) {
  display.clearDisplay();
  draw_dead_emoji(64, 15);
  display.setTextSize(1);
  display.setCursor(25, 34);
  display.println("SENSOR ERROR");
  int cursor_x = safe_center_text(error_msg, 1);
  display.setCursor(cursor_x, 46);
  display.println(error_msg);
  display.setCursor(10, 56);
  display.println("Check connections");
  display.display();
  watchdog_update();
}

void display_timeout() {
  display.clearDisplay();
  display.setTextSize(2);
  int cursor_x = safe_center_text("TIMEOUT", 2);
  display.setCursor(cursor_x, 20);
  display.println("TIMEOUT");
  display.setTextSize(1);
  display.setCursor(15, 45);
  display.println("Analysis too long");
  display.display();
  watchdog_update();
}
