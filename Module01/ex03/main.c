#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    DDRB |= (1 << PB1); // En sortie
    TCCR1B |= (1 << WGM13) | (1 << WGM12); // configure en PWM, permet de definir un duty cycle
    TCCR1B |= (1 << CS12) | (1 << CS10); // configure le prescaluer sur /1024

    TCCR1A |= (1 << WGM11); // configure en PWM, permet de definir un duty cycle
    TCCR1A |= (1 << COM1A1); //  Connecte la sortie OC1A au comparateur PWM duty cycle sur PB1
    ICR1 = 7812; // = (fcpu / 2*1024(prescaler)*1(hz)) - 1 = 7811,5 a peu pres 1 hz
    OCR1A = 781;


    DDRD &= ~(1 << PD2);
    PORTD |= (1 << PD2);

    DDRD &= ~(1 << PD4);
    PORTD |= (1 << PD4);


    int prev_plus = 1;
    int cur_plus = 0;

    int prev_malus = 1;
    int cur_malus = 0;
    while (1)
    {
        cur_plus = (PIND & (1 << PD2)) ? 1 : 0;
        cur_malus = (PIND & (1 << PD4)) ? 1 : 0;
    
        if (cur_plus == 0 && prev_plus == 1)
        {
            if (OCR1A + 781 <= ICR1)
                OCR1A += 781;
            else
                OCR1A = ICR1;
        }
        if (cur_malus == 0 && prev_malus == 1)
        {
            if (OCR1A > 781)
                OCR1A -= 781;
            else
                OCR1A = 781;
        }
        _delay_ms(50);
        prev_plus = cur_plus;
        prev_malus = cur_malus;
    }
    return 0;
}