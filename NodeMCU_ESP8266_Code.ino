#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "ENTER_YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "ENTER_YOUR_AUTH_TOKEN"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <HCSR04.h>

char ssid[] = "ACCESS POINT NAME";
char pass[] = "YOUR_PASSWORD";

const int turbiditySensorPin = A0;
const int waterFlowSensorPin = D2; // Water flow sensor pin

const int turbidityPin = V0; // Adjusted virtual pin for turbidity
const int turbidityVolumePin = V1; // Adjusted virtual pin for turbidity volume
const int flowRatePin = V2;
const int distancePin = V3;
const int turbidityStatusPin = V8; // Virtual pin for turbidity status

const int relayPin_1 = D7; // Relay pin for sensor 1
const int relayPin_2 = D8; // Relay pin for sensor 2
const int relayPin_3 = D1; // Relay pin for sensor 3 (changed from D9)
const int relayPin_4 = D3; // Relay pin for sensor 4 (changed from D10)

HCSR04 hc(D6, D5);
BlynkTimer timer;

void setup() {
  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, "blr1.blynk.cloud", 8080);

  pinMode(turbiditySensorPin, INPUT);
  pinMode(waterFlowSensorPin, INPUT_PULLUP); // Assuming the water flow sensor output needs pull-up resistor
  pinMode(D6, OUTPUT);
  pinMode(D5, INPUT);

  pinMode(relayPin_1, OUTPUT);
  pinMode(relayPin_2, OUTPUT);
  pinMode(relayPin_3, OUTPUT);
  pinMode(relayPin_4, OUTPUT);

  timer.setInterval(1000L, sendSensor);
}

void loop() {
  Blynk.run();
  timer.run();
  measureAndSendTurbidity();
  measureAndSendFlowRate();
}

void sendSensor() {
  int distance_cm = hc.dist();
  if (distance_cm == 0) {
    Serial.println("Failed to read from ultrasonic sensor!");
    return;
  }
  Serial.print("Distance: ");
  Serial.println(distance_cm);
  Blynk.virtualWrite(distancePin, distance_cm);
}

void measureAndSendTurbidity() {
  int sensorValue = analogRead(turbiditySensorPin);
  Serial.println(sensorValue);

  int turbidity = map(sensorValue, 0, 750, 100, 0);
  Blynk.virtualWrite(turbidityPin, turbidity);

  String turbidityStatus;
  if (turbidity < 20) {
    turbidityStatus = "Clear";
    Serial.println("Turbidity: Clear");
  } else if (turbidity >= 20 && turbidity < 50) {
    turbidityStatus = "Cloudy";
    Serial.println("Turbidity: Cloudy");
  } else {
    turbidityStatus = "Dirty";
    Serial.println("Turbidity: Dirty");
  }

  Blynk.virtualWrite(turbidityStatusPin, turbidityStatus);
  
  // Calculate turbidity volume (example calculation, adjust as needed)
  float turbidityVolume = turbidity * 0.5; // Example formula, adjust according to your requirement
  Serial.print("Turbidity Volume: ");
  Serial.println(turbidityVolume);
  Blynk.virtualWrite(turbidityVolumePin, turbidityVolume);
}

void measureAndSendFlowRate() {
  unsigned long pulseCount = pulseIn(waterFlowSensorPin, HIGH);
  float flowRate = pulseCount / 750;
  Serial.print("Flow Rate: ");
  Serial.println(flowRate);
  Blynk.virtualWrite(flowRatePin, flowRate);
}

BLYNK_WRITE(V4) { // Virtual pin handler for relay 1 button
  int value = param.asInt();
  digitalWrite(relayPin_1, value); // Turn on/off relay for sensor 1
}

BLYNK_WRITE(V5) { // Virtual pin handler for relay 2 button
  int value = param.asInt();
  digitalWrite(relayPin_2, value); // Turn on/off relay for sensor 2
}

BLYNK_WRITE(V6) { // Virtual pin handler for relay 3 button
  int value = param.asInt();
  digitalWrite(relayPin_3, value); // Turn on/off relay for sensor 3
}

BLYNK_WRITE(V7) { // Virtual pin handler for relay 4 button
  int value = param.asInt();
  digitalWrite(relayPin_4, value); // Turn on/off relay for sensor 4
}
