#include "lib_avr.h"

/* ========================================================= */
/*                      HEX UTILITIES                        */
/* ========================================================= */

uint8_t	hex_digit(char c)
{
	if (c >= '0' && c <= '9')
		return (c - '0');
	if (c >= 'A' && c <= 'F')
		return (c - 'A' + 10);
	if (c >= 'a' && c <= 'f')
		return (c - 'a' + 10);
	return (0);
}

uint16_t	hex_to_u16(const char *s)
{
	return (hex_digit(s[0]) << 12) | (hex_digit(s[1]) << 8) | (hex_digit(s[2]) << 4) | hex_digit(s[3]);
}

uint8_t	hex_to_u8(const char *s)
{
	return (hex_digit(s[0]) << 4) | hex_digit(s[1]);
}

/* ========================================================= */
/*                        UART INPUT                         */
/* ========================================================= */

char *uart_read_addr(char *addr)
{
    char buffer[8];
    int  idx;
    char c;
    char x;
    uint16_t a;

    int address_ok = 0;

    while (!address_ok)
    {
        uart_printstr("Address [0000–03FF]: ");
        idx = 0;

        while (1)
        {
            c = uart_rx();

            /* ----- backspace ------ */
            if (c == '\b' || c == 127)
            {
                if (idx > 0)
                {
                    idx--;
                    uart_printstr("\b \b");
                }
                continue;
            }

            /* ----- ENTER -> tentative validation ----- */
            if (c == '\r' || c == '\n')
            {
                buffer[idx] = 0;
                uart_printstr("\r\n");

                if (idx != 4)
                {
                    uart_printstr("Invalid: must be 4 hex digits.\r\n");
                    break; // on laisse la boucle externe recommencer
                }

                /* Vérification hex */
                int valid = 1;
                for (int i = 0; i < 4; i++)
                {
                    x = buffer[i];
                    if (!((x >= '0' && x <= '9') ||
                          (x >= 'A' && x <= 'F') ||
                          (x >= 'a' && x <= 'f')))
                    {
                        valid = 0;
                        break;
                    }
                }

                if (!valid)
                {
                    uart_printstr("Invalid: only 0-9 A-F allowed.\r\n");
                    break;
                }

                /* conversion */
                a = hex_to_u16(buffer);
                if (a > 0x03FF)
                {
                    uart_printstr("Invalid: out of range (0000–03FF).\r\n");
                    break;
                }

                /* ADRESSE VALIDÉE */
                for (int i = 0; i < 4; i++)
                    addr[i] = buffer[i];
                addr[4] = 0;
                return (addr); // sortir lecture adresse
            }

            /* ----- Accept Hex ----- */
            if (idx < 4 &&
                ((c >= '0' && c <= '9') ||
                 (c >= 'A' && c <= 'F') ||
                 (c >= 'a' && c <= 'f')))
            {
                buffer[idx++] = c;
                uart_tx(c);
            }
        }
    }
}

char *uart_read_val(char *val)
{
    char buffer[8];
    int  idx;
    char c;
    char x;
    int value_ok = 0;

    while (!value_ok)
    {
        uart_printstr("Value   [00–FF]: ");
        idx = 0;

        while (1)
        {
            c = uart_rx();

            /* ----- backspace ----- */
            if (c == '\b' || c == 127)
            {
                if (idx > 0)
                {
                    idx--;
                    uart_printstr("\b \b");
                }
                continue;
            }

            /* ----- ENTER -> validation ----- */
            if (c == '\r' || c == '\n')
            {
                buffer[idx] = 0;
                uart_printstr("\r\n");

                if (idx != 2)
                {
                    uart_printstr("Invalid: must be 2 hex digits.\r\n");
                    break;
                }

                /* validation hex */
                int valid = 1;
                for (int i = 0; i < 2; i++)
                {
                    x = buffer[i];
                    if (!((x >= '0' && x <= '9') ||
                          (x >= 'A' && x <= 'F') ||
                          (x >= 'a' && x <= 'f')))
                    {
                        valid = 0;
                        break;
                    }
                }

                if (!valid)
                {
                    uart_printstr("Invalid: only 0-9 A-F allowed.\r\n");
                    break;
                }

                /* VALUE VALIDÉE */
                val[0] = buffer[0];
                val[1] = buffer[1];
                val[2] = 0;

                return (val);
            }

            /* ----- Accept Hex ----- */
            if (idx < 2 &&
                ((c >= '0' && c <= '9') ||
                 (c >= 'A' && c <= 'F') ||
                 (c >= 'a' && c <= 'f')))
            {
                buffer[idx++] = c;
                uart_tx(c);
            }
        }
    }
}


/* ========================================================= */
/*                     EEPROM OPERATIONS                     */
/* ========================================================= */

int16_t EEPROM_write_if_needed(uint16_t addr, uint8_t value)
{
    if (EEPROM_read(addr) != value)
    {
        EEPROM_write(addr, value);
        return addr;       // highlight cette adresse
    }
    return -1;             // rien écrit → pas de highlight
}


/* Print avec highlight en rouge */
void EEPROM_print_highlight(uint16_t highlight)
{
    for (uint16_t base = 0; base < 1024; base += 16)
    {
        print_addr(base);

        for (uint8_t i = 0; i < 16; i += 2)
        {
            uint16_t a1 = base + i;
            uint16_t a2 = base + i + 1;

            uint8_t b1 = EEPROM_read(a1);
            uint8_t b2 = EEPROM_read(a2);

            /* --- octet 1 --- */
            if (a1 == highlight)
                uart_printstr("\033[31m"); // rouge
            uart_print_hex(b1);
            if (a1 == highlight)
                uart_printstr("\033[0m");

            /* --- octet 2 --- */
            if (a2 == highlight)
                uart_printstr("\033[31m");
            uart_print_hex(b2);
            if (a2 == highlight)
                uart_printstr("\033[0m");

            uart_printstr(" ");
        }

        uart_printstr("\r\n");
    }
    uart_printstr("\r\n");
}


/* ========================================================= */
/*                          MAIN                              */
/* ========================================================= */

int	main(void)
{
	char		addr_str[5];
	char		val_str[3];
	uint16_t	addr;
	uint8_t		value;
    int16_t     changed;


	uart_init();
	while (1)
	{
		addr = hex_to_u16(uart_read_addr(addr_str));
		value = hex_to_u8(uart_read_val(val_str));
		changed = EEPROM_write_if_needed(addr, value);
        EEPROM_print_highlight(changed);
	}
	return (0);
}
