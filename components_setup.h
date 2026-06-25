#ifndef COMPONENTS_SETUP_H
#define COMPONENTS_SETUP_H

#include <LiquidCrystal_I2C.h>
#include <Adafruit_NeoPixel.h>
#include "photosynthesis.h"
#include "error_handler.h"
#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h> 
#include <time.h>
#include <DHT.h>

//wifi
#define WIFI_SSID "********"
#define WIFI_PASS "********"
//sensor pins
#define DHT11PIN  4 
#define LIGHT_SENSOR_PIN  7
#define SOIL_PIN  9
//push button pins
#define PHOTOSYNTHESIS_ON_OFF 10
#define IRRIGATION_ON_OFF     11
#define COOLING_SYSTEM_ON_OFF 12  
#define MODE_AUTO_MANUAL      13  
//LCD settings 
#define LCD_ADDRESS 0x27
#define LCD_COLS  16
#define LCD_ROWS  2
#define SDA_PIN   21
#define SCL_PIN   47
//water pump & DC fan
#define WATER_PUMP_5V_PIN 15
#define DC_FAN_12V_PIN    16 
//HC-SR04
#define TRIG_PIN  5
#define ECHO_PIN  18
#define SOUND_SPEED 0.034 //speed in cm/µs
//LED ring settings 
#define LED_RING_PIN  39 //pwm led rgb
#define LED_RING_COUNT  12 //12 leds in led ring
extern Adafruit_NeoPixel strip;
extern const uint8_t brightness;     // 0-255
extern long duration;
extern float distanceCm;
extern DHT dht11;
extern LiquidCrystal_I2C lcd;
//time settings Greece timezone auto DST
extern const char* timeZoneInfo;
extern const char* ntpServer1;
extern const char* ntpServer2;

//wifi
bool connectWiFi();
//time functions
void timeZone_setup();
bool getHourFromNTP(int &hourOut);
bool getMinuteFromNTP(int& minuteOut);
bool getMonthFromNTP(int& monthOut);
void printLocalTime();
//setup sensors & components
void strip_setup();
void dht11_setup();
void lcd_setup();
void waterDistance_setup();
void waterPump_setup();
void dcFan_setup();
void mode_btn_setup();
void photosynthesis_btn_setup();
void irrigation_btn_setup();
void cooling_btn_setup();
//LCD
void lcdAutoMode();
void lcdManualMode();
//read from sensors
float readTemperature();
float readHumidity();
int readLight();
int readSoilMoist();
float readWaterDistance();
//functionality
void WaterPump_TurnOn();
void WaterPump_TurnOff();
void DCfan_TurnOn();
void DCfan_TurnOff();

#endif