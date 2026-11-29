#include <Arduino.h>
#include "IRS.h"
#include "BUS.h"
#include "TUS.h"
#include "imucal.h"
#include <Servo.h>

Servo s1;
const int TF = 5;
const int LF = 6;
const int irs = A2;
const int btrig = 11;
const int becho = 2;
const int ttrig = 13;
const int techo = 3;
bool startm = false;
bool isTurning = false;
int turnDirection = 1;
int turncount = 0;
bool exitingMaze = false;
bool barHandled = false;

void SAB() {
  s1.write(90);
  analogWrite(TF, 0);

  analogWrite(LF, 0);
  delay(500);
  analogWrite(LF, 255);
  delay(2000);
  resetYaw(0.0);
  barHandled = true;
   analogWrite(TF, 240);
}

void setup() {
  iniBUS(btrig, becho);
  iniTUS(ttrig, techo);
  s1.attach(9); 
  pinMode(TF, OUTPUT);
  pinMode(LF, OUTPUT);
  if (!initIMU()) {
    // Serial.println("MPU6050 not found!");
    while (1)
      delay(10);
  }
  calibrateIMU();
  Serial.begin(9600);
}

void loop() {
  if (!startm) {
    digitalWrite(LF,HIGH);
    delay(400);
    digitalWrite(TF, HIGH);
    resetYaw(0.0);
    startm = true;
  }

  updateYaw();
  float yaw = getYaw();
  int tdis = Tusdist();
  //int bdis = busdist();
  int bdis = 999;
  if (!barHandled && !isTurning) {
    delay(30);                    // 2nd: Wait 30ms so Front US sound waves die out completely
    bdis = busdist();             // 3rd: Now safely fire Overhead Bar Ultrasonic Sensor
  }
   

  if (!isTurning && !exitingMaze && (tdis > 172 || turncount >= 3)) {
    if (!barHandled) {
      analogWrite(TF, 247); // Controlled speed so that the  sensor never misses the bar
      if (bdis > 2.0 && bdis < 15.0) {
        SAB();
      }
    } else {
      analogWrite(TF, 255);
    }

    if (yaw > 10.0) {
      s1.write(75);
    } else if (yaw < -10.0) {
      s1.write(105);
    } else {
      s1.write(90);
    }
  }

  // turning zone  : 
  if (turncount < 3 && (tdis <= 172 || isTurning)) {
    isTurning = true;
    analogWrite(TF, 220); // Slow down thrust fan for tight turn
    // Swing servo hard in the current turn direction (50° or 130°)
    if (turnDirection == 1) {
      s1.write(130); // Turn one way
    } else {
      s1.write(50); // Turn opposite way on the next turn
    }
    // Check if the hovercraft has rotated ~170° (close to a full 180° U-turn)
    if ((abs(yaw) >= 140.0 && tdis > 172.0) || abs(yaw) >= 180.0) {
      s1.write(90);                   // here we make the servo look staright away
      resetYaw(0.0);                  // here we reset the angle 
      turnDirection = -turnDirection; // here we change the direction for the NEXT turn what i mean is the left and the right turn 
      turncount++;
      isTurning = false; // Exit turning mode , goig back to sytaright line
    }
  }
 int ird = IRdis(irs);
  if (turncount >= 3 && !isTurning) {
   // int ird = IRdis(irs);
    if (ird > 65 && !exitingMaze) {
      exitingMaze = true;
      resetYaw(0.0);
    }

    // turn when the irs detects the exit 
    if (exitingMaze) {
      analogWrite(TF, 140);
      s1.write(130);
      if (abs(yaw) >= 85.0) {
        s1.write(90);
        resetYaw(0.0);
        exitingMaze = false;
        turncount = 99;
        return;
      }
    }
  }
 // Serial.print("distance\n");
  //Serial.print(ird);
  //delay(1000);
  }