#ifndef BUS
#define BUS
#include "imucal.h"
#include <Arduino.h>
int BTrigPin;
int BechoPin;

// we will call this i the setup
void iniBUS(int trigPin, int echoPin) {
  BTrigPin = trigPin;
  BechoPin = echoPin;
  pinMode(BTrigPin, OUTPUT);
  pinMode(BechoPin, INPUT);
}

// we will call in the loop for distance 
float busdist() {
  digitalWrite(BTrigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(BTrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(BTrigPin, LOW);

  long duration = pulseIn(BechoPin, HIGH, 15000);
  if (duration == 0) {
    return 999.0;  // Nothing detected within range
  }
  return (duration * 0.0343) / 2.0;
}
/*void SAB() {
  s1.write(90);          
  analogWrite(TF, 0);    

  analogWrite(LF, 0);
  delay(500);
  analogWrite(LF, 255);
  delay(2000);
  resetYaw(0.0);
  barHandled = true;
}*/

#endif