
  #include "servo.h"
  #include <avr/io.h>

  void servo_init(void)
    {
      DDRB |= (1 << PB5);    // activate pin d11 output compare mode
      TCCR1A = (1 << COM1A1) | (1 << WGM11);    // non-inverting pwm on OC1A, mode 14
      TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11);    // mode 14, prescaler = 8 (0.5 us/tick)
      ICR1 = 39999;    // 20 ms period (50 hz)
      OCR1A = 1000;   // start at 0 deg
    }

  void servo_set_angle (uint8_t angle)
    {
      if (angle > 180)
        {
          angle = 180;
        }
      OCR1A = 900 + ((uint32_t)angle * 3900) / 180;    // calibrate SG-90 stops (450us-2400us) and convert to angle in degrees
    }