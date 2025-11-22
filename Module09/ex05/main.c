#include "lib_avr.h"
#include <util/delay.h>

#define PCA9555PW_ADDR 0x20 // Device Address
#define PCA9555PW_ADDR 0x20 // Device Address

#define CONFIG_REG_0   0x06
#define INPUT_PORT_0   0x00
#define OUTPUT_PORT_0  0x02

#define CONFIG_REG_1   0x07
#define OUTPUT_PORT_1  0x03

# define ZERO  0b00111111
# define ONE   0b00000110
# define TWO   0b01011011
# define THREE 0b01001111
# define FOUR  0b01100110
# define FIVE  0b01101101
# define SIX   0b01111101
# define SEVEN 0b00000111
# define EIGHT 0b01111111
# define NINE  0b01101111

static void pca95555pw_write(uint8_t IO_register, uint8_t data)
{
    i2c_start();

    // p.7 |  Device address -> [0|1|0|0|A0|A1|A2|R/W] <=> addr = 0100 000 = 0x20
    // où A0:2 = configuration physique des trois interrupteurs/sitchs SW5 donc les mettre a 0 manuellement ou risque de pas pouvoir parler a la led

    i2c_write(PCA9555PW_ADDR << 1); // Device Address + mode WRITE
    i2c_write(IO_register);         // Register selection
    i2c_write(data);                // Data

    i2c_stop();

}

static uint8_t pca95555pw_read(uint8_t IO_register)
{
    uint8_t data;

    i2c_start();
    i2c_write(PCA9555PW_ADDR << 1);       // Device Address + mode WRITE
    i2c_write(IO_register);               // Register selection
    
    i2c_start();
    i2c_write((PCA9555PW_ADDR << 1) | 1); // Device Address + mode READ
    data = i2c_read_nack();               // NACK car dernier octet

    i2c_stop();

    return data;
}

static void display_digit(uint8_t position, uint8_t segments)
{
    pca95555pw_write(OUTPUT_PORT_1, 0b00000000);   // Éteindre segments
    pca95555pw_write(OUTPUT_PORT_0, position);     // Activer digit
    pca95555pw_write(OUTPUT_PORT_1, segments);     // Afficher segments
    _delay_ms(5);
}

int main(void)
{
    i2c_init();

    // IO0_7 = DP4 = CA4 & IO0_6 = DP3 = CA3 (output, bit = 0)
    pca95555pw_write(CONFIG_REG_0, 0b00000000);
    // IO1_0:7 = 7 segments + DPX  (output, bit = 0)
    pca95555pw_write(CONFIG_REG_1, 0b00000000);

    while (1)
    {
        display_digit(0b10111111, FOUR); // IO0_6 = DP3 = CA3 = "4" (output, bit = 1)
        display_digit(0b01111111, TWO);  // IO0_7 = DP4 = CA4 = "2" (output, bit = 1)
    }
}