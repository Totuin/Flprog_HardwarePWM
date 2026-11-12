#pragma once

#include <Arduino.h>
#include "flprogUtilites.h"

// Универсальная заглушка существует только для платформ, для которых
// не назначена собственная реализация PWM-таймера.
// На известных платформах, отличных от STM32, автоматический PWM-таймер
// пока НЕ реализован: там можно вызывать FlprogHardwarePwmPin::tick() вручную.
#if !defined(RT_HW_CORE_STM32) && !defined(RT_HW_CORE_RP2040) && \
    !defined(RT_HW_CORE_ESP8266) && !defined(RT_HW_CORE_ESP32) && \
    !defined(RT_HW_CORE_AVR)

typedef void (*FLProgPwmHardwareTimerTickEvent)();
void initFlprogHardwarePwmTimer(FLProgPwmHardwareTimerTickEvent func);
void setFlprogHardwarePwmTimerTickPeriod(uint32_t period);
uint32_t getFlprogHardwarePwmTimerTickPeriod();

#endif
