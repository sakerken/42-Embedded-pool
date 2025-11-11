#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include "isr.h"

volatile uint8_t value = 0; // valeur affichée sur les LEDs

// --- Fonction d'affichage binaire sur D1..D4 ---
void print_value(void)
{
    PORTB &= ~((1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB4)); // éteint toutes les LEDs

    if (value & (1 << 0)) PORTB |= (1 << PB0); // bit 0 → LED D1
    if (value & (1 << 1)) PORTB |= (1 << PB1); // bit 1 → LED D2
    if (value & (1 << 2)) PORTB |= (1 << PB2); // bit 2 → LED D3
    if (value & (1 << 3)) PORTB |= (1 << PB4); // bit 3 → LED D4
}

ISR_EXTERNAL_0
{
    _delay_ms(20);
    if (!(PIND & (1 << PD2))) // if bouton relache
    {
        if (value < 15)
            value++;
        print_value();
    }
}

// --- Interruption PCINT2 : bouton SW2 (PD4) → décrémente ---
ISR_PIN_CHANGE_2
{
    _delay_ms(20);
    if (!(PIND & (1 << PD4))) // if bouton relache
    {
        if (value > 0)
            value--;
        print_value();
    }
}

int main(void)
{
    DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB4);
    PORTB = 0; // éteint toutes les LEDs au démarrage

    // --- Configuration des boutons (entrées avec pull-up) ---
    DDRD &= ~((1 << PD2) | (1 << PD4)); // entrées
    PORTD |= (1 << PD2) | (1 << PD4);   // résistances pull-up activées

    /* Interrupt bouton PD2 */
    EICRA |= (1 << ISC01); // interrupt sur Front descendant | Page 80 Table 13-1
    EIMSK |= (1 << INT0);  // Activer External Interrupt Page 81

    /* Interrupt bouton PD4 | Page 82 */
    PCICR  |= (1 << PCIE2);   // PCIE2 → pins PCINT16 à PCINT23  
    PCMSK2 |= (1 << PCINT20); // active la broche PD4 (PCINT20)

    sei(); // active les interruptions globales | Page 20

    while (1) {}
}
