#include <avr/io.h>

int main(void)
{
    DDRB |= (1 << PB0); // LED D1 -> PB0 en sortie 
    PORTB |= (1 << PB0); // 1 dans PB0
    return 0;
}