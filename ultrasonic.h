
  #pragma once
  #include <stdint.h>

  #ifdef __cplusplus
    extern "C"
    {
  #endif

  void ultrasonic_init(void);
  void ultrasonic_trig(void);
  uint8_t ultrasonic_read(void);

  #ifdef __cplusplus
    }
  #endif