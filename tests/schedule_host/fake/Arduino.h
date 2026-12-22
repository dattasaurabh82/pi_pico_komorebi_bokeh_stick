// Arduino.h for the Mac: only what main/controls.cpp uses. A pin is a number
// in a table, the test sets it. No hardware.
#pragma once
#include <stdint.h>

#define INPUT_PULLUP 2
#define LOW 0
#define HIGH 1
#define CHANGE 4

extern int fakePin[32];                       // what digitalRead() gives, HIGH is "not pressed"

inline void pinMode(uint8_t, int) {}
inline int  digitalRead(uint8_t pin) { return fakePin[pin]; }
inline int  digitalPinToInterrupt(uint8_t pin) { return pin; }
inline void attachInterrupt(int, void (*)(), int) {}
inline void noInterrupts() {}
inline void interrupts() {}
