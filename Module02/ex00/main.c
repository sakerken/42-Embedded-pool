#include <avr/io.h>
#include <util/delay.h>

#define UART_BAUDRATE 115200UL
#define BAUDRATE_PRES (F_CPU / (16UL * UART_BAUDRATE))

void uart_init(void)
{
    // Configure le baud rate
    UBRR0H = BAUDRATE_PRES >> 8;
    UBRR0L = BAUDRATE_PRES;

    // Active la transmission (TX)
    UCSR0B = (1 << TXEN0);

    // Configure le format : 8 bits de données, 1 stop, pas de parité
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0))) ; /* Wait for empty transmit buffer */
    UDR0 = c;
}

int main(void)
{
    uart_init();

    while (1)
    {
        uart_tx('Z');
        _delay_ms(1000);
    }

    return 0;
}