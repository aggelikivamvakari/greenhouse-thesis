#ifndef BLYNKMSSG_H
#define BLYNKMSSG_H

#define BLYNK_TEMPLATE_ID "**********"
#define BLYNK_TEMPLATE_NAME "thesis greenhouse"
#define BLYNK_AUTH_TOKEN "*************"
#define BLYNK_PRINT Serial
//tell Blynk NOT to create the global object automatically
#define NO_GLOBAL_BLYNK
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include "irrigation.h"
#include "cooling.h"
#include "components_setup.h"

//virtual pins
#define VPIN_LDR    V0
#define VPIN_SOIL   V1
#define VPIN_TEMP   V2
#define VPIN_HUM    V3
#define VPIN_PHOTOS V4
#define VPIN_IRRIG  V5
#define VPIN_COOLING  V6
#define VPIN_MODE   V7

extern BlynkWifi Blynk;
extern BlynkTimer timer;
//current values of segmented switches
extern int v4Value_photosynthesis;
extern int v5Value_irrigation;
extern int v6Value_cooling;
extern int v7Value_mode;
//debounce
extern int lastBtn_Mode_State;
extern unsigned long lastDebounce_Mode;
extern const unsigned long debounceDelayBlynk;

//functions
void connectBlynk();
void send_BLYNK_data();
void setupBlynkTimer();
void checkBtn_Mode_7();

#endif