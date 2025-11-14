#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#include "lib_avr.h"
#include "isr.h"

void uart_print_uint16(uint16_t value)
{
    char digits[5];
    uint8_t i = 0;

    // Cas particulier : valeur = 0
    if (value == 0) {
        uart_tx('0');
        return;
    }

    // Extraction des chiffres (dans l’ordre inverse)
    while (value > 0 && i < 5) {
        digits[i] = (value % 10) + '0';
        value /= 10;
        i++;
    }

    // Envoi des chiffres dans le bon ordre
    while (i > 0) {
        i--;
        uart_tx(digits[i]);
    }
}

ISR_TC1_COMPARE_MATCH_A {

    uint16_t value = 0;

    value = adc_read(0);
    uart_print_uint16(value);
    uart_tx(',');

    value = adc_read(1);
    uart_print_uint16(value);
    uart_tx(',');

    value = adc_read(2);
    uart_print_uint16(value);
    uart_tx('\n');
    uart_tx('\r');
}

int main(void)
{
    uart_init();
    adc_init();

    // Page 141 -- Table 16-4 | Mode = 4 
    // Page 143 -- Table 16-5 | clkI/O/64 (From prescaler)
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);

    // OCIE1A: Timer/Counter1, Output Compare A Match Interrupt Enable | Page 145
	TIMSK1 = (1 << OCIE1A);

    // Output Compare Registers | Page 121
    // Init limit high to have 5 changes in 1 second (0.20ms)
	OCR1A = (F_CPU / (64 * 50)) - 1; // = 4999

    sei(); // active les interruptions globales | Page 20

    while (1) {}
}