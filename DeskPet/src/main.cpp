#include <Arduino.h>

const int monitor = 2;

void setup() {
  Serial.begin(115200);
}

void loop() {
  Serial.println("Hello");
  delay(2000);
}