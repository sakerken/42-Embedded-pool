#include <avr/io.h>
#include <util/delay.h>

void init_rgb()
{
    // ROUGE = PD5(OC0B), VERT = PD6(OC0A), BLEU = PD3(OC2B)
    DDRD |= (1 << PD3) | (1 << PD5) | (1 << PD6);

    // Timer0 : PWM pour ROUGE (OC0B) et VERT (OC0A)
    TCCR0A = (1 << COM0A1) | (1 << COM0B1) | (1 << WGM00) | (1 << WGM01);
    TCCR0B = (1 << CS01); // prescaler 8

    // Timer2 : PWM pour BLEU (OC2B)
    TCCR2A = (1 << COM2B1) | (1 << WGM20) | (1 << WGM21);
    TCCR2B = (1 << CS21); // prescaler 8
}


void set_rgb(uint8_t r, uint8_t g, uint8_t b) // modify le duty cycle de chaque couleur 
{
    OCR0B = r;
    OCR0A = g;
    OCR2B = b;
}

void wheel(uint8_t pos)
{
    pos = 255 - pos;
    if (pos < 85) {
        set_rgb(255 - pos * 3, 0, pos * 3);
    } else if (pos < 170) {
        pos = pos - 85;
        set_rgb(0, pos * 3, 255 - pos * 3);
    } else {
        pos = pos - 170;
        set_rgb(pos * 3, 255 - pos * 3, 0);
    }
}

int main(void)
{
    init_rgb();

    while (1)
    {
        for (uint16_t i = 0; i < 256; i++)
        {
            wheel(i);
            _delay_ms(10);
        }
    }
}
