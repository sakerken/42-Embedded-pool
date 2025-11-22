#ifndef LIB_AVR
#define LIB_AVR

#include <avr/io.h>
#include <avr/eeprom.h>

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
void uart_print_hex(uint8_t val);
void uart_print_nbr(uint32_t val);

/*----------------------------------------------------------------------------------*/
/*                                     ADC                                          */
/*----------------------------------------------------------------------------------*/

void adc_init(void);
int adc_read(int channel);

/*----------------------------------------------------------------------------------*/
/*                                  I2C ou TWI                                      */
/*----------------------------------------------------------------------------------*/

// https://www.nxp.com/docs/en/user-guide/UM10204.pdf

/*Standard-mode | Page 43 - Table 10*/
#define SCL_FREQ 100000
#define SCL_PRES 1 // default

void print_status(void);
void i2c_init(void);
void i2c_start(void);
void i2c_stop(void);
void i2c_write(uint8_t data);
void i2c_read(void);
uint8_t i2c_read_ack(void);
uint8_t i2c_read_nack(void);


/*----------------------------------------------------------------------------------*/
/*                                    EEPROM                                        */
/*----------------------------------------------------------------------------------*/


unsigned char EEPROM_read(unsigned int uiAddress);
void EEPROM_print(void);


/*----------------------------------------------------------------------------------*/
/*                                    EEPROM                                        */
/*----------------------------------------------------------------------------------*/

void SPI_MasterInit(void);
void SPI_MasterTransmit(char data);
void send_action_frame(uint8_t action);
void led_send_frame(uint8_t r, uint8_t g, uint8_t b, uint8_t brightness);

#endif