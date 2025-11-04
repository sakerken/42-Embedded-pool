#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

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

ISR(INT0_vect)
{
    _delay_ms(30); // anti-rebond
    if (!(PIND & (1 << PD2))) // if bouton relache
    {
        if (value < 15)
            value++;
        print_value();
    }
}

// --- Interruption PCINT2 : bouton SW2 (PD4) → décrémente ---
ISR(PCINT2_vect)
{
    _delay_ms(30); // anti-rebond
    if (!(PIND & (1 << PD4))) // if bouton relache
    {
        if (value > 0)
            value--;
        print_value();
    }
}

int main(void)
{
    // --- Configuration des LEDs (sorties) ---
    DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB4);
    PORTB = 0; // éteint toutes les LEDs au démarrage

    // --- Configuration des boutons (entrées avec pull-up) ---
    DDRD &= ~((1 << PD2) | (1 << PD4)); // entrées
    PORTD |= (1 << PD2) | (1 << PD4);   // résistances pull-up activées

    // --- Activation de INT0 (SW1 sur PD2) ---
    EICRA |= (1 << ISC01) | (1 << ISC00); // front montant
    EIMSK |= (1 << INT0);                 // active INT0

    // --- Activation de PCINT pour PD4 (SW2) ---
    PCICR  |= (1 << PCIE2);   // active les interruptions sur PORTD
    PCMSK2 |= (1 << PCINT20); // active la broche PD4 (PCINT20)

    sei(); // active les interruptions globales

    while (1) {}
}
