#ifndef __MENU_H
#define __MENU_H
#include <lvgl.h>
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <Image.h>
#include <Key.h>
#include <blue_fun.h>
#include <Menu_blue.h>
#include <Menu_uart.h>
#include <Menu_wave.h>
#include <Menu_i2c.h>
#include <Menu_angle.h>
#include <Menu_speed.h>
#include <Menu_clock.h>
#include <Menu_wifi.h>
#include "font_cjk12.h"

// 电压从小到大排序
static const float vol_table[] = {3.00f, 3.30f, 3.50f, 3.60f, 3.65f, 3.70f, 3.75f, 3.80f, 3.85f, 3.90f, 3.95f, 4.00f, 4.05f, 4.10f, 4.15f, 4.20f};
static const uint8_t soc_table[] = {0, 2, 5, 10, 15, 20, 25, 30, 40, 50, 60, 65, 70, 80, 90, 100};
#define SOC_CNT (sizeof(vol_table)/sizeof(vol_table[0]))

extern lv_obj_t *home_page;
extern lv_obj_t *clock_label;
extern lv_obj_t *wave_btn;
extern lv_obj_t *i2c_btn;
extern lv_obj_t *uart_btn;
extern lv_obj_t *blue_btn;
extern lv_obj_t *angle_btn;
extern lv_obj_t *speed_btn;
extern lv_obj_t *clock_btn;
extern lv_obj_t *wifi_btn;
extern lv_obj_t *bat_label;
extern lv_obj_t *menu_return_btn;
extern lv_obj_t *cpu_label;
extern lv_obj_t *ram_label;
extern lv_obj_t *cpu_bar;
extern lv_obj_t *ram_bar;
extern lv_obj_t *infor_label;
extern lv_obj_t *music_canvas;
extern lv_obj_t *music_bar;
extern lv_obj_t *music_title_label;
extern lv_obj_t *music_time_label;
extern lv_obj_t *pause_icon;

extern bool dd_opened, monitor_flag, bat_state, infor_flag, world_time;
extern float bat_voltage;
extern uint32_t g_lvkey;
extern lv_group_t * main_group;
extern SemaphoreHandle_t lv_mutex;

extern char time_buff[10], cpu_buff[10], ram_buff[10], infor_buff[30];
extern uint8_t h_time;
extern uint8_t min_time;
extern uint8_t s_time;

void Menu_Task(void *pvParameters);
void Menu_Init(void);
void Menu_Home_SetClock(void);
void Menu_inforbuffer_clear(void);
void infor_show(void);
void infor_hide(void);

#endif

