#include "secrets.h"  // Copy secrets.example.h to secrets.h and fill it in
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = WIFI_SSID;
char pass[] = WIFI_PASSWORD;

// Ultrasonic sensor pins
const int trigPin1 = 12;
const int echoPin1 = 13;
const int trigPin2 = 19;
const int echoPin2 = 21;

// Relay pin
const int relayPin = 23;

// Built-in LED pin (ESP32)
const int ledPin = 2;  // Built-in LED

// Tank heights in centimeters
const float tankHeight1 = 13.0; // Height of Tank 1
const float tankHeight2 = 11.0; // Height of Tank 2

void setup() {
  // Initialize serial communication
  Serial.begin(9600);

  // Set ultrasonic sensor pins as output/input
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);

  // Set relay pin as output
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH); // Ensure relay is off initially if active-low

  // Set LED pin as output
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW); // Ensure LED is off initially

  // Initialize Blynk
  Blynk.begin(auth, ssid, pass);
}

void loop() {
  // Measure distance and calculate water levels
  float distance1 = measureDistance(trigPin1, echoPin1);
  float distance2 = measureDistance(trigPin2, echoPin2);

  // Calculate water levels
  float waterLevel1 = tankHeight1 - distance1; // Tank 1 height: 13 cm
  float waterLevel2 = tankHeight2 - distance2; // Tank 2 height: 11 cm

  // Display water levels to Serial Monitor
  Serial.print("Water Level of Tank 1: ");
  Serial.print(waterLevel1);
  Serial.println(" cm");

  Serial.print("Water Level of Tank 2: ");
  Serial.print(waterLevel2);
  Serial.println(" cm");

  // Control motor based on water levels
  if (waterLevel1 > 3 && waterLevel2 < tankHeight2) {
    digitalWrite(relayPin, LOW); // Turn motor on (active-low relay)
    digitalWrite(ledPin, HIGH); // Turn on the built-in LED
    Blynk.virtualWrite(V3, 1); // Send motor status to Blynk app
  } else {
    digitalWrite(relayPin, HIGH);  // Turn motor off (active-low relay)
    digitalWrite(ledPin, LOW);    // Turn off the built-in LED
    Blynk.virtualWrite(V3, 0); // Send motor status to Blynk app
  }

  // Send water levels to Blynk app
  Blynk.virtualWrite(V1, waterLevel1); // Send Tank 1 water level to Blynk app
  Blynk.virtualWrite(V2, waterLevel2); // Send Tank 2 water level to Blynk app

  // Update Blynk
  Blynk.run();

  // Delay before next measurement
  delay(1000);
}

float measureDistance(int trigPin, int echoPin) {
  // Clear the trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the echo
  long duration = pulseIn(echoPin, HIGH);
  float distance = duration * 0.0344 / 2;

  return distance;
}
