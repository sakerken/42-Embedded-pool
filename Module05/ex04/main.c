#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#define UART_BAUDRATE 115200UL
#define BAUDRATE_PRES (F_CPU / (16UL * UART_BAUDRATE))

// ---------- UART (option debug) ----------
static inline void uart_init(void) {
    UBRR0H = BAUDRATE_PRES >> 8;
    UBRR0L = BAUDRATE_PRES;
    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}
static inline void uart_tx(char c){ while(!(UCSR0A & (1<<UDRE0))); UDR0=c; }
static inline void uart_print_uint8(uint8_t v){
    char d[3]; uint8_t i=0; if(!v){uart_tx('0');uart_tx('\r');uart_tx('\n');return;}
    while(v && i<3){ d[i++]='0'+(v%10); v/=10; }
    while(i) uart_tx(d[--i]); uart_tx('\r'); uart_tx('\n');
}

// ---------- ADC : 8 bits (ADLAR=1), ref AVCC ----------
static inline void adc_init(void){
    PRR &= ~(1<<PRADC);
    ADCSRA = (1<<ADEN)|(1<<ADPS2)|(1<<ADPS1)|(1<<ADPS0); // /128
    ADMUX  = (1<<ADLAR)|(1<<REFS0); // ADLAR=1 -> lecture ADCH (8 bits)
}
static inline uint8_t adc_read8(uint8_t channel){
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
    _delay_us(10);
    ADCSRA |= (1<<ADSC);
    while(ADCSRA & (1<<ADSC));
    return ADCH; // 8 bits
}

// ---------- PWM RGB : PD6=OC0A (R), PD5=OC0B (G), PD3=OC2B (B) ----------
static inline void init_rgb(void){
    DDRD |= (1<<PD3)|(1<<PD5)|(1<<PD6);

    // Timer0 : Fast PWM, non-inverting sur OC0A et OC0B, prescaler /64
    TCCR0A = (1<<COM0A1)|(1<<COM0B1)|(1<<WGM01)|(1<<WGM00);
    TCCR0B = (1<<CS01)|(1<<CS00);

    // Timer2 : Fast PWM, non-inverting sur OC2B, prescaler /64
    TCCR2A = (1<<COM2B1)|(1<<WGM21)|(1<<WGM20);
    TCCR2B = (1<<CS22);
}

set_rgb(uint8_t r, uint8_t g, uint8_t b) {
    OCR0B = r;  // Rouge (PD5)
    OCR0A = g;  // Vert  (PD6)
    OCR2B = b;  // Bleu  (PD3)
}


// ---------- Dégradé arc-en-ciel ----------
static inline void wheel(uint8_t pos){
    pos = 255 - pos;
    if (pos < 85) {
        set_rgb(255 - pos * 3, 0, pos * 3);
    } else if (pos < 170) {
        pos -= 85;
        set_rgb(0, pos * 3, 255 - pos * 3);
    } else {
        pos -= 170;
        set_rgb(pos * 3, 255 - pos * 3, 0);
    }
}

// ---------- Jauge LEDs discrètes (0%,25%,50%,75%,100%) ----------
static inline void digital_gauge(uint8_t value) {
    PORTB = 0;
    // Convertit 0–255 → 0–100 %
    uint8_t percent = (uint16_t)value * 100 / 255;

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

// ---------- Interruption toutes les 20 ms ----------
ISR(TIMER1_COMPA_vect){
    uint8_t value = adc_read8(0); // Potentiomètre sur ADC0 (0–255)
    wheel(value);                 // Met à jour la couleur RGB
    digital_gauge(value);         // Met à jour les LEDs de jauge
    // uart_print_uint8(value);   // Debug optionnel
}

// ---------- Programme principal ----------
int main(void){
    uart_init();
    adc_init();
    init_rgb();

    // Configure les LEDs de la jauge en sortie
    DDRB |= (1<<PB0)|(1<<PB1)|(1<<PB2)|(1<<PB4);

    // Timer1 : mode CTC, prescaler 64, période 20 ms
    TCCR1B = (1<<WGM12)|(1<<CS11)|(1<<CS10);
    TIMSK1 = (1<<OCIE1A);
    OCR1A  = (F_CPU / (64 * 50)) - 1;

    sei();
    // Test de correspondance des couleurs


    while(1){
        _delay_ms(20);
    }
}
