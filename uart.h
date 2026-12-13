
  #pragma once
  #include <stdint.h>

  #ifdef __cplusplus
    extern "C"
    {
  #endif

  void uart_init(void);
  void uart_ochar (char c);
  void uart_ostring (const char *str);
  void uart_oint16 (uint16_t num);

  #ifdef __cplusplus
    }  
  #endif