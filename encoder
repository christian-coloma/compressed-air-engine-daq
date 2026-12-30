// read a 600 P/R quadrature encoder and print RPM
// Uses Encoder library that that comes with Teensyduino

#include <Encoder.h>
#define SAMPLING_PERIOD 100

const long PULSES_PER_REV = 600;
const long COUNTS_PER_REV = PULSES_PER_REV * 4;  // counts all 4 edges = 2400

const unsigned long SAMPLE_MS = 100;  // how often to calculate RPM

Encoder myEnc(34, 35);

void setup() {
  Serial.begin(9600);
  Serial.println("Encoder Test: ");
}

double oldPosition = 0;

void loop() {
  double newPosition = myEnc.read();
  Serial.print(((abs(newPosition - oldPosition)/ COUNTS_PER_REV) * (60000 / SAMPLING_PERIOD)));
  Serial.println("\t RPM");
  oldPosition = newPosition;
  delay(SAMPLING_PERIOD);
  
}
