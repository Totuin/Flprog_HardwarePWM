#pragma once

#include <Arduino.h>
#include "flprogUtilites.h"

#ifdef RT_HW_CORE_STM32
#include <HardwareTimer.h>

// Настраивает TIM3 на периодическое прерывание с периодом 3 мкс.
// TIM3 используется только этой библиотекой; нельзя одновременно назначать
// его Servo/Tone/другим таймерам проекта без проверки конфликта периферии.
// Сам объект HardwareTimer создаётся единственный раз в файле .cpp.
void initFlprogHardwarePwmTimer(callback_function_t func);
#endif
