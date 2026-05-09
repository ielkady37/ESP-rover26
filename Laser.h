#pragma once
#include <Arduino.h>

class Laser {
public:
  
    explicit Laser(uint8_t pin);
    void begin();
    void set(uint8_t on);

private:
    uint8_t _pin;
};
