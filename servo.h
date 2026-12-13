
  #pragma once
  #include <stdint.h>
  
  #ifdef __cplusplus
    extern "C"
    {
  #endif

  void servo_init(void);
  void servo_set_angle (uint8_t angle);

  #ifdef __cplusplus
    }
  #endif