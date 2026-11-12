#pragma once

#include <Arduino.h>
#include "flprogUtilites.h"

// Выбор реализации источника периодических прерываний.
// Сейчас автоматический PWM-таймер предусмотрен только для STM32.
#ifndef FLPROG_PWM_TIMER_CORE_SELECTED
#ifdef RT_HW_CORE_STM32
#include "variant/stm32/flprogStm32HardwarePwmTimer.h"
#define FLPROG_PWM_TIMER_CORE_SELECTED
#endif
#endif

#ifndef FLPROG_PWM_TIMER_CORE_SELECTED
#include "variant/anon/flprogAnonHardwarePwmTimer.h"
#endif

/**
 * @brief Программный PWM на обычном цифровом выходе FlprogDiscreteOutputPin.
 *
 * tick() вызывается с постоянным периодом из прерывания аппаратного таймера
 * или вручную. Частота результирующего PWM = частота tick / maxPwmValue.
 * Объект не владеет переданным указателем pin; его время жизни должно быть
 * не меньше времени жизни объекта PWM.
 *
 * Внимание: при вызове tick() из ISR реализация digitalWrite() используемого
 * пина должна допускать вызов из прерывания.
 */
class FlprogHardwarePwmPin
{
public:
  /** @param pin Цифровой выход (nullptr допустим: запись будет пропущена).
   *  @param maxPwmValue Количество тиков на период, значение 0 заменяется на 1.
   */
  FlprogHardwarePwmPin(FlprogDiscreteOutputPin *pin, uint16_t maxPwmValue);

  /** Один шаг программного PWM; вызывать через равные интервалы. */
  void tick();

  /**
   * Установить скважность в тиках: 0=всегда LOW, maxPwmValue=всегда HIGH.
   * Значения выше maxPwmValue игнорируются, чтобы избежать неверного периода.
   */
  void pwmWrite(uint16_t value);

  /**
   * Изменить число тиков PWM-периода (0 игнорируется).
   * Если текущая скважность превышает новый максимум, она ограничивается им.
   */
  void setMaxPwmValue(uint16_t maxPwmValue);

protected:
  FlprogDiscreteOutputPin *_pin;
  // Эти поля также используются из обработчика прерывания tick().
  volatile uint16_t _pwmValue = 0;
  volatile uint16_t _maxPwmValue = 255;
  volatile uint16_t _pwmCounter = 0;
};
