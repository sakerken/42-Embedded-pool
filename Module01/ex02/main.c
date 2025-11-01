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
    while (1) {} // vide
    return 0;
}