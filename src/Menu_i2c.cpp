#include <Menu_i2c.h>

lv_obj_t *i2c_page;
lv_obj_t *i2c_title;
lv_obj_t *i2c_address_btn;
lv_obj_t *i2c_return_btn;

lv_obj_t *add_title;
lv_obj_t *add_label;
lv_obj_t *add_add_label;
lv_obj_t *add_scan_btn;
lv_obj_t *add_return_btn;


// lv_obj_t *;



static void btn_goto_address(lv_event_t *e)
{
    lv_obj_add_flag(i2c_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(i2c_address_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(i2c_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);
    
    lv_obj_clear_flag(add_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(add_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(add_add_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(add_scan_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(add_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, add_scan_btn);
    lv_group_add_obj(main_group, add_return_btn);
}

static void btn_address_scan(lv_event_t *e)
{
    scan_flag = !scan_flag;
}

static void btn_address_return(lv_event_t *e)
{
    lv_label_set_text(add_add_label, "0x00");
    lv_obj_set_style_bg_color(add_scan_btn, lv_color_hex(0xB0D8F5), 0);
    scan_flag = false;

    lv_obj_add_flag(add_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(add_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(add_add_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(add_scan_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(add_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(i2c_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(i2c_address_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(i2c_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, i2c_address_btn);
    lv_group_add_obj(main_group, i2c_return_btn);
}

static void btn_i2c_return_cb(lv_event_t *e)
{
    lv_group_remove_all_objs(main_group);
    if (i2c_page != NULL) {
        lv_obj_del_async(i2c_page);
        i2c_page = NULL;
    }
    lv_obj_clear_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, i2c_btn);
    lv_group_add_obj(main_group, uart_btn);
    lv_group_add_obj(main_group, blue_btn);
    lv_group_add_obj(main_group, angle_btn);
    lv_group_add_obj(main_group, speed_btn);
    lv_group_add_obj(main_group, clock_btn);
    lv_group_add_obj(main_group, wifi_btn);
    lv_group_add_obj(main_group, menu_return_btn);
    lv_group_add_obj(main_group, wave_btn);
    lv_scr_load(home_page);
}

void Menu_I2C_Init(void)
{
    i2c_page = lv_obj_create(NULL);

//i2c标题
    i2c_title = lv_label_create(i2c_page);
    lv_label_set_text(i2c_title, "I2C");
    lv_obj_align(i2c_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(i2c_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(i2c_title, &lv_font_montserrat_10, 0); //10号字体

//adress按钮
    i2c_address_btn = lv_btn_create(i2c_page);
    lv_obj_set_size(i2c_address_btn ,120, 15);
    lv_obj_align(i2c_address_btn, LV_ALIGN_TOP_MID, 0, 15);
    lv_obj_t *adress_label = lv_label_create(i2c_address_btn);
    lv_label_set_text(adress_label, "Adress read");
    lv_obj_align(adress_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(adress_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(adress_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(i2c_address_btn, 0, 0);
    lv_obj_set_style_outline_width(i2c_address_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(i2c_address_btn, 0, 0);  
    lv_obj_set_style_bg_opa(i2c_address_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(i2c_address_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(i2c_address_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(i2c_address_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(i2c_address_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(i2c_address_btn, btn_goto_address, LV_EVENT_CLICKED, NULL);

//return按钮
    i2c_return_btn = lv_btn_create(i2c_page);
    lv_obj_set_size(i2c_return_btn ,120, 15);
    lv_obj_align(i2c_return_btn, LV_ALIGN_TOP_MID, 0, 32);
    lv_obj_t *return_label = lv_label_create(i2c_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(i2c_return_btn, 0, 0);
    lv_obj_set_style_outline_width(i2c_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(i2c_return_btn, 0, 0);  
    lv_obj_set_style_bg_opa(i2c_return_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(i2c_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(i2c_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(i2c_return_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(i2c_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(i2c_return_btn, btn_i2c_return_cb, LV_EVENT_CLICKED, NULL);

//主页图片
    lv_obj_set_style_bg_img_src(i2c_page, &kanna128_mohu, 0);
    lv_obj_set_style_bg_color(i2c_page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(i2c_page, LV_OPA_COVER, 0);     // 不透明，强制覆盖
}

void Menu_I2CAddress_Init(void)
{
//raw标题
    add_title = lv_label_create(i2c_page);
    lv_label_set_text(add_title, "ADDR");
    lv_obj_align(add_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(add_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(add_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(add_title, LV_OBJ_FLAG_HIDDEN);

//label标题    
    add_label = lv_label_create(i2c_page);
    lv_label_set_text(add_label, "Address:");
    lv_obj_align(add_label, LV_ALIGN_TOP_MID, -34, 15);
    lv_obj_set_style_text_color(add_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(add_label, &lv_font_montserrat_12, 0); 
    lv_obj_add_flag(add_label, LV_OBJ_FLAG_HIDDEN);

//label标题    
    add_add_label = lv_label_create(i2c_page);
    lv_label_set_text(add_add_label, "0x00");
    lv_obj_align(add_add_label, LV_ALIGN_TOP_MID, 0, 32);
    lv_obj_set_style_text_color(add_add_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(add_add_label, &lv_font_montserrat_26, 0); 
    lv_obj_add_flag(add_add_label, LV_OBJ_FLAG_HIDDEN);

//scan按钮
    add_scan_btn = lv_btn_create(i2c_page);
    lv_obj_set_size(add_scan_btn ,120, 30);
    lv_obj_align(add_scan_btn, LV_ALIGN_BOTTOM_MID, 0, -33);
    lv_obj_t *scan_label = lv_label_create(add_scan_btn);
    lv_label_set_text(scan_label, "SCAN");
    lv_obj_align(scan_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(scan_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(scan_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(add_scan_btn, 0, 0);
    lv_obj_set_style_shadow_width(add_scan_btn, 0, 0);  
    lv_obj_set_style_bg_opa(add_scan_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(add_scan_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(add_scan_btn, lv_color_hex(0xB0D8F5), 0);
    lv_obj_add_flag(add_scan_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(add_scan_btn, btn_address_scan, LV_EVENT_CLICKED, NULL);
    
//return按钮
    add_return_btn = lv_btn_create(i2c_page);
    lv_obj_set_size(add_return_btn ,120, 15);
    lv_obj_align(add_return_btn, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_t *return_label = lv_label_create(add_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(add_return_btn, 0, 0);
    lv_obj_set_style_outline_width(add_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(add_return_btn, 0, 0);  
    lv_obj_set_style_bg_opa(add_return_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(add_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(add_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(add_return_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(add_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(add_return_btn, btn_address_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(add_return_btn, LV_OBJ_FLAG_HIDDEN);
}





