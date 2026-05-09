#pragma once
#include <Arduino.h>

class ESC {
public:

  ESC(uint8_t pinDir, uint8_t pinBrake, uint8_t pinPWM);
  void begin();
  void set(uint8_t dir, uint8_t brake, float speed);

private:
  uint8_t _pinDir;
  uint8_t _pinBrake;
  uint8_t _pinPWM;
};
