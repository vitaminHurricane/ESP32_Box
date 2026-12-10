#ifndef __UART_FUN_H
#define __UART_FUN_H
#include "Menu_uart.h"
#include "Menu.h"

#define BUFFER_LENGTH       100
#define TA_MAX_LINE         6
#define CANAVS_MID          45
#define UART1_TX            32
#define UART1_RX            33

extern bool uart_connect_flag;
extern bool uart_send_flag, uart_ble_flag;
extern bool uart_hex_flag;
extern char uart_buffer[];
extern uint8_t uart_id;

void ta_limit_7line(lv_obj_t * ta);

void UART_Start(void);
void UART_Stop(void);
void UART_Draw_Clear(void);
void UART_Send(void);
void UART_Receive(void);
void UART_SetUARTID(uint8_t id);
void UART_Setbauderate(uint8_t index);
void UART_Setmode(uint8_t index);
void UART_Monitor(void);

#endif
