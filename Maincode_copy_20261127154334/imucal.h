#ifndef IMU_HELPER_H
#define IMU_HELPER_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// Internal IMU object and tracking variables
Adafruit_MPU6050 mpu;
float gyroZ_offset = 0.0;
float currentYaw = 0.0;
float currentGyroZ_deg = 0.0;
unsigned long lastIMUTime = 0;

// 1. Initialize the MPU-6050 sensor (call once in setup)
bool initIMU() {
  Wire.begin();
  if (!mpu.begin()) {
    return false;  // Sensor not found
  }
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  return true;
}

// 2. Calibrate resting Z-gyro offset while stationary (call once in setup)
void calibrateIMU(int samples = 500) {
  float sum = 0.0;
  for (int i = 0; i < samples; i++) {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);
    sum += g.gyro.z;
    delay(2);  // 500 samples * 2ms = 1 second
  }
  gyroZ_offset = sum / (float)samples;
  currentYaw = 0.0;
  lastIMUTime = micros();  // Reset stopwatch right after calibration
}

// 3. Update the yaw angle (call on every cycle of loop)
void updateYaw() {
  unsigned long now = micros();
  float dt = (now - lastIMUTime) / 1000000.0;
  lastIMUTime = now;

  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  currentGyroZ_deg = (g.gyro.z - gyroZ_offset) * 57.2958;

  // Deadband: ignore tiny resting jitter (< 0.4 deg/s)
  if (abs(currentGyroZ_deg) > 0.4) {
    currentYaw += currentGyroZ_deg * dt;
  }
}

// 4. Helper getters to read your angle or spin rate anywhere in main.cpp
float getYaw() {
  return currentYaw;
}

float getGyroZRate() {
  return currentGyroZ_deg;
}

void resetYaw(float newAngle = 0.0) {
  currentYaw = newAngle;
}
#endif