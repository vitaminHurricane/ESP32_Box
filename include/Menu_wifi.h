#ifndef __MENU_WIFI_H
#define __MENU_WIFI_H
#include <Menu.h>

extern lv_obj_t *wifi_page;
extern lv_obj_t *wifi_return_btn;
extern lv_obj_t *wifi_connect_btn;
extern lv_obj_t *wifi_tcp_btn;
extern lv_obj_t *wifi_udp_btn;
extern lv_obj_t *wifi_setting_btn;


void Menu_WIFI_Init(void);

#endif
