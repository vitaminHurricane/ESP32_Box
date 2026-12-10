#ifndef _MENU_ANGLE_H
#define _MENU_ANGLE_H
#include <lvgl.h>
#include <Menu.h>
#include <mpu_fuc.h>

extern lv_obj_t *angle_page;
extern lv_obj_t *angle_title;
extern lv_obj_t *angle_measure_btn;
extern lv_obj_t *angle_warning_btn;
extern lv_obj_t *angle_return_btn;

extern lv_obj_t *measure_show_label;
extern lv_obj_t *measure_pitch_label;
extern lv_obj_t *measure_roll_label;

extern bool xyz_flag;
extern bool warning_flag;
extern bool trans_flag;

extern char pitch_buff[15];
extern char roll_buff[15];
extern char show_buff[10];

void Menu_Angle_Init(void);
void Menu_AngleMeasure_Init(void);
void Menu_AngleWarning_Init(void);
void angle_warning_setside(uint8_t index);
void angle_warning_setangle(uint8_t index);

#endif

