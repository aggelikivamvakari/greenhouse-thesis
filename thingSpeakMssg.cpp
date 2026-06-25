#include "thingSpeakMssg.h"

WiFiClient client;
//fields
unsigned int field1_ldr       = 1;
unsigned int field2_soilMoist = 2;
unsigned int field3_tmp       = 3;
unsigned int field4_hum       = 4;
unsigned int field5_irrigOnOff  = 5;
//time
const unsigned long postingThingSpeak = 15000;
unsigned long lastThingSpeakTime = 0;


void connectThingSpeak() {
  //use after wifi is connected
  ThingSpeak.begin(client);
}

void uploadDataThingSpeak() {
  if (millis() - lastThingSpeakTime >= postingThingSpeak) {
    //allows new data point every 15 sec
    //if the auto irrigation on/off has been sent to thingspeak
    lastThingSpeakTime = millis();
    //thingspeak second upload
    write2ThingSpeak_Data();
  }
}

//write multiple fields to thingspeak
void write2ThingSpeak_Data(){
  int f1_ldrData        = readLight();
  int f2_soilMoistData  = readSoilMoist();
  float f3_tmpData      = readTemperature();
  float f4_humData      = readHumidity();
  int f5_irrigOnOffData = v5Value_irrigation;

  ThingSpeak.setField( field1_ldr, f1_ldrData );
  ThingSpeak.setField( field2_soilMoist, f2_soilMoistData );
  ThingSpeak.setField( field3_tmp, f3_tmpData );
  ThingSpeak.setField( field4_hum, f4_humData );
  //this is for manual irrigation
  ThingSpeak.setField( field5_irrigOnOff, f5_irrigOnOffData );
   
  int writeSuccess = ThingSpeak.writeFields( CHANNEL_ID, CHANNEL_API_WRITE_KEY );
  //check if data was written successfully == 200
  if (writeSuccess == 200) {
    Serial.println("ThingSpeak updated all values successfully");
  } else {
    Serial.print("ThingSpeak update failed with error code: ");
    Serial.println(writeSuccess);
  }
  
}


//write into a single field.
void writeTSData(uint8_t TSField, int data){
  //this is for auto irrigation
  int  writeSuccess = ThingSpeak.writeField( CHANNEL_ID, TSField, data, CHANNEL_API_WRITE_KEY ); 
  //check if data was written successfully == 200
  if (writeSuccess == 200) {
    Serial.println("ThingSpeak updated auto irrigation successfully");
  } else {
    Serial.print("ThingSpeak update failed with error code: ");
    Serial.println(writeSuccess);
  }  
}
