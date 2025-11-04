#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#define UART_BAUDRATE 115200UL
#define BAUDRATE_PRES (F_CPU / (16UL * UART_BAUDRATE))

void uart_init(void)
{
    // Configure le baud rate
    UBRR0H = BAUDRATE_PRES >> 8;
    UBRR0L = BAUDRATE_PRES;

    // Active la transmission (TX) et la reception (RX) et (RXCIE0 (USART RX Complete Interrupt Enable) active l’interruption automatique sur réception
    UCSR0B = (1 << RXEN0) | (1 << TXEN0) | (1 << RXCIE0);

    // Configure le format : 8 bits de données, 1 stop, pas de parité
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0))) ; /* Wait for empty transmit buffer */
    UDR0 = c; /* Put data into buffer, sends the data */
}

ISR(USART_RX_vect)
{
    char c = UDR0; // Lit le caractère reçu
    if (c >= 'A' && c <= 'Z')
        c += 32;
    else if (c >= 'a' && c <= 'z')
        c -=32;
    uart_tx(c);
}

int main(void)
{
    uart_init();
    sei(); // Active les interruptions (met I=1 dans SREG)

    while (1)
    {}
}