#include <avr/io.h>
#include <util/delay.h>

#define UART_BAUDRATE 115200UL
#define UBRR_VALUE (((F_CPU) + 8UL * (UART_BAUDRATE)) / (16UL * (UART_BAUDRATE)) -1UL) // cat /usr/lib/avr/include/util/setbaud.h

char input[8];
uint8_t idx = 0;

void uart_init(void)
{
    // Configure le baud rate | Page 185
    UBRR0H = UBRR_VALUE >> 8;
    UBRR0L = UBRR_VALUE;

    // Active la transmission (TX) et la reception (RX) | page 185
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);

    // Configure le format : 8 bits de données, 1 stop, pas de parité | page 185
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

char uart_rx(void)
{
    while (!(UCSR0A & (1 << RXC0))) ; /* Wait for data to be received  | Page 210 */ 
    return UDR0; /* Get and return received data from buffer  |  Page 210 */
}

void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0))) ; /* Wait for empty transmit buffer | Page 186 */
    UDR0 = c; /* Put data into buffer, sends the data | Page 186*/
}

void uart_printstr(const char *str)
{
    while (*str)
        uart_tx(*str++);
}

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

void set_rgb(uint8_t r, uint8_t g, uint8_t b) // modify le duty cycle de chaque couleur 
{
    OCR0B = r;
    OCR0A = g;
    OCR2B = b;
}

uint8_t hex_to_int(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return 0;
}

uint8_t parse_byte(char high, char low)
{
    return (hex_to_int(high) << 4) | hex_to_int(low); 
    // Combine deux hex : high devient les 4 bits hauts, low les 4 bits bas
}

void parse_color(char *input)
{
    if (input[0] != '#')
        return;
    
    uint8_t length = 0;
    while (input[length] != '\0')
        length++;

    if (length < 7)
        return;

    uint8_t r = parse_byte(input[1], input[2]);
    uint8_t g = parse_byte(input[3], input[4]);
    uint8_t b = parse_byte(input[5], input[6]);

    set_rgb(r, g, b);

    uart_printstr("Color set!\r\n");
}

int main(void)
{
    uart_init();
    init_rgb();
    _delay_ms(100);

    uart_printstr("\r\nUART RGB Ready! Enter color as #RRGGBB\r\n> ");

    while (1)
    {
        char c = uart_rx();

        if (c == 127)
        {
            if (idx > 0)
            {
                idx--;
                uart_printstr("\b \b"); // efface dans le terminal
            }
            continue;
        }

        if (c == '\n' || c == '\r')
        {
            input[idx] = '\0';
            uart_printstr("\r\n");
            parse_color(input);
            idx = 0;
            uart_printstr("> ");
            continue;
        }

        if (idx < sizeof(input) - 1)
        {
            input[idx++] = c;
            uart_tx(c);
        }
    }
}
