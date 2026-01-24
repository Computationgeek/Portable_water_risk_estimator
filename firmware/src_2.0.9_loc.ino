/**
 * PWRE - Portable Water Risk Estimator
 * Firmware v2.0.9 - Bug fix and TDS optimised Release
 *
 */
#include <Wire.h> //standard library for I2C Communication 
#include <Adafruit_GFX.h> //graphical library for arduino
#include <Adafruit_SSD1306.h> //specific Arduino Library for SSD1306
#include <OneWire.h> //library for one wire protocol used to interface DS18B20 Temperature Sensor
#include <DallasTemperature.h> //simplifeid library for one wire protocol Temperature Sensor DS18B20

/**
*LOGO BITMAP - 128x64 monochrome (1024 bytes)
*Hexadecimal bitmaps used to dsplay the team Distruptors Logo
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

// PIN DEFINITIONS
#define RUN_BUTTON_PIN     17 //Button input for System control pin is GPIO 17
#define TDS_ADC_PIN        26 //ADC pin for TDS Sensor is GPIO 26
#define TURB_ADC_PIN       28 //ADC pin for Turbidity Sensor is GPIO 28
#define TEMP_ONEWIRE_PIN   1  //1 Wire data pin for DS18B20 Temperature Sensor is GPIO 1
#define MOTOR_PIN          20 //Output pin for Vibration Motor is GPIO 20
#define OLED_SDA           12 //I2C SDA pin for SSD1306 OLED GPIO 12
#define OLED_SCL           13 //I2C SCL pin for SSD1306 OLED GPIO 13
#define SENSOR_POWER_PIN   18 //testing pin for all sensor is GPIO 18

const uint8_t UNUSED_PINS[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 14, 15, 16, 19, 21, 22, 27}; //Array of unused pins 
const uint8_t NUM_UNUSED_PINS = sizeof(UNUSED_PINS) / sizeof(UNUSED_PINS[0]); //automatically calculated unused pins without hard coding

// DISPLAY
#define SCREEN_WIDTH 128 //OLED display width is 128
#define SCREEN_HEIGHT 64 //OLED display height is 64
#define OLED_RESET    -1 //OLED reset pin, it doesn't have dedicated reset, uses ardunio reset
#define OLED_ADDR     0x3C //SSD1306 I2C address 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET); //display object such as width, height, OLED reset

// SENSORS
OneWire oneWire(TEMP_ONEWIRE_PIN); //1 Wire bus instant using Temperature Sensor GPIO pin
DallasTemperature tempSensor(&oneWire); //DallasTemperature sensor linked to 1 wire bus(DS18B20)

// CALIBRATION
#define TDS_K_FACTOR           1.78 //TDS Sensor calibration Factor is 1.78
#define ADC_VREF               3.28 //ADC reference voltage is 3.28
#define ADC_BITS               12 //RP2040 ADC resolution is 12
#define ADC_MAX_VALUE          4096.0 //maximum ADC reading value for 12 bit resolution
#define TURB_BASELINE_V        2.16 //Turbidity Sensor basiline Volatge is 2.16
#define TEMP_CONVERSION_TIME_MS 800 //DS18B20 temperature Sensor delya is 800

// SENSOR VALIDATION RANGES
#define TDS_MIN_VALID_V        0.02 //minimum valid TDS Sensor Voltage is 0.02
#define TDS_MAX_VALID_V        2.50 //maximum valid TDS Sensor Volatge is 2.50 
#define TURB_MIN_VALID_V       0.50 //minimum valid Turbidity Sensor Voltage is 0.50
#define TURB_MAX_VALID_V       3.20 //Maximum valid Turbidity Sensor Volatage is 3.20

// THRESHOLDS
#define TURB_CLEAR_MAX         0.02 //Turbidity of clear water is 0.02
#define TURB_SLIGHT_MAX        0.08 //Turbidity of slightly cloudy water is 0.08
#define TURB_MODERATE_MAX      0.20 //Turbidity of moderately cloudy water is 0.20
#define TURB_HIGH_MAX          0.40 //Turbidity of maximum cloudy water is 0.40
#define TDS_MODERATE_MAX       500 //TDS of moderate hard water is 500
#define TDS_HIGH_MAX           1000 //TDS of hard water maximum is 1000

// TIMING - OPTIMIZED FOR SPEED
#define LOGO_DISPLAY_MS        3000 //logo splash screen display duration is 3 seconds
#define SENSOR_WARMUP_MS       500 //warmup delay after power ON is 0.5 seconds
#define SENSOR_POWEROFF_DELAY  300 //delay before powering OFF Sensor after reading is 0.3 seconds
#define SAMPLE_INTERVAL_MS     2000  //sample interval  between water quality measurement is 2 seconds
#define DISPLAY_TIME_MS        15000 //main display cycke duration is 15 seconds
#define HAPTIC_TOTAL_MS        5000 //total haptic feedback duration for alert is 5 seconds
#define HAPTIC_PULSE_MS        500 //individual haptic pulse duration
#define TOTAL_SAMPLES          5 //5 number of sample averaged per measurement 
#define LED_BLINK_MS           500 //0.5 seconds LED blink for status indication 
#define BUTTON_DEBOUNCE_MS     50 //button press debouncing delay 
#define TEMP_UPDATE_INTERVAL_MS 2000 //DS18B20 temperature Sensor update interval is 2 seconds
#define SAMPLE_TIMEOUT_MS      20000 // maximum time aloowed for all sensor for sampling is 20 seconds
#define IDLE_TIMEOUT_MS        50000 //after 50 seconds the system enters sleep mode

/*
*water quality state enumeration for system logic
*/
enum WaterState {
  WATER_SAFE = 0, //meets all drinking water standards
  WATER_FILTERABLE, //water safe after Filteration
  WATER_UNSAFE, //water requires advance treatment
  NUM_WATER_STATES //senitinel value for array bounce
};
/*
*water state data structure
*/
struct WaterStateInfo {
  const char* label; //display name (eg.safe)
  const char* action; //recommended user action
};
/*
*corrected array after operation
*/
const WaterStateInfo state_info[NUM_WATER_STATES] = {
  {"SAFE",       "Drink Safely"},
  {"FILTERABLE", "Filter First"},
  {"UNSAFE",     "Do Not Drink"}
};

