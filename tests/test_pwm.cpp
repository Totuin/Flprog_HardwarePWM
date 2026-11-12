#include <cassert>
#include "flprogHardwarePwm.h"

uint32_t currentMillis = 0;
class TestPwm : public FlprogHardwarePwmPin {
public:
  TestPwm(FlprogDiscreteOutputPin* pin, uint16_t max) : FlprogHardwarePwmPin(pin, max) {}
  uint16_t value() const { return _pwmValue; }
  uint16_t max() const { return _maxPwmValue; }
  uint16_t counter() const { return _pwmCounter; }
};

int main() {
  FlprogDiscreteOutputPin p;
  TestPwm pwm(&p, 4);
  assert(pwm.value()==0 && pwm.max()==4);
  pwm.pwmWrite(2);
  assert(p.state && pwm.value()==2);
  pwm.tick(); assert(p.state && pwm.counter()==1);
  pwm.tick(); assert(!p.state && pwm.counter()==2);
  pwm.tick(); assert(!p.state && pwm.counter()==3);
  pwm.tick(); assert(p.state && pwm.counter()==0);
  pwm.pwmWrite(5); assert(pwm.value()==2); // invalid > max ignored
  pwm.pwmWrite(0); assert(!p.state);
  pwm.tick(); assert(!p.state); // 0% constant LOW
  pwm.pwmWrite(4); assert(p.state);
  pwm.tick(); assert(p.state); // 100% constant HIGH
  pwm.pwmWrite(3); assert(pwm.value()==3);
  pwm.setMaxPwmValue(2); assert(pwm.max()==2 && pwm.value()==2 && p.state);
  pwm.setMaxPwmValue(0); assert(pwm.max()==2); // zero ignored
  pwm.pwmWrite(0); assert(!p.state);
  pwm.pwmWrite(1); assert(p.state && pwm.counter()==0); // from 0% starts immediately
  pwm.tick(); assert(!p.state);
  pwm.tick(); assert(p.state);

  FlprogDiscreteOutputPin p2;
  TestPwm zero(&p2, 0);
  assert(zero.max()==1);
  zero.pwmWrite(1); assert(p2.state);

  TestPwm noPin(nullptr, 65535);
  noPin.pwmWrite(32767);
  for(int i=0;i<70000;++i) noPin.tick(); // nullptr does not dereference

  // Period 65535: no overflow in count step when max is UINT16_MAX.
  FlprogDiscreteOutputPin p3;
  TestPwm high(&p3,65535);
  high.pwmWrite(65534);
  for(int i=0;i<65534;++i) high.tick();
  assert(!p3.state && high.counter()==65534);
  high.tick(); assert(p3.state && high.counter()==0);

  // All 8 legal duty cycles produce exactly N HIGH samples per full cycle.
  for(int duty=1;duty<8;++duty) {
    FlprogDiscreteOutputPin p4;
    TestPwm v(&p4,8);
    v.pwmWrite(duty);
    unsigned highSamples=0;
    for(int t=0;t<8;++t){ if(p4.state)++highSamples; v.tick(); }
    assert(highSamples==unsigned(duty));
  }
}
