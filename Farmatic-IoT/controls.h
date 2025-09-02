#ifndef CONTROLS
#define CONTROLS

#include "firebase-wifi.h"
#include <ArduinoJson.h>

extern bool isAutomatic = false;
extern bool isPumpOn[6] = {""};
extern bool isFanOn[2] = {""};
extern bool isLightOn;

void fanControl(){
  int fan1 = fb.getBool("Controls/Fan/Left", isFanOn[0]);
  int fan2 = fb.getBool("Controls/Fan/Right", isFanOn[1]);

  Serial.println(isFanOn[1]);
  Serial.println(isFanOn[1]);

  if (fan1 != 200) {
    Serial.println("Could not retrieve data from Firebase");
    Serial.print("Response code ");
    Serial.print(fan1);
    Serial.println(" indicates an error occurred.");
    Serial.println("This might be due to:");
    Serial.println("- Network connectivity issues");
    Serial.println("- Incorrect Firebase URL or path");
    Serial.println("- Authentication problems");
    return;
    }
}

void solenoidControl() {
  // int isAuto = fb.getBool("Controls/isAutomatic", isAutomatic);
  int sp1 = fb.getBool("Controls/Pump/Top-left", isPumpOn[0]);
  int sp2 = fb.getBool("Controls/Pump/Middle-left", isPumpOn[1]);
  int sp3 = fb.getBool("Controls/Pump/Bottom-left", isPumpOn[2]);
  int sp4 = fb.getBool("Controls/Pump/Top-right", isPumpOn[3]);
  int sp5 = fb.getBool("Controls/Pump/Middle-right", isPumpOn[4]);
  int sp6 = fb.getBool("Controls/Pump/Bottom-right", isPumpOn[5]);
  Serial.print("Get JSON - Response Code: ");
  Serial.println(sp3);
 
  // Check if the retrieval was successful
  if (sp1 != 200) {
    Serial.println("Could not retrieve data from Firebase");
    Serial.print("Response code ");
    Serial.print(isPumpOn[0]);
    Serial.println(" indicates an error occurred.");
    Serial.println("This might be due to:");
    Serial.println("- Network connectivity issues");
    Serial.println("- Incorrect Firebase URL or path");
    Serial.println("- Authentication problems");
    return;
  }

}
#endif