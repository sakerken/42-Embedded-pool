#include "lib_avr.h"
#include "aht20.h"
#include <stdlib.h>

// https://files.seeedstudio.com/wiki/Grove-AHT20_I2C_Industrial_Grade_Temperature_and_Humidity_Sensor/AHT20-datasheet-2020-4-16.pdf


/*Page 8 | 5.4 Sensor reading process*/
void	AHT20_init(void)
{
	uint8_t	status;

	_delay_ms(40); // Wait 40ms after power-on

    i2c_start();
	i2c_write(AHT20_WRITE);
	i2c_write(0x71);

    i2c_start();
	i2c_write(AHT20_READ); 
	status = i2c_read_nack();
	i2c_stop();

	if (!(status & 0x08))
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

void AHT20_read(t_aht20_data *d)
{
    _delay_ms(80);  

    i2c_start();
    i2c_write(AHT20_READ);

	d->status = i2c_read_ack();
    d->hum1   = i2c_read_ack();
    d->hum2   = i2c_read_ack();
    d->hum3   = i2c_read_ack();
    d->temp1  = i2c_read_ack();
    d->temp2  = i2c_read_ack();
    d->crc    = i2c_read_nack();

	i2c_stop();

	AHT20_temp(d);
	AHT20_hum(d);

	update_average(d);
    print_aht20(d);
}

void AHT20_temp(t_aht20_data *d)
{
	d->raw_temp  = ((uint32_t)(d->hum3 & 0x0F) << 16);
	d->raw_temp |= ((uint32_t)d->temp1 << 8);
	d->raw_temp |= ((uint32_t)d->temp2);
	
    /*Page 9 | 6.2 Temperature transformation*/
	d->temperature = ((float)d->raw_temp / 1048576.0f) * 200.0f - 50.0f; // T(°C) = (T * 200) / 2^20 - 50
}

void AHT20_hum(t_aht20_data *d)
{
	d->raw_hum  = ((uint32_t)d->hum1 << 12);
	d->raw_hum |= ((uint32_t)d->hum2 << 4);
	d->raw_hum |= ((uint32_t)d->hum3 >> 4);

	/*Page 9 | 6.1 Relative humidity transformation*/
	d->humidity = ((float)d->raw_hum / 1048576.0f) * 100.0f; // RH[%] = (RH * 100) / 2^20
}

float round_1_decimal(float x)
{
    return (float)((int)(x * 10 + 0.5f)) / 10.0f;
}

void update_average(t_aht20_data *d)
{
    d->last_temp[d->index] = d->temperature;
    d->last_hum[d->index]  = d->humidity;

    d->index = (d->index + 1) % 3;

	if (d->count < 3)
	    d->count++;

    float sumt = d->last_temp[0] + d->last_temp[1] + d->last_temp[2];
    float sumh = d->last_hum[0]  + d->last_hum[1]  + d->last_hum[2];

    d->temperature = sumt / 3.0f;
    d->humidity    = sumh / 3.0f;
	
}

void print_aht20(t_aht20_data *d)
{
	if (d->count < 3)
	{
		uart_printstr("Not enough data\r\n");
		return ;
	}
    char buf[10];

    float t = round_1_decimal(d->temperature);
    float h = round_1_decimal(d->humidity);

    uart_printstr("Temperature: ");
    /*Page 2 | Sensor Performance | Relative Temperature*/
    dtostrf(t, 0, 1, buf); // accuracy ±0.3℃
    uart_printstr(buf);
    uart_printstr("C, ");

    uart_printstr("Humidity: ");
    /*Page 2 | Sensor Performance | Relative Humidity*/
    dtostrf(h, 0, 0, buf); // accuracy ±2%
    uart_printstr(buf);
    uart_printstr("%\r\n");
}
