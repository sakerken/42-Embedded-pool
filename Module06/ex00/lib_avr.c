#include <avr/io.h>
#include "lib_avr.h"

/*----------------------------------------------------------------------------------*/
/*                                    UART                                          */
/*----------------------------------------------------------------------------------*/

void uart_init(void)
{
    // Configure le baud rate | Page 185
    UBRR0H = UBRR_VALUE >> 8;
    UBRR0L = UBRR_VALUE;

    // Active la transmission (TX) et la reception (RX) | page 185
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);

    // Configure le format : 8 bits de données, 1 stop, pas de parité | page 185
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

char uart_rx(void)
{
    while (!(UCSR0A & (1 << RXC0))) ; /* Wait for data to be received  | Page 210 */ 
    return UDR0; /* Get and return received data from buffer  |  Page 210 */
}

void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0))) ; /* Wait for empty transmit buffer | Page 186 */
    UDR0 = c; /* Put data into buffer, sends the data | Page 186*/
}

void uart_printstr(const char *str)
{
    while (*str)
        uart_tx(*str++);
}

/*----------------------------------------------------------------------------------*/
/*                                     ADC                                          */
/*----------------------------------------------------------------------------------*/

void adc_init(void)
{
    PRR &= ~(1 << PRADC);  // Désactive la réduction de puissance sur l’ADC | Page 248
    
    ADCSRA |= (1 << ADEN); // ADC Enable bit | Page 258

    /*ADC frequency must be between 50kHz and 200kHz| Page 249*/
    /*ADC Prescaler = 128 |  16mhz / 128 = 125kh | Page 259 -- Table 24-5 */
    ADCSRA |= (1 << ADPS0) | (1 << ADPS1) | (1 << ADPS2);

    /*24.5 Changing Channel or Reference Selection | Page 251*/
    ADMUX |= (1 << REFS0); // AVCC with external capacitor at AREF pin | Page 257 - Table 24-3
    
    /*Left Adjust = 8 bits fort dans ADCH | Page 259*/
    ADMUX |= (1 << ADLAR);
}

int adc_read(int channel)
{
    /*selects the analog connected to the ADC*/
    /*Preserve the upper 4 bits of ADMUX*/
    /*Replace only the lower 4 bits (MUX3:0) with the desired channel*/
    /*Page 257-258   Table 24-4 */
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);

    /* ADC Start Conversion | Page 258*/
    ADCSRA |= (1 << ADSC);

    /* ADSC will read as one as long as a conversion is in progress*/
    /* When the conversion is complete, it returns to zero. */
    while (ADCSRA & (1 << ADSC)); // Page 258

    /*Left Adjust = 8 bits fort dans ADCH | Page 259*/
    return ADCH;
}

/*----------------------------------------------------------------------------------*/
/*                                  I2C ou TWI                                      */
/*----------------------------------------------------------------------------------*/

void i2c_init(void) {

    /*The SCL period is controlled by settings in the TWI Bit Rate Register (TWBR)*/
    /* Page 221*/
    unsigned long tmp = ((F_CPU / SCL_FREQ) - 16) / (2 * SCL_PRES);
    TWBR = tmp;

    /*The TWEN bit enables TWI operation and activates the TWI interface*/
    /*Page 240*/
    TWCR = 1 << TWEN;
}

void i2c_start(void)
{

}

void i2c_stop(void)
{

}