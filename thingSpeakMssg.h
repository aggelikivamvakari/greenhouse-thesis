#ifndef THINGSPEAKMSSG_H
#define THINGSPEAKMSSG_H

#include "components_setup.h"
#include <ThingSpeak.h>
#include <WiFi.h>
#include "components_setup.h"
#include "irrigation.h"

//ThingSpeak 
#define CHANNEL_ID *********
#define CHANNEL_API_WRITE_KEY "*************"
#define CHANNEL_API_READ_KEY "**************"
extern WiFiClient client;
//fields
extern unsigned int field1_ldr;
extern unsigned int field2_soilMoist;
extern unsigned int field3_tmp;
extern unsigned int field4_hum;
extern unsigned int field5_irrigOnOff;
//time
extern const unsigned long postingThingSpeak;
extern unsigned long lastThingSpeakTime;

//functions
void connectThingSpeak();
void uploadDataThingSpeak();
void write2ThingSpeak_Data();
void writeTSData( uint8_t TSField, int data );

#endif