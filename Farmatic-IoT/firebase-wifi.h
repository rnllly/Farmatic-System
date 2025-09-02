#ifndef WIFI_FIREBASE_H
#define WIFI_FIREBASE_H

#include "secrets.h"
#include "WiFiS3.h"
#include <Firebase.h>

Firebase fb(DATABASE_URL, FIREBASE_AUTH_TOKEN);

bool wifiConnected = false;
bool firebaseInitialized = false;

void checkWifiStatus();
void connectToWifi();
void initializeFirebase();
void authenticateUser();

void checkWiFiStatus() {
  if (WiFi.status() == WL_CONNECTED) {
    if (!wifiConnected) {
      wifiConnected = true;
    }
  } else {
    while (wifiConnected) {
      Serial.println("WiFi disconnected!");
      wifiConnected = false;
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
      if (WiFi.status() == WL_CONNECTED){
        Serial.println("WiFi reconnected!");
        wifiConnected = true;
      }
    }
  }
}

void initializeFirebase() {
  if (!firebaseInitialized && WiFi.status() == WL_CONNECTED) {
    Serial.println("Initializing Firebase...");
    Firebase fb(DATABASE_URL, FIREBASE_AUTH_TOKEN);
    firebaseInitialized = true;
    Serial.println("Firebase Initialized");
  }
}

void connectToWiFi() {
  Serial.begin(9600);
  WiFi.disconnect();
  delay(1000);

  Serial.println();
  Serial.println();
  Serial.print("Connecting to: ");
  Serial.println(WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print("-");
    delay(500);
  }

  Serial.println();
  Serial.println("WiFi Connected");
  Serial.println();
}

// //Initialize serial and wait for port to open:
// Serial.begin(9600);
// while (!Serial){
//   ; // wait for serial port to connect. Needed for native USB port only
// }

// WiFi.disconnect();
// delay(1000);

// // check for the WiFi module:
// if (WiFi.status() == WL_NO_MODULE){
//   Serial.println("Communication with WiFi module Failed!");
//   // don't continue
//   while(true);
// }

// String fv = WiFi.firmwareVersion();
// if (fv < WIFI_FIRMWARE_LATEST_VERSION){
//   Serial.println("Please upgrade the firmware");
// }

// // attempt to connect to WiFi network:
// Serial.println();
// Serial.println();
// Serial.print("Connecting to: ");
// Serial.println(WIFI_SSID);
// WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

// while (WiFi.status() != WL_CONNECTED) {
//     Serial.print("-");
//     delay(500);
// }

// Serial.println();
// Serial.println("WiFi Connected");
// Serial.println();

// Serial.println("Retrieving JSON from Firebase...");

// JsonDocument docOutput;

//   // Add various data types to the JSON document
//   docOutput["myString"] = "Hello World!";
//   docOutput["myInt"] = 123;
//   docOutput["myFloat"] = 45.67;
//   docOutput["myBool"] = true;

//   // You can also create nested objects
//   JsonObject sensor = docOutput.createNestedObject("sensor");
//   sensor["temperature"] = 25.6;
//   sensor["humidity"] = 60.3;
//   sensor["status"] = "active";

//   // Create a string to hold the serialized JSON data
//   String output;

//   // Optional: Shrink the JSON document to fit its contents exactly
//   docOutput.shrinkToFit();

//   // Serialize the JSON document to a string
//   serializeJson(docOutput, output);

//   Serial.println("JSON data created:");
//   Serial.println(output);
//   Serial.println();

//   // Set the serialized JSON data in Firebase
//   Serial.println("Sending JSON to Firebase...");
//   int responseCode = fb.setJson("Example", output);
//   Serial.print("Set JSON - Response Code: ");
//   Serial.println(responseCode);

//   if (responseCode == 200) {
//       Serial.println("JSON data successfully sent to Firebase!");
//   } else {
//       Serial.println("Failed to send JSON data to Firebase!");
//       Serial.print("Response code ");
//       Serial.print(responseCode);
//       Serial.println(" indicates an error occurred.");
//       return; // Exit if we can't send data
//   }

//   Serial.println();

//   /* ===== JSON DESERIALIZATION: RETRIEVE AND PARSE DATA ===== */

//   Serial.println("Retrieving JSON from Firebase...");

//   // Retrieve the serialized JSON data from Firebase
//   String input;
//   responseCode = fb.getJson("Example", input);
//   Serial.print("Get JSON - Response Code: ");
//   Serial.println(responseCode);

//   // Check if the retrieval was successful
//   if (responseCode != 200) {
//       Serial.println("Could not retrieve data from Firebase");
//       Serial.print("Response code ");
//       Serial.print(responseCode);
//       Serial.println(" indicates an error occurred.");
//       Serial.println("This might be due to:");
//       Serial.println("- Network connectivity issues");
//       Serial.println("- Incorrect Firebase URL or path");
//       Serial.println("- Authentication problems");
//       return;
//   }

//   Serial.println("JSON data retrieved:");
//   Serial.println(input);
//   Serial.println();

//   // Create a JSON document to hold the deserialized data
//   JsonDocument docInput;

//   // Deserialize the JSON string into the JSON document
//   DeserializationError error = deserializeJson(docInput, input);

//   if (error) {
//       Serial.print("deserializeJson() failed: ");
//       Serial.println(error.c_str());
//       return;
//   }

//   Serial.println("Parsing JSON data...");

//   // Extract the values from the deserialized JSON document
//   const char* retrievedString = docInput["myString"];   // "Hello World!"
//   int retrievedInt = docInput["myInt"];                 // 123
//   float retrievedFloat = docInput["myFloat"];           // 45.67
//   bool retrievedBool = docInput["myBool"];              // true

//   // Extract nested object values
//   float temperature = docInput["sensor"]["temperature"]; // 25.6
//   float humidity = docInput["sensor"]["humidity"];       // 60.3
//   const char* status = docInput["sensor"]["status"];     // "active"

//   /* Print the deserialized data */
//   Serial.println("--- Parsed Data ---");
//   Serial.print("Retrieved String: ");
//   Serial.println(retrievedString);
//   Serial.print("Retrieved Int: ");
//   Serial.println(retrievedInt);
//   Serial.print("Retrieved Float: ");
//   Serial.println(retrievedFloat);
//   Serial.print("Retrieved Bool: ");
//   Serial.println(retrievedBool);

//   Serial.println("--- Sensor Data ---");
//   Serial.print("Temperature: ");
//   Serial.print(temperature);
//   Serial.println("°C");
//   Serial.print("Humidity: ");
//   Serial.print(humidity);
//   Serial.println("%");
//   Serial.print("Status: ");
//   Serial.println(status);

//   /* ===== CLEANUP ===== */

//   Serial.println("Cleaning up...");

//   // Remove the example data from Firebase
//   responseCode = fb.remove("Example");
//   Serial.print("Remove Example - Response Code: ");
//   Serial.println(responseCode);

//   if (responseCode == 200) {
//       Serial.println("Example data successfully removed from Firebase!");
//   } else {
//       Serial.println("Failed to remove example data from Firebase!");
//       Serial.print("Response code ");
//       Serial.print(responseCode);
//       Serial.println(" indicates an error occurred.");
//   }

//   Serial.println();
//   Serial.println("JSON example completed!");

#endif