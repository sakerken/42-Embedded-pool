#include <avr/io.h>
#include <util/delay.h>

#define UART_BAUDRATE 115200UL
#define BAUDRATE_PRES (F_CPU / (16UL * UART_BAUDRATE))

void uart_init(void)
{
    // Configure le baud rate
    UBRR0H = BAUDRATE_PRES >> 8;
    UBRR0L = BAUDRATE_PRES;

    // Active la transmission (TX) et la reception (RX)
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);

    // Configure le format : 8 bits de données, 1 stop, pas de parité
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

char uart_rx(void)
{
    while (!(UCSR0A & (1 << RXC0))) ; /* Wait for data to be received */
    return UDR0; /* Get and return received data from buffer */
}

void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0))) ; /* Wait for empty transmit buffer */
    UDR0 = c; /* Put data into buffer, sends the data */
}

int main(void)
{
    uart_init();

    while (1)
    {
        char c = uart_rx(); 
        uart_tx(c);
    }

    return 0;
}