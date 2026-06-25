#ifndef PHOTOSYNTHESIS_H
#define PHOTOSYNTHESIS_H

#include "components_setup.h"
#include "blynkMssg.h"

//LED ring settings
extern int hour;
//brightness
extern uint8_t current_brt;
extern const uint8_t redLedsByHour[24];
extern const uint8_t blueLedsByHour[24];
extern const uint8_t selectedBrtByHour[24];
extern const uint8_t bluePositions[5][4];
//debounce
extern int lastBtn_Photosynthesis_State;
extern unsigned long lastDebounce_Photosynthesis;


void checkBtn_Photosynthesis_4();
void photosynthesisAutoMode(int photoresistorValue, uint8_t hours_manual);
void photosynthesisManualMode(int photoresistorValue);
void setAllOff(Adafruit_NeoPixel& strip);
void applyRedBlueCount(Adafruit_NeoPixel& strip, uint8_t redCount, uint8_t blueCount);
uint8_t brt_Auto_Setup(int photoresistorValue, uint8_t prev_brt, uint8_t brtByHour); 
uint8_t brt_Manual_Setup(int photoresistorValue, uint8_t prev_brt );

#endif