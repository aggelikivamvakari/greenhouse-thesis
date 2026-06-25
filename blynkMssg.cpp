#include "blynkMssg.h"

//manually instantiate the objects that the library usually creates
static WiFiClient _blynkWifiClient;
static BlynkEsp32Client _blynkTransport(_blynkWifiClient);
BlynkWifi Blynk(_blynkTransport);
BlynkTimer timer;
//current values of segmented switches
int v4Value_photosynthesis = 0;
int v5Value_irrigation = 0;
int v6Value_cooling = 0;
int v7Value_mode = 0;
//debounce
int lastBtn_Mode_State = HIGH;
unsigned long lastDebounce_Mode = 0;
const unsigned long debounceDelayBlynk = 50;

//when segmented switch change from blynk-sync esp32s3
BLYNK_WRITE(V7) {
  int requestedBtnNewValue = param.asInt();
  //only if all manual processes are complete, then you can go  back to auto mode
  if (v4Value_photosynthesis == 0 && v5Value_irrigation == 0 && v6Value_cooling == 0) {
    v7Value_mode = requestedBtnNewValue;
    if (v7Value_mode == 1) {
      lcd.clear();
      Serial.println("Manual Mode from Blynk Is On");
      lcd.setCursor(0, 0);
      lcd.print("Manual Mode");
      lcd.setCursor(0, 1);
      lcd.print("Is On");
    } else {  
      lcd.clear();
      Serial.println("Auto Mode from Blynk Is On");
      lcd.setCursor(0, 0);
      lcd.print("Auto Mode");
      lcd.setCursor(0, 1);
      lcd.print("Is On");
    }
    Serial.print("V7 mode from Blynk. New value: ");
    Serial.println(v7Value_mode);
    //delay so the lcd message is been shown
    delay(1000);
  }
}
BLYNK_WRITE(V4) {
  int requestedBtnNewValue = param.asInt();
  if (v7Value_mode == 1) {
    v4Value_photosynthesis = requestedBtnNewValue;
    //User starts manual photosynthesis
    if (v4Value_photosynthesis == 1) {
      photosynthesisManualMode(readLight());
    } else {  //User ends manual photosynthesis
      setAllOff(strip);
    }
    Serial.print("V4 photosynthesis from Blynk. New value: ");
    Serial.println(v4Value_photosynthesis);
  }
}
BLYNK_WRITE(V5) {
  int requestedBtnNewValue = param.asInt();
  if (v7Value_mode == 1) {
    v5Value_irrigation = requestedBtnNewValue;
    //User starts manual irrigation
    if (v5Value_irrigation == 1) {
      irrigationManualBeggin();
    } else {  //User ends manual irrigation
      irrigationManualTerminate();
    }
    Serial.print("V5 irrigation from Blynk. New value: ");
    Serial.println(v5Value_irrigation);
  }
}
BLYNK_WRITE(V6) {
  int requestedBtnNewValue = param.asInt();
  if (v7Value_mode == 1) {
    v6Value_cooling = requestedBtnNewValue;
    //User starts manual cooling
    if (v6Value_cooling == 1) {
      coolingManualBeggin();
    } else {  //User ends manual cooling
      coolingManualTerminate();
    }
    Serial.print("V6 cooling system from Blynk. New value: ");
    Serial.println(v6Value_cooling);
  }
}

BLYNK_CONNECTED() {
  //update values from blynk cloud when esp32s3 reconnects
  Blynk.syncVirtual(V4);
  Blynk.syncVirtual(V5);
  Blynk.syncVirtual(V6);
  Blynk.syncVirtual(V7);
}

void connectBlynk() {
  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS);
}

void send_BLYNK_data() {
  Blynk.virtualWrite(VPIN_LDR, readLight());
  Blynk.virtualWrite(VPIN_SOIL, readSoilMoist());
  Blynk.virtualWrite(VPIN_TEMP, readTemperature());
  Blynk.virtualWrite(VPIN_HUM, readHumidity());
}

void setupBlynkTimer() {
  //every 15 sec
  timer.setInterval(15000L, send_BLYNK_data);
}

void checkBtn_Mode_7() {
  //only if all manual processes are complete, go back to auto mode
  if (v4Value_photosynthesis == 0 && v5Value_irrigation == 0 && v6Value_cooling == 0) {
    int btnV7Reading = digitalRead(MODE_AUTO_MANUAL);
    if (btnV7Reading == LOW && lastBtn_Mode_State == HIGH && millis() - lastDebounce_Mode > debounceDelayBlynk) {
      lastDebounce_Mode = millis();
      //toggle 0-1 & 1-0
      v7Value_mode = !v7Value_mode;
      //update segmented switch from blynk
      Blynk.virtualWrite(VPIN_MODE, v7Value_mode);
      //user starts manual mode
      if (v7Value_mode == 1) {
        lcd.clear();
        Serial.println("Manual Mode BUTTON Is On");
        lcd.setCursor(0, 0);
        lcd.print("Manual Mode");
        lcd.setCursor(0, 1);
        lcd.print("Is On");
      } else {  //user starts auto mode
        lcd.clear();
        Serial.println("Auto Mode BUTTON Is On");
        lcd.setCursor(0, 0);
        lcd.print("Auto Mode");
        lcd.setCursor(0, 1);
        lcd.print("Is On");
      }
      Serial.print("Button mode was pressed. New value: ");
      Serial.println(v7Value_mode);
    }
    lastBtn_Mode_State = btnV7Reading;
  }
}

