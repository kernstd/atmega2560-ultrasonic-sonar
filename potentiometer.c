
  #include "potentiometer.h"
  #include <avr/io.h>

  void potentiometer_init(void)
    {
      ADCSRA |= (1 << ADEN); // turn on adc
      ADCSRA |= (1 << ADPS0)| (1 << ADPS1) | (1 << ADPS2); // prescale = 128 (125 kHz)
      ADMUX = (ADMUX & ~(1 << REFS1)) | (1 << REFS0); // set Vmax to VCC
    }

  uint16_t potentiometer_read(uint8_t channel)
  {
    if (channel > 7) //if channel > 7 select upper bank 8-15, if not select lower bank 0-7
      {
        ADCSRB |= (1 << MUX5);
      }
    else 
      {
        ADCSRB &= ~(1 << MUX5);
      }

    ADMUX = (ADMUX & 0xE0) | (channel & 0x07); // keep top 3 setup bits & clear bottom 5 channel bits, set channel
    ADCSRA |= (1 << ADSC); // start listening

    while (ADCSRA & (1 << ADSC));
    return ADC;
  }
      