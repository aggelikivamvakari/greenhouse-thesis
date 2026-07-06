#include "irrigation.h"

float waterDistance;
int soilValue;
int flagWaterTank;
int lastBtn_Irrigation_State = HIGH;
unsigned long lastDebounce_Irrigation = 0;
bool autoIrrigationRunning = false;
unsigned long autoIrrigationStartTime = 0;
const unsigned long autoIrrigationDuration = 16000;   //16 seconds water pump on in auto mode


void checkBtn_Irrigation_5() {
  //if manual mode is activated
  if (v7Value_mode == 1) {
    int btnReading = digitalRead(IRRIGATION_ON_OFF);
    if (btnReading == LOW && lastBtn_Irrigation_State == HIGH && millis() - lastDebounce_Irrigation > debounceDelayBlynk) {
      lastDebounce_Irrigation = millis();
      v5Value_irrigation = !v5Value_irrigation;
      //update segmented switch from blynk
      Blynk.virtualWrite(VPIN_IRRIG, v5Value_irrigation);

      //User starts manual irrigation
      if (v5Value_irrigation == 1) {
        //check waterDISTANCE
        irrigationManualBeggin();
      } else {  //User ends manual irrigation
        irrigationManualTerminate();
      }
      Serial.print("Button irrigation was pressed. New value: ");
      Serial.println(v5Value_irrigation);
    }
    lastBtn_Irrigation_State = btnReading;
  }
}
void irrigationManualBeggin() {
  lcd.clear();
  //if there is NO water in tank return
  flagWaterTank = checkWaterTank();
  if (flagWaterTank == 1) {
    return;
  }
  Serial.println("Beggining Manual Irrigation");
  lcd.setCursor(0, 0);
  lcd.print("Beggining Manual");
  lcd.setCursor(0, 1);
  lcd.print("Irrigation...");
  WaterPump_TurnOn();
}
void irrigationManualTerminate() {
  lcd.clear();
  Serial.println("Terminate Manual Irrigation");
  lcd.setCursor(0, 0);
  lcd.print("Terminate Manual");
  lcd.setCursor(0, 1);
  lcd.print("Irrigation !");
  WaterPump_TurnOff();
}

int checkWaterTank() {
  flagWaterTank = 0;
  float waterDistance = readWaterDistance();
  //alert user when water in tank is low
  if (waterDistance >= 5.0 && waterDistance < 6.0) {
    //blynk notification
    Blynk.logEvent("low_tank_water_level", String("Water Distance is: ") + waterDistance);
    Serial.println("Low Tank Water Level - Fill The Tank");
  } else if (waterDistance >= 6.0) {
    //water is low stop irrigation
    //blynk alert
    flagWaterTank = 1;
    Blynk.logEvent("no_water_in_tank", String("No Water in Tank - Must Fill The Tank"));
    Serial.println("No Water in Tank - Must Fill The Tank");
    Serial.println("Cant proceed with irrigation");
  }
  return flagWaterTank;
}


void irrigationAutoMode(int soilValue) {
  if (soilValue >= WATER_PUMP_ANALOG_THRESHOLD || autoIrrigationRunning == true) {
    //if irrigation not running
    if (autoIrrigationRunning == false) {
      //blynk alert
      Blynk.logEvent("dry_soil", String("Dry Soil Detected!: ") + soilValue);
      //if there is NO water in tank return
      flagWaterTank = checkWaterTank();
      if (flagWaterTank == 1) {
        return;
      }
      lcd.clear();
      Serial.println("Beggining Auto Irrigation");
      lcd.setCursor(0, 0);
      lcd.print("Beggining Auto");
      lcd.setCursor(0, 1);
      lcd.print("Irrigation...");
      //start auto irrigation
      autoIrrigationRunning = true;
      autoIrrigationStartTime = millis();
      //update thingspeak (need15sec)
      v5Value_irrigation = 1;
      WaterPump_TurnOn();
      writeTSData(field5_irrigOnOff, v5Value_irrigation);
      lastThingSpeakTime = millis();
    }

    //if irrigation is running and 16sec have passed
    if (autoIrrigationRunning == true && millis() - autoIrrigationStartTime >= autoIrrigationDuration) {
      autoIrrigationRunning = false;
      //for updating thingspeak in main loop() need15sec in millis()
      v5Value_irrigation = 0;
      WaterPump_TurnOff();
      writeTSData(field5_irrigOnOff, v5Value_irrigation);
      lastThingSpeakTime = millis();
      lcd.clear();
      Serial.println("Auto Irrigation Complete");
      lcd.setCursor(0, 0);
      lcd.print("Auto Irrigation");
      lcd.setCursor(0, 1);
      lcd.print("Complete !");
    }
  }
}
