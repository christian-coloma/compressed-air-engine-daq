#include <Wire.h>
#include <Adafruit_ADS1X15.h>

constexpr float PSIscaleFactor = 1.0f / 834.7f;
const float  PSIconstant = 11.5f;

Adafruit_ADS1115 ads1115;


void setup(void)
{
  Serial.begin(9600);
  Serial.println("Getting readings from AIN0..3");
  ads1115.begin();
}

void loop(void)
{

  float adc0, adc1, adc2, adc3;
  adc0 = ads1115.readADC_SingleEnded(0) * PSIscaleFactor + PSIconstant;
  adc1 = ads1115.readADC_SingleEnded(1) * PSIscaleFactor + PSIconstant;
  adc2 = ads1115.readADC_SingleEnded(2) * PSIscaleFactor + PSIconstant;
  adc3 = ads1115.readADC_SingleEnded(3) * PSIscaleFactor + PSIconstant;

  Serial.print("AIN0: "); Serial.println(adc0); 
  Serial.print("AIN1: "); Serial.println(adc1);
  Serial.print("AIN2: "); Serial.println(adc2);
  Serial.print("AIN3: "); Serial.println(adc3);
  Serial.println(" ");
  
  delay(200);
}
