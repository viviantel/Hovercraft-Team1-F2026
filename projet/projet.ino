#include <Servo.h>
int pin1 = 13;
int pin2 = 11;
int pin3 = 9;
const int trigPin = 6;
const int echoPin = 4;
float duration, distance;
Servo servo1;
void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
pinMode(pin1, OUTPUT);
pinMode(pin2, OUTPUT);
pinMode(pin3, OUTPUT);
servo1.attach(7);
 Serial.begin(9600);
}    
void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = (duration*.0343)/2;
 Serial.print("Distance: ");
  Serial.println(distance);
  delay(100);
digitalWrite(pin1, HIGH);
 delay(1000);
 digitalWrite(pin1,LOW);
 delay(1000);
 digitalWrite(pin2, HIGH);
 delay(1000);
 digitalWrite(pin2,LOW);
 delay(1000);
 digitalWrite(pin3, HIGH);
 delay(1000);
 digitalWrite(pin3,LOW);
 delay(1000);
 for (int angle = 0; angle <= 180; angle += 1) {
    servo1.write(angle);         
    delay(15);                   
  }
}


