#include <cassert>
#include "flprogHardwarePwm.h"
#include "HardwareTimer.h"
unsigned timerConstructors=0, timerAttaches=0;
uint32_t lastOverflow=0;
uint32_t currentMillis=0;
void callback() {}
int otherTranslationUnit();
int main(){
  assert(timerConstructors==1); // Only one static HardwareTimer for all TUs.
  initFlprogHardwarePwmTimer(callback);
  assert(timerAttaches==1 && lastOverflow==3);
  assert(otherTranslationUnit()==1);
}