// STATE MACHINE ENENUMERATION
enum SystemState {
  STATE_BOOT = 0, //initial power ON sequence
  STATE_SLEEP, //Low Power sleep mode
  STATE_IDLE, //ready state, waiting for input
  STATE_WAKE, //wake up transition
  STATE_SENSOR_POWERUP, //Power ON Sensor+warm up
  STATE_TEMP_CONVERSION, //DS18B20 temperature conversion delay
  STATE_ANALYSIS, //Read or average TDS and Turbidity Sensor
  STATE_PROCESSING, //Calculate water quality state
  STATE_DISPLAY_RESULT, //show result on OLED and haptic feedback
  STATE_SHUTDOWN, //Sensors Power OFF and sleep preparation
  STATE_ERROR, //Sensor Failure
  STATE_TIMEOUT //operation timeout detected
};

SystemState currentState = STATE_BOOT; //Current active system state is initial power ON

// GLOBAL STATE TIMERS
unsigned long stateStartTime = 0; //time stamp when current state begin is set to 0
unsigned long lastSensorSample = 0; //last Sensor reading stamp is set to 0
unsigned long hapticStartTime = 0; //haptic feedback start time is set to 0
unsigned long ledBlinkTime = 0; //LED toggle timestamp set to 0
unsigned long lastButtonCheck = 0; //last button debounce check is set to 0
unsigned long tempConversionStartTime = 0; //DS18B20 temperature conversion request time set to 0
unsigned long lastHapticToggle = 0; //last haptic pulse toggle is set to 0
unsigned long lastActivityTime = 0; //last system activity set to 0
unsigned long analysisStartTime = 0; //Sensor analysis start time set to 0
/*
*global state flags
*/
bool ledState = false; //curent LED is OFF state
bool hapticState = false; //curent haptic motor is OFF state
bool tempConversionPending = false; //DS18B20 tempearture conversion in progress
bool oledEnabled = false; //OLED display is OFF state
bool sensorsEnabled = false; //Sensor power control is OFF state
bool sensorsPreWarmed = false; // Track if sensors warmed during boot is OFF state

/*
*SENSOR DATA
*/
struct SensorReadings {
  float tds_samples[TOTAL_SAMPLES]; //TDS Voltage samples pending
  float turb_voltage_samples[TOTAL_SAMPLES]; //Raw Turbidity Sensor Voltage readings
  float turb_delta_samples[TOTAL_SAMPLES]; //Turbidity of Baseline od clean water
  float temperature; //current Temperature of water 
  uint8_t sample_count; //actual number of valid sample collected
  bool sensors_ok; //all sensor returned valid readings
  char error_message[64]; //Human readable error message if sensors are faulty
} readings; //Global Sensors readings
/*
*final processed result
*/
WaterState finalState = WATER_SAFE; //computed water quality state
float finalTDS = 0; //averaged TDS value in ppm is set to 0
float finalTurbDelta = 0; //averaged turbidity deviation base line set to 0
float finalTurbVoltage = 0; //averaged raw Turbidity voltage set to 0
float finalTemp = 0; //Final temperature reading set to 0
int estimatedNTU = 0; //estimated trbidity in NTU in units is set to 0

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

