#include "flprogHardwarePwm.h"

// STM32: аппаратный TIM3 вызывает tick() каждые 3 мкс.
// На других платформах автоматический таймер этой библиотеки не реализован:
// здесь tick() вызывается вручную из loop(), поэтому частота будет зависеть
// от загрузки контроллера и НЕ будет стабильной.
#ifndef CONTROL_PIN
#ifdef RT_HW_PLC_CODE
#define CONTROL_PIN RT_HW_Base.getPinDOT(0)
#elif defined(RT_HW_CORE_STM32)
#define CONTROL_PIN PB9
#elif defined(RT_HW_CORE_RP2040)
#define CONTROL_PIN 7
#elif defined(RT_HW_CORE_ESP8266)
#define CONTROL_PIN 5
#elif defined(RT_HW_CORE_ESP32)
#define CONTROL_PIN 2
#else
#define CONTROL_PIN 13
#endif
#endif

#ifndef BLINK_PIN
#ifdef LED_BUILTIN
#define BLINK_PIN LED_BUILTIN
#elif defined(RT_HW_CORE_STM32)
#define BLINK_PIN PC13
#else
#define BLINK_PIN 13
#endif
#endif

FlprogDiscreteOutputPin controlPin(CONTROL_PIN);
FlprogDiscreteOutputPin blinkPin(BLINK_PIN);
FlprogHardwarePwmPin pwmPin(&controlPin, 4095);
uint32_t startTimerTime = 0;

void pwmTimerHandler()
{
  // Обработчик прерывания: не использовать delay(), Serial или выделение памяти.
  pwmPin.tick();
}

void setup()
{
#ifdef RT_HW_CORE_STM32
  initFlprogHardwarePwmTimer(pwmTimerHandler);
#endif
  pwmPin.pwmWrite(2000);
  startTimerTime = millis();
}

void loop()
{
#ifndef RT_HW_CORE_STM32
  pwmPin.tick(); // Только демонстрационный fallback; не аппаратный таймер!
#endif
  if (flprog::isTimer(startTimerTime, 500))
  {
    blinkPin.digitalWrite(!blinkPin.digitalRead());
    startTimerTime = millis();
  }
}
