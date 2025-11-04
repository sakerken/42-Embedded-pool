#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

volatile uint8_t pressed = 0;

ISR(INT0_vect)
{
    _delay_ms(20);        // Debounce rapide
    pressed = 1;          // Marque un appui
}


int main(void)
{
    DDRB |= (1 << PB0);   // LED sortie
    DDRD &= ~(1 << PD2);  // Bouton entrée
    PORTD |= (1 << PD2);  // Pull-up activée

    // Activer External Interrupt
    EIMSK |= (1 << INT0);

    // Détection sur front montant
    EICRA |= (1 << ISC01) | (1 << ISC00);


    sei();   // Active interruptions globales

    while (1)
    {
        if (pressed)
        {
            _delay_ms(20);
            PORTB ^= (1 << PB0);  // Toggle LED
            pressed = 0;
        }
    }
}
