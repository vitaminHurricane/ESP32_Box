#include "Menu_uart.h"


lv_obj_t *uart_page;
lv_obj_t *uart_title;
lv_obj_t *uart_raw_btn;
lv_obj_t *uart_plot_btn;
lv_obj_t *uart_setting_btn;
lv_obj_t *uart_return_btn;

lv_obj_t *raw_title;
lv_obj_t *raw_text;
lv_obj_t *raw_connect_btn;
lv_obj_t *raw_abc_btn;
lv_obj_t *raw_hex_btn;
lv_obj_t *raw_return_btn;

lv_obj_t *plot_title;
lv_obj_t *plot_canvas;
lv_obj_t *plot_connect_btn;
lv_obj_t *plot_resize_btn;
lv_obj_t *plot_return_btn;

lv_obj_t *setting_title;
lv_obj_t *setting_baud_dd;
lv_obj_t *setting_mode_dd;
lv_obj_t *setting_uart_dd;
lv_obj_t *setting_send_switch;
lv_obj_t *setting_send_label;
lv_obj_t *setting_ble_switch;
lv_obj_t *setting_ble_label;
lv_obj_t *setting_return_btn;

lv_color_t canvas_buf[120 * 90];

static uint8_t list_index1 = 0;
static uint8_t list_index2 = 0;
static uint8_t list_index3 = 0;

static void dd_open_cb(lv_event_t *e)
{
    dd_opened = !dd_opened;
    if (!dd_opened) {
        uint16_t selected = lv_dropdown_get_selected(lv_event_get_target(e));
        if (lv_event_get_target(e) == setting_baud_dd) {
            UART_Setbauderate(selected);
        } else if (lv_event_get_target(e) == setting_mode_dd) {
            UART_Setmode(selected);
        } else {
            UART_SetUARTID(selected);
        }
    }
}

static void key_cb(lv_event_t *e)
{
    uint32_t key = lv_event_get_key(e);
    lv_obj_t *dd = lv_event_get_target(e);
    
    if (dd == setting_baud_dd) {
        if(key == LV_KEY_UP) {
            list_index1++;
            if (list_index1 >= 5) {
                list_index1 = 0;
            } 
            lv_dropdown_set_selected(dd, list_index1);
        } else if(key == LV_KEY_DOWN) {
            if (list_index1 == 0) {
                list_index1 = 5 - 1;
            } else {
                list_index1--;
            }
            lv_dropdown_set_selected(dd, list_index1);
        } 
    } else if (dd == setting_mode_dd) {
        if(key == LV_KEY_UP) {
            list_index2++;
            if (list_index2 >= 4) {
                list_index2 = 0;
            } 
            lv_dropdown_set_selected(dd, list_index2);
        } else if(key == LV_KEY_DOWN) {
            if (list_index2 == 0) {
                list_index2 = 4 - 1;
            } else {
                list_index2--;
            }
            lv_dropdown_set_selected(dd, list_index2);
        } 
    } else {
        if(key == LV_KEY_UP) {
            list_index3++;
            if (list_index3 >= 2) {
                list_index3 = 0;
            } 
            lv_dropdown_set_selected(dd, list_index3);
        } else if(key == LV_KEY_DOWN) {
            if (list_index3 == 0) {
                list_index3 = 2 - 1;
            } else {
                list_index3--;
            }
            lv_dropdown_set_selected(dd, list_index3);
        } 
    }
}

//UART页面：返回主页
static void btn_uart_return_cb(lv_event_t *e)
{
    lv_group_remove_all_objs(main_group);
    if (uart_page != NULL) {
        lv_obj_del_async(uart_page);
        uart_page = NULL;
    }
    lv_obj_clear_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, uart_btn);
    lv_group_add_obj(main_group, blue_btn);
    lv_group_add_obj(main_group, angle_btn);
    lv_group_add_obj(main_group, speed_btn);
    lv_group_add_obj(main_group, clock_btn);
    lv_group_add_obj(main_group, wifi_btn);
    lv_group_add_obj(main_group, menu_return_btn);
    lv_group_add_obj(main_group, wave_btn);
    lv_group_add_obj(main_group, i2c_btn);
    lv_scr_load(home_page);
}


