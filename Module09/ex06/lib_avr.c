#include "lib_avr.h"

volatile uint8_t	status = 0;

/*----------------------------------------------------------------------------------*/
/*                                    UART                                          */
/*----------------------------------------------------------------------------------*/

void	uart_init(void)
{
	// Configure le baud rate | Page 185
	UBRR0H = UBRR_VALUE >> 8;
	UBRR0L = UBRR_VALUE;
	// Active la transmission (TX) et la reception (RX) | page 185
	UCSR0B = (1 << RXEN0) | (1 << TXEN0);
	// Configure le format : 8 bits de données, 1 stop, pas de parité | page 185
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

char	uart_rx(void)
{
	while (!(UCSR0A & (1 << RXC0)))
		;        /* Wait for data to be received  | Page 210 */
	return (UDR0); /* Get and return received data from buffer  |  Page 210 */
}

void	uart_tx(char c)
{
	while (!(UCSR0A & (1 << UDRE0)))
		;     /* Wait for empty transmit buffer | Page 186 */
	UDR0 = c; /* Put data into buffer, sends the data | Page 186*/
}

void	uart_printstr(const char *str)
{
	while (*str)
		uart_tx(*str++);
}

void	uart_print_nbr(uint32_t val)
{
	if (val >= 10)
		uart_print_nbr(val / 10);
	uart_tx('0' + (val % 10));
}

void	uart_print_hex(uint8_t val)
{
	const char	hex[] = "0123456789abcdef";

	uart_tx(hex[val >> 4]);
	uart_tx(hex[val & 0x0F]);
}

void	print_nibble(uint8_t n)
{
	const char	*hex = "0123456789abcdef";

	uart_tx(hex[n & 0xF]);
}

void	print_addr(unsigned int addr)
{
	uart_printstr("000");
	print_nibble((addr >> 12) & 0xF);
	print_nibble((addr >> 8) & 0xF);
	print_nibble((addr >> 4) & 0xF);
	print_nibble(addr & 0xF);
	uart_printstr(" ");
}

/*----------------------------------------------------------------------------------*/
/*                                     ADC                                          */
/*----------------------------------------------------------------------------------*/

void	adc_init(void)
{
	PRR &= ~(1 << PRADC);
		// Désactive la réduction de puissance sur l’ADC | Page 248
	ADCSRA |= (1 << ADEN); // ADC Enable bit | Page 258
	/*ADC frequency must be between 50kHz and 200kHz| Page 249*/
	/*ADC Prescaler = 128 |  16mhz / 128 = 125kh | Page 259 -- Table 24-5 */
	ADCSRA |= (1 << ADPS0) | (1 << ADPS1) | (1 << ADPS2);
	/*24.5 Changing Channel or Reference Selection | Page 251*/
	ADMUX |= (1 << REFS0);
		// AVCC with external capacitor at AREF pin | Page 257 - Table 24-3
	/*Left Adjust = 8 bits fort dans ADCH | Page 259*/
	// ADMUX |= (1 << ADLAR);
}

int	adc_read(int channel)
{
	/*selects the analog connected to the ADC*/
	/*Preserve the upper 4 bits of ADMUX*/
	/*Replace only the lower 4 bits (MUX3:0) with the desired channel*/
	/*Page 257-258   Table 24-4 */
	ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
	/* ADC Start Conversion | Page 258*/
	ADCSRA |= (1 << ADSC);
	/* ADSC will read as one as long as a conversion is in progress*/
	/* When the conversion is complete, it returns to zero. */
	while (ADCSRA & (1 << ADSC))
		; // Page 258
	/*Left Adjust = 8 bits fort dans ADCH | Page 259*/
	return ADC;
}

/*----------------------------------------------------------------------------------*/
/*                                  TWI ou TWI                                      */
/*----------------------------------------------------------------------------------*/

void	print_status(void)
{
	uart_printstr("Status : 0x");
	uart_print_hex(status);
	uart_printstr("\r\n");
}

void	print_hex_value(char c)
{
	const char	*hex = "0123456789abcdef";

	uart_tx(hex[(c >> 4) & 0x0F]); // high nibble
	uart_tx(hex[c & 0x0F]);        // low nibble
	uart_tx(' ');
}

void	i2c_init(void)
{
	unsigned long	tmp;

	/*The SCL period is controlled by settings in the TWI Bit Rate Register (TWBR)*/
	/* Page 221*/
	tmp = ((F_CPU / SCL_FREQ) - 16) / (2 * SCL_PRES);
	TWBR = tmp;
	/*The TWEN bit enables TWI operation and activates the TWI interface*/
	/*Page 240*/
	TWCR = 1 << TWEN;
	/* Update status: keep the 5 status bits (bits 7..3) and clear the 3 prescaler bits (bits 2..0) */
	/* The TWI Status Register (TWSR) contains a value indicating the current state of the TWI bus*/
	status = TWSR & 0xF8;
	print_status();
}

void	i2c_start(void)
{
	/*The TWCR is used to control the operation of the TWI*/
	/*The TWINT Flag must be cleared by writing a logic one to it | Page 239*/
	/*the TWSTA bit to one make the MCU master | Page 240*/
	/*The TWEN bit enables TWI operation and activates the TWI interface | Page 240*/
	TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
	/*TWINT(0) == the TWI has finished its current job and expects application software response*/
	/*Page 239*/
	while (!(TWCR & (1 << TWINT)))
		;
	/* Update status: keep the 5 status bits (bits 7..3) and clear the 3 prescaler bits (bits 2..0) */
	/* The TWI Status Register (TWSR) contains a value indicating the current state of the TWI bus*/
	status = TWSR & 0xF8;
}

void	i2c_stop(void)
{
	/*The TWINT Flag must be cleared by writing a logic one to it | Page 239*/
	/*The TWSTO bit to one in Master mode will generate a STOP condition | Page 240*/
	/*The TWEN bit enables TWI operation and activates the TWI interface | Page 240*/
	TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
	/* Update status: keep the 5 status bits (bits 7..3) and clear the 3 prescaler bits (bits 2..0) */
	/* The TWI Status Register (TWSR) contains a value indicating the current state of the TWI bus*/
	status = TWSR & 0xF8;
}

void	i2c_write(uint8_t data)
{
	/* In Transmit mode,
		TWDR unit contains the Data and Address Shift Register | Page 222 */
	/* In Transmit mode,
		TWDR contains the next byte to be transmitted | Page 241*/
	TWDR = data;
	/*The TWINT Flag must be cleared by writing a logic one to it | Page 239*/
	/*The TWEN bit enables TWI operation and activates the TWI interface | Page 240*/
	TWCR = (1 << TWINT) | (1 << TWEN);
	/*TWINT(0) == the TWI has finished its current job and expects application software response*/
	/*Page 239*/
	while (!(TWCR & (1 << TWINT)))
		;
	/* Update status: keep the 5 status bits (bits 7..3) and clear the 3 prescaler bits (bits 2..0) */
	/* The TWI Status Register (TWSR) contains a value indicating the current state of the TWI bus*/
	status = TWSR & 0xF8;
}

void	i2c_read(void)
{
	unsigned char	b;

	// 7 bytes = status + hum1 + hum2 + hum3 + temp1 + temp2 + crc
	for (int i = 0; i < 7; i++)
	{
		if (i < 6)
			b = i2c_read_ack(); // ACK for first 6 bytes
		else
			b = i2c_read_nack(); // NACK for last byte
		print_hex_value(b);
	}
	uart_printstr("\r\n");
}

uint8_t	i2c_read_ack(void)
{
	/*The TWINT Flag must be cleared by writing a logic one to it | Page 239*/
	/*The TWEN bit enables TWI operation and activates the TWI interface | Page 240*/
	/*The TWEA bit controls the generation of the acknowledge pulse | Page 240*/
	/*acknowledge pulse = continuer à recevoir*/
	TWCR = (1 << TWINT) | (1 << TWEA) | (1 << TWEN);
	/*TWINT(0) == the TWI has finished its current job and expects application software response*/
	/*Page 239*/
	while (!(TWCR & (1 << TWINT)))
		;
	/* Update status: keep the 5 status bits (bits 7..3) and clear the 3 prescaler bits (bits 2..0) */
	/* The TWI Status Register (TWSR) contains a value indicating the current state of the TWI bus*/
	status = TWSR & 0xF8;
	return (TWDR);
}

uint8_t	i2c_read_nack(void)
{
	/*TWEA(0) = NACK == stock receiving */
	/*The TWINT Flag must be cleared by writing a logic one to it | Page 239*/
	/*The TWEA bit controls the generation of the acknowledge pulse | Page 240*/
	TWCR = (1 << TWINT) | (1 << TWEN);
	/*TWINT(0) == the TWI has finished its current job and expects application software response*/
	/*Page 239*/
	while (!(TWCR & (1 << TWINT)))
		;
	/* Update status: keep the 5 status bits (bits 7..3) and clear the 3 prescaler bits (bits 2..0) */
	/* The TWI Status Register (TWSR) contains a value indicating the current state of the TWI bus*/
	status = TWSR & 0xF8;
	return (TWDR);
}

/*----------------------------------------------------------------------------------*/
/*                                    EEPROM                                        */
/*----------------------------------------------------------------------------------*/

/*
 EEPROM (Electrically Erasable Programmable Read-Only Memory)


	* EEPROM is a non-volatile memory used to store information that must not be lost
 * when the device is no longer powered.
 * Unlike traditional read-only memories, EEPROM can be electrically erased and
 * rewritten, allowing data to be updated without removing the chip.
 * ATmega328P => EEPROM = 1024 bytes
 */

/*Page 35*/
unsigned char	EEPROM_read(unsigned int uiAddress)
{
	/* Wait for completion of previous write */
	while (EECR & (1 << EEPE)); // p.31:2 | EECR = Control Register | EEPE = Write Enable bit

	/* Set up address register */
	EEAR = uiAddress;           // p.31 | Address Register

    /* Start eeprom read by writing EERE */
	EECR |= (1 << EERE);

    /* Return data from Data Register */
	return (EEDR);              // p.31 | Data Register
}

void	EEPROM_print(void)
{
	unsigned int	addr;

	addr = 0;
	while (addr < 1024) // p.31 | 1Kbytes EEPROM space .. EEPROM data bytes are addressed linearly between 0 and 1023
	{
		print_addr(addr);
		for (int i = 0; i < 16; i += 2)
		{
			uart_print_hex(EEPROM_read(addr + i));
			uart_print_hex(EEPROM_read(addr + i + 1));
			uart_printstr(" ");
		}
		uart_printstr("\r\n");
		addr += 16;
	}
}

/*----------------------------------------------------------------------------------*/
/*                                     SPI                                          */
/*----------------------------------------------------------------------------------*/

// The Serial Peripheral Interface
// allows high-speed synchronous data transfer between the 
// MCU and peripheral devices or between several AVR devices. 


void SPI_MasterInit(void)
{
    // --- Configurer MOSI, SCK, et SS en sortie ---
    DDRB |= (1 << PB2) | (1 << PB3) | (1 << PB5);


    // Mettre SS = HIGH au repos
    // PORTB |= (1 << ss_pin);

    // --- Config SPI hardware ---
    SPCR = (1 << SPE) | (1 << MSTR) | (1 << SPR0); // /16 speed
}

void SPI_MasterTransmit(char data)
{
    SPDR = data;
    while (!(SPSR & (1 << SPIF)));
}

void send_action_frame(uint8_t action)
{
    for (uint8_t i = 0; i < 4; i++) {
        SPI_MasterTransmit(action);
    }
}

void led_send_frame(uint8_t r, uint8_t g, uint8_t b, uint8_t brightness)
{
    if (brightness > 31) brightness = 31;

    SPI_MasterTransmit(0b11100000 | brightness);
    SPI_MasterTransmit(b);
    SPI_MasterTransmit(g);
    SPI_MasterTransmit(r);
}
