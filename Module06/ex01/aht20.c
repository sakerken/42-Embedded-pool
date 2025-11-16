#include "lib_avr.h"
#include "aht20.h"

// https://files.seeedstudio.com/wiki/Grove-AHT20_I2C_Industrial_Grade_Temperature_and_Humidity_Sensor/AHT20-datasheet-2020-4-16.pdf


/*Page 8 | 5.4 Sensor reading process*/
void	AHT20_init(void)
{
	uint8_t	status;

	_delay_ms(40); // Wait 40ms after power-on

    i2c_start();
	i2c_write(AHT20_READ);    // you can get a byte of status word by sending 0x71
	status = i2c_read_nack();
	i2c_stop();

	if (!(status & 0x08))  // check if Bit [3] of the status word is 1
	{
		i2c_start();
		i2c_write(AHT20_WRITE);
		i2c_write(0xBE);
		i2c_write(0x08);
		i2c_write(0x00);
		i2c_stop();
		_delay_ms(10);
	}
}

void AHT20_tm(void)
{
    i2c_start();
    i2c_write(AHT20_WRITE);
    i2c_write(0xAC);
    i2c_write(0x33);
    i2c_write(0x00);
    i2c_stop();
}

void AHT20_read(void)
{
    _delay_ms(80);  

    i2c_start();
    i2c_write(AHT20_READ);

    i2c_read();

    i2c_stop();
}