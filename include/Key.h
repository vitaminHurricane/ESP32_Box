#ifndef __KEY_H
#define __KEY_H
#include <Arduino.h>
#include <Menu.h>
#include <lvgl.h>

extern uint8_t key_state;

extern bool pre1, pre2, pre3;
extern bool cur1, cur2, cur3;
extern bool count_flag;
extern uint16_t time_cnt;

void Key_Init(void);
void Key_GetState(void);

#endif
