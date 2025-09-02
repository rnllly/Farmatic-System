#ifndef SENDVALUES
#define SENDVALUES

#include "firebase-wifi.h"
#include <ArduinoJson.h>

JsonDocument docOutput;
String output;
const int dry = 0;
const int wet = 0;
extern float percentSoil[6] = {0}; 

void sendSoilMoisture(int sensor1, int sensor2, int sensor3, int sensor4, int sensor5, int sensor6) {

  // float percentage = map(sensorReadings, dry, wet, 0, 100);
  JsonObject soilMoistureSensor = docOutput.createNestedObject("Soil Moisture Sensor");
  soilMoistureSensor["Top-left"] = sensor1;
  soilMoistureSensor["Middle-left"] = sensor2;
  soilMoistureSensor["Bottom-left"] = sensor3;
  soilMoistureSensor["Top-right"] = sensor4;
  soilMoistureSensor["Middle-right"] = sensor5;
  soilMoistureSensor["Bottom-right"] = sensor6;

  //Shrink the JSON document to fit its contents exactly
  docOutput.shrinkToFit();

  //Serialize the JSON document to a string
  serializeJson(docOutput, output);

  Serial.println("JSON data created:");
  Serial.println(output);
  Serial.println();

  //Send data to firebase
  Serial.println("Sending JSON to Firebase...");
  int responseCode = fb.setJson("Sensors", output);
  Serial.print("Set JSON - Response Code: ");
  Serial.println(responseCode);

  if (responseCode == 200) {
    Serial.println("JSON data successfully sent to Firebase!");
  } else {
    Serial.println("Failed to send JSON data to Firebase!");
    Serial.print("Response code ");
    Serial.print(responseCode);
    Serial.println(" indicates an error occurred.");
    return;  // Exit if we can't send data
  }
}
void sendTempHumidity(float temp1, float temp2, float humid1, float humid2){
  JsonObject tempHumidity = docOutput.createNestedObject("Temperature and Humidity");
  tempHumidity["Left"] = temp1;
  tempHumidity["Left"] = humid1;
  tempHumidity["Right"] = temp2;
  tempHumidity["Right"] = humid2;

  docOutput.shrinkToFit();
  serializeJson(docOutput, output);

  Serial.println("JSON data created:");
  Serial.println(output);
  Serial.println();

  //Send data to firebase
  Serial.println("Sending JSON to Firebase...");
  int responseCode = fb.setJson("Sensors", output);
  Serial.print("Set JSON - Response Code: ");
  Serial.println(responseCode);

  if (responseCode == 200) {
    Serial.println("JSON data successfully sent to Firebase!");
  } else {
    Serial.println("Failed to send JSON data to Firebase!");
    Serial.print("Response code ");
    Serial.print(responseCode);
    Serial.println(" indicates an error occurred.");
    return;  // Exit if we can't send data
  }
}

#endif