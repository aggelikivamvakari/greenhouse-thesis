#include "error_handler.h"
#include "components_setup.h"
#include "thingSpeakMssg.h"
#include "photosynthesis.h"
#include "irrigation.h"
#include "blynkMssg.h"
#include "cooling.h"

uint8_t hours_manual = 0;

void setup() {
  Serial.begin(115200);
  analogSetAttenuation(ADC_11db);  // measurable input range 3.3 V
  lcd_setup();
  waterPump_setup();
  dcFan_setup();
  waterDistance_setup();
  dht11.begin();
  //push buttons
  mode_btn_setup();
  photosynthesis_btn_setup();
  irrigation_btn_setup();
  cooling_btn_setup();
  //wifi
  if (connectWiFi()) {
    Serial.printf("Connected to wifi: %s \n", WIFI_SSID);
  } else {
    Serial.printf("Failed to connect to wifi: %s \n", WIFI_SSID);
  }
  timeZone_setup();
  connectThingSpeak();
  connectBlynk();
  setupBlynkTimer();
  //led ring
  strip_setup();
  delay(1000);
}


void loop() {
  Serial.println("----------Loop start----------");
  int lightValue = readLight();
  int soilValue = readSoilMoist();
  float tempValue = readTemperature();
  float humidValue = readHumidity();
  float waterDistance = readWaterDistance();
  //blynk
  Blynk.run();
  timer.run();
  //serial print
  Serial.print("Light Value: ");
  Serial.println(lightValue);
  Serial.print("Soil Moisture Value: ");
  Serial.println(soilValue);
  Serial.print("Temperature Value: ");
  Serial.println(tempValue);
  Serial.print("Humidity Value: ");
  Serial.println(humidValue);
  Serial.print("Water Distance in Tank: ");
  Serial.println(waterDistance);
  //LCD print
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("L:");
  lcd.setCursor(2, 0);
  lcd.print(lightValue);
  lcd.setCursor(7, 0);
  lcd.print("S:");
  lcd.setCursor(9, 0);
  lcd.print(soilValue);
  lcd.setCursor(0, 1);
  lcd.print("T:");
  lcd.setCursor(2, 1);
  lcd.print(tempValue);
  lcd.setCursor(8, 1);
  lcd.print("H:");
  lcd.setCursor(10, 1);
  lcd.print(humidValue);
  if (v7Value_mode == 1) {
    lcdManualMode();
  } else {
    lcdAutoMode();
  }
  
 //getHourFromNTP(hour);
  checkBtn_Mode_7();
  checkBtn_Photosynthesis_4();
  checkBtn_Irrigation_5();
  checkBtn_Cooling_6();
  //while we are in auto mode
  if (v7Value_mode == 0) {
    //auto irrigation mode every 16sec in millis()
    irrigationAutoMode(soilValue);
    photosynthesisAutoMode(lightValue,hours_manual);
    coolingAutoMode();
  }
  uploadDataThingSpeak(); 
  //for auto photosynthesis with manual hour count
  hours_manual++;
  if (hours_manual >= 24) hours_manual = 0;

  delay(5000);
}