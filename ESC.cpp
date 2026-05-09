#include "ESC.h"

ESC::ESC(uint8_t pinDir, uint8_t pinBrake, uint8_t pinPWM)
  : _pinDir(pinDir), _pinBrake(pinBrake), _pinPWM(pinPWM) {}

void ESC::begin() {
  pinMode(_pinDir, OUTPUT);
  pinMode(_pinBrake, OUTPUT);
  pinMode(_pinPWM, OUTPUT);

  // Safe default: brake ON, speed 0
  digitalWrite(_pinDir, LOW);
  digitalWrite(_pinBrake, HIGH);
  analogWrite(_pinPWM, 0);
}

void ESC::set(uint8_t dir, uint8_t brake, float speed) {
  if (speed < 0.0f) speed = 0.0f;
  if (speed > 1.0f) speed = 1.0f;

  digitalWrite(_pinDir, dir ? HIGH : LOW);
  digitalWrite(_pinBrake, brake ? HIGH : LOW);
  analogWrite(_pinPWM, (int)(speed * 255.0f));
}
