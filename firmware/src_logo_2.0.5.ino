/**
 * PWRE - Portable Water Risk Estimator
 * Firmware v2.0.5 - Bug fix & logo  Release
 * 
 * FIXED:
 * - Non-blocking logo display (state machine based)
 * - Reverted ADC_VREF to calibrated 3.28V
 * - Logo shows while sensors initialize in parallel
 * - Clean, maintainer-friendly code
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// LOGO BITMAP - 128x64 monochrome (1024 bytes)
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

// PIN DEFINITIONS
#define RUN_BUTTON_PIN     17
#define TDS_ADC_PIN        26
#define TURB_ADC_PIN       28
#define TEMP_ONEWIRE_PIN   1
#define MOTOR_PIN          20
#define OLED_SDA           12
#define OLED_SCL           13
#define SENSOR_POWER_PIN   18

const uint8_t UNUSED_PINS[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 14, 15, 16, 19, 21, 22};
const uint8_t NUM_UNUSED_PINS = sizeof(UNUSED_PINS) / sizeof(UNUSED_PINS[0]);

// DISPLAY
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDR     0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// SENSORS
OneWire oneWire(TEMP_ONEWIRE_PIN);
DallasTemperature tempSensor(&oneWire);

// CALIBRATION (RESTORED CORRECT VALUES)
#define TDS_K_FACTOR           1.78
#define ADC_VREF               3.28  // FIXED: was 3.30, reverted to calibrated value
#define ADC_BITS               12
#define ADC_MAX_VALUE          4096.0
#define TURB_BASELINE_V        2.16
#define TEMP_CONVERSION_TIME_MS 800

// SENSOR VALIDATION RANGES
#define TDS_MIN_VALID_V        0.02
#define TDS_MAX_VALID_V        3.20
#define TURB_MIN_VALID_V       0.50
#define TURB_MAX_VALID_V       3.20

// THRESHOLDS
#define TURB_CLEAR_MAX         0.02
#define TURB_SLIGHT_MAX        0.08
#define TURB_MODERATE_MAX      0.20
#define TURB_HIGH_MAX          0.40
#define TDS_MODERATE_MAX       300
#define TDS_HIGH_MAX           1000

// TIMING
#define LOGO_DISPLAY_MS        3000  // Non-blocking logo duration
#define SENSOR_WARMUP_MS       2000
#define SENSOR_POWEROFF_DELAY  500
#define SAMPLE_INTERVAL_MS     4500
#define DISPLAY_TIME_MS        15000
#define HAPTIC_TOTAL_MS        5000
#define HAPTIC_PULSE_MS        500
#define TOTAL_SAMPLES          5
#define LED_BLINK_MS           500
#define BUTTON_DEBOUNCE_MS     50
#define TEMP_UPDATE_INTERVAL_MS 2000
#define SAMPLE_TIMEOUT_MS      30000
#define IDLE_TIMEOUT_MS        50000

// WATER STATES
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

// STATE MACHINE (ADDED BOOT STATE)
enum SystemState {
  STATE_BOOT = 0,
  STATE_SLEEP,
  STATE_IDLE,
  STATE_WAKE,
  STATE_SENSOR_POWERUP,
  STATE_TEMP_CONVERSION,
  STATE_ANALYSIS,
  STATE_PROCESSING,
  STATE_DISPLAY_RESULT,
  STATE_SHUTDOWN,
  STATE_ERROR,
  STATE_TIMEOUT
};

SystemState currentState = STATE_BOOT;

// GLOBAL STATE
unsigned long stateStartTime = 0;
unsigned long lastSensorSample = 0;
unsigned long hapticStartTime = 0;
unsigned long ledBlinkTime = 0;
unsigned long lastButtonCheck = 0;
unsigned long tempConversionStartTime = 0;
unsigned long lastHapticToggle = 0;
unsigned long lastActivityTime = 0;
unsigned long analysisStartTime = 0;

bool ledState = false;
bool hapticState = false;
bool tempConversionPending = false;
bool oledEnabled = false;
bool sensorsEnabled = false;

// SENSOR DATA
struct SensorReadings {
  float tds_samples[TOTAL_SAMPLES];
  float turb_voltage_samples[TOTAL_SAMPLES];
  float turb_delta_samples[TOTAL_SAMPLES];
  float temperature;
  uint8_t sample_count;
  bool sensors_ok;
  char error_message[64];
} readings;

WaterState finalState = WATER_SAFE;
float finalTDS = 0;
float finalTurbDelta = 0;
float finalTurbVoltage = 0;
float finalTemp = 0;
int estimatedNTU = 0;

// FUNCTION PROTOTYPES
void init_gpio();
void enable_sensors();
void disable_sensors();
void enable_oled();
void disable_oled();
void enter_sleep_mode();
void exit_sleep_mode();
bool check_button_press();
bool check_sensors();
void sample_sensors();
void process_data();
void display_water_state(WaterState state);
void display_error(const char* error_msg);
void display_timeout();
void draw_dead_emoji(int x, int y);
float read_tds_voltage();
float read_turbidity_voltage();
float read_temperature();
float calculate_tds(float voltage, float temp);
float calculate_turbidity_delta(float voltage);
int estimate_ntu_from_delta(float delta_v);
WaterState classify_water_fusion(float tds, float turb_delta);
int safe_center_text(const char* text, int textsize);
void show_ready_screen();
void draw_water_droplet(int x, int y, int size, bool filled);
void draw_animated_boot_screen(unsigned long elapsed);
void draw_smooth_progress_bar(int x, int y, int width, int height, int percent);
void draw_analysis_screen(uint8_t sample_count, float temp);

// SETUP
void setup() {
  Serial.begin(115200);
  delay(100);
  
  init_gpio();
  
  Wire.setSDA(OLED_SDA);
  Wire.setSCL(OLED_SCL);
  Wire.begin();
  
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    while (1) delay(100);
  }
  
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  oledEnabled = true;
  
  // Boot screen will be animated in the loop
  
  // Initialize sensors in parallel while logo is visible
  tempSensor.begin();
  tempSensor.setResolution(12);
  
  // LED startup blink
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(100);
    digitalWrite(LED_BUILTIN, LOW);
    delay(100);
  }
  
  stateStartTime = millis();
  lastActivityTime = millis();
}

// GPIO INITIALIZATION
void init_gpio() {
  pinMode(RUN_BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(MOTOR_PIN, OUTPUT);
  pinMode(SENSOR_POWER_PIN, OUTPUT);
  
  digitalWrite(LED_BUILTIN, LOW);
  digitalWrite(MOTOR_PIN, LOW);
  digitalWrite(SENSOR_POWER_PIN, LOW);
  
  analogReadResolution(ADC_BITS);
  
  for (uint8_t i = 0; i < NUM_UNUSED_PINS; i++) {
    pinMode(UNUSED_PINS[i], OUTPUT);
    digitalWrite(UNUSED_PINS[i], LOW);
  }
}

// POWER MANAGEMENT
void enable_sensors() {
  if (!sensorsEnabled) {
    digitalWrite(SENSOR_POWER_PIN, HIGH);
    sensorsEnabled = true;
  }
}

void disable_sensors() {
  if (sensorsEnabled) {
    delay(SENSOR_POWEROFF_DELAY);
    digitalWrite(SENSOR_POWER_PIN, LOW);
    sensorsEnabled = false;
  }
}

void enable_oled() {
  if (!oledEnabled) {
    display.ssd1306_command(SSD1306_DISPLAYON);
    oledEnabled = true;
  }
}

void disable_oled() {
  if (oledEnabled) {
    display.clearDisplay();
    display.display();
    display.ssd1306_command(SSD1306_DISPLAYOFF);
    oledEnabled = false;
  }
}

void enter_sleep_mode() {
  disable_oled();
  disable_sensors();
  digitalWrite(LED_BUILTIN, LOW);
  digitalWrite(MOTOR_PIN, LOW);
  currentState = STATE_SLEEP;
}

void exit_sleep_mode() {
  enable_oled();
  show_ready_screen();
  currentState = STATE_IDLE;
  lastActivityTime = millis();
}

void draw_water_droplet(int x, int y, int size, bool filled) {
  // Draw a water droplet shape (teardrop)
  int r = size / 2;
  // Top circular part
  if (filled) {
    display.fillCircle(x, y - r, r, SSD1306_WHITE);
  } else {
    display.drawCircle(x, y - r, r, SSD1306_WHITE);
  }
  // Bottom point (triangle)
  int point_y = y + r;
  if (filled) {
    display.fillTriangle(x - r, y, x, point_y, x + r, y, SSD1306_WHITE);
  } else {
    display.drawLine(x - r, y, x, point_y, SSD1306_WHITE);
    display.drawLine(x, point_y, x + r, y, SSD1306_WHITE);
    display.drawLine(x - r, y, x + r, y, SSD1306_WHITE);
  }
}

void draw_animated_boot_screen(unsigned long elapsed) {
  display.clearDisplay();
  
  // Calculate animation progress (0-100%)
  int progress = (elapsed * 100) / LOGO_DISPLAY_MS;
  if (progress > 100) progress = 100;
  
  // Animated water droplets falling from top (cycling)
  int numDrops = 4;
  for (int i = 0; i < numDrops; i++) {
    int phase = (elapsed / 150 + i * 250) % 900;
    int y_pos = -5 + (phase * 55) / 900;
    int x_pos = 15 + i * 30;
    int size = 6 + (i % 3);
    bool filled = ((elapsed / 200 + i) % 2 == 0);
    
    // Only draw if visible on screen
    if (y_pos >= -5 && y_pos < 50) {
      draw_water_droplet(x_pos, y_pos + 5, size, filled);
    }
  }
  
  // PWRE text (centered, appears after initial droplets)
  if (elapsed > 500) {
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    int text_x = safe_center_text("PWRE", 2);
    display.setCursor(text_x, 22);
    display.println("PWRE");
  }
  
  // Version text
  if (elapsed > 800) {
    display.setTextSize(1);
    int version_x = safe_center_text("v2.0.5", 1);
    display.setCursor(version_x, 42);
    display.println("v2.0.5");
  }
  
  // Smooth progress bar at bottom
  draw_smooth_progress_bar(10, 54, 108, 6, progress);
  
  display.display();
}

void draw_smooth_progress_bar(int x, int y, int width, int height, int percent) {
  // Outer border
  display.drawRect(x, y, width, height, SSD1306_WHITE);
  
  // Calculate filled width
  int filled_width = (width - 2) * percent / 100;
  if (filled_width > 0) {
    display.fillRect(x + 1, y + 1, filled_width, height - 2, SSD1306_WHITE);
  }
  
  // Animated "wave" effect at the end
  if (percent < 100 && filled_width > 2) {
    for (int i = 0; i < 3; i++) {
      int wave_y = y + 1 + i * (height - 2) / 2;
      if (wave_y < y + height - 1) {
        display.drawPixel(x + filled_width - 1, wave_y, SSD1306_BLACK);
      }
    }
  }
}

void show_ready_screen() {
  display.clearDisplay();
  
  // Draw decorative water droplets at top
  draw_water_droplet(20, 8, 8, true);
  draw_water_droplet(64, 10, 10, true);
  draw_water_droplet(108, 8, 8, true);
  
  // Main title with better centering
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  int title_x = safe_center_text("PWRE", 2);
  display.setCursor(title_x, 18);
  display.println("PWRE");
  
  // Decorative line
  display.drawLine(25, 36, 103, 36, SSD1306_WHITE);
  
  // Version with better alignment
  display.setTextSize(1);
  int version_x = safe_center_text("v2.0.5", 1);
  display.setCursor(version_x, 40);
  display.println("v2.0.5");
  
  // Instruction text with icon
  display.setCursor(5, 52);
  display.print("> ");
  display.print("Press RUN");
  
  display.display();
}

void draw_analysis_screen(uint8_t sample_count, float temp) {
  display.clearDisplay();
  
  // Header with animated dots
  display.setTextSize(1);
  display.setCursor(5, 2);
  display.print("Analyzing");
  int dotCount = (millis() / 300) % 4;
  for (int i = 0; i < dotCount; i++) {
    display.print(".");
  }
  
  // Decorative line
  display.drawLine(0, 12, 128, 12, SSD1306_WHITE);
  
  // Sample progress with icon
  display.setCursor(5, 18);
  display.print("Sample: ");
  display.print(sample_count);
  display.print("/");
  display.print(TOTAL_SAMPLES);
  
  // Water droplet icon next to sample count
  draw_water_droplet(105, 20, 6, false);
  
  // Temperature display with better alignment
  display.setCursor(5, 30);
  display.print("Temp: ");
  display.print(temp, 1);
  display.print(" C");
  
  // Large progress bar at bottom with percentage
  int progress = (sample_count * 100) / TOTAL_SAMPLES;
  draw_smooth_progress_bar(5, 42, 118, 8, progress);
  
  // Progress percentage text (centered)
  display.setTextSize(1);
  char progress_str[8];
  sprintf(progress_str, "%d%%", progress);
  int progress_x = safe_center_text(progress_str, 1);
  display.setCursor(progress_x, 54);
  display.print(progress_str);
  
  display.display();
}

// MAIN LOOP
void loop() {
  // Auto-sleep from idle only
  if (currentState == STATE_IDLE && (millis() - lastActivityTime > IDLE_TIMEOUT_MS)) {
    enter_sleep_mode();
  }
  
  // Wake from sleep
  if (currentState == STATE_SLEEP && check_button_press()) {
    exit_sleep_mode();
    return;
  }
  
  // LED blink during active states
  if (currentState != STATE_IDLE && currentState != STATE_SLEEP && 
      currentState != STATE_SHUTDOWN && currentState != STATE_ERROR &&
      currentState != STATE_BOOT) {
    if (millis() - ledBlinkTime >= LED_BLINK_MS) {
      ledState = !ledState;
      digitalWrite(LED_BUILTIN, ledState);
      ledBlinkTime = millis();
    }
  }
  
  // Timeout check
  if (currentState == STATE_ANALYSIS) {
    if (millis() - analysisStartTime > SAMPLE_TIMEOUT_MS) {
      currentState = STATE_TIMEOUT;
      stateStartTime = millis();
    }
  }
  
  switch (currentState) {
    
    case STATE_BOOT:
      // Animated boot sequence with water droplets
      draw_animated_boot_screen(millis() - stateStartTime);
      if (millis() - stateStartTime >= LOGO_DISPLAY_MS) {
        show_ready_screen();
        currentState = STATE_IDLE;
        lastActivityTime = millis();
      }
      break;
    
    case STATE_SLEEP:
      break;
      
    case STATE_IDLE:
      if (check_button_press()) {
        currentState = STATE_WAKE;
        stateStartTime = millis();
        analysisStartTime = millis();
        lastActivityTime = millis();
      }
      break;
      
    case STATE_WAKE:
      readings.sample_count = 0;
      readings.sensors_ok = false;
      readings.temperature = 0;
      tempConversionPending = false;
      memset(readings.error_message, 0, sizeof(readings.error_message));
      
      enable_sensors();
      currentState = STATE_SENSOR_POWERUP;
      stateStartTime = millis();
      break;
      
    case STATE_SENSOR_POWERUP:
      if (millis() - stateStartTime >= SENSOR_WARMUP_MS) {
        tempSensor.requestTemperatures();
        tempConversionStartTime = millis();
        currentState = STATE_TEMP_CONVERSION;
      }
      break;
      
    case STATE_TEMP_CONVERSION:
      if (millis() - tempConversionStartTime >= TEMP_CONVERSION_TIME_MS) {
        readings.temperature = read_temperature();
        readings.sensors_ok = check_sensors();
        
        if (readings.sensors_ok) {
          draw_analysis_screen(0, readings.temperature);
          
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
      // Update temperature periodically
      if (!tempConversionPending && (millis() - tempConversionStartTime >= TEMP_UPDATE_INTERVAL_MS)) {
        tempSensor.requestTemperatures();
        tempConversionPending = true;
        tempConversionStartTime = millis();
      }
      
      if (tempConversionPending && (millis() - tempConversionStartTime >= TEMP_CONVERSION_TIME_MS)) {
        readings.temperature = read_temperature();
        tempConversionPending = false;
      }
      
      // Sample sensors
      if (millis() - lastSensorSample >= SAMPLE_INTERVAL_MS) {
        sample_sensors();
        lastSensorSample = millis();
        
        // Draw beautified analysis screen
        draw_analysis_screen(readings.sample_count, readings.temperature);
        
        if (readings.sample_count >= TOTAL_SAMPLES) {
          currentState = STATE_PROCESSING;
        }
      } else {
        // Update display periodically even when not sampling (for animated dots)
        static unsigned long lastDisplayUpdate = 0;
        if (millis() - lastDisplayUpdate >= 300) {
          draw_analysis_screen(readings.sample_count, readings.temperature);
          lastDisplayUpdate = millis();
        }
      }
      break;
      
    case STATE_PROCESSING:
      process_data();
      currentState = STATE_DISPLAY_RESULT;
      stateStartTime = millis();
      hapticStartTime = millis();
      lastHapticToggle = millis();
      hapticState = true;
      digitalWrite(MOTOR_PIN, HIGH);
      break;
      
    case STATE_DISPLAY_RESULT:
      if (millis() - stateStartTime < 100) {
        display_water_state(finalState);
      }
      
      // Haptic pulses
      if (millis() - hapticStartTime < HAPTIC_TOTAL_MS) {
        if (millis() - lastHapticToggle >= HAPTIC_PULSE_MS) {
          hapticState = !hapticState;
          digitalWrite(MOTOR_PIN, hapticState);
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
      disable_sensors();
      digitalWrite(LED_BUILTIN, LOW);
      digitalWrite(MOTOR_PIN, LOW);
      show_ready_screen();
      currentState = STATE_IDLE;
      lastActivityTime = millis();
      break;
  }
}

// BUTTON HANDLING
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

// SENSOR DIAGNOSTICS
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

void sample_sensors() {
  uint8_t idx = readings.sample_count;
  
  float tds_voltage = read_tds_voltage();
  readings.tds_samples[idx] = calculate_tds(tds_voltage, readings.temperature);
  
  float turb_voltage = read_turbidity_voltage();
  readings.turb_voltage_samples[idx] = turb_voltage;
  readings.turb_delta_samples[idx] = calculate_turbidity_delta(turb_voltage);
  
  readings.sample_count++;
}

float read_tds_voltage() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(TDS_ADC_PIN);
    delayMicroseconds(100);
  }
  return (sum / 10.0) * ADC_VREF / ADC_MAX_VALUE;
}

float read_turbidity_voltage() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(TURB_ADC_PIN);
    delayMicroseconds(100);
  }
  return (sum / 10.0) * ADC_VREF / ADC_MAX_VALUE;
}

float read_temperature() {
  return tempSensor.getTempCByIndex(0);
}

// SENSOR CALCULATIONS
float calculate_tds(float voltage, float temp) {
  float compensation_coeff = 1.0 + 0.02 * (temp - 25.0);
  float compensated_voltage = voltage / compensation_coeff;
  float tds_raw = (133.42 * compensated_voltage * compensated_voltage * compensated_voltage) 
                  - (255.86 * compensated_voltage * compensated_voltage) 
                  + (857.39 * compensated_voltage);
  return tds_raw * TDS_K_FACTOR;
}

float calculate_turbidity_delta(float voltage) {
  float delta = TURB_BASELINE_V - voltage;
  return (delta < 0) ? 0 : delta;
}

int estimate_ntu_from_delta(float delta_v) {
  if (delta_v <= TURB_CLEAR_MAX) return 0;
  else if (delta_v <= TURB_SLIGHT_MAX) return 3;
  else if (delta_v <= TURB_MODERATE_MAX) return 15;
  else if (delta_v <= TURB_HIGH_MAX) return 60;
  else return 200;
}

void process_data() {
  float tds_sum = 0;
  for (int i = 0; i < TOTAL_SAMPLES; i++) tds_sum += readings.tds_samples[i];
  float tds_avg = tds_sum / TOTAL_SAMPLES;
  
  float turb_v_sum = 0;
  float turb_delta_sum = 0;
  for (int i = 0; i < TOTAL_SAMPLES; i++) {
    turb_v_sum += readings.turb_voltage_samples[i];
    turb_delta_sum += readings.turb_delta_samples[i];
  }
  float turb_v_avg = turb_v_sum / TOTAL_SAMPLES;
  float turb_delta_avg = turb_delta_sum / TOTAL_SAMPLES;
  
  finalTDS = tds_avg;
  finalTurbVoltage = turb_v_avg;
  finalTurbDelta = turb_delta_avg;
  finalTemp = readings.temperature;
  estimatedNTU = estimate_ntu_from_delta(turb_delta_avg);
  
  finalState = classify_water_fusion(tds_avg, turb_delta_avg);
}

WaterState classify_water_fusion(float tds, float turb_delta) {
  bool tds_safe = (tds <= TDS_MODERATE_MAX);
  bool tds_filterable = (tds > TDS_MODERATE_MAX && tds <= TDS_HIGH_MAX);
  bool tds_unsafe = (tds > TDS_HIGH_MAX);
  
  bool turb_safe = (turb_delta <= TURB_SLIGHT_MAX);
  bool turb_filterable = (turb_delta > TURB_SLIGHT_MAX && turb_delta <= TURB_HIGH_MAX);
  bool turb_unsafe = (turb_delta > TURB_HIGH_MAX);
  
  if (tds_unsafe || turb_unsafe) {
    return WATER_UNSAFE;
  } else if (tds_filterable || turb_filterable) {
    return WATER_FILTERABLE;
  } else {
    return WATER_SAFE;
  }
}

// DISPLAY FUNCTIONS
int safe_center_text(const char* text, int textsize) {
  int16_t x1, y1;
  uint16_t w, h;
  display.setTextSize(textsize);
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  if (w >= SCREEN_WIDTH) return 0;
  return (SCREEN_WIDTH - w) / 2;
}

void display_water_state(WaterState state) {
  display.clearDisplay();
  
  // Decorative water droplet at top center
  draw_water_droplet(64, 8, 10, true);
  
  // State label with better alignment
  int cursor_x = safe_center_text(state_info[state].label, 2);
  display.setTextSize(2);
  display.setCursor(cursor_x, 15);
  display.println(state_info[state].label);
  
  // Decorative line
  display.drawLine(10, 33, 118, 33, SSD1306_WHITE);
  
  // Action text with better alignment
  cursor_x = safe_center_text(state_info[state].action, 1);
  display.setTextSize(1);
  display.setCursor(cursor_x, 38);
  display.println(state_info[state].action);
  
  // Sensor data with better alignment and spacing
  display.setCursor(8, 48);
  display.print("TDS: ");
  display.print((int)finalTDS);
  display.print(" ppm");
  
  display.setCursor(8, 56);
  display.print("Turb: ~");
  display.print(estimatedNTU);
  display.print(" NTU  ");
  display.print(finalTemp, 1);
  display.print("C");
  
  display.display();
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
}
