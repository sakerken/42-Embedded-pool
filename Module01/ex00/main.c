#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    DDRB |= (1 << PB1);
    PORTB &= ~(1 << PB1);
    while(1)
    {
        PINB |= (1 << PB1); // switch
        _delay_ms(500);
    }
    return 0;
}