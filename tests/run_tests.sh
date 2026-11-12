#!/bin/sh
set -eu
cd "$(dirname "$0")"
OUT="$(mktemp -d)"
trap 'rm -rf "$OUT"' EXIT
SRC="$(dirname "$PWD")/src"
CXX="${CXX:-g++}"
FLAGS="-std=c++11 -Wall -Wextra -Werror -pedantic -g -fsanitize=address,undefined -fno-omit-frame-pointer"
INCLUDES="-I$PWD/mock -I$SRC"
$CXX $FLAGS $INCLUDES "$SRC/flprogHardwarePwm.cpp" test_pwm.cpp -o "$OUT/test_pwm"
ASAN_OPTIONS=detect_leaks=1 "$OUT/test_pwm"
$CXX $FLAGS -DRT_HW_CORE_STM32 $INCLUDES "$SRC/flprogHardwarePwm.cpp" "$SRC/variant/stm32/flprogStm32HardwarePwmTimer.cpp" test_stm32.cpp stm32_other.cpp -o "$OUT/test_stm32"
ASAN_OPTIONS=detect_leaks=1 "$OUT/test_stm32"
$CXX $FLAGS $INCLUDES "$SRC/variant/anon/flprogAnonHardwarePwmTimer.cpp" test_fallback.cpp -o "$OUT/test_fallback"
ASAN_OPTIONS=detect_leaks=1 "$OUT/test_fallback"
# Compile sketch for STM32 and for a non-STM32 platform.
$CXX $FLAGS -DRT_HW_CORE_STM32 $INCLUDES -x c++ -c "$(dirname "$PWD")/examples/FLProgPwmHardwareTimer/FLProgPwmHardwareTimer.ino" -o "$OUT/example_stm32.o"
$CXX $FLAGS -DRT_HW_CORE_ESP32 $INCLUDES -x c++ -c "$(dirname "$PWD")/examples/FLProgPwmHardwareTimer/FLProgPwmHardwareTimer.ino" -o "$OUT/example_esp32.o"
printf 'PWM_MOCK_TESTS_PASS\n'
