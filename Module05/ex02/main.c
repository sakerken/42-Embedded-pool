#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#define UART_BAUDRATE 115200UL
#define BAUDRATE_PRES (F_CPU / (16UL * UART_BAUDRATE))

void uart_init(void)
{
    // Configure le baud rate
    UBRR0H = BAUDRATE_PRES >> 8; // partie haute du registre 
    UBRR0L = BAUDRATE_PRES; // parie basse du registre

    // Active la transmission (TX)
    UCSR0B = (1 << TXEN0);

    // Configure le format : 8 bits de données, 1 stop, pas de parité
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_tx(char c) // transmet le char 
{
    while (!(UCSR0A & (1 << UDRE0))) ; /* Wait for empty transmit buffer */
    UDR0 = c; /* Put data into buffer, sends the data */
}

void adc_init(void)
{
    PRR &= ~(1 << PRADC);  // Désactive la réduction de puissance sur l’ADC
	ADCSRA |= (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // ADEN = active adc, ADSPn = prescaler 128
	ADMUX |= (1 << REFS0); // ADLAR = lis ADCH seulement , REFS0 = AVCC (5V), MUX = 0 canal ADC0
    ADMUX &= ~(1 << ADLAR); // ⚠️ NE PAS ALIGNER À GAUCHE → on veut les 10 bits

}

int adc_read(int channel)
{
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F); // selctionne canal ADC0

    ADCSRA |= (1 << ADSC); // Démarre la conversion

    while (ADCSRA & (1 << ADSC)); // Attends que ADSC retombe à 0

    return ADC;
}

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

ISR(TIMER1_COMPA_vect) {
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