static void btn_raw_abc(lv_event_t *e)
{
    uart_hex_flag = false;
    lv_obj_set_style_bg_color(raw_abc_btn, lv_color_hex(0xB0D8F5), 0);
    lv_obj_set_style_bg_color(raw_hex_btn, lv_color_hex(0x888888), 0);
}

static void btn_raw_hex(lv_event_t *e)
{
    uart_hex_flag = true;
    lv_obj_set_style_bg_color(raw_hex_btn, lv_color_hex(0xB0D8F5), 0);
    lv_obj_set_style_bg_color(raw_abc_btn, lv_color_hex(0x888888), 0);
}

static void btn_raw_return(lv_event_t *e)
{
    lv_textarea_set_text(raw_text, "");
    uart_connect_flag = false;
    lv_obj_set_style_bg_color(raw_connect_btn, lv_color_hex(0xff3333), 0);
    UART_Stop();

    lv_obj_add_flag(raw_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(raw_text, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(raw_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(raw_abc_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(raw_hex_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(raw_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(uart_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(uart_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(uart_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(uart_setting_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(uart_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, uart_raw_btn);
    lv_group_add_obj(main_group, uart_plot_btn);
    lv_group_add_obj(main_group, uart_setting_btn);
    lv_group_add_obj(main_group, uart_return_btn);
}

static void btn_plot_resize(lv_event_t *e)
{
    UART_Draw_Resize();
}

static void btn_plot_return(lv_event_t *e)
{
    lv_canvas_fill_bg(plot_canvas, lv_color_hex(0x888888), LV_OPA_COVER);
    uart_connect_flag = false;
    lv_obj_set_style_bg_color(plot_connect_btn, lv_color_hex(0xff3333), 0);
    UART_Draw_Clear();
    UART_Stop();

    lv_obj_add_flag(plot_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(plot_canvas, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(plot_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(plot_resize_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(plot_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(uart_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(uart_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(uart_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(uart_setting_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(uart_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, uart_plot_btn);
    lv_group_add_obj(main_group, uart_setting_btn);
    lv_group_add_obj(main_group, uart_return_btn);
    lv_group_add_obj(main_group, uart_raw_btn);
}

static void btn_setting_switch(lv_event_t *e)
{
    lv_obj_t * sw = lv_event_get_target(e);
    bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
    if (sw == setting_send_switch) {
        if (on) {
            uart_send_flag = true;
            uart_ble_flag = false;
            lv_obj_clear_state(setting_ble_switch, LV_STATE_CHECKED);
        } else {
            uart_send_flag = false;
        }
    } else {
        if (on) {
            if (blue_connected) {
                uart_send_flag = false;
                uart_ble_flag = true;
                lv_obj_clear_state(setting_send_switch, LV_STATE_CHECKED);
            } else {
                lv_obj_clear_state(setting_ble_switch, LV_STATE_CHECKED); 
                infor_flag = true;
                Menu_inforbuffer_clear();
                lv_label_set_text(infor_label, "No Connected Dev");
            }
        } else {
            uart_ble_flag = false;
        }
    }
}

static void btn_setting_return(lv_event_t *e)
{
    lv_obj_add_flag(setting_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(setting_baud_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(setting_mode_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(setting_uart_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(setting_send_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(setting_send_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(setting_ble_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(setting_ble_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(setting_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(uart_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(uart_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(uart_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(uart_setting_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(uart_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, uart_setting_btn);
    lv_group_add_obj(main_group, uart_return_btn);
    lv_group_add_obj(main_group, uart_raw_btn);
    lv_group_add_obj(main_group, uart_plot_btn);
}

static void btn_goto_rawmode(lv_event_t *e)
{
    lv_obj_add_flag(uart_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(uart_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(uart_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(uart_setting_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(uart_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(raw_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(raw_text, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(raw_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(raw_abc_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(raw_hex_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(raw_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, raw_connect_btn);
    lv_group_add_obj(main_group, raw_abc_btn);
    lv_group_add_obj(main_group, raw_hex_btn);
    lv_group_add_obj(main_group, raw_return_btn);
}

static void btn_goto_plotmode(lv_event_t *e)
{
    lv_obj_add_flag(uart_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(uart_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(uart_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(uart_setting_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(uart_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(plot_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(plot_canvas, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(plot_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(plot_resize_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(plot_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, plot_connect_btn);
    lv_group_add_obj(main_group, plot_resize_btn);
    lv_group_add_obj(main_group, plot_return_btn);
}

static void btn_goto_setting(lv_event_t *e)
{
    lv_obj_add_flag(uart_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(uart_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(uart_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(uart_setting_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(uart_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(setting_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(setting_baud_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(setting_mode_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(setting_uart_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(setting_send_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(setting_send_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(setting_ble_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(setting_ble_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(setting_return_btn, LV_OBJ_FLAG_HIDDEN);    

    lv_group_add_obj(main_group, setting_baud_dd);
    lv_group_add_obj(main_group, setting_mode_dd);
    lv_group_add_obj(main_group, setting_uart_dd);
    lv_group_add_obj(main_group, setting_send_switch);
    lv_group_add_obj(main_group, setting_ble_switch);
    lv_group_add_obj(main_group, setting_return_btn);
}

static void btn_raw_start(lv_event_t *e)
{
    uart_connect_flag = !uart_connect_flag;
    if (uart_connect_flag) {
        lv_obj_set_style_bg_color(raw_connect_btn, lv_color_hex(0x39b54a), 0);
        // UART_Start();
    } else {
        lv_obj_set_style_bg_color(raw_connect_btn, lv_color_hex(0xff3333), 0);
        UART_Stop();
    }
}

static void btn_plot_start(lv_event_t *e)
{
    uart_connect_flag = !uart_connect_flag;
    if (uart_connect_flag) {
        for (uint8_t x = 0; x < 120; x++) { 
            lv_canvas_set_px(plot_canvas, x, CANAVS_MID, lv_color_hex(0xFF0000)); 
            lv_canvas_set_px(plot_canvas, x, CANAVS_MID - 1, lv_color_hex(0xFF0000)); 
        }
        lv_obj_set_style_bg_color(plot_connect_btn, lv_color_hex(0x39b54a), 0);
        // UART_Start();
    } else {
        lv_obj_set_style_bg_color(plot_connect_btn, lv_color_hex(0xff3333), 0);
        UART_Stop();
    }
}

void Menu_UART_Init(void)
{
    uart_page = lv_obj_create(NULL);

//uart标题
    uart_title = lv_label_create(uart_page);
    lv_label_set_text(uart_title, "UART");
    lv_obj_align(uart_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(uart_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(uart_title, &lv_font_montserrat_10, 0); //10号字体

//uart_raw按钮
    uart_raw_btn = lv_btn_create(uart_page);
    lv_obj_set_size(uart_raw_btn ,120, 15);
    lv_obj_align(uart_raw_btn, LV_ALIGN_TOP_MID, 0, 15);
    lv_obj_t *raw_label = lv_label_create(uart_raw_btn);
    lv_label_set_text(raw_label, "Raw_Mode");
    lv_obj_align(raw_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(raw_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(raw_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(uart_raw_btn, 0, 0);
    lv_obj_set_style_outline_width(uart_raw_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(uart_raw_btn, 0, 0);  
    lv_obj_set_style_bg_opa(uart_raw_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(uart_raw_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(uart_raw_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(uart_raw_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(uart_raw_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(uart_raw_btn, btn_goto_rawmode, LV_EVENT_CLICKED, NULL);

//uart_plot按钮
    uart_plot_btn = lv_btn_create(uart_page);
    lv_obj_set_size(uart_plot_btn ,120, 15);
    lv_obj_align(uart_plot_btn, LV_ALIGN_TOP_MID, 0, 32);
    lv_obj_t *plot_label = lv_label_create(uart_plot_btn);
    lv_label_set_text(plot_label, "Plot_Mode");
    lv_obj_align(plot_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(plot_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(plot_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(uart_plot_btn, 0, 0);
    lv_obj_set_style_outline_width(uart_plot_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(uart_plot_btn, 0, 0);  
    lv_obj_set_style_bg_opa(uart_plot_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(uart_plot_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(uart_plot_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(uart_plot_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(uart_plot_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(uart_plot_btn, btn_goto_plotmode, LV_EVENT_CLICKED, NULL);

//uart_setting按钮
    uart_setting_btn = lv_btn_create(uart_page);
    lv_obj_set_size(uart_setting_btn ,120, 15);
    lv_obj_align(uart_setting_btn, LV_ALIGN_TOP_MID, 0, 49);
    lv_obj_t *setting_label = lv_label_create(uart_setting_btn);
    lv_label_set_text(setting_label, "Setting");
    lv_obj_align(setting_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(setting_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(setting_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(uart_setting_btn, 0, 0);
    lv_obj_set_style_outline_width(uart_setting_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(uart_setting_btn, 0, 0);  
    lv_obj_set_style_bg_opa(uart_setting_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(uart_setting_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(uart_setting_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(uart_setting_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(uart_setting_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(uart_setting_btn, btn_goto_setting, LV_EVENT_CLICKED, NULL);

//uart_return按钮
    uart_return_btn = lv_btn_create(uart_page);
    lv_obj_set_size(uart_return_btn ,120, 15);
    lv_obj_align(uart_return_btn, LV_ALIGN_TOP_MID, 0, 66);
    lv_obj_t *return_label = lv_label_create(uart_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(uart_return_btn, 0, 0);
    lv_obj_set_style_outline_width(uart_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(uart_return_btn, 0, 0);  
    lv_obj_set_style_bg_opa(uart_return_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(uart_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(uart_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(uart_return_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(uart_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(uart_return_btn, btn_uart_return_cb, LV_EVENT_CLICKED, NULL);


//主页图片
    lv_obj_set_style_bg_img_src(uart_page, &kanna128_mohu, 0);
    lv_obj_set_style_bg_color(uart_page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(uart_page, LV_OPA_COVER, 0);     // 不透明，强制覆盖
}



void Menu_UARTRAW_Init(void)
{
//raw标题
    raw_title = lv_label_create(uart_page);
    lv_label_set_text(raw_title, "RAW");
    lv_obj_align(raw_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(raw_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(raw_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(raw_title, LV_OBJ_FLAG_HIDDEN);

//raw_text接收区
    raw_text = lv_textarea_create(uart_page);
    lv_obj_set_size(raw_text, 120, 90);
    lv_obj_align(raw_text, LV_ALIGN_TOP_MID, 0, 15);
    lv_obj_set_style_bg_color(raw_text, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(raw_text, LV_OPA_60, 0);
    // 去掉边框、阴影
    lv_obj_set_style_border_width(raw_text, 0, 0);
    lv_obj_set_style_shadow_width(raw_text, 0, 0);
    // 文字颜色不透明
    lv_obj_set_style_text_color(raw_text,lv_color_hex(0x0066ff), 0);
    lv_obj_set_style_text_font(raw_text, &lv_font_montserrat_10, 0);
    // 关闭光标（不需要编辑）
    // lv_textarea_set_cursor_click_pos(raw_text, false);
    lv_textarea_set_one_line(raw_text, false);
    lv_obj_add_flag(raw_text, LV_OBJ_FLAG_HIDDEN);

//uart_connect按钮
    raw_connect_btn = lv_btn_create(uart_page);
    lv_obj_set_size(raw_connect_btn ,28, 15);
    lv_obj_align(raw_connect_btn, LV_ALIGN_BOTTOM_MID, -45, -4);
    lv_obj_t *connect_label = lv_label_create(raw_connect_btn);
    lv_label_set_text(connect_label, "~");
    lv_obj_align(connect_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(connect_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(connect_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(raw_connect_btn, 0, 0);
    lv_obj_set_style_shadow_width(raw_connect_btn, 0, 0);  
    lv_obj_set_style_bg_opa(raw_connect_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(raw_connect_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(raw_connect_btn, lv_color_hex(0xff3333), 0);
    lv_obj_add_flag(raw_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(raw_connect_btn, btn_raw_start, LV_EVENT_CLICKED, NULL);

//uart_abc按钮
    raw_abc_btn = lv_btn_create(uart_page);
    lv_obj_set_size(raw_abc_btn ,28, 15);
    lv_obj_align(raw_abc_btn, LV_ALIGN_BOTTOM_MID, -15, -4);
    lv_obj_t *abc_label = lv_label_create(raw_abc_btn);
    lv_label_set_text(abc_label, "Abc");
    lv_obj_align(abc_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(abc_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(abc_label, &lv_font_montserrat_10, 0); 
    lv_obj_set_style_border_width(raw_abc_btn, 0, 0);
    lv_obj_set_style_shadow_width(raw_abc_btn, 0, 0);  
    lv_obj_set_style_bg_opa(raw_abc_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(raw_abc_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(raw_abc_btn, lv_color_hex(0xB0D8F5), 0);
    lv_obj_add_event_cb(raw_abc_btn, btn_raw_abc, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(raw_abc_btn, LV_OBJ_FLAG_HIDDEN);

//uart_hex按钮
    raw_hex_btn = lv_btn_create(uart_page);
    lv_obj_set_size(raw_hex_btn ,28, 15);
    lv_obj_align(raw_hex_btn, LV_ALIGN_BOTTOM_MID, 15, -4);
    lv_obj_t *hex_label = lv_label_create(raw_hex_btn);
    lv_label_set_text(hex_label, "Hex");
    lv_obj_align(hex_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(hex_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(hex_label, &lv_font_montserrat_10, 0); 
    lv_obj_set_style_border_width(raw_hex_btn, 0, 0);
    lv_obj_set_style_shadow_width(raw_hex_btn, 0, 0);  
    lv_obj_set_style_bg_opa(raw_hex_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(raw_hex_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(raw_hex_btn, lv_color_hex(0x888888), 0);
    lv_obj_add_event_cb(raw_hex_btn, btn_raw_hex, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(raw_hex_btn, LV_OBJ_FLAG_HIDDEN);

//uart_return按钮
    raw_return_btn = lv_btn_create(uart_page);
    lv_obj_set_size(raw_return_btn ,28, 15);
    lv_obj_align(raw_return_btn, LV_ALIGN_BOTTOM_MID, 45, -4);
    lv_obj_t *return_label = lv_label_create(raw_return_btn);
    lv_label_set_text(return_label, ">");
    lv_obj_align(return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(raw_return_btn, 0, 0);
    lv_obj_set_style_shadow_width(raw_return_btn, 0, 0);  
    lv_obj_set_style_bg_color(raw_return_btn, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(raw_return_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(raw_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_event_cb(raw_return_btn, btn_raw_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(raw_return_btn, LV_OBJ_FLAG_HIDDEN);
}

void Menu_UARTPLOT_Init(void)
{
//plot标题
    plot_title = lv_label_create(uart_page);
    lv_label_set_text(plot_title, "PLOT");
    lv_obj_align(plot_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(plot_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(plot_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(plot_title, LV_OBJ_FLAG_HIDDEN);

//plot画布
    plot_canvas = lv_canvas_create(uart_page);
    lv_canvas_set_buffer(plot_canvas, canvas_buf, 120, 90, LV_IMG_CF_TRUE_COLOR);
    lv_obj_set_size(plot_canvas, 120, 90);
    lv_obj_align(plot_canvas, LV_ALIGN_TOP_MID, 0, 15);
    lv_canvas_fill_bg(plot_canvas, lv_color_hex(0x888888), LV_OPA_COVER);
    lv_obj_set_style_img_opa(plot_canvas, LV_OPA_60, 0);
    // 去掉边框、阴影
    lv_obj_set_style_border_width(plot_canvas, 0, 0);
    lv_obj_set_style_shadow_width(plot_canvas, 0, 0);
    lv_obj_add_flag(plot_canvas, LV_OBJ_FLAG_HIDDEN);

//plot_connect按钮
    plot_connect_btn = lv_btn_create(uart_page);
    lv_obj_set_size(plot_connect_btn ,35, 15);
    lv_obj_align(plot_connect_btn, LV_ALIGN_BOTTOM_MID, -42, -4);
    lv_obj_t *connect_label = lv_label_create(plot_connect_btn);
    lv_label_set_text(connect_label, "~");
    lv_obj_align(connect_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(connect_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(connect_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(plot_connect_btn, 0, 0);
    lv_obj_set_style_shadow_width(plot_connect_btn, 0, 0);  
    lv_obj_set_style_bg_opa(plot_connect_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(plot_connect_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(plot_connect_btn, lv_color_hex(0xff3333), 0);
    lv_obj_add_flag(plot_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(plot_connect_btn, btn_plot_start, LV_EVENT_CLICKED, NULL);

//plot_resize按钮
    plot_resize_btn = lv_btn_create(uart_page);
    lv_obj_set_size(plot_resize_btn ,35, 15);
    lv_obj_align(plot_resize_btn, LV_ALIGN_BOTTOM_MID, 0, -4);
    lv_obj_t *resize_label = lv_label_create(plot_resize_btn);
    lv_label_set_text(resize_label, "[ + ]");
    lv_obj_align(resize_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(resize_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(resize_label, &lv_font_montserrat_10, 0); 
    lv_obj_set_style_border_width(plot_resize_btn, 0, 0);
    lv_obj_set_style_shadow_width(plot_resize_btn, 0, 0);  
    lv_obj_set_style_bg_opa(plot_resize_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(plot_resize_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(plot_resize_btn, lv_color_hex(0xB0D8F5), 0);
    lv_obj_add_event_cb(plot_resize_btn, btn_plot_resize, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(plot_resize_btn, LV_OBJ_FLAG_HIDDEN);

//uart_return按钮
    plot_return_btn = lv_btn_create(uart_page);
    lv_obj_set_size(plot_return_btn ,35, 15);
    lv_obj_align(plot_return_btn, LV_ALIGN_BOTTOM_MID, 42, -4);
    lv_obj_t *return_label = lv_label_create(plot_return_btn);
    lv_label_set_text(return_label, ">");
    lv_obj_align(return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(plot_return_btn, 0, 0);
    lv_obj_set_style_shadow_width(plot_return_btn, 0, 0);  
    lv_obj_set_style_bg_color(plot_return_btn, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(plot_return_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(plot_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_event_cb(plot_return_btn, btn_plot_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(plot_return_btn, LV_OBJ_FLAG_HIDDEN);
}

void Menu_UARTSetting_Init(void)
{
//setting标题
    setting_title = lv_label_create(uart_page);
    lv_label_set_text(setting_title, "SETTING");
    lv_obj_align(setting_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(setting_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(setting_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(setting_title, LV_OBJ_FLAG_HIDDEN);

//setting_baud下拉框
    setting_baud_dd = lv_dropdown_create(uart_page);
    lv_dropdown_set_text(setting_baud_dd, "Bauderate select");
    lv_obj_set_style_text_font(setting_baud_dd, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_align(setting_baud_dd, LV_TEXT_ALIGN_LEFT, 0);
    lv_obj_set_size(setting_baud_dd, 120, 15);
    
    lv_obj_set_style_pad_left(setting_baud_dd, 2, 0);
    lv_obj_set_style_pad_top(setting_baud_dd, 1, 0);
    lv_obj_set_style_pad_bottom(setting_baud_dd, 0, 0);
    
    lv_obj_align(setting_baud_dd, LV_ALIGN_TOP_MID, 0, 14);
    lv_obj_set_style_bg_opa(setting_baud_dd, LV_OPA_TRANSP, 0); //背景完全透明
    lv_obj_set_style_border_width(setting_baud_dd, 0, 0);       //去掉边框
    lv_obj_set_style_shadow_width(setting_baud_dd, 0, 0);       //去掉阴影
    lv_dropdown_clear_options(setting_baud_dd);
 
    lv_dropdown_set_selected_highlight(setting_baud_dd, true);
    lv_dropdown_add_option(setting_baud_dd, "115200", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(setting_baud_dd, "57600", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(setting_baud_dd, "38400", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(setting_baud_dd, "19200", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(setting_baud_dd, "9600", LV_DROPDOWN_POS_LAST);
    lv_obj_add_event_cb(setting_baud_dd, dd_open_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(setting_baud_dd, key_cb, LV_EVENT_KEY, NULL);

    lv_obj_t *baud_dd_list = lv_dropdown_get_list(setting_baud_dd);
    lv_obj_set_style_bg_color(baud_dd_list, lv_color_hex(0x888888), 0);
    lv_obj_set_style_text_line_space(baud_dd_list, 0, LV_PART_MAIN);

    lv_obj_set_style_bg_opa(baud_dd_list, LV_OPA_90, 0);   //列表背景
    lv_obj_set_style_border_width(baud_dd_list, 0, 0);
    lv_obj_set_style_shadow_width(baud_dd_list, 0, 0);
    lv_obj_set_style_pad_all(baud_dd_list, 3, 0);

    lv_obj_set_style_outline_width(setting_baud_dd, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_color(setting_baud_dd, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(setting_baud_dd, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(setting_baud_dd, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_dropdown_set_selected(setting_baud_dd, list_index1);
    lv_obj_add_flag(setting_baud_dd, LV_OBJ_FLAG_HIDDEN);


//setting_mode下拉框
    setting_mode_dd = lv_dropdown_create(uart_page);
    lv_dropdown_set_text(setting_mode_dd, "Mode select");
    lv_obj_set_style_text_font(setting_mode_dd, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_align(setting_mode_dd, LV_TEXT_ALIGN_LEFT, 0);
    lv_obj_set_size(setting_mode_dd, 120, 15);
    
    lv_obj_set_style_pad_left(setting_mode_dd, 2, 0);
    lv_obj_set_style_pad_top(setting_mode_dd, 1, 0);
    lv_obj_set_style_pad_bottom(setting_mode_dd, 0, 0);
    
    lv_obj_align(setting_mode_dd, LV_ALIGN_TOP_MID, 0, 32);
    lv_obj_set_style_bg_opa(setting_mode_dd, LV_OPA_TRANSP, 0); //背景完全透明
    lv_obj_set_style_border_width(setting_mode_dd, 0, 0);       //去掉边框
    lv_obj_set_style_shadow_width(setting_mode_dd, 0, 0);       //去掉阴影
    lv_dropdown_clear_options(setting_mode_dd);
 
    lv_dropdown_set_selected_highlight(setting_mode_dd, true);
    lv_dropdown_add_option(setting_mode_dd, "SERIAL_8N1", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(setting_mode_dd, "SERIAL_8E1", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(setting_mode_dd, "SERIAL_8O1", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(setting_mode_dd, "SERIAL_8N2", LV_DROPDOWN_POS_LAST);
    lv_obj_add_event_cb(setting_mode_dd, dd_open_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(setting_mode_dd, key_cb, LV_EVENT_KEY, NULL);
    
    lv_obj_t *mode_dd_list = lv_dropdown_get_list(setting_mode_dd);
    lv_obj_set_style_bg_color(mode_dd_list, lv_color_hex(0x888888), 0);
    lv_obj_set_style_text_line_space(mode_dd_list, 0, LV_PART_MAIN);

    lv_obj_set_style_bg_opa(mode_dd_list, LV_OPA_90, 0);   //列表背景
    lv_obj_set_style_border_width(mode_dd_list, 0, 0);
    lv_obj_set_style_shadow_width(mode_dd_list, 0, 0);
    lv_obj_set_style_pad_all(mode_dd_list, 3, 0);

    lv_obj_set_style_outline_width(setting_mode_dd, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_color(setting_mode_dd, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(setting_mode_dd, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(setting_mode_dd, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_dropdown_set_selected(setting_mode_dd, list_index2);
    lv_obj_add_flag(setting_mode_dd, LV_OBJ_FLAG_HIDDEN);

//setting_uart下拉框
    setting_uart_dd = lv_dropdown_create(uart_page);
    lv_dropdown_set_text(setting_uart_dd, "UART select");
    lv_obj_set_style_text_font(setting_uart_dd, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_align(setting_uart_dd, LV_TEXT_ALIGN_LEFT, 0);
    lv_obj_set_size(setting_uart_dd, 120, 15);
    
    lv_obj_set_style_pad_left(setting_uart_dd, 2, 0);
    lv_obj_set_style_pad_top(setting_uart_dd, 1, 0);
    lv_obj_set_style_pad_bottom(setting_uart_dd, 0, 0);
    
    lv_obj_align(setting_uart_dd, LV_ALIGN_TOP_MID, 0, 50);
    lv_obj_set_style_bg_opa(setting_uart_dd, LV_OPA_TRANSP, 0); //背景完全透明
    lv_obj_set_style_border_width(setting_uart_dd, 0, 0);       //去掉边框
    lv_obj_set_style_shadow_width(setting_uart_dd, 0, 0);       //去掉阴影
    lv_dropdown_clear_options(setting_uart_dd);
 
    lv_dropdown_set_selected_highlight(setting_uart_dd, true);
    lv_dropdown_add_option(setting_uart_dd, "Micro USB", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(setting_uart_dd, "UART1", LV_DROPDOWN_POS_LAST);
    lv_obj_add_event_cb(setting_uart_dd, dd_open_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(setting_uart_dd, key_cb, LV_EVENT_KEY, NULL);
    
    lv_obj_t *uart_dd_list = lv_dropdown_get_list(setting_uart_dd);
    lv_obj_set_style_bg_color(uart_dd_list, lv_color_hex(0x888888), 0);
    lv_obj_set_style_text_line_space(uart_dd_list, 0, LV_PART_MAIN);

    lv_obj_set_style_bg_opa(uart_dd_list, LV_OPA_90, 0);   //列表背景
    lv_obj_set_style_border_width(uart_dd_list, 0, 0);
    lv_obj_set_style_shadow_width(uart_dd_list, 0, 0);
    lv_obj_set_style_pad_all(uart_dd_list, 3, 0);

    lv_obj_set_style_outline_width(setting_uart_dd, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_color(setting_uart_dd, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(setting_uart_dd, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(setting_uart_dd, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_dropdown_set_selected(setting_uart_dd, list_index3);
    lv_obj_add_flag(setting_uart_dd, LV_OBJ_FLAG_HIDDEN);

//开关标题    
    setting_send_label = lv_label_create(uart_page);
    lv_label_set_text(setting_send_label, "Send test");
    lv_obj_align(setting_send_label, LV_ALIGN_TOP_MID, -30, 67);
    lv_obj_set_style_text_color(setting_send_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(setting_send_label, &lv_font_montserrat_12, 0); 
    lv_obj_add_flag(setting_send_label, LV_OBJ_FLAG_HIDDEN);

//uart_send开关
    setting_send_switch = lv_switch_create(uart_page);
    lv_obj_set_size(setting_send_switch, 24, 12);
    lv_obj_align(setting_send_switch, LV_ALIGN_TOP_MID, 40, 68);
    lv_obj_set_style_bg_color(setting_send_switch, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(setting_send_switch, LV_OPA_30, 0);
    lv_obj_set_style_bg_grad_dir(setting_send_switch, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_flag(setting_send_switch, LV_OBJ_FLAG_HIDDEN);
    if (uart_send_flag) {
        lv_obj_add_state(setting_send_switch, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(setting_send_switch, btn_setting_switch, LV_EVENT_VALUE_CHANGED, NULL);


//开关标题    
    setting_ble_label = lv_label_create(uart_page);
    lv_label_set_text(setting_ble_label, "Send ble");
    lv_obj_align(setting_ble_label, LV_ALIGN_TOP_MID, -33, 84);
    lv_obj_set_style_text_color(setting_ble_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(setting_ble_label, &lv_font_montserrat_12, 0); 
    lv_obj_add_flag(setting_ble_label, LV_OBJ_FLAG_HIDDEN);

//uart_send开关
    setting_ble_switch = lv_switch_create(uart_page);
    lv_obj_set_size(setting_ble_switch, 24, 12);
    lv_obj_align(setting_ble_switch, LV_ALIGN_TOP_MID, 40, 85);
    lv_obj_set_style_bg_color(setting_ble_switch, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(setting_ble_switch, LV_OPA_30, 0);
    lv_obj_set_style_bg_grad_dir(setting_ble_switch, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_flag(setting_ble_switch, LV_OBJ_FLAG_HIDDEN);
    if (uart_ble_flag) {
        lv_obj_add_state(setting_ble_switch, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(setting_ble_switch, btn_setting_switch, LV_EVENT_VALUE_CHANGED, NULL);


//setting_return返回按键
    setting_return_btn = lv_btn_create(uart_page);
    lv_obj_set_size(setting_return_btn ,120, 15);
    lv_obj_align(setting_return_btn, LV_ALIGN_TOP_MID, 0, 100);
    lv_obj_t *return_label = lv_label_create(setting_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_LEFT_MID, -10, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(setting_return_btn, 0, 0);
    lv_obj_set_style_outline_width(setting_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(setting_return_btn, 0, 0);  
    lv_obj_set_style_bg_opa(setting_return_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(setting_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(setting_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(setting_return_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(setting_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(setting_return_btn, btn_setting_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(setting_return_btn, LV_OBJ_FLAG_HIDDEN);
}
