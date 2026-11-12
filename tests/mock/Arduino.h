#pragma once
#include <stdint.h>
#define PB9 9
#define PC13 13
#define LED_BUILTIN 13
extern uint32_t currentMillis;
inline uint32_t millis() { return currentMillis; }
