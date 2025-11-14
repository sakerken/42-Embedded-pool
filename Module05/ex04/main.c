// #include "isr.h"
#include "lib_avr.h"
#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/delay.h>

void init_rgb()
{
    // ROUGE = PD5(OC0B), VERT = PD6(OC0A), BLEU = PD3(OC2B)
    DDRD |= (1 << PD3) | (1 << PD5) | (1 << PD6);

    // Timer0 : ROUGE (OC0B) et VERT (OC0A)
    TCCR0A |= (1 << WGM00) | (1 << WGM01); // Fast PWM, TOP = 0xFF = 255 | Page 115 / Tabe 15-8 
    TCCR0A |= (1 << COM0A1) | (1 << COM0B1); // Set OC0A & OC0B on Compare Match | Page 113 / Table 15-2 
    TCCR0B |= (1 << CS01); // clkI/O/8 (From prescaler) | Page 117 / Table 15-9 

    // Timer2 : PWM pour BLEU (OC2B)
    TCCR2A |= (1 << WGM20) | (1 << WGM21); // Fast PWM, TOP = 0xFF = 255 | Page 115 / Table 15-8 
    TCCR2A |= (1 << COM2B1); // Set OC2B on Compare Match | Page 164 / table 18-7
    TCCR2B |= (1 << CS21); // clkT2S/8 (From prescaler) | Page 165 / table 18-9
}

void	set_rgb(uint8_t r, uint8_t g, uint8_t b)
{
	OCR0B = r; // Rouge (PD5)
	OCR0A = g; // Vert  (PD6)
	OCR2B = b; // Bleu  (PD3)
}

void	wheel(uint8_t pos)
{
	pos = 255 - pos;
	if (pos < 85)
	{
		set_rgb(255 - pos * 3, 0, pos * 3);
	}
	else if (pos < 170)
	{
		pos -= 85;
		set_rgb(0, pos * 3, 255 - pos * 3);
	}
	else
	{
		pos -= 170;
		set_rgb(pos * 3, 255 - pos * 3, 0);
	}
}

void	digital_gauge(uint8_t value)
{
	uint8_t	percent;

	PORTB = 0;
	// Convertit 0–255 → 0–100 %
	percent = (uint16_t)value * 100 / 255;
	// Allume les LEDs selon le pourcentage
	if (percent == 100)
		PORTB |= (1 << PB4);
	if (percent >= 75)
		PORTB |= (1 << PB2);
	if (percent >= 50)
		PORTB |= (1 << PB1);
	if (percent >= 25)
		PORTB |= (1 << PB0);
}

int	main(void)
{
	uart_init();
	adc_init();
	init_rgb();

	DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB4);
	while (1)
	{
		uint8_t value = adc_read(0); // Potentiomètre sur ADC0 (0–255)
		wheel(value);
		digital_gauge(value);
	}
}
