#include <Arduino.h>

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);  // Set built-in LED as output
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH); // Turn LED on
  delay(500);                     // Wait half a second
  digitalWrite(LED_BUILTIN, LOW);  // Turn LED off
  delay(500);                     // Wait half a second
}