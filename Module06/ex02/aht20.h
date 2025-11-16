#ifndef AHT20
#define AHT20

#define AHT20_ADDR 0x38
#define AHT20_WRITE (AHT20_ADDR << 1)      // 0x70
#define AHT20_READ ((AHT20_ADDR << 1) | 1) // 0x71

typedef struct s_aht20_data
{
    uint8_t  status;
    uint8_t  hum1;
    uint8_t  hum2;
    uint8_t  hum3;
    uint8_t  temp1;
    uint8_t  temp2;
    uint8_t  crc;

    uint32_t raw_hum;
    uint32_t raw_temp;

    float humidity;     // %RH
    float temperature;  // °C

    float last_temp[3];
    float last_hum[3];
    uint8_t index;
    uint8_t count;
}   t_aht20_data;


void AHT20_init(void);

void AHT20_tm(void);

void AHT20_read(t_aht20_data *d);

void AHT20_hum(t_aht20_data *d);

void AHT20_temp(t_aht20_data *d);

void print_aht20(t_aht20_data *d);

void update_average(t_aht20_data *d);

#endif