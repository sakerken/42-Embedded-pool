#include "lib_avr.h"

/* ========================================================= */
/*                      HEX UTILITIES                        */
/* ========================================================= */

uint8_t hex_digit(char c)
{
    if (c >= '0' && c <= '9')
        return (c - '0');
    if (c >= 'A' && c <= 'F')
        return (c - 'A' + 10);
    if (c >= 'a' && c <= 'f')
        return (c - 'a' + 10);
    return (0);
}

uint16_t hex_to_u16(const char *s)
{
    return (hex_digit(s[0]) << 12)
         | (hex_digit(s[1]) << 8)
         | (hex_digit(s[2]) << 4)
         | hex_digit(s[3]);
}

uint8_t hex_to_u8(const char *s)
{
    return (hex_digit(s[0]) << 4) | hex_digit(s[1]);
}

/* ========================================================= */
/*                        UART INPUT                         */
/* ========================================================= */

void uart_readword(char *buf)
{
    char    c;
    uint8_t i = 0;

    buf[0] = 0;

    /* Skip blancs initiaux */
    while (1)
    {
        c = uart_rx();
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n')
            break;
    }

    while (1)
    {
        /* Fin de mot : espace ou fin de ligne */
        if (c == ' ' || c == '\t')
        {
            uart_tx(c);
            buf[i] = 0;
            return;
        }
        if (c == '\r' || c == '\n')
        {
            uart_printstr("\r\n");
            buf[i] = 0;
            return;
        }

        /* Backspace */
        if ((c == '\b' || c == 127) && i > 0)
        {
            i--;
            uart_printstr("\b \b");
        }
        /* Caractère normal (imprimable) */
        else if (c >= 32 && c <= 126)
        {
            if (i < 15)      // sécurité taille cmd[16]
            {
                buf[i++] = c;
                uart_tx(c);
            }
        }

        buf[i] = 0;
        c = uart_rx();
    }
}

void uart_read_quoted(char *buf, uint8_t max)
{
    char    c;
    uint8_t i = 0;

    buf[0] = 0;

    /* Attendre le premier " */
    do {
        c = uart_rx();
        if (c == 32)
            uart_tx(c);
    } while (c != '"');
    uart_tx('"');

    while (1)
    {
        c = uart_rx();

        /* Fin de la chaîne : deuxième " */
        if (c == '"')
        {
            buf[i] = 0;
            uart_tx('"');
            return;
        }

        /* Backspace */
        if ((c == '\b' || c == 127))
        {
            if (i > 0)
            {
                i--;
                uart_printstr("\b \b");
            }
            continue;
        }

        /* (Optionnel) Si l'utilisateur fait ENTER avant le guillemet, on ferme quand même proprement */
        if (c == '\r' || c == '\n')
        {
            buf[i] = 0;
            return;
        }

        /* Caractère normal */
        if (c >= 32 && c <= 126)
        {
            if (i < max - 1)
            {
                buf[i++] = c;
                uart_tx(c);
            }
        }
    }
}

/* ========================================================= */
/*                     EEPROM OPERATIONS                     */
/* ========================================================= */

void EEPROM_write_if_needed(uint16_t addr, uint8_t value)
{
    if (EEPROM_read(addr) != value)
        EEPROM_write(addr, value);
}

/* ========================================================= */
/*                   HEXDUMP -C (ex02 PRINT)                 */
/* ========================================================= */

void EEPROM_hexdump(void)
{
    uint16_t addr = 0;

    while (addr < 1024)
    {
        /* Offset (7 hex digits + 2 spaces) */
        uart_print_hex((addr >> 8) & 0xFF);
        uart_print_hex(addr & 0xFF);
        uart_printstr("  ");

        uint8_t line[16];
        for (uint8_t i = 0; i < 16; i++)
            line[i] = EEPROM_read(addr + i);

        /* Hex dump : 8 octets + espace + 8 octets */
        for (uint8_t i = 0; i < 16; i++)
        {
            uart_print_hex(line[i]);
            uart_printstr(" ");
            if (i == 7)     // espace supplémentaire au milieu
                uart_printstr(" ");
        }

        /* ASCII zone */
        uart_printstr("|");
        for (uint8_t i = 0; i < 16; i++)
        {
            char c = line[i];
            if (c >= 32 && c <= 126)
                uart_tx(c);
            else
                uart_tx('.');
        }
        uart_printstr("|\r\n");

        addr += 16;
    }
}


/* ========================================================= */
/*                          UTILS                            */
/* ========================================================= */

uint8_t ft_strlen(const char *s)
{
    uint8_t i = 0;
    while (s[i])
        i++;
    return i;
}

