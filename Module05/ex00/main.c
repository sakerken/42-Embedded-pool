#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#include "lib_avr.h"

void adc_init(void)
{
    PRR &= ~(1 << PRADC);  // Désactive la réduction de puissance sur l’ADC
	ADCSRA |= (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // ADEN = active adc, ADSPn = prescaler 128
	ADMUX |= (1 << ADLAR) | (1 << REFS0) | (0 << REFS1); // ADLAR = lis ADCH seulement , REFS0 = AVCC (5V), MUX = 0 canal ADC0
}

int adc_read(int channel)
{
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F); // selctionne canal ADC0

    ADCSRA |= (1 << ADSC); // Démarre la conversion

    while (ADCSRA & (1 << ADSC)); // Attends que ADSC retombe à 0

    return ADCH;
}

void uart_print_hex(uint8_t value)
{
    const char hex_chars[] = "0123456789ABCDEF";
    
    uart_tx(hex_chars[(value >> 4) & 0x0F]);
    uart_tx(hex_chars[value & 0x0F]);
    uart_tx('\r');
    uart_tx('\n');
}

ISR(TIMER1_COMPA_vect) {

	char buf[5];

	uint8_t value = adc_read(0);
	// Convert value to hexa string
	uart_print_hex(value);

}

int main(void)
{
    uart_init();
    adc_init();
    	TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);
	// Enable Timer/Counter Compare Match A interrupt
	TIMSK1 = (1 << OCIE1A);
	// Init limit high to have 5 changes in 1 second (0.20ms)
	OCR1A = (F_CPU / (64 * 50)) - 1; // = 4999
    sei();
    while (1) {
        _delay_ms(20);
    }
}