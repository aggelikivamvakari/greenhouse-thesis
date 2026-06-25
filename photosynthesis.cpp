#include "photosynthesis.h"

int hour;
//brightness
uint8_t current_brt = 0;
const uint8_t redLedsByHour[24] = {
  0, 0, 0, 0, 0, 0, 10, 10, 10, 9, 9, 8, 9, 9, 9, 10, 10, 11, 11, 11, 11, 12, 12, 12
};
const uint8_t blueLedsByHour[24] = {
  0, 0, 0, 0, 0, 0, 2, 2, 2, 3, 3, 4, 3, 3, 3, 2, 2, 1, 1, 1, 1, 0, 0, 0
};
const uint8_t selectedBrtByHour[24] = {  //brightness
  0, 0, 0, 0, 0, 0, 60, 60, 120, 120, 120, 180, 180, 180, 255, 255, 180, 180, 180, 120, 120, 60, 60, 60
};

int lastBtn_Photosynthesis_State = HIGH;
unsigned long lastDebounce_Photosynthesis = 0;



void checkBtn_Photosynthesis_4(){
  //if manual mode is activated
  if (v7Value_mode == 1) {
    int btnReading = digitalRead(PHOTOSYNTHESIS_ON_OFF);
    if (btnReading == LOW && lastBtn_Photosynthesis_State == HIGH && millis() - lastDebounce_Photosynthesis > debounceDelayBlynk) {
      lastDebounce_Photosynthesis = millis();
      //toggle 0-1 & 1-0
      v4Value_photosynthesis = !v4Value_photosynthesis;
      //update segmented switch from blynk
      Blynk.virtualWrite(VPIN_PHOTOS, v4Value_photosynthesis);

      //User starts manual photosynthesis
      if (v4Value_photosynthesis == 1) {
        photosynthesisManualMode(readLight());
      } else {  //User ends manual photosynthesis
        setAllOff(strip);
      }
      Serial.print("Button photosynthesis was pressed. New value: ");
      Serial.println(v4Value_photosynthesis);
    }
    lastBtn_Photosynthesis_State = btnReading;
  }
}

void photosynthesisAutoMode(int photoresistorValue, uint8_t hours_manual){
  //auto hour count
  getHourFromNTP(hour);
  printLocalTime();
  //manual hours count 
  Serial.printf("The hour is: %u\n", hours_manual);
  //BRIGHTNESS SETUP
  //auto ntp hour
  //current_brt = brt_Auto_Setup(photoresistorValue, current_brt, selectedBrtByHour[hour]);
  //manual hour count
  current_brt = brt_Auto_Setup(photoresistorValue, current_brt, selectedBrtByHour[hours_manual]);
  strip.setBrightness(current_brt);
  //LED RING COLOR
  //auto ntp hour
  //applyRedBlueCount(strip, redLedsByHour[hour], blueLedsByHour[hour]);
  //manual hour count
  applyRedBlueCount(strip, redLedsByHour[hours_manual], blueLedsByHour[hours_manual]); 
}

void photosynthesisManualMode(int photoresistorValue){
  lcd.clear();
  Serial.println("Beggining Manual Photosynthesis");
  lcd.setCursor(0, 0);
  lcd.print("Beggining Manual");
  lcd.setCursor(0, 1);
  lcd.print("Photosynthesis..");
  current_brt = brt_Manual_Setup(photoresistorValue, current_brt);
  strip.setBrightness(current_brt);
  //max sun 
  applyRedBlueCount(strip, redLedsByHour[11], blueLedsByHour[11]); 
}

void setAllOff(Adafruit_NeoPixel& strip) {
  lcd.clear();
  Serial.println("Terminate Manual Photosynthesis");
  lcd.setCursor(0, 0);
  lcd.print("Terminate Manual");
  lcd.setCursor(0, 1);
  lcd.print("Photosynthesis !");
  strip.clear();
  strip.show();
}

void applyRedBlueCount(Adafruit_NeoPixel& strip, uint8_t redCount, uint8_t blueCount) {
  strip.clear();
  uint32_t redColor = strip.Color(255, 0, 0);
  uint32_t blueColor = strip.Color(0, 0, 255);
  //red LEDs
  for (uint8_t i = 0; i < redCount; i++) {
    strip.setPixelColor(i, redColor ); 
  }
  //blue LEDs 
  for (uint8_t i = 0; i < blueCount; i++) {
    strip.setPixelColor(redCount + i, blueColor ); 
  }
  strip.show();
}

uint8_t brt_Auto_Setup(int photoresistorValue, uint8_t prev_brt, uint8_t brtByHour){
  //normilized ldr value
  float normal_ldr = (float)photoresistorValue / 4095;
  Serial.printf("normal_ldr value %f \n", normal_ldr);
  //use brtness table values
  float normalBrtTable = (float)brtByHour / 255;
  Serial.printf("normal_brtByHour %f \n", normalBrtTable);
  //normilized brtness for minimized power consumption
  float normal_brt = normalBrtTable - normal_ldr;
  Serial.printf("normal_brt %f \n", normal_brt);
  //brtness from normilized to true value
  uint8_t selected_brt = (uint8_t)(normal_brt * 255);
  Serial.printf("selected_brt  %u \n",selected_brt);

  if (normal_brt < 0.0 ){
    //the outside light is enough to provide the table brtness
    Serial.printf("the outside light is enough, return 0 \n");
    return 0;
  } else if (abs(selected_brt - prev_brt) < 25){
    //dont change the light brtness unless the new br is different by 25
    Serial.printf("return prev_brt not enough difference \n");
    return prev_brt;
  } else {
    //change the brtness
    Serial.printf("return selected_brt \n");
    return selected_brt;
  }
}

uint8_t brt_Manual_Setup(int photoresistorValue, uint8_t prev_brt ) {
  float normal_ldr = (float)photoresistorValue / 4095;
  Serial.println(normal_ldr);
  float normal_brt = 1.0 - normal_ldr;
  Serial.println(normal_brt);
  uint8_t brt = (uint8_t)(normal_brt * 255);
  Serial.println(brt);
  if (abs(brt - prev_brt) < 25) {
    //dont change the light brtness unless the new br is different by 25 
    Serial.printf("return prev_brt not enough difference \n");
    return prev_brt;
  } else {
    Serial.printf("return brt \n");
    return brt;
  }
}

