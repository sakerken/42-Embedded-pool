#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    DDRD |= (1 << PD3) | (1 << PD5) | (1 << PD6); // met led B(PD3) R(PD5) G(PD6) en sortie 
    while (1)
    {
        PORTD |= (1 << PD5); // Red
        _delay_ms(1000);
        PORTD &= ~(1 << PD5);

        PORTD |= (1 << PD6); // Green
        _delay_ms(1000);
        PORTD &= ~(1 << PD6);

        PORTD |= (1 << PD3); // Blue
        _delay_ms(1000);
        PORTD &= ~(1 << PD3);

        PORTD |= (1 << PD5) | (1 << PD6); // Yellow
        _delay_ms(1000);
        PORTD &= ~((1 << PD5) | (1 << PD6));

        PORTD |= (1 << PD3) | (1 << PD6); // Cyan
        _delay_ms(1000);
        PORTD &= ~((1 << PD3) | (1 << PD6));

        PORTD |= (1 << PD3) | (1 << PD5); // Magenta
        _delay_ms(1000);
        PORTD &= ~((1 << PD3) | (1 << PD5));
    
        PORTD |= (1 << PD3) | (1 << PD5) | (1 << PD6); // White
        _delay_ms(1000);
        PORTD &= ~((1 << PD3) | (1 << PD5) | (1 << PD6));

    }
}