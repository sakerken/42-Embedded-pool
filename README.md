# 42 Embedded pool

Bare-metal C on an AVR ATmega328P running at 16 MHz: 45 exercises written at register level, with the datasheet as the reference. No Arduino core and no HAL: every peripheral is configured through its registers.

Written during the embedded systems pool of 42 Paris.

## Modules

| Module | Topic | Examples |
|---|---|---|
| 00 | GPIO | LED driven by a push button with pull-up, 4-bit binary counter on two buttons |
| 01 | Timers and PWM | LED blinking driven by Timer1 in CTC mode instead of a delay loop, PWM duty cycle changed in 10 % steps with buttons |
| 02 | UART | transmit, receive, echo, line input with backspace handling |
| 03 | RGB LED | colors mixed with PWM, color set from the terminal as `#RRGGBB` |
| 04 | Interrupts | external interrupt (INT0) and pin-change interrupt on buttons, timer interrupt modulating a PWM duty cycle |
| 05 | ADC | potentiometer and analog inputs sent over UART, internal temperature sensor |
| 06 | I2C | AHT20 temperature and humidity sensor |
| 07 | EEPROM | hexdump of the memory, small key/value store with `READ`, `WRITE`, `FORGET`, `PRINT` and `ERASE` commands |
| 08 | SPI | APA102-type RGB LEDs: color and brightness, color set from the terminal as `#RRGGBBDX`, rainbow effect |
| 09 | I2C GPIO expander | PCA9555 driving LEDs and a 7-segment display |

From module 05 on, the exercises share a small driver library written along the way (`lib_avr.c`): UART, ADC, I2C, SPI and EEPROM.

## Build and flash

Requirements: `avr-gcc`, `avr-libc`, `avrdude` and `make`. On Debian or Ubuntu:

```bash
sudo apt install gcc-avr avr-libc avrdude make
```

Each exercise has its own Makefile:

```bash
cd Module02/ex01
make hex      # compiles main.c and produces main.hex
make flash    # sends main.hex to the board with avrdude
make          # both
make clean
```

The Makefiles target an `atmega328p` with `F_CPU=16000000UL`, and flash through `/dev/ttyUSB0` at 115200 baud with the `arduino` programmer. Change `PORT` in the Makefile if the board shows up on another device.

## What the pool covers

- Reading a datasheet: the comments point to the page and table each register setting comes from.
- GPIO, timers in CTC and PWM modes, external and pin-change interrupts.
- UART, I2C (TWI) and SPI written from the registers, then reused as a library.
- ADC sampling driven by a timer interrupt.
- Persistent storage in EEPROM.

## Layout

```
Module00/ ... Module09/
    ex00/ ... exNN/
        Makefile
        main.c
        lib_avr.c, lib_avr.h      (module 05 and later)
```
