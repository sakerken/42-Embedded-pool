#include "lib_avr.h"

int main(void)
{
    SPI_MasterInit();

    send_action_frame(0x00);            // Start frame = 4 × 00 byte

    led_send_frame(255, 0, 0, 1); // LED 1 = D6 → Rouge
    led_send_frame(0, 0, 0, 0b00000);   // LED 2 = D7 → OFF
    led_send_frame(0, 0, 0, 0b00000);   // LED 3 = D8 → OFF

    send_action_frame(0xFF);            // End frame =  4 x FF byte

    while (1) {}
}