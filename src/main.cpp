#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("NEXA: PlatformIO OK");
}

void loop() {
  delay(1000);
  Serial.println("tick");
}
