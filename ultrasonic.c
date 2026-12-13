
  #define F_CPU 16000000UL
  #include "ultrasonic.h"
  #include <avr/io.h>
  #include "timer.h"
  #include <util/delay.h>
  #include <avr/interrupt.h>

  volatile uint16_t start_time;
  volatile uint16_t echo_time;
  volatile uint8_t echo_ready;
  volatile uint8_t falling;

  void ultrasonic_init(void)
    {
      timer_init();
      DDRL |= (1 << PL4);    // set pin d45 to output, trig
      DDRL &= ~(1 << PL0);    // set pin d49 to input, echo
      TIMSK4 |= (1 << ICIE4);    // turn on input capture for interrupt
      TCCR4B |= (1 << ICES4);    // set rising edge
      TIFR4 = (1 << ICF4);    // clear interrupt flag
    }

  void ultrasonic_trig(void)    // send out 10us pulse to start echolocating
    {
      echo_ready = 0;
      falling = 0;
      TCCR4B |= (1 << ICES4);
      TIFR4 = (1 << ICF4);

      PORTL |= (1 << PL4);
      _delay_us(10);
      PORTL &= ~(1 << PL4);
    }

  ISR(TIMER4_CAPT_vect)
    {
      if (falling == 0)     // icr4 just went high & echo is being sent out, now see when it goes low
        {       
          start_time = ICR4; 
          TCCR4B &= ~(1 << ICES4);   
          TIFR4 |= (1 << ICF4);      
          falling = 1;
        }
      else    // icr4 just went low & echo came back, calculate time, and see when it goes high again
        {
          echo_time = ICR4 - start_time;
          TCCR4B |=(1 << ICES4);
          TIFR4 |= (1 << ICF4);
          falling = 0;
          echo_ready = 1;
        }
    }

  uint8_t ultrasonic_read(void)    // timeout protection and calculate distance in inches
    {
      if (echo_ready == 1)
        {
          echo_ready = 0;
          if (echo_time > 50000) return 0;
          else return (echo_time / 296);
        }
      return 0;
    }