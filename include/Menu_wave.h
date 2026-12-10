#ifndef __MENU_WAVE_H
#define __MENU_WAVE_H
#include <lvgl.h>
#include <Menu.h>
#include <wave_fuc.h>

extern lv_obj_t *wave_page;
extern lv_obj_t *wave_title;
extern lv_obj_t *wave_pwm_btn;
extern lv_obj_t *wave_adc_btn;
extern lv_obj_t *wave_return_btn;

extern lv_obj_t *adc_canvas;
extern lv_obj_t *adc_val_label;

extern char voltage_buff[10];

void Menu_Wave_Init(void);
void Menu_WavePWM_Init(void);
void Menu_WaveADC_Init(void);

#endif
