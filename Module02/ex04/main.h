#ifndef MAIN_H
#define MAIN_H

#define MSG_LOGIN   "\rEnter your login:\r\n    username: "
#define MSG_PASS    "\r\n   password: "
#define MSG_OK      "\r\nHello sakerken!\r\nShall we play a game?\r\n"
#define MSG_ERR     "\r\nBad combination username/password\r\n\r\n"
#define USERNAME    "sakerken"
#define PASSWORD    "42"

#define MAX_INPUT_LENGTH 100
#define UART_BAUDRATE 115200UL
#define BAUDRATE_PRES (F_CPU / (16UL * UART_BAUDRATE))

typedef struct {
    char user[MAX_INPUT_LENGTH];
    char pass[MAX_INPUT_LENGTH];
    uint16_t index;
} Credential;

typedef struct 
{
    uint8_t display_3;   // Hello user! Shall we play a game?
    uint8_t display_err; // bad combination username/password
    uint8_t display_err2;// dépassement de buffer
} Display;

typedef struct
{
    uint8_t step;        // 1 = username, 2 = password, 3 = logged in, 4 = error
    Display display;
    Credential credential;
} Data;

#endif