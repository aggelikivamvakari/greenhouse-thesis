#ifndef COOLING_H
#define COOLING_H

#include "components_setup.h"
#include "blynkMssg.h"

extern int currentMinute;
extern int currentHour;
extern int currentMonth;
extern int month;
extern int lastMinute;
extern int lastHour;
extern int lastMonth;
extern int select_Day_Night;
extern bool select_Winter_ventilation;
extern bool select_Summer_ventilation;
extern int select_Summer_Winter;
//cooling seasons timer
extern bool seasonFan_Running;
extern unsigned long summerFanStartTime;
extern const unsigned long summerFanDuration;
extern unsigned long winterFanStartTime;
extern const unsigned long winterFanDuration;
//fan cooldown auto function
extern const unsigned long fanMaxTime;
extern const unsigned long fanCooldownTime;
extern bool fanRunning;
extern bool fanCooldown;
extern unsigned long fanStartTime;
extern unsigned long fanCooldownStartTime;
//debounce
extern int lastBtn_Cooling_State;
extern unsigned long lastDebounce_Cooling;

void checkBtn_Cooling_6();
void coolingAutoMode();
void coolingManualBeggin();
void coolingManualTerminate();
//for cooling auto
void checkNewMonth();
void yearly_Auto_cooling();
void checkNewMinute();
void summer_checkNewMinute();
void checkNewHour();
void winter_checkNewHour();
void day_24hours_function();
void day_function();
void night_function();

#endif
