#include "lib_avr.h"
#include <avr/io.h>

#include "aht20.h"

int main(void)
{
    uart_init();
    i2c_init();

    AHT20_init();

    while (1)
    {
        AHT20_tm();
        AHT20_read();
        _delay_ms(1000);
    }
}