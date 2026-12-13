
  #define F_CPU 16000000UL
  #include "uart.h"
  #include <avr/io.h>

  void uart_init(void)
    {
      UBRR0 = 103; // set baud rate 9600
      UCSR0B = (1 << TXEN0) | (1 << RXEN0); // turn on transmit and receive
      UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); // set frame size to 8n1
    }

  void uart_ochar (char c)
    {
      while (!(UCSR0A & (1 << UDRE0)));
      UDR0 = c;
    }

  void uart_ostring (const char *str)
    {
      while (*str)
        {
          uart_ochar(*str++);
        }
    }

  void uart_oint16 (uint16_t num)
    {
      char buffer[6];
      uint8_t i = 0;

      if (num == 0)
        {
          uart_ochar('0');
          return;
        }

      while (num > 0)
        {
          buffer[i++] = (num % 10) + '0';
          num /= 10;
        }

      while (i > 0)
        {
          uart_ochar(buffer[--i]);
        }
    }