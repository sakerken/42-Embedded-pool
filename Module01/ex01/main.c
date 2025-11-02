#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    DDRB |= (1 << PB1); // En sortie
    TCCR1B |= (1 << CS12) | (1 << CS10); // configure le prescaler sur /1024
    TCCR1B |= (1 << WGM12); // configure en ctc, permet de definri un top pour le timer, et remet a 0 ensuite 
    TCCR1A |= (1 << COM1A0); // Toggle automatique sur PB1
    OCR1A = 7812; // = (fcpu / 2*1024(prescaler)*1(hz)) - 1 = 7811,5 a peu pres 0.5 hz
    while (1) {}  
    return 0;
}