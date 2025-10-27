#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    int on_off = 0;
    DDRD &= ~(1 << PD2);
    PORTD |= (1 << PD2);
    DDRB |= (1 << PB0);
    
    while (1)
    {
        if (PIND & (1 << 2) && on_off)
        { 
            on_off = 0;
        }
        if (PIND & (1 << 2) && !on_off)
        {
            on_off = 1;
        }

        if (!on_off)
            PORTB &= ~(1 << PB0);
        else
            PORTB |= (1 << PB0);
        _delay_ms(50);
    }
    return 0;
}