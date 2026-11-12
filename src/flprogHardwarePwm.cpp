#include "flprogHardwarePwm.h"

FlprogHardwarePwmPin::FlprogHardwarePwmPin(FlprogDiscreteOutputPin *pin, uint16_t maxPwmValue)
  : _pin(pin), _maxPwmValue(maxPwmValue == 0 ? 1 : maxPwmValue)
{
}

void FlprogHardwarePwmPin::tick()
{
  // В крайних положениях выход уже установлен вызовом pwmWrite().
  if (_pin == nullptr || _pwmValue == 0 || _pwmValue >= _maxPwmValue)
  {
    return;
  }

  // Сначала учитываем конец периода, затем момент выключения выхода.
  // Сравнение >= защищает от ситуации, когда максимум изменён на ходу.
  const uint16_t nextCounter = static_cast<uint16_t>(_pwmCounter + 1);
  if (nextCounter >= _maxPwmValue)
  {
    _pwmCounter = 0;
    _pin->digitalWrite(true);
    return;
  }

  _pwmCounter = nextCounter;
  if (_pwmCounter == _pwmValue)
  {
    _pin->digitalWrite(false);
  }
}

void FlprogHardwarePwmPin::pwmWrite(uint16_t value)
{
  if (value == _pwmValue || value > _maxPwmValue)
  {
    return;
  }

  const uint16_t oldValue = _pwmValue;
  _pwmValue = value;
  if (_pin == nullptr)
  {
    return;
  }

  if (value == 0)
  {
    _pin->digitalWrite(false);
  }
  else if (value == _maxPwmValue)
  {
    _pin->digitalWrite(true);
  }
  else if (oldValue == 0)
  {
    // После состояния 0% новый период начинаем с включённого выхода,
    // иначе он мог бы оставаться LOW почти целый период PWM.
    _pwmCounter = 0;
    _pin->digitalWrite(true);
  }
}

void FlprogHardwarePwmPin::setMaxPwmValue(uint16_t maxPwmValue)
{
  if (maxPwmValue == 0 || maxPwmValue == _maxPwmValue)
  {
    return;
  }

  // Исправляем значение/счётчик до переключения масштаба периода.
  if (_pwmValue > maxPwmValue)
  {
    _pwmValue = maxPwmValue;
  }
  if (_pwmCounter >= maxPwmValue)
  {
    _pwmCounter = 0;
  }
  _maxPwmValue = maxPwmValue;

  // Прямая запись необходима: вызов pwmWrite(_pwmValue) ничего бы не сделал,
  // так как pwmWrite() намеренно пропускает неизменённые значения.
  if (_pin != nullptr)
  {
    if (_pwmValue == 0)
    {
      _pin->digitalWrite(false);
    }
    else if (_pwmValue == _maxPwmValue)
    {
      _pin->digitalWrite(true);
    }
  }
}
