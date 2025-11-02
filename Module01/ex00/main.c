#include <avr/io.h>
#include <util/delay.h>

void delay_ms(int ms)
{
    volatile unsigned long i, j;
    for (i = 0; i < ms; i++) 
        for(j = 0; j < 500; j++); // 36 cycle * 500 / 16mhz ~ 1ms
}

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