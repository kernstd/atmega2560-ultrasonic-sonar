
  #include "timer.h"
  #include <avr/io.h>

  void timer_init(void)
    {
      TCCR4A = 0x00; // clear timer 4
      TCCR4B = (1 << CS41); // set prescaler to 8, normal timer mode
    } 

