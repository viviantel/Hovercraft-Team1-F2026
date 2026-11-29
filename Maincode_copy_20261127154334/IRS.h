#ifndef IRS
#define IRS
#include<Arduino.h>

int IRdis(int sensorPin) {
  float volts = analogRead(sensorPin) * 0.0048828125;
  
  if (volts < 0.1) return 80; 
  
  int distance = 30 * pow(volts, -1.173);
  return constrain(distance, 10, 80); //we are keeping the distance between 10 and 80 cm
}
#endif
