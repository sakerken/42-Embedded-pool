#ifndef LIB_AVR
#define LIB_AVR

/*----------------------------------------------------------------------------------*/
/*                                    UART                                          */
/*----------------------------------------------------------------------------------*/

#define UART_BAUDRATE 115200UL
/*  cat /usr/lib/avr/include/util/setbaud.h  */
#define UBRR_VALUE (((F_CPU) + 8UL * (UART_BAUDRATE)) / (16UL * (UART_BAUDRATE)) -1UL)

void uart_init(void);
char uart_rx(void);
void uart_tx(char c);
void uart_printstr(const char *str);

/*----------------------------------------------------------------------------------*/
/*                                     ADC                                          */
/*----------------------------------------------------------------------------------*/

void adc_init(void);
int adc_read(int channel);

#endif