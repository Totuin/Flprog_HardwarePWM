#include "flprogAnonHardwarePwmTimer.h"

#if !defined(RT_HW_CORE_STM32) && !defined(RT_HW_CORE_RP2040) && \
    !defined(RT_HW_CORE_ESP8266) && !defined(RT_HW_CORE_ESP32) && \
    !defined(RT_HW_CORE_AVR)

// Заглушки: на неизвестной платформе нет штатного аппаратного таймера.
// Эти функции оставлены для исходной совместимости; сами PWM не генерируют.
void initFlprogHardwarePwmTimer(FLProgPwmHardwareTimerTickEvent func)
{
  (void)func;
}

void setFlprogHardwarePwmTimerTickPeriod(uint32_t period)
{
  (void)period;
}

uint32_t getFlprogHardwarePwmTimerTickPeriod()
{
  return 1;
}

#endif
