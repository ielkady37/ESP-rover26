#include "ServoController.h"

ServoController::ServoController(uint8_t pin, float minDeg, float maxDeg)
    : _pin(pin), _minDeg(minDeg), _maxDeg(maxDeg) {}

void ServoController::begin() {
    _servo.attach(_pin);
    setAngle((_minDeg + _maxDeg) * 0.5f);
}

void ServoController::setAngle(float degrees) {
    if (degrees < _minDeg) degrees = _minDeg;
    if (degrees > _maxDeg) degrees = _maxDeg;
    _servo.write((int)degrees);
}