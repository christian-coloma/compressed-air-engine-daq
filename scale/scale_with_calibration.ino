
#include "HX711.h"

#define DT_PIN  31
#define CLK_PIN 32

// Last Calibration: 12/29/2026
#define LastOffset 119224
#define LastScaleRatio 206.360291

HX711 scale;


void setup() {
  Serial.begin(9600);
  while (!Serial && millis() < 3000) {}

  Serial.println("Starting...");
  scale.begin(DT_PIN, CLK_PIN, true, false);  // fastProcessor = true, doReset = false

  // saved values from last calibration, used if you skip calibration
  scale.set_offset(LastOffset);
  scale.set_scale(LastScaleRatio);

  while (Serial.available()) Serial.read(); //clears previous bytes
  Serial.println("Calibrate? (Y/N)");
  while (!Serial.available());
  char answer = Serial.read();

  if (tolower(answer) == 'y') {
    flushSerial();
    Serial.println("Remove all weight. Taring in:");
    for (int i = 5; i > 0; i--) {
      Serial.println(i);
      delay(1000);
    }
    scale.tare(20);

    Serial.println("Place known weight, type its grams, press enter:");
    flushSerial();
    while (!Serial.available());
    float weight = Serial.parseFloat();

    scale.calibrate_scale(weight, 20); // scale factor from input
    flushSerial();

    Serial.print("Weight used: ");
    Serial.println(weight, 1);
    printValues();


    Serial.println("Calibration done. Press enter to start.");
    while (!Serial.available());
    flushSerial();
  } else {
    printValues();
  }
  Serial.println("begin() done");
}

void loop() {
  if (scale.is_ready()) {
    Serial.println((int)(scale.get_units(5)));   // grams, averaged over 5 readings, truncated 
  } else {
    Serial.println("HX711 not ready (check wiring/power)");
  }
  delay(200);
}

void flushSerial() {
  delay(100); // lets the newline arrive
  while (Serial.available()) Serial.read();
}

void printValues() {
  Serial.print("Values used: offset = ");
  Serial.print(scale.get_offset());
  Serial.print(", scale = ");
  Serial.println(scale.get_scale(), 6);
}

// Future additions:
// - Code will print the values used to get the offset and the average so that we can see if there are any extreme values that may skew calculations
