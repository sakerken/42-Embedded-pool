#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    DDRD &= ~(1 << PD2);      // PD2 en entrée (bouton)
    PORTD |= (1 << PD2);      // Pull-up activée

    DDRB |= (1 << PB0);       // PB0 en sortie (LED)

    while (1)                 // Boucle infinie
    {
        if (PIND & (1 << PD2))       // Bouton NON appuyé → PD2 = HIGH
            PORTB &= ~(1 << PB0);    // Éteint LED
        else                         // Bouton appuyé → PD2 = LOW
            PORTB |= (1 << PB0);     // Allume LED
    }

    return 0;
}