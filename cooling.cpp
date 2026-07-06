#include "cooling.h"

int currentMinute = -1;
int currentHour = -1;
int currentMonth = -1;
int month = -1;
int lastMinute = -1;
int lastHour = -1;
int lastMonth = -1;
int select_Day_Night = 0;
bool select_Winter_ventilation = 0;
bool select_Summer_ventilation = 0;
int select_Summer_Winter = 0;


bool seasonFan_Running = false;
unsigned long summerFanStartTime = 0;
const unsigned long summerFanDuration = 1000;   //1 second
unsigned long winterFanStartTime = 0;
const unsigned long winterFanDuration = 30UL * 60UL * 1000UL; //30 minutes

//fan cooldown auto function
const unsigned long fanMaxTime = 3UL * 60UL * 1000UL;       //3 minutes
const unsigned long fanCooldownTime = 30UL * 60UL * 1000UL;  //30 minutes
bool fanRunning = false;
bool fanCooldown = false;
unsigned long fanStartTime = 0;
unsigned long fanCooldownStartTime = 0;

//debounce
int lastBtn_Cooling_State = HIGH;
unsigned long lastDebounce_Cooling = 0;


void checkBtn_Cooling_6() {
  //if manual mode is activated
  if (v7Value_mode == 1) {
    int btnReading = digitalRead(COOLING_SYSTEM_ON_OFF);
    if (btnReading == LOW && lastBtn_Cooling_State == HIGH && millis() - lastDebounce_Cooling > debounceDelayBlynk) {
      lastDebounce_Cooling = millis();
      v6Value_cooling = !v6Value_cooling;
      //update segmented switch from blynk
      Blynk.virtualWrite(VPIN_COOLING, v6Value_cooling);

      //User starts manual cooling
      if (v6Value_cooling == 1) {
        coolingManualBeggin();
      } else {  //User ends manual cooling
        coolingManualTerminate();
      }
    }
    lastBtn_Cooling_State = btnReading;
  }
}

void coolingAutoMode() {
  yearly_Auto_cooling();
  day_24hours_function();
}

void coolingManualBeggin() {
  lcd.clear();
  Serial.println("Beggining Manual Cooling");
  lcd.setCursor(0, 0);
  lcd.print("Beggining Manual");
  lcd.setCursor(0, 1);
  lcd.print("Cooling ...");
  DCfan_TurnOn();
}
void coolingManualTerminate() {
  lcd.clear();
  Serial.println("Terminate Manual Cooling");
  lcd.setCursor(0, 0);
  lcd.print("Terminate Manual");
  lcd.setCursor(0, 1);
  lcd.print("Cooling !");
  DCfan_TurnOff();
}

void checkNewMonth() {
  //get current month
  getMonthFromNTP(currentMonth);
  //tm_mon: 0 = january,..., 11 = december
  //if the month has changed
  if (currentMonth != lastMonth) {
    Serial.println("new month");

    if (currentMonth >= 4 && currentMonth <= 9) {
      select_Summer_Winter = 1;
      Serial.println("Summer cooling mode");
    } else {
      select_Summer_Winter = 2;
      Serial.println("Winter cooling mode");
    }
    //update month
    lastMonth = currentMonth;
  }
}

void yearly_Auto_cooling() {
  //get current month
  checkNewMonth();
  if (select_Summer_Winter == 1) {
    //summer spring 1sec
    summer_checkNewMinute();
  } else if (select_Summer_Winter == 2) {
    //winter autumn 30 min
    winter_checkNewHour();
  }
}

void checkNewMinute() {
  //get current minute
  getMinuteFromNTP(currentMinute);

  //if the minute has changed
  if (currentMinute != lastMinute) {
    Serial.println("new summer minute");
    select_Summer_ventilation = 1;
    //update minute
    lastMinute = currentMinute;
  }
}

void summer_checkNewMinute() {
  //get current minute
  checkNewMinute();
  if (select_Summer_ventilation) {
    //if summerCheck not running
    if (seasonFan_Running == false && fanRunning == false) {
      //start auto summercheck
      Serial.println(" summer fan on 1 sec");
      seasonFan_Running = true;
      summerFanStartTime = millis();
      DCfan_TurnOn();
    }
    //if summerCheck is running and 1sec has passed
    if (seasonFan_Running == true && millis() - summerFanStartTime >= summerFanDuration) {
      Serial.println(" summer fan off 1 sec");
      seasonFan_Running = false;
      select_Summer_ventilation = 0;
      DCfan_TurnOff();
    }
  }
}

void checkNewHour() {
  //get current hour
  getHourFromNTP(currentHour);
  //for manual mode do: void checkNewHour(uint8_t hours_manual) and currentHour = hours_manual;

  //if the hour has changed
  if (currentHour != lastHour) {
    Serial.println("new hour");
    select_Winter_ventilation = 1;
    if (currentHour >= 6 && currentHour < 20) {
      select_Day_Night = 1;
      Serial.println("Day cooling mode");
    } else {
      select_Day_Night = 2;
      Serial.println("Night cooling mode");
    }
    lastHour = currentHour;
  }
}

