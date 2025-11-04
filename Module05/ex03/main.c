#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#define UART_BAUDRATE 115200UL
#define BAUDRATE_PRES (F_CPU / (16UL * UART_BAUDRATE))

#define DEFAULT_OFFSET 335.2
#define GAIN 1.06154

void uart_init(void)
{
    UBRR0H = BAUDRATE_PRES >> 8;
    UBRR0L = BAUDRATE_PRES;
    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = c;
}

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

void uart_printstr(const char *s) { while (*s) uart_tx(*s++); }

void adc_init(void)
{
    PRR &= ~(1 << PRADC);
    // Enable ADC + prescaler /128
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
    // Internal 1.1V ref, Temperature sensor channel ADC8 (MUX[3:0]=1000)
    ADMUX = (1 << REFS1) | (1 << REFS0) | (1 << MUX3);
    ADMUX &= ~(1 << ADLAR);
}

uint16_t adc_read(void)
{
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));
    return ADC;
}

float adc_to_temperature(uint16_t adc_value)
{
    return (adc_value - DEFAULT_OFFSET) / GAIN;
}

ISR(TIMER1_COMPA_vect)
{
    uint16_t adc_val = adc_read();
    float temp = adc_to_temperature(adc_val);
    int16_t temp_int = (int16_t)temp;

    uart_print_int16(temp_int);
    uart_printstr("\r\n");
}

int main(void)
{
    uart_init();
    adc_init();

    // Timer1 : mode CTC, prescaler 64
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);
    TIMSK1 = (1 << OCIE1A);
    OCR1A = (F_CPU / (64 * 50)) - 1; // toutes les 20 ms
    sei();

    while (1) _delay_ms(20);
}
