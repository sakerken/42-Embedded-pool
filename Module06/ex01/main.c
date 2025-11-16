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
        /*Page 5 |  2.4 Temperature influence*/
        _delay_ms(2000); // p. 5 : it is recommended to measure data every 2 seconds
    }
}