#include <avr/io.h>
#include <util/delay.h>
#include "main.h"

void uart_init(void)
{
    // Configure le baud rate
    UBRR0H = BAUDRATE_PRES >> 8;
    UBRR0L = BAUDRATE_PRES;
    // Active la transmission (TX) et la reception (RX)
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
    // Configure le format : 8 bits de données, 1 stop, pas de parité
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

char uart_rx(void)
{
    while (!(UCSR0A & (1 << RXC0))) ; /* Wait for data to be received */
    return UDR0; /* Get and return received data from buffer */
}

void toggle_white()
{
    DDRD |= (1 << PD3) | (1 << PD5) | (1 << PD6); 
    for (int i = 0; i < 3; i++)
    {
        PORTD |= (1 << PD3) | (1 << PD5) | (1 << PD6); // led White on
        _delay_ms(200);
        PORTD &= ~((1 << PD3) | (1 << PD5) | (1 << PD6)); // led White off
        _delay_ms(200);
    }

}

void light_succes(void)
{
    toggle_white();
    PORTD |= (1 << PD6); // on led green
}

void light_failure(void)
{
    toggle_white();
    PORTD |= (1 << PD5); // on led red
}

void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0))) ; /* Wait for empty transmit buffer */
    UDR0 = c; /* Put data into buffer, sends the data */
}

void uart_printstr(const char* str)
{
    while (*str)
        uart_tx(*str++);
}

int ft_strcmp(const char *s1, const char *s2)
{
    while (*s1 || *s2)
    {
        if (*s1 != *s2)
            return (*s1 - *s2);
        s1++;
        s2++;
    }
    return 0;
}

void ft_clear(Data *d)
{
    for (uint16_t i = 0; i < MAX_INPUT_LENGTH; i++)
    {
        d->credential.user[i] = '\0';
        d->credential.pass[i] = '\0';
    }
    d->credential.index = 0;
}

int add_char(Data *d, char c)
{
    char *buf = (d->step == 1) ? d->credential.user : d->credential.pass;

    if (d->credential.index >= MAX_INPUT_LENGTH - 1)
    {
        uart_printstr("\r\nInput too long! Please try again.\r\n\r\n");
        uart_printstr(MSG_LOGIN);
        ft_clear(d);
        d->step = 1;
        return 0;
    }

    buf[d->credential.index] = c;
    buf[d->credential.index + 1] = '\0';
    d->credential.index++;

    return 1;
}

void remove_char(Data *d)
{
    if (d->credential.index > 0)
    {
        d->credential.index--;
        char *buf = (d->step == 1) ? d->credential.user : d->credential.pass;
        buf[d->credential.index] = '\0';

        // Efface à l’écran : retour arrière + espace + retour arrière
        uart_printstr("\b \b");
    }
}

void display_char(Data *d, char c)
{
    if (c == '\r' || c == '\n')
        return;
    if (d->step == 1)
        uart_tx(c);
    else if (d->step == 2)
        uart_tx('*');
}

uint8_t login(Data *d)
{
    return (ft_strcmp(d->credential.user, USERNAME) == 0 &&
            ft_strcmp(d->credential.pass, PASSWORD) == 0);
}

int main(void)
{
    Data data = {0};

    uart_init();
    _delay_ms(100);
    uart_printstr(MSG_LOGIN);

    data.step = 1;

    while (1)
    {
        char c = uart_rx(); 

        if (c == 127)
        {
            remove_char(&data);
            continue;
        }

        display_char(&data, c);

        if (c != '\n' && c != '\r')
            add_char(&data, c);

        if (c == '\r' || c == '\n')
        {
            if (data.step == 1)
            {
                data.step = 2;
                data.credential.index = 0;
                for (uint8_t i = 0; i < MAX_INPUT_LENGTH; i++)
                    data.credential.pass[i] = '\0';
                uart_printstr(MSG_PASS);
            }
            else if (data.step == 2)
            {
                if (login(&data))
                {
                    light_succes();
                    uart_printstr(MSG_OK);
                    data.step = 3;
                }
                else
                {
                    light_failure();
                    uart_printstr(MSG_ERR);
                    uart_printstr(MSG_LOGIN);
                    ft_clear(&data);
                    data.step = 1;
                }
            }
        }
    }
    return 0;
}
