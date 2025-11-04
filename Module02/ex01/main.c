#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#define UART_BAUDRATE 115200UL
#define BAUDRATE_PRES (F_CPU / (16UL * UART_BAUDRATE))

void uart_init(void)
{
    // Configure le baud rate
    UBRR0H = BAUDRATE_PRES >> 8; // partie haute du registre 
    UBRR0L = BAUDRATE_PRES; // parie basse du registre

    // Active la transmission (TX)
    UCSR0B = (1 << TXEN0);

    // Configure le format : 8 bits de données, 1 stop, pas de parité
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_tx(char c) // transmet le char 
{
    while (!(UCSR0A & (1 << UDRE0))) ; /* Wait for empty transmit buffer */
    UDR0 = c; /* Put data into buffer, sends the data */
}

void uart_printstr(const char* str)
{
    int i = 0;
    while (str[i])
        uart_tx(str[i++]);
}

void timer_init(void)
{
    TCCR1B |= (1 << CS12) | (1 << CS10); // configure le prescaler sur /1024
    TCCR1B |= (1 << WGM12); // configure en ctc, permet de definri un top pour le timer, et remet a 0 ensuite
    TIMSK1 |= (1 << OCIE1A);
    // TCCR1A |= (1 << COM1A0); // Toggle automatique sur PB1
    OCR1A = 31249; // = (fcpu / 1024(prescaler)*1(hz))= 15624 ; x2 = 31249 a peu pres 0.5 hz
}

ISR(TIMER1_COMPA_vect) // ISR = Interrupt Service Routine : routine d'interruption appelée lors du "Compare Match A" du Timer1
{
    uart_printstr("Hello World!\r\n");
}


int main(void)
{
    uart_init();
    timer_init();
    sei(); // Active les interruptions (met I=1 dans SREG)

    while (1) {}

    return 0;
}