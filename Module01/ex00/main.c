#include <avr/io.h>

void delay_ms(int ms)
{
    volatile unsigned long i, j;
    for (i = 0; i < ms; i++) 
        for(j = 0; j < 445; j++); // 36 cycle * 445 ~ 16 000 cycles ~ 1ms
}

int main(void)
{
    DDRB |= (1 << PB1);
    PORTB &= ~(1 << PB1);
    while(1)
    {
        PINB |= (1 << PB1); // switch
        delay_ms(500);
    }
    return 0;
}