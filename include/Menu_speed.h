#ifndef __MENU_SPEED_H
#define __MENU_SPEED_H
#include <lvgl.h>
#include <Menu.h>
#include <mpu_fuc.h>

extern lv_obj_t *speed_page;
extern lv_obj_t *speed_title;
extern lv_obj_t *speed_measure_btn;
extern lv_obj_t *speed_warning_btn;
extern lv_obj_t *speed_return_btn;

extern lv_obj_t *speed_measure_show_label;
extern lv_obj_t *speed_measure_show_max_label;

extern bool speed_flag;
extern char speed_show_buff[10];
extern char speed_show_max_buff[12];

void Menu_Speed_Init(void);
void Menu_SpeedMeasure_Init(void);

#endif
