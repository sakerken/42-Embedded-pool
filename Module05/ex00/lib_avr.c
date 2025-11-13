#include <avr/io.h>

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
    PRR &= ~(1 << PRADC);  // Désactive la réduction de puissance sur l’ADC | Page 55

	// ADCSRA |= (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // ADEN = active adc, ADSPn = prescaler 128
    ADCSRA |= (1 << ADATE);  // Auto Trigger Enable bit | Page 248  
	ADMUX |= (1 << ADLAR) | (1 << REFS0) | (0 << REFS1); // ADLAR = lis ADCH seulement , REFS0 = AVCC (5V), MUX = 0 canal ADC0
}

int adc_read(int channel)
{
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F); // selctionne canal ADC0

    ADCSRA |= (1 << ADSC); // Démarre la conversion

    while (ADCSRA & (1 << ADSC)); // Attends que ADSC retombe à 0

    return ADCH;
}

/*----------------------------------------------------------------------------------*/
/*                                                                                  */
/*----------------------------------------------------------------------------------*/