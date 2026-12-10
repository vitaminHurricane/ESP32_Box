#ifndef __MENU_I2C_H
#define __MENU_I2C_H
#include <Menu.h>
#include <i2c_fuc.h>

extern lv_obj_t *i2c_page;
extern lv_obj_t *i2c_title;
extern lv_obj_t *i2c_return_btn;
extern lv_obj_t *i2c_address_btn;
extern lv_obj_t *add_add_label;
extern lv_obj_t *add_scan_btn;

void Menu_I2C_Init(void);
void Menu_I2CAddress_Init(void);

#endif
