#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#include "isr.h"

volatile uint8_t up = 0;
volatile uint8_t duty = 0;

void timer1_init(void)
{
    TCCR1B |= (1 << WGM12); // configure en PWM, permet de definir un duty cycle
    TCCR1B |= (1 << CS11) | (1 << CS10); // configure le prescaler sur /64

    TCCR1A |= (1 << WGM10); // configure en PWM, permet de definir un duty cycle
    TCCR1A |= (1 << COM1A1); //  Connecte la sortie OC1A au comparateur PWM duty cycle sur PB1
    OCR1A = 155;
}

void timer0_init()
{
    TCCR0A |= (1 << WGM01); // 
    TCCR0B |= (1 << CS02) | (1 << CS00); // configure le prescaluer sur /1064

    OCR0A = 30;
    TIMSK0 |= (1 << OCIE0A);
}

ISR_TC0_COMPARE_MATCH_A
{
    if (up)
    {
        if (duty < 255) // duty < 100
            duty++;
        else
            up = 0;
    }
    else
    {
        if (duty > 0) // duty > 0
            duty--;
        else
            up = 1;
    }
    OCR1A = duty;
}

int main(void)
{
    DDRB |= (1 << PB1); // En sortie
    timer1_init();
    timer0_init();
    sei();
    while (1) {}
}