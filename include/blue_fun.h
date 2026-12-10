#ifndef __BLUE_FUN_H
#define __BLUE_FUN_H
#include <Menu_blue.h>
#include <NimBLEDevice.h>
// #include <WiFi.h>
// #include <time.h>

extern bool blue_connected;

void ble_init(void);
void ble_send(const char *buf);
void ble_stop();
void ble_start();
void ble_send_test(void);
void ble_sendmodeset(uint8_t index);
void ble_send_uart(void);
uint8_t ble_getsendmode(void);
void ble_Receive(void);
void ble_receivebuff_clear(void);
void Ble_Draw_Resize(void);
void ble_draw_clear(void);

#endif
