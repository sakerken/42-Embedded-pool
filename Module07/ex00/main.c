#include "lib_avr.h"

int	main(void)
{
    uart_init();
    EEPROM_print();
}