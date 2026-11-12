#include "flprogStm32HardwarePwmTimer.h"

#ifdef RT_HW_CORE_STM32

namespace {
  // Единственный экземпляр TIM3 на программу. Нельзя создавать его в заголовке:
  // иначе каждый файл, подключивший заголовок, получит свой объект.
  HardwareTimer flprogHardwarePwmTimer(TIM3);
}

void initFlprogHardwarePwmTimer(callback_function_t func)
{
  // Период 3 мкс намеренно сохранён совместимым с исходной библиотекой.
  // Убедитесь, что ISR и обращение к цифровым пинам успевают выполниться.
  flprogHardwarePwmTimer.pause();
  flprogHardwarePwmTimer.setOverflow(3, MICROSEC_FORMAT);
  flprogHardwarePwmTimer.attachInterrupt(func);
  flprogHardwarePwmTimer.setPreloadEnable(false);
  flprogHardwarePwmTimer.resume();
}

#endif
