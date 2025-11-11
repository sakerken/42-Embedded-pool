#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#include "isr.h"

volatile uint8_t up = 0;
volatile uint8_t duty = 0;

void timer1_init(void)
{
    TCCR1B |= (1 << WGM12); // Mode CTC, TOP = OCR1A | Page 141 / Table 16-4
    TCCR1B |= (1 << CS11) | (1 << CS10); // clkT2S/64 (From prescaler) | Page 143 / Table 16-5

    TCCR1A |= (1 << WGM10); // Mode PWM, Phase Correct, 8-bit, TOP = 0x00FF | Page 141 / Tabel 16-4

    //  Clear OC1A on Compare Match when up-counting, Set when down-counting
    TCCR1A |= (1 << COM1A1); //  Page 141 / Table 16-3

    OCR1A = 155;
}

void timer0_init()
{
    TCCR0A |= (1 << WGM01); // Mode CTC | TOP = OCRA | Page 115 / Table 15-8
    TCCR0B |= (1 << CS02) | (1 << CS00); // clkT2S/1024 (From prescaler) | Page 117 / Table 15-9

    OCR0A = 30; // TOP

    TIMSK0 |= (1 << OCIE0A); // Active l’interruption quand Timer0 atteint OCR0A | Page 118 / 15.9.6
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