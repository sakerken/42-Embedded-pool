#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "main.h"

Data data = {0}; // structure globale

void uart_init(void)
{
    UBRR0H = BAUDRATE_PRES >> 8;
    UBRR0L = BAUDRATE_PRES;
    UCSR0B = (1 << RXEN0) | (1 << TXEN0) | (1 << RXCIE0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_tx(char c)
{
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = c;
}

void uart_printstr(const char* str)
{
    while (*str)
        uart_tx(*str++);
}

int ft_strcmp(char *s1, char *s2)
{
    while (*s1)
    {
        if (*s1 != *s2)
            return (*s1 - *s2);
        s1++;
        s2++;
    }
    return 0;
}

int add_char(Data *d, char c)
{
    char *buf = (d->step == 1) ? d->credential.user : d->credential.pass;

    if (d->credential.index >= MAX_INPUT_LENGTH - 1)
    {
        d->display.display_err2 = 1;
        return 0;
    }

    buf[d->credential.index++] = c;
    buf[d->credential.index] = '\0';
    return 1;
}

void display_char(Data *d, char c)
{
    if (c == '\n')
        uart_printstr("\r\n");

    if (d->step == 1)
        uart_tx(c);
    else if (d->step == 2)
    {
        if (!d->display.display_2)
        {
            d->display.display_2 = 1;
            uart_printstr("password: ");
        }
        else
            uart_tx('*');
    }
}

uint8_t login(Data *d)
{
    if (ft_strcmp(d->credential.user, USERNAME) == 0 && ft_strcmp(d->credential.pass, PASSWORD) == 0)
        return 1;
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
    d->display.display_2 = 0;
    d->display.display_err = 0;
    d->display.display_err2 = 0;
}

ISR(USART_RX_vect)
{
    char c = UDR0;
    display_char(&data, c);

    if (data.step < 3)
    {
        add_char(&data, c);

        if (c == '\n' && data.step == 1)
        {
            data.step = 2;
            data.credential.index = 0;
        }
        else if (c == '\n' && data.step == 2)
        {
            if (login(&data))
            {
                uart_printstr("\r\nHello sakerken!\r\nShall we play a game?\r\n");
                data.step = 3;
                // LEDs vertes
            }
            else
            {
                uart_printstr("\r\nBad combination username/password\r\n\r\nEnter your login:\r\nusername: ");
                ft_clear(&data);
                data.step = 1;
                // LEDs rouges
            }
        }
    }
}

int main(void)
{
    uart_init();
    uart_printstr("Enter your login:\r\nusername: ");
    sei();
    while (1)
    {}
}
