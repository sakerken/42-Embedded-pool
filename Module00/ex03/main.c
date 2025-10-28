#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    int prev = 1;
    int cur = 0;
    int on_off = 0;
    DDRD &= ~(1 << PD2);
    PORTD |= (1 << PD2);
    DDRB |= (1 << PB0);

    while (1)
    {
        cur = (PIND & (1 << PD2)) ? 1 : 0;
        if (cur == 0 && prev == 1)
        {
            on_off = !on_off;
            if (on_off)
                PORTB |= (1 << PB0); // allume
            else
                PORTB &= ~(1 << PB0); // eteins 
            _delay_ms(50);
        }
        prev = cur;
    }
    return 0;
}