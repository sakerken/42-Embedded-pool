#include <avr/io.h>
#include <util/delay.h>

void print_value(int value)
{
    PORTB = 0;
    if (value & (1 << 0))
        PORTB |= (1 << PB0); // allume
    if (value & (1 << 1))
        PORTB |= (1 << PB1); // allume
    if (value & (1 << 2))
        PORTB |= (1 << PB2); // allume
    if (value & (1 << 3))
        PORTB |= (1 << PB4); // allume
}

int main(void)
{
    int prev_plus = 1;
    int cur_plus = 0;

    int prev_malus = 1;
    int cur_malus = 0;
    int value = 0;

    DDRB |= (1 << PB0); 

    DDRB |= (1 << PB1); 

    DDRB |= (1 << PB2); 

    DDRB |= (1 << PB4); 

    DDRD &= ~(1 << PD2);
    PORTD |= (1 << PD2);

    DDRD &= ~(1 << PD4);
    PORTD |= (1 << PD4);
    PORTB = 0;

    while (1)
    {
        cur_plus = (PIND & (1 << PD2)) ? 1 : 0;
        cur_malus = (PIND & (1 << PD4)) ? 1 : 0;
    
        if (cur_plus == 0 && prev_plus == 1 && value < 15)
        {
            value++;
            print_value(value);
        }
        if (cur_malus == 0 && prev_malus == 1 && value > 0)
        {
            value--;
            print_value(value);
        }
        _delay_ms(50);
        prev_plus = cur_plus;
        prev_malus = cur_malus;
    }
    return 0;
}