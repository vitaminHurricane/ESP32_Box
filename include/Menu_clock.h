#ifndef __MENU_CLOCK_H
#define __MENU_CLOCK_H
#include <Menu.h>
#include <clock_fuc.h>

extern lv_obj_t *clock_page;
extern lv_obj_t *clock_title;
extern lv_obj_t *clock_stopwatch_btn;
extern lv_obj_t *clock_countdown_btn;
extern lv_obj_t *clock_return_btn;

extern lv_obj_t *stopwatch_label;
extern lv_obj_t *h_label;
extern lv_obj_t *min_label;
extern lv_obj_t *s_label;

extern lv_obj_t *countdown_switch;

extern uint32_t stopwatch_tick;
extern uint32_t stopwatch_lasttick;
extern bool stopwatch_flag, countdown_flag, time_choose, shake_off_en;
extern char stopwatch_buf[10];
extern uint8_t countdown_cnt;
extern int8_t countdown_h;
extern int8_t countdown_min;
extern int8_t countdown_s;
extern int8_t countdown_last_s;

void Menu_Clock_Init(void);
void Menu_Stopwatch_Init(void);
void Menu_Countdown_Init(void);

#endif
