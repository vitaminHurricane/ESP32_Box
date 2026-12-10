#ifndef __MENU_BLUE_H
#define __MENU_BLUE_H
#include <blue_fun.h>
#include <Menu.h>
#include <lvgl.h>

extern lv_obj_t *blue_page;
extern lv_obj_t *blue_title;
extern lv_obj_t *blue_return_btn;
extern lv_obj_t *blue_connect_btn;
extern lv_obj_t *blue_tx_btn;
extern lv_obj_t *blue_rx_raw_btn;
extern lv_obj_t *blue_rx_plot_btn;

extern lv_obj_t *blue_raw_text;
extern lv_obj_t *blue_plot_canvas;

extern bool blue_start;
extern bool blue_send_flag;

void Menu_BLUE_Init(void);
void Menu_BLUEConnect_Init(void);
void Menu_BLUESend_Init(void);
void Menu_BLUERaw_Init(void);
void Menu_BLUEPlot_Init(void);

#endif

