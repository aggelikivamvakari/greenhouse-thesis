#include "components_setup.h"

long duration;
float distanceCm;
//time ntp settings Greece timezone_auto DST
const char* timeZoneInfo = "EET-2EEST,M3.5.0/3,M10.5.0/4";
const char* ntpServer1 = "pool.ntp.org";
const char* ntpServer2 = "time.nist.gov";
DHT dht11(DHT11PIN, DHT11);
//set the lcd address to 0x27 for a 16 chars and 2 line display
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS);
const uint8_t brightness = 50;  // 0-255
Adafruit_NeoPixel strip = Adafruit_NeoPixel(LED_RING_COUNT, LED_RING_PIN, NEO_GRB + NEO_KHZ800);


//wifi
bool connectWiFi() {
  Serial.printf("Connecting to %s \n", WIFI_SSID);
  lcd.setCursor(0, 0);
  lcd.print("Connecting");
  lcd.setCursor(0, 1);
  lcd.print("To WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    delay(500);
    Serial.print(".");
  }
  if (WiFi.status() == WL_CONNECTED) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi Connected");
    delay(1000);
    lcd.clear();
    return true;
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi Failed");
    delay(1000);
    lcd.clear();
    return false;
  }
}
//time functions
void timeZone_setup() {
  configTzTime(timeZoneInfo, ntpServer1, ntpServer2);
}
bool getHourFromNTP(int& hourOut) {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo, 2000)) {  //wait up to 2 seconds
    Serial.println("No time available yet");
    return false;
  }
  hourOut = timeinfo.tm_hour;  // 0-23
  return true;
}
bool getMinuteFromNTP(int& minuteOut) {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo, 2000)) {  //wait up to 2 seconds
    Serial.println("No time available yet");
    return false;
  }
  minuteOut = timeinfo.tm_min;  // 0-59
  return true;
}
bool getMonthFromNTP(int& monthOut) {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo, 2000)) {  //wait up to 2 seconds
    Serial.println("No time available yet");
    return false;
  }
  monthOut = timeinfo.tm_mon;  // 0-11
  return true;
}


void printLocalTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo, 2000)) {  // wait up to 2 seconds
    Serial.println("No time available yet");
    return;
  }
  Serial.printf("The local NTP time is: ");
  Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");
}


//sensors & components setup
void strip_setup() {
  strip.begin();
  strip.setBrightness(brightness);
  setAllOff(strip);
}
void dht11_setup() {
  dht11.begin();
}
void lcd_setup() {
  if (!i2cScanFinder()) {
    Serial.println("ERROR: LCD init failed!");
  }
  Wire.begin(SDA_PIN, SCL_PIN);
  lcd.init();
  lcd.backlight();
  lcd.clear();
}
void waterDistance_setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);  //ECHO pin INPUT with resistor divider for 3.4V
}
void waterPump_setup() {
  pinMode(WATER_PUMP_5V_PIN, OUTPUT);
  WaterPump_TurnOff();
}
void dcFan_setup() {
  pinMode(DC_FAN_12V_PIN, OUTPUT);
  DCfan_TurnOff();
}
void mode_btn_setup() {
  pinMode(MODE_AUTO_MANUAL, INPUT_PULLUP);
}
void photosynthesis_btn_setup() {
  pinMode(PHOTOSYNTHESIS_ON_OFF, INPUT_PULLUP);
}
void irrigation_btn_setup() {
  pinMode(IRRIGATION_ON_OFF, INPUT_PULLUP);
}
void cooling_btn_setup() {
  pinMode(COOLING_SYSTEM_ON_OFF, INPUT_PULLUP);
}

//LCD
void lcdAutoMode() {
  lcd.setCursor(14, 0);
  lcd.print("A");
}
void lcdManualMode() {
  lcd.setCursor(15, 0);
  lcd.print("M");
}


//read from sensors
float readTemperature() {
  //0-50 celcius °C
  float temperature = dht11.readTemperature();
  if (isnan(temperature)) {
    Serial.println("Failed to read temperature from DHT11");
  }
  return temperature;
}
float readHumidity() {
  //20-90 %rh
  float humidity = dht11.readHumidity();
  if (isnan(humidity)) {
    Serial.println("Failed to read humidity from DHT11");
  }
  return humidity;
}
int readLight() {
  //0-4095
  int ldr = analogRead(LIGHT_SENSOR_PIN);
  ldr = constrain(ldr, 0, 4095);
  return ldr;
}
int readSoilMoist() {
  int soil = analogRead(SOIL_PIN);
  //soil well watered reads 1800 when no water 4095
  soil = constrain(soil, 0, 4095);
  return soil;
}
float readWaterDistance() {
  //send a 10µs pulse to trigger pin
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  //read echo time with 30ms timeout
  duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) {
    Serial.println("No echo received (timeout). Check wiring/pins/power.");
    return 0;
  }
  //convert time to distance
  distanceCm = duration * SOUND_SPEED / 2;
  return distanceCm;
}


//functionality
void WaterPump_TurnOff() {
  // turn off pump with relay 5v connection
  // on startup
  // if soil moisture is high
  digitalWrite(WATER_PUMP_5V_PIN, HIGH);
}
void WaterPump_TurnOn() {
  // turn on pump with relay 5v connection
  // if soil moisture is low
  digitalWrite(WATER_PUMP_5V_PIN, LOW);
}
void DCfan_TurnOff() {
  // turn off pump with relay 12v connection
  // on startup
  // if it has no high temp
  digitalWrite(DC_FAN_12V_PIN, HIGH);
}
void DCfan_TurnOn() {
  // turn on fan with relay 12v connection
  // if it has high temp
  digitalWrite(DC_FAN_12V_PIN, LOW);
}