// SETUP
void setup() {
  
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
  
  // OPTIMIZATION: Pre-warm sensors during logo display (saves 1.5s later!)
  enable_sensors();
  sensorsPreWarmed = true;
  
  // Show logo immediately
  display.drawBitmap(0, 0, logo_bitmap, 128, 64, SSD1306_WHITE);
  display.display();
  
  // Initialize temp sensor in parallel while logo visible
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
    sensorsPreWarmed = false;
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

void show_ready_screen() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(40, 10);
  display.println("PWRE");
  display.setTextSize(1);
  display.setCursor(46, 30);
  display.println("v2.0.8");
  display.setCursor(35, 50);
  display.println("Press RUN");
  display.display();
}

// MAIN LOOP
void loop() {
  if (currentState == STATE_IDLE && (millis() - lastActivityTime > IDLE_TIMEOUT_MS)) {
    enter_sleep_mode();
  }
  
  if (currentState == STATE_SLEEP && check_button_press()) {
    exit_sleep_mode();
    return;
  }
  
  if (currentState != STATE_IDLE && currentState != STATE_SLEEP && 
      currentState != STATE_SHUTDOWN && currentState != STATE_ERROR &&
      currentState != STATE_BOOT) {
    if (millis() - ledBlinkTime >= LED_BLINK_MS) {
      ledState = !ledState;
      digitalWrite(LED_BUILTIN, ledState);
      ledBlinkTime = millis();
    }
  }
  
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
      break;
      
    // Add proper sleep between button checks in idle state
case STATE_IDLE:
  if (check_button_press()) {
    currentState = STATE_WAKE;
    stateStartTime = millis();
    analysisStartTime = millis();
    lastActivityTime = millis();
  } else {
    delay(10);  // Small delay to reduce CPU usage
  }
  break;

    case STATE_WAKE:
      readings.sample_count = 0;
      readings.sensors_ok = false;
      readings.temperature = 0;
      tempConversionPending = false;
      memset(readings.error_message, 0, sizeof(readings.error_message));
      
      if (sensorsPreWarmed) {
        tempSensor.requestTemperatures();
        tempConversionStartTime = millis();
        currentState = STATE_TEMP_CONVERSION;
        stateStartTime = millis();
      } else {
        enable_sensors();
        currentState = STATE_SENSOR_POWERUP;
        stateStartTime = millis();
      }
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
          display.clearDisplay();
          display.setTextSize(1);
          display.setCursor(27, 10);
          display.println("Analyzing...");
          display.setCursor(25, 30);
          display.print("Temp: ");
          display.print(readings.temperature, 1);
          display.println(" C");
          display.display();
          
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
        sample_sensors();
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
        
        if (readings.sample_count >= TOTAL_SAMPLES) {
          currentState = STATE_PROCESSING;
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
      digitalWrite(LED_BUILTIN, LOW);
      digitalWrite(MOTOR_PIN, LOW);
      show_ready_screen();
      currentState = STATE_IDLE;
      lastActivityTime = millis();
      // Keep sensors warm for fast next run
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
  unsigned long sum = 0;
  const int samples = 64; // Increased from 8 to 64
  for (int i = 0; i < samples; i++) {
    sum += analogRead(TDS_ADC_PIN);
    delayMicroseconds(50); // Small pause for ADC stability
  }
  return (sum / (float)samples) * ADC_VREF / ADC_MAX_VALUE;
}

float read_turbidity_voltage() {
  unsigned long sum = 0;
  for (int i = 0; i < 8; i++) {
    sum += analogRead(TURB_ADC_PIN);
    delayMicroseconds(100);
  }
  return (sum / 8.0) * ADC_VREF / ADC_MAX_VALUE;
}

float read_temperature() {
  return tempSensor.getTempCByIndex(0);
}

// SENSOR CALCULATIONS
float calculate_tds(float voltage, float temp) {
  if (voltage < 0.05) return 0.0; // Filter out ghost voltage/noise when dry

  // Temperature compensation (standard 2% per degree C)
  float compensation_coeff = 1.0 + 0.02 * (temp - 25.0);
  float compensated_voltage = voltage / compensation_coeff;

  // Refined TDS Polynomial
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
  display.setCursor(5, 54);
  display.print("Temp: "); display.print(finalTemp, 1); display.println(" C");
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
