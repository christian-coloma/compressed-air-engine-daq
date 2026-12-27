#include "HX711.h"

#define DT_PIN  31
#define CLK_PIN 32

HX711 scale;

void setup() {
  Serial.begin(9600);
  while (!Serial && millis() < 3000) {}

  Serial.println("Starting...");
  scale.begin(DT_PIN, CLK_PIN, true, false);  // fastProcessor = true, doReset = false
  Serial.println("begin() done");
}

void loop() {
  if (scale.is_ready()) {
    Serial.println((int)(scale.read()-117455)/205);
  } else {
    Serial.println("HX711 not ready (check wiring/power)");
  }
  delay(200);
}
