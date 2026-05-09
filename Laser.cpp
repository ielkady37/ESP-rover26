#include "Laser.h"

Laser::Laser(uint8_t pin) : _pin(pin) {}

void Laser::begin() {
    pinMode(_pin, OUTPUT);
    digitalWrite(_pin, LOW);
}

void Laser::set(uint8_t on) {
    digitalWrite(_pin, on ? HIGH : LOW);
}
