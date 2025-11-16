#ifndef AHT20
#define AHT20

#define AHT20_ADDR 0x38
#define AHT20_WRITE (AHT20_ADDR << 1)      // 0x70
#define AHT20_READ ((AHT20_ADDR << 1) | 1) // 0x71


void AHT20_init(void);

void AHT20_tm(void);

void AHT20_read(void);

#endif