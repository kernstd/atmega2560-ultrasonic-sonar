
  #define F_CPU 16000000UL
  #include <avr/io.h>
  #include <util/delay.h>
  #include <stdint.h>
  #include <avr/interrupt.h>
  #include "ultrasonic.h"
  #include "uart.h"
  #include "servo.h"
  #include "potentiometer.h"

  int16_t angle = 0;
  int8_t dir = 2;    // used to set direction and default speed of auto sweep, + = faster, - = slower
  uint8_t print_count = 0;

  void delay_ms_var(uint16_t ms)    // used to pass a variable to delay without the compiler freaking out
    {
      for (uint16_t i = 0; i < ms; i++)
        {
          _delay_ms(1);
        }
    }

  int main(void)
    {
      ultrasonic_init ();
      uart_init();
      potentiometer_init();
      servo_init();
      sei();

      while (1)
      {
        servo_set_angle(angle);
        ultrasonic_trig();

        uint16_t raw = potentiometer_read(0);    // reads pin a0 input
        uint16_t step_delay = 20 + ((uint32_t)raw * 40) / 1023;    // used to set auto sweep speed floor for accurate distance readings + adds sweep speed control
        delay_ms_var(step_delay);
        uint8_t distance = ultrasonic_read();

        print_count++;    
        if (print_count >= 3)    // used to slow the telemetry readings down a little without affecting other functions
          {
            print_count = 0;
            uart_ostring("Angle: ");
            uart_oint16(angle);
            uart_ostring(" | Dist: ");
            uart_oint16(distance);
            uart_ostring(" in              \r");
          }
        
        angle += dir;
        if (angle >= 180) 
          {
            angle = 180;
            dir = -2;
          } 
        else if (angle <= 0) 
          {
            angle = 0;
            dir = 2;
          }
      }
      return 0;
    }