
  #pragma once
  #include <stdint.h>

  #ifdef __cplusplus
    extern "C"
    {
  #endif

  void potentiometer_init(void);
  uint16_t potentiometer_read(uint8_t channel);
    
  #ifdef __cplusplus
    }
  #endif