#pragma once
#include <stdint.h>
static const uint32_t TIM3 = 3;
static const uint32_t MICROSEC_FORMAT = 1;
typedef void (*callback_function_t)();
extern unsigned timerConstructors;
extern unsigned timerAttaches;
extern uint32_t lastOverflow;
struct HardwareTimer {
  explicit HardwareTimer(uint32_t instance) : instance(instance) { ++timerConstructors; }
  uint32_t instance;
  void pause() {}
  void resume() {}
  void setOverflow(uint32_t overflow, uint32_t format) { lastOverflow = overflow; (void)format; }
  void attachInterrupt(callback_function_t) { ++timerAttaches; }
  void setPreloadEnable(bool) {}
};
