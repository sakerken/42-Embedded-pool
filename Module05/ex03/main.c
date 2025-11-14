#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#include "lib_avr.h"
#include "isr.h"

// https://www.netquote.it/nqmain/2011/04/arduino-nano-v3-internal-temperature-sensor/
#define TOS 324.31 // Temperature Offset Stored,
#define K 1.22 // pente

void uart_print_int16(int16_t value)
{
    char buf[6];
    int i = 0, neg = 0;
    if (value < 0) { neg = 1; value = -value; }
    if (value == 0) { uart_tx('0'); return; }
    while (value > 0 && i < 6) { buf[i++] = '0' + (value % 10); value /= 10; }
    if (neg) uart_tx('-');
    while (i--) uart_tx(buf[i]);
}

float adc_to_temperature(uint16_t adc_value)
{
    return (adc_value - TOS) / K; // Page 257
}

ISR_TC1_COMPARE_MATCH_A {

    uint16_t adc_val = adc_read(8); // internal temperature ADC8 channel | Page 256
    float temp = adc_to_temperature(adc_val);
    int16_t temp_int = (int16_t)temp;

    uart_print_int16(temp_int);
    uart_printstr("\r\n");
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