int ft_strcmp(const char *a, const char *b)
{
    uint8_t i = 0;

    while (a[i] && b[i])
    {
        if (a[i] != b[i])
            return (a[i] - b[i]);
        i++;
    }
    return (a[i] - b[i]);
}

/* ========================================================= */
/*                       KEY / VALUE DB                       */
/* ========================================================= */

int find_kv(const char *key, uint16_t *addr_out)
{
    uint16_t addr = 0;
    uint8_t magic, klen, vlen;
    char tmp[40];

    while (addr < 1024)
    {
        magic = EEPROM_read(addr);
        if (magic != 0x7F)
        {
            addr++;
            continue;
        }

        klen = EEPROM_read(addr + 1);
        vlen = EEPROM_read(addr + 2);

        for (uint8_t i = 0; i < klen; i++)
            tmp[i] = EEPROM_read(addr + 3 + i);
        tmp[klen] = 0;

        if (ft_strcmp(tmp, key) == 0)
        {
            *addr_out = addr;
            return 0;
        }

        addr += 3 + klen + vlen;
    }

    return -1;
}

int read_kv(const char *key, char *value_out)
{
    uint16_t addr;

    if (find_kv(key, &addr) < 0)
        return -1;

    uint8_t klen = EEPROM_read(addr + 1);
    uint8_t vlen = EEPROM_read(addr + 2);

    for (uint8_t i = 0; i < vlen; i++)
        value_out[i] = EEPROM_read(addr + 3 + klen + i);

    value_out[vlen] = 0;
    return 0;
}

int write_kv(const char *key, const char *value)
{
    uint16_t addr = 0;
    uint16_t existing;

    if (find_kv(key, &existing) == 0)
        return 1; // already exists

    uint8_t klen = ft_strlen(key);
    uint8_t vlen = ft_strlen(value);
    uint16_t need = 3 + klen + vlen;

    while (addr < 1024)
    {
        if (EEPROM_read(addr) != 0x7F)
            break;
        uint8_t k = EEPROM_read(addr + 1);
        uint8_t v = EEPROM_read(addr + 2);
        addr += 3 + k + v;
    }

    if (addr + need >= 1024)
        return -2;

    EEPROM_write_if_needed(addr, 0x7F);
    EEPROM_write_if_needed(addr + 1, klen);
    EEPROM_write_if_needed(addr + 2, vlen);

    for (uint8_t i = 0; i < klen; i++)
        EEPROM_write_if_needed(addr + 3 + i, key[i]);

    for (uint8_t i = 0; i < vlen; i++)
        EEPROM_write_if_needed(addr + 3 + klen + i, value[i]);

    return addr;
}

int forget_kv(const char *key)
{
    uint16_t addr;
    if (find_kv(key, &addr) < 0)
        return -1;

    EEPROM_write_if_needed(addr, 0x00);
    return 0;
}

/* ========================================================= */
/*                           MAIN                             */
/* ========================================================= */

int main(void)
{
    uart_init();

    char cmd[16];
    char key[40];
    char value[40];
    char out[40];

    while (1)
    {
        uart_printstr("> ");
        uart_readword(cmd);

        /* READ */
        if (ft_strcmp(cmd, "READ") == 0)
        {
            uart_read_quoted(key, 32);
            uart_printstr("\r\n");
            if (key[0] == 0) continue;

            if (read_kv(key, out) == 0)
            {
                uart_printstr("\"");
                uart_printstr(out);
                uart_printstr("\"\r\n");
            }
            else
                uart_printstr("empty\r\n");
        }

        /* WRITE */
        else if (ft_strcmp(cmd, "WRITE") == 0)
        {
            uart_read_quoted(key, 32);
            if (key[0] == 0) { uart_printstr("\r\n"); continue; }
            uart_read_quoted(value, 32);
            uart_printstr("\r\n");
            if (value[0] == 0) continue;

            int r = write_kv(key, value);

            if (r == 1) uart_printstr("already exists\r\n");
            else if (r == -2) uart_printstr("no space left\r\n");
            else uart_printstr("done\r\n");
        }

        /* FORGET */
        else if (ft_strcmp(cmd, "FORGET") == 0)
        {
            uart_read_quoted(key, 32);
            uart_printstr("\r\n");
            if (key[0] == 0) continue;
            if (forget_kv(key) == 0) uart_printstr("done\r\n");
            else uart_printstr("not found\r\n");
        }

        /* PRINT */
        else if (ft_strcmp(cmd, "PRINT") == 0)
        {
            uart_printstr("\r\n");
            EEPROM_hexdump();
        }
    }
}