void winter_checkNewHour() {
  checkNewHour();
  if (select_Winter_ventilation) {
    //if winterCheck not running
    if (seasonFan_Running == false && fanRunning == false) {
      //start auto winterCheck
      seasonFan_Running = true;
      winterFanStartTime = millis();
      DCfan_TurnOn();
    }
    //if winterCheck is running and 30 minutes have passed
    if (seasonFan_Running == true && millis() - winterFanStartTime >= winterFanDuration) {
      seasonFan_Running = false;
      select_Winter_ventilation = 0;
      DCfan_TurnOff();
    }
  }
}

void day_24hours_function() {
  //if fan worked for 3 min and is in 30 min cooldown
  if (fanCooldown) {
    if (millis() - fanCooldownStartTime >= fanCooldownTime) {
      fanCooldown = false;
      Serial.println("Fan cooldown 30 minutes - Finished");
    } else {
      Serial.println("Fan is still in 30 minutes cooldown");
      return;
    }
  }
  //select the function
  checkNewHour();
  if (select_Day_Night == 1) {
    day_function();
  } else if (select_Day_Night == 2) {
    night_function();
  }
}

void day_function() {
  float temp = readTemperature();
  float hum = readHumidity();
  //if winter/summer_checkNewHour() isnt running
  //and fan isnt running from cooldown
  if (seasonFan_Running == false && fanRunning == false) {
    if (temp > 26 || hum > 70.0) {
      //blynk alert
      Blynk.logEvent("high_temperature", String("High Temperature Detected!: ") + temp);
      fanRunning = true;
      fanStartTime = millis();

      lcd.clear();
      Serial.println("Beggining Auto Cooling");
      lcd.setCursor(0, 0);
      lcd.print("Beggining Auto");
      lcd.setCursor(0, 1);
      lcd.print("Cooling ...");
      DCfan_TurnOn();
    }
  }
  //while fan is running
  if (fanRunning == true) {
    if (temp <= 25.0 && hum <= 68.0) {
      fanRunning = false;
      DCfan_TurnOff();
      Serial.println("Fan stopped and temp<25 & hum <68");
      lcd.clear();
      Serial.println("Auto Cooling Complete");
      lcd.setCursor(0, 0);
      lcd.print("Auto Cooling");
      lcd.setCursor(0, 1);
      lcd.print("Complete !");
    }
  }
  if (fanRunning == true && millis() - fanStartTime >= fanMaxTime) {
    fanRunning = false;
    fanCooldown = true;
    fanCooldownStartTime = millis();
    DCfan_TurnOff();
    Serial.println("Fan stopped: max 3 minutes reached");
    Serial.println("Cooldown started for 30 minutes");

    lcd.clear();
    Serial.println("Auto Cooling Complete");
    lcd.setCursor(0, 0);
    lcd.print("Auto Cooling");
    lcd.setCursor(0, 1);
    lcd.print("Complete !");
  }
}

void night_function() {
  float temp = readTemperature();
  float hum = readHumidity();
  //if winter/summer_checkNewHour() isnt running
  //and fan isnt running from cooldown
  if (seasonFan_Running == false && fanRunning == false) {
    if (temp > 20.0 || hum > 80.0) {
      //blynk alert
      Blynk.logEvent("high_temperature", String("High Temperature Detected!: ") + temp);
      fanRunning = true;
      fanStartTime = millis();

      lcd.clear();
      Serial.println("Beggining Auto Cooling");
      lcd.setCursor(0, 0);
      lcd.print("Beggining Auto");
      lcd.setCursor(0, 1);
      lcd.print("Cooling ...");
      DCfan_TurnOn();
    }
  }
  //while fan is running
  if (fanRunning == true) {
    if (temp <= 19.0 && hum <= 78.0) {
      fanRunning = false;
      DCfan_TurnOff();
      Serial.println("Fan stopped and temp<19 & hum <78");
      lcd.clear();
      Serial.println("Auto Cooling Complete");
      lcd.setCursor(0, 0);
      lcd.print("Auto Cooling");
      lcd.setCursor(0, 1);
      lcd.print("Complete !");
    }
  }
  if (fanRunning == true && millis() - fanStartTime >= fanMaxTime) {
    fanRunning = false;
    fanCooldown = true;
    fanCooldownStartTime = millis();
    DCfan_TurnOff();
    Serial.println("Fan stopped: max 3 minutes reached");
    Serial.println("Cooldown started for 30 minutes");

    lcd.clear();
    Serial.println("Auto Cooling Complete");
    lcd.setCursor(0, 0);
    lcd.print("Auto Cooling");
    lcd.setCursor(0, 1);
    lcd.print("Complete !");
  }
}