#ifndef __MENU_UART_H
#define __MENU_UART_H
#include "Menu.h"
#include "uart_fun.h"

extern lv_obj_t *uart_page;
extern lv_obj_t *uart_title;
extern lv_obj_t *uart_raw_btn;
extern lv_obj_t *uart_plot_btn;
extern lv_obj_t *uart_setting_btn;
extern lv_obj_t *uart_return_btn;

extern lv_obj_t *raw_text;

extern lv_obj_t *plot_canvas;

extern lv_color_t canvas_buf[120 * 90];

void Menu_UART_Init(void);
void Menu_UARTRAW_Init(void);
void Menu_UARTPLOT_Init(void);
void UART_Draw_Resize(void);
void Menu_UARTSetting_Init(void);

#endif
