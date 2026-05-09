#pragma once
#include <Arduino.h>
#include <ESP32Servo.h> 

class ServoController {
public:
    ServoController(uint8_t pin, float minDeg = 0.0f, float maxDeg = 180.0f);
    void begin();
    void setAngle(float degrees);

private:
    uint8_t _pin;
    float   _minDeg;
    float   _maxDeg;
    Servo   _servo;
};
