#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    DDRB |= (1 << PB1); // En sortie
    TCCR1B |= (1 << WGM13) | (1 << WGM12); // configure en PWM, permet de definir un duty cycle
    TCCR1B |= (1 << CS12) | (1 << CS10); // configure le prescaluer sur /1024

    TCCR1A |= (1 << WGM11); // configure en PWM, permet de definir un duty cycle
    TCCR1A |= (1 << COM1A1); //  Connecte la sortie OC1A au comparateur PWM duty cycle sur PB1
    ICR1 = 15624; // = (fcpu / 1024(prescaler)*1(hz)) - 1 = 15624 a peu pres 1 hz
    OCR1A = 1562;

    DDRD &= ~(1 << PD2); // PD2 en entrée (bouton)
    PORTD |= (1 << PD2); // Pull-up activée

    DDRD &= ~(1 << PD4); // PD4 en entrée (bouton)
    PORTD |= (1 << PD4); // Pull-up activée


    while (1)
    {
        if (!(PIND & (1 << PD2))) // if push 
        {
            _delay_ms(50);
            if (PIND & (1 << PD2)) // if release 
            {
                if (OCR1A + 1562 <= ICR1) 
                    OCR1A += 1562; // add +10%
                else
                    OCR1A = ICR1; // max 
            }
        }
        if (!(PIND & (1 << PD4))) // if push 
        {
            _delay_ms(50);
            if (PIND & (1 << PD4)) // if release
            {
                if (OCR1A > 1562)
                    OCR1A -= 1562; // sub 10%
                else
                    OCR1A = 1562; // min
            }
        }
    }
    return 0;
}