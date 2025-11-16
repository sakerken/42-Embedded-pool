#include "lib_avr.h"
#include <avr/io.h>

#include "aht20.h"

int main(void)
{
    uart_init();
    i2c_init();

    t_aht20_data data = {0};

    AHT20_init();

    while (1)
    {
        AHT20_tm();
        AHT20_read(&data);
        _delay_ms(1000);
    }
}