#include <Arduino.h>
#include "HX711.h"

#define calibration_factor 974.4356f

#define LOADCELL_DOUT_PIN  5
#define LOADCELL_SCK_PIN  6

HX711 scale;

float khoiluong=0;

void setup() {
  Serial.begin(57600);
  Serial.println("HX711 scale demo");

  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale(calibration_factor);
  scale.tare();

  Serial.println("Readings:");
}

void loop() 
{
  Serial.print("Reading: ");
  Serial.print(scale.get_units(5), 2);
  Serial.print(" g");
  
  Serial.println();
   delay(1000);
}
