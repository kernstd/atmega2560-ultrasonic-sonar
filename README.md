# Ultrasonic Sonar System (ATmega2560)

A modular, embedded C ultrasonic sonar system built from scratch on the ATmega2560 without external Arduino libraries

Demo Video:
https://www.youtube.com/watch?v=WdAjuXAY4Cs

Features & Architecture:
- Ultrasonic Ranging (ultrasonic.c, ultrasonic_timer.c): Uses Timer4 Input Capture (TIMER4_CAPT_vect on ICP4 / Pin D49) at 0.5 us resolution (1/8 prescaler) to mark rising and falling ECHO edges in the background. Uses volatile state variables and resets edge state automatically in case a wire disconnects live  
- Calibrated 50 Hz Hardware PWM (servo.c): Configures Timer1 in Fast PWM Mode 14 (ICR1 = 39999 for a 20 ms period) on OC1A (Pin D11), calibrated to the SG90 servo's physical stops (900 to 4800 ticks at 0.5 us resolution)
- Potentiometer Speed Control (potentiometer.c): Reads a 10k potentiometer on ADC0 (Pin A0) to adjust sweep speed in real time
- UART Telemetry (uart.c): 9600-baud USART0 driver streaming live angle and distance readings to the terminal


Hardware Pinout & Registers:
- SG90 Servo Signal -> Pin D11 (PB5 / OC1A) -> Timer1 Fast PWM (DDRB, TCCR1A, TCCR1B, ICR1, OCR1A)
- HC-SR04 TRIG -> Pin D45 (PL4) -> GPIO 10 us Output Pulse (DDRL, PORTL)
- HC-SR04 ECHO -> Pin D49 (PL0 / ICP4) -> Timer4 Input Capture ISR (TCCR4B, ICR4, TIMSK4, TIFR4)
- 10k Potentiometer Wiper -> Pin A0 (PF0 / ADC0) -> 10-bit ADC (ADMUX, ADCSRA, ADC)
- UART TX/RX -> USART0 9600 Baud (UCSR0A, UCSR0B, UCSR0C, UBRR0, UDR0)


Hardware Verification & Calibration:
- Verified servo signal pin input impedance before connecting using a 1k series resistor and DMM.
- Calibrated SG90 PWM pulse endpoints (900-4800 ticks) to maximize sweep range without stalling against mechanical stops.
- Tested live fault recovery by disconnecting and reconnecting ECHO/TRIG leads during active sweeps.


Files:
- main.c: sonar sweep and UART output
- servo.h / servo.c: Timer1 50 Hz PWM driver and angle-to-tick mapping
- ultrasonic.h / ultrasonic.c: HC-SR04 trigger and TIMER4_CAPT_vect Input Capture ISR
- ultrasonic_timer.h / ultrasonic_timer.c: 0.5 us Timer4 clock setup
- potentiometer.h / potentiometer.c: ADC initialization and read potentiometer
- uart.h / uart.c:  UART initialization and transmit functions

