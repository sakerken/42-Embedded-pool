#include <avr/io.h>
#include <util/delay.h>

void print_value(int value)
{
    PORTB = 0;
    if (value & (1 << 0)) // if bit 0 de value
        PORTB |= (1 << PB0); // allume
    if (value & (1 << 1))
        PORTB |= (1 << PB1);
    if (value & (1 << 2))
        PORTB |= (1 << PB2);
    if (value & (1 << 3))
        PORTB |= (1 << PB4);
}

int main(void)
{

    int value = 0;

    DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB4); // 4 PB led en sortie

    DDRD &= ~(1 << PD2);// PD2 en entrée (bouton)
    PORTD |= (1 << PD2);// Pull-up activée

    DDRD &= ~(1 << PD4);// PD4 en entrée (bouton)
    PORTD |= (1 << PD4);// Pull-up activée
    PORTB = 0; // turn off leds

    while (1)
    {    
        if (!(PIND & (1 << PD2))) // if push 
        {
            _delay_ms(50);
            if (PIND & (1 << PD2) && value < 15) // if release
            {
                value++;
                print_value(value);
            }
        }
        if (!(PIND & (1 << PD4))) // if push 
        {
            _delay_ms(50);
            if (PIND & (1 << PD4) && value > 0) // if release
            {
                value--;
                print_value(value);
            }
        }
    }
    return 0;
}