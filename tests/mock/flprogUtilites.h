#pragma once
#include "Arduino.h"
struct FlprogDiscreteOutputPin {
  explicit FlprogDiscreteOutputPin(uint16_t n = 0) : number(n) {}
  uint16_t number;
  bool state = false;
  unsigned writes = 0;
  bool digitalRead() const { return state; }
  void digitalWrite(bool value) { state=value; ++writes; }
};
namespace flprog { inline bool isTimer(uint32_t t, uint32_t d) { return uint32_t(millis()-t)>=d; } }
