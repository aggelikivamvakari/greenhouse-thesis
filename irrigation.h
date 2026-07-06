#ifndef IRRIGATION_H
#define IRRIGATION_H

#include "components_setup.h"
#include "thingSpeakMssg.h"
#include "blynkMssg.h"

#define WATER_PUMP_ANALOG_THRESHOLD  1438 //soil moisture sensor

extern float waterDistance;
extern int soilValue;
extern int flagWaterTank;
//debounce
extern int lastBtn_Irrigation_State;
extern unsigned long lastDebounce_Irrigation;
//irrigation timer
extern bool autoIrrigationRunning;
extern unsigned long autoIrrigationStartTime;
extern const unsigned long autoIrrigationDuration;

void checkBtn_Irrigation_5();
void irrigationManualBeggin();
void irrigationManualTerminate();
int checkWaterTank();
void irrigationAutoMode(int soilValue);

#endif