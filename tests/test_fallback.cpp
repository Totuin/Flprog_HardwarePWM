#include <cassert>
#include "flprogHardwarePwm.h"
uint32_t currentMillis=0;
void callback() {}
int main(){
  initFlprogHardwarePwmTimer(callback); // Fake API intentionally does nothing.
  setFlprogHardwarePwmTimerTickPeriod(12);
  assert(getFlprogHardwarePwmTimerTickPeriod()==1);
}
