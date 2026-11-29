#ifndef TUS
#define TUS
#include<Arduino.h>
int TTrigPin;
int TechoPin;

// we will call this i the setup
void iniTUS(int trigPin, int echoPin) {
  TTrigPin = trigPin;
  TechoPin = echoPin;
  pinMode(TTrigPin, OUTPUT);
  pinMode(TechoPin, INPUT);
}

// we will call in the loop for distance 
float Tusdist() {
  digitalWrite(TTrigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(TTrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(TTrigPin, LOW);

  // 15,000 us timeout (~250 cm max) keeps your loop fast
  long duration = pulseIn(TechoPin, HIGH, 25000);
  if (duration == 0) {
    return 999.0;  // Nothing detected within range
  }
  return (duration * 0.0343) / 2.0;
}
#endif