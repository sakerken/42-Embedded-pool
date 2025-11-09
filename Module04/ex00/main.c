#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

volatile uint8_t pressed = 0;

ISR(INT0_vect) // Page 66 | Table 12-1 | Vector 4
{
    _delay_ms(20);        // Debounce rapide
    pressed = 1;          // Marque un appui
}

int main(void)
{
    DDRB |= (1 << PB0);   // LED sortie
    DDRD &= ~(1 << PD2);  // Bouton entrée
    PORTD |= (1 << PD2);  // Pull-up activée

    // Activer External Interrupt | Page 81
    EIMSK |= (1 << INT0);

    // Rising edge of INT1 generates an interrupt request. 
    EICRA |= (1 << ISC01) | (1 << ISC00); // Page 80 Table 13-1

    sei();   // Active interruptions globales | Page 20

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
