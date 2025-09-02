#include "firebase-wifi.h"
#include "secrets.h"
#include "sendValues.h"
#include "controls.h"
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
#include <Wire.h>
#include "RTC.h"
#include "PCF8574.h"
PCF8574 pcf8574(0x20);

#define solenoidPumpPin1 P0
#define solenoidPumpPin2 P1
#define solenoidPumpPin3 P2
#define solenoidPumpPin4 P3
#define solenoidPumpPin5 P4
#define solenoidPumpPin6 P5
#define fanPIN1 P6
#define fanPIN2 P7
#define DHTPIN1 2
#define DHTPIN2 3
#define DHTTYPE DHT22
#define growLightPIN 6
#define growLightPIN 7

DHT dht1(DHTPIN1, DHTTYPE);
DHT dht2(DHTPIN2, DHTTYPE);

const int sensorPins[6] = { A0, A1, A2, A3, A4, A5 };
const int lighSensorPins[2] = {4, 5};
int sensorValues[6];

int timeOn = millis();
float moistureThreshold = 0;
float temperatureThresholdHigh = 0;
float temperatureThresholdLow = 0;
float humidityThresholdHigh = 0;
float humidityThresholdLow = 0;
float lightThreshold = 0;

unsigned int fanTimer = 0;
unsigned int pumpTimer = 0;

void setup(){
  Serial.begin(9600);
  connectToWiFi();
  initializeFirebase();

  RTC.begin();
  RTCTime startTime(1, Month::JULY, 2025, 00, 00, 00, DayOfWeek::TUESDAY, SaveLight::SAVING_TIME_ACTIVE);
  RTC.setTime(startTime);
  Wire.begin();
  dht1.begin();
  dht2.begin();
  pcf8574.pinMode(solenoidPumpPin1, OUTPUT);
  pcf8574.pinMode(solenoidPumpPin2, OUTPUT);
  pcf8574.pinMode(solenoidPumpPin3, OUTPUT);
  pcf8574.pinMode(solenoidPumpPin4, OUTPUT);
  pcf8574.pinMode(solenoidPumpPin5, OUTPUT);
  pcf8574.pinMode(solenoidPumpPin6, OUTPUT);
  pcf8574.pinMode(fanPIN1, OUTPUT);
  pcf8574.pinMode(fanPIN2, OUTPUT);
  if (pcf8574.begin()){
    Serial.print("It is ready");
  } else {
    Serial.print("Fail to connect");
  }
}

void loop(){
  float humidity1 = dht1.readHumidity();
  float temperature1 = dht1.readTemperature();
  float humidity2 = dht2.readHumidity();
  float temperature2 = dht2.readTemperature();
  sensorValues[6] = analogRead(sensorPins[6]);
  checkWiFiStatus();
  
  // fanControl();
  pcf8574.digitalWrite(solenoidPumpPin1, HIGH);
  Serial.print(digitalRead(solenoidPumpPin1));
  Serial.print("");
  pcf8574.digitalWrite(solenoidPumpPin2, HIGH);
  Serial.print(digitalRead(solenoidPumpPin2));
  // solenoidControl();
    if ((isAutomatic && sensorValues[0] > moistureThreshold) || (isAutomatic == false && isPumpOn[0])) {
      pcf8574.digitalWrite(solenoidPumpPin1, HIGH);
    }
    if ((isAutomatic && sensorValues[1] > moistureThreshold) || (isAutomatic == false && isPumpOn[1])) {
      pcf8574.digitalWrite(solenoidPumpPin2, HIGH);
    }
    if ((isAutomatic && sensorValues[2] > moistureThreshold) || (isAutomatic == false && isPumpOn[2])) {
      pcf8574.digitalWrite(solenoidPumpPin3, HIGH);
    }
    if ((isAutomatic && sensorValues[3] > moistureThreshold) || (isAutomatic == false && isPumpOn[3])) {
      pcf8574.digitalWrite(solenoidPumpPin4, HIGH);
    }
    if ((isAutomatic && sensorValues[4] > moistureThreshold) || (isAutomatic == false && isPumpOn[4])) {
      pcf8574.digitalWrite(solenoidPumpPin5, HIGH);
    }
    if ((isAutomatic && sensorValues[5] > moistureThreshold) || (isAutomatic == false && isPumpOn[5])) {
      pcf8574.digitalWrite(solenoidPumpPin6, HIGH);
    }
  // else {
  //   Serial.println("It is not automatic");
  //   if (isPumpOn[0]) {
  //     digitalWrite(solenoidPumpPin1, HIGH);
  //   } else {
  //     digitalWrite(solenoidPumpPin1, LOW);
  //   }
  //   if (isPumpOn[1]) {
  //     digitalWrite(solenoidPumpPin2, HIGH);
  //   } else {
  //     digitalWrite(solenoidPumpPin2, LOW);
  //   }
  //   if (isPumpOn[2]) {
  //     digitalWrite(solenoidPumpPin3, HIGH);
  //   } else {
  //     digitalWrite(solenoidPumpPin3, LOW);
  //   }
  //   if (isPumpOn[3]) {
  //     digitalWrite(solenoidPumpPin4, HIGH);
  //   } else {
  //     digitalWrite(solenoidPumpPin4, LOW);
  //   }
  //   if (isPumpOn[4]) {
  //     digitalWrite(solenoidPumpPin5, HIGH);
  //   } else {
  //     digitalWrite(solenoidPumpPin5, LOW);
  //   }
  //   if (isPumpOn[5]) {
  //     digitalWrite(solenoidPumpPin6, HIGH);
  //   } else {
  //     digitalWrite(solenoidPumpPin6, LOW);
  //   }
  // if (isnan(humidity1) || isnan(temperature1)) {
  //   Serial.println("Failed to read from DHT22 number 1!");
  //   Serial.print("Read Error!");
  //   delay(2000);
  //   return;
  // }
  // if (isnan(humidity1) || isnan(temperature1)) {
  //   Serial.println("Failed to read from DHT22 number 2!");
  //   Serial.print("Read Error!");
  //   delay(2000);
  //   return;
  // }

  if (humidityThresholdHigh < humidity1 < humidityThresholdLow || temperatureThresholdHigh < temperature1 < temperatureThresholdLow){
    pcf8574.digitalWrite(fanPIN1, HIGH);
  }
  if (humidityThresholdHigh < humidity1 < humidityThresholdLow || temperatureThresholdHigh < temperature1 < temperatureThresholdLow){
    pcf8574.digitalWrite(fanPIN2, HIGH);
  }
  // Serial.print("Humidity: ");
  // Serial.print(humidity1);
  // Serial.print("%  Temperature: ");
  // Serial.print(temperature1);
  // Serial.println("°C");
  // Serial.print("Humidity: ");
  // Serial.print(humidity2);
  // Serial.print("%  Temperature: ");
  // Serial.print(temperature2);
  // Serial.println("°C");
  // sendSoilMoisture(sensorValues[0], sensorValues[1], sensorValues[2], sensorValues[3], sensorValues[4], sensorValues[5]);
  // sendTempHumidity(temperature1, temperature2, humidity1, humidity2);
  delay(1000);
}