#ifndef ISR_H
#define ISR_H

// Page 66 | Table 12-1.

#define MY_ISR(n) __attribute__((signal)) void __vector_##n()

#define ISR_RESET                       MY_ISR(0)
#define ISR_EXTERNAL_0                  MY_ISR(1)
#define ISR_EXTERNAL_1                  MY_ISR(2)
#define ISR_PIN_CHANGE_0                MY_ISR(3)
#define ISR_PIN_CHANGE_1                MY_ISR(4)
#define ISR_PIN_CHANGE_2                MY_ISR(5)
#define ISR_WATCHDOG_TIMEOUT            MY_ISR(6)
#define ISR_TC2_COMPARE_MATCH_A         MY_ISR(7)
#define ISR_TC2_COMPARE_MATCH_B         MY_ISR(8)
#define ISR_TC2_OVERFLOW                MY_ISR(9)
#define ISR_TC1_CAPTURE                 MY_ISR(10)
#define ISR_TC1_COMPARE_MATCH_A         MY_ISR(11)
#define ISR_TC1_COMPARE_MATCH_B         MY_ISR(12)
#define ISR_TC1_OVERFLOW                MY_ISR(13)
#define ISR_TC0_COMPARE_MATCH_A         MY_ISR(14)
#define ISR_TC0_COMPARE_MATCH_B         MY_ISR(15)
#define ISR_TC0_OVERFLOW                MY_ISR(16)
#define ISR_SPI_TRANSFER_COMPLETE       MY_ISR(17)
#define ISR_USART_RECEPTION_COMPLETE    MY_ISR(18)
#define ISR_USART_DATA_REGISTER_EMPTY   MY_ISR(19)
#define ISR_USART_TRANSMISSION_COMPLETE MY_ISR(20)
#define ISR_ADC_CONVERSION_COMPLETE     MY_ISR(21)
#define ISR_EEPROM_READY                MY_ISR(22)
#define ISR_ANALOG_COMPARATOR           MY_ISR(23)
#define ISR_TWI                         MY_ISR(24)
#define ISR_SPM_READY                   MY_ISR(25)

#endif
