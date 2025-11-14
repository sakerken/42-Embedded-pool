#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#include "lib_avr.h"
#include "isr.h"

void uart_print_hex(uint8_t value)
{
    const char hex_chars[] = "0123456789ABCDEF";
    
    uart_tx(hex_chars[(value >> 4) & 0x0F]);
    uart_tx(hex_chars[value & 0x0F]);
}

ISR_TC1_COMPARE_MATCH_A {

    uint8_t value = 0;

	value = adc_read(0);
	// Convert value to hexa string
	uart_print_hex(value);
    
    uart_tx(',');

    value = adc_read(1);
	// Convert value to hexa string
	uart_print_hex(value);

    uart_tx(',');

    value = adc_read(2);
	// Convert value to hexa string
	uart_print_hex(value);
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