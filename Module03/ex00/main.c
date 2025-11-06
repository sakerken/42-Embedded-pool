#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    DDRD |= (1 << PD3) | (1 << PD5) | (1 << PD6); // met led B(PD3) R(PD5) G(PD6) en sortie 
    while (1)
    {
        PORTD |= (1 << PD5); // turn on Red
        _delay_ms(1000);
        PORTD &= ~(1 << PD5); // turn off Red
        
        PORTD |= (1 << PD6); // turn on Green 
        _delay_ms(1000);
        PORTD &= ~(1 << PD6); // turn off green
        
        PORTD |= (1 << PD3); // turn on Blue
        _delay_ms(1000);
        PORTD &= ~(1 << PD3); // turn off blue
    }
}