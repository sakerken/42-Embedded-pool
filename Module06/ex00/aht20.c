#include "lib_avr.h"
#include <util/twi.h>
#include "aht20.h"

// https://files.seeedstudio.com/wiki/Grove-AHT20_I2C_Industrial_Grade_Temperature_and_Humidity_Sensor/AHT20-datasheet-2020-4-16.pdf


/*Page 8 | 5.4 Sensor reading process*/
void	AHT20_init(void)
{
	uint8_t	status;

    i2c_start();
	i2c_write(AHT20_WRITE);
}
