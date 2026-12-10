#include "Menu_blue.h"

lv_obj_t *blue_page;
lv_obj_t *blue_title;
lv_obj_t *blue_return_btn;
lv_obj_t *blue_connect_btn;
lv_obj_t *blue_tx_btn;
lv_obj_t *blue_rx_raw_btn;
lv_obj_t *blue_rx_plot_btn;


static lv_obj_t *connect_title;
static lv_obj_t *connect_switch;
static lv_obj_t *connect_switch_label;
static lv_obj_t *connect_info_dd;
static lv_obj_t *connect_return_btn;

lv_obj_t *send_title;
lv_obj_t *send_switch;
lv_obj_t *send_switch_label;
lv_obj_t *send_mode_dd;
lv_obj_t *send_return_btn;

lv_obj_t *blue_raw_title;
lv_obj_t *blue_raw_text;
lv_obj_t *blue_raw_return_btn;

lv_obj_t *blue_plot_title;
lv_obj_t *blue_plot_canvas;
lv_obj_t *blue_plot_resize_btn;
lv_obj_t *blue_plot_return_btn;

bool blue_start = false;
bool blue_send_flag = false;

static uint8_t list_index1 = 0;

static void dd_open_cb(lv_event_t *e)
{
    dd_opened = !dd_opened;
    if (!dd_opened) {
        uint16_t selected = lv_dropdown_get_selected(lv_event_get_target(e));
        lv_obj_clear_state(send_switch, LV_STATE_CHECKED);
        blue_send_flag = false;
        ble_sendmodeset(selected);
    }
}

static void key_cb(lv_event_t *e)
{
    uint32_t key = lv_event_get_key(e);
    lv_obj_t *dd = lv_event_get_target(e);
    
    if (dd == send_mode_dd) {
        if(key == LV_KEY_UP) {
            list_index1++;
            if (list_index1 >= 2) {
                list_index1 = 0;
            } 
            lv_dropdown_set_selected(dd, list_index1);
        } else if(key == LV_KEY_DOWN) {
            if (list_index1 == 0) {
                list_index1 = 2 - 1;
            } else {
                list_index1--;
            }
            lv_dropdown_set_selected(dd, list_index1);
        } 
    }
}

static void btn_send_switch(lv_event_t *e)
{
    if (blue_start) {
        lv_obj_t * sw = lv_event_get_target(e);
        bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
        if (on) {
            blue_send_flag = true;
        } else {
            blue_send_flag = false;
        }
    } else {
        infor_flag = true;
        Menu_inforbuffer_clear();
        lv_label_set_text(infor_label, "BLE is OFF!");
        lv_obj_clear_state(send_switch, LV_STATE_CHECKED);
    }
}

static void btn_connect_switch(lv_event_t *e)
{
    lv_obj_t * sw = lv_event_get_target(e);
    bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
    if (on) {
        blue_start = true;
        ble_start();
    } else {
        blue_start = false;
        blue_send_flag = false;
        lv_obj_clear_state(send_switch, LV_STATE_CHECKED);
        ble_stop();
    }
}

static void btn_blue_return_cb(lv_event_t *e)
{
    lv_group_remove_all_objs(main_group);
    if (blue_page != NULL) {
        lv_obj_del_async(blue_page);
        blue_page = NULL;
    }
    lv_obj_clear_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, blue_btn);
    lv_group_add_obj(main_group, angle_btn);
    lv_group_add_obj(main_group, speed_btn);
    lv_group_add_obj(main_group, clock_btn);
    lv_group_add_obj(main_group, wifi_btn);
    lv_group_add_obj(main_group, menu_return_btn);
    lv_group_add_obj(main_group, wave_btn);
    lv_group_add_obj(main_group, i2c_btn);
    lv_group_add_obj(main_group, uart_btn);
    lv_scr_load(home_page);
}

static void btn_goto_send(lv_event_t *e)
{
    lv_obj_add_flag(blue_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_tx_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_rx_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_rx_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(send_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(send_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(send_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(send_mode_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(send_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, send_switch);
    lv_group_add_obj(main_group, send_mode_dd);
    lv_group_add_obj(main_group, send_return_btn);
}

static void btn_goto_plot(lv_event_t *e)
{
    ble_receivebuff_clear();
    for (uint8_t x = 0; x < 120; x++) { 
        lv_canvas_set_px(blue_plot_canvas, x, CANAVS_MID, lv_color_hex(0xFF0000)); 
        lv_canvas_set_px(blue_plot_canvas, x, CANAVS_MID - 1, lv_color_hex(0xFF0000)); 
    }

    lv_obj_add_flag(blue_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_tx_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_rx_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_rx_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(blue_plot_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_plot_canvas, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_plot_resize_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_plot_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, blue_plot_resize_btn);
    lv_group_add_obj(main_group, blue_plot_return_btn);
}

static void btn_goto_raw(lv_event_t *e)
{
    ble_receivebuff_clear();

    lv_obj_add_flag(blue_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_tx_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_rx_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_rx_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(blue_raw_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_raw_text, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_raw_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, blue_raw_return_btn);
}

static void btn_goto_connect(lv_event_t *e)
{
    lv_obj_add_flag(blue_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_tx_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_rx_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_rx_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(connect_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(connect_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(connect_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(connect_info_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(connect_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, connect_switch);
    lv_group_add_obj(main_group, connect_info_dd);
    lv_group_add_obj(main_group, connect_return_btn);
}

static void btn_connect_return(lv_event_t *e)
{
    lv_obj_add_flag(connect_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(connect_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(connect_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(connect_info_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(connect_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(blue_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_tx_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_rx_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_rx_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, blue_connect_btn);
    lv_group_add_obj(main_group, blue_tx_btn);
    lv_group_add_obj(main_group, blue_rx_raw_btn);
    lv_group_add_obj(main_group, blue_rx_plot_btn);
    lv_group_add_obj(main_group, blue_return_btn);
}

static void btn_plot_return(lv_event_t *e)
{
    lv_canvas_fill_bg(blue_plot_canvas, lv_color_hex(0x888888), LV_OPA_COVER);
    ble_draw_clear();

    lv_obj_add_flag(blue_plot_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_plot_canvas, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_plot_resize_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_plot_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(blue_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_tx_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_rx_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_rx_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, blue_rx_plot_btn);
    lv_group_add_obj(main_group, blue_return_btn);
    lv_group_add_obj(main_group, blue_connect_btn);
    lv_group_add_obj(main_group, blue_tx_btn);
    lv_group_add_obj(main_group, blue_rx_raw_btn);
}

static void btn_raw_return(lv_event_t *e)
{
    lv_textarea_set_text(blue_raw_text, "");

    lv_obj_add_flag(blue_raw_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_raw_text, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(blue_raw_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(blue_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_tx_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_rx_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_rx_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, blue_rx_raw_btn);
    lv_group_add_obj(main_group, blue_rx_plot_btn);
    lv_group_add_obj(main_group, blue_return_btn);
    lv_group_add_obj(main_group, blue_connect_btn);
    lv_group_add_obj(main_group, blue_tx_btn);
}

static void btn_send_return(lv_event_t *e)
{
    lv_obj_add_flag(send_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(send_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(send_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(send_mode_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(send_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(blue_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_connect_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_tx_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_rx_raw_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_rx_plot_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(blue_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, blue_tx_btn);
    lv_group_add_obj(main_group, blue_rx_raw_btn);
    lv_group_add_obj(main_group, blue_rx_plot_btn);
    lv_group_add_obj(main_group, blue_return_btn);
    lv_group_add_obj(main_group, blue_connect_btn);
}

void Menu_BLUE_Init(void)
{
    blue_page = lv_obj_create(NULL);

//blue标题
    blue_title = lv_label_create(blue_page);
    lv_label_set_text(blue_title, "BLUETOOTH");
    lv_obj_align(blue_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(blue_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(blue_title, &lv_font_montserrat_10, 0); //10号字体

//blue_send按钮
    blue_connect_btn = lv_btn_create(blue_page);
    lv_obj_set_size(blue_connect_btn ,120, 15);
    lv_obj_align(blue_connect_btn, LV_ALIGN_TOP_MID, 0, 15);
    lv_obj_t *connect_label = lv_label_create(blue_connect_btn);
    lv_label_set_text(connect_label, "Connect");
    lv_obj_align(connect_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(connect_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(connect_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(blue_connect_btn, 0, 0);
    lv_obj_set_style_outline_width(blue_connect_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(blue_connect_btn, 0, 0);  
    lv_obj_set_style_bg_opa(blue_connect_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(blue_connect_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(blue_connect_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(blue_connect_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(blue_connect_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(blue_connect_btn, btn_goto_connect, LV_EVENT_CLICKED, NULL);

//blue_return按钮
    blue_tx_btn = lv_btn_create(blue_page);
    lv_obj_set_size(blue_tx_btn ,120, 15);
    lv_obj_align(blue_tx_btn, LV_ALIGN_TOP_MID, 0, 32);
    lv_obj_t *tx_label = lv_label_create(blue_tx_btn);
    lv_label_set_text(tx_label, "Blue_Send");
    lv_obj_align(tx_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(tx_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(tx_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(blue_tx_btn, 0, 0);
    lv_obj_set_style_outline_width(blue_tx_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(blue_tx_btn, 0, 0);  
    lv_obj_set_style_bg_opa(blue_tx_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(blue_tx_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(blue_tx_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(blue_tx_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(blue_tx_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(blue_tx_btn, btn_goto_send, LV_EVENT_CLICKED, NULL);

//blue_return按钮
    blue_rx_raw_btn = lv_btn_create(blue_page);
    lv_obj_set_size(blue_rx_raw_btn ,120, 15);
    lv_obj_align(blue_rx_raw_btn, LV_ALIGN_TOP_MID, 0, 49);
    lv_obj_t *rx_raw_label = lv_label_create(blue_rx_raw_btn);
    lv_label_set_text(rx_raw_label, "Blue_RXraw");
    lv_obj_align(rx_raw_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(rx_raw_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(rx_raw_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(blue_rx_raw_btn, 0, 0);
    lv_obj_set_style_outline_width(blue_rx_raw_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(blue_rx_raw_btn, 0, 0);  
    lv_obj_set_style_bg_opa(blue_rx_raw_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(blue_rx_raw_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(blue_rx_raw_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(blue_rx_raw_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(blue_rx_raw_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(blue_rx_raw_btn, btn_goto_raw, LV_EVENT_CLICKED, NULL);

//blue_return按钮
    blue_rx_plot_btn = lv_btn_create(blue_page);
    lv_obj_set_size(blue_rx_plot_btn ,120, 15);
    lv_obj_align(blue_rx_plot_btn, LV_ALIGN_TOP_MID, 0, 66);
    lv_obj_t *rx_plot_label = lv_label_create(blue_rx_plot_btn);
    lv_label_set_text(rx_plot_label, "Blue_RXplot");
    lv_obj_align(rx_plot_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(rx_plot_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(rx_plot_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(blue_rx_plot_btn, 0, 0);
    lv_obj_set_style_outline_width(blue_rx_plot_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(blue_rx_plot_btn, 0, 0);  
    lv_obj_set_style_bg_opa(blue_rx_plot_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(blue_rx_plot_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(blue_rx_plot_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(blue_rx_plot_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(blue_rx_plot_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(blue_rx_plot_btn, btn_goto_plot, LV_EVENT_CLICKED, NULL);

//blue_return按钮
    blue_return_btn = lv_btn_create(blue_page);
    lv_obj_set_size(blue_return_btn ,120, 15);
    lv_obj_align(blue_return_btn, LV_ALIGN_TOP_MID, 0, 83);
    lv_obj_t *return_label = lv_label_create(blue_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(blue_return_btn, 0, 0);
    lv_obj_set_style_outline_width(blue_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(blue_return_btn, 0, 0);  
    lv_obj_set_style_bg_opa(blue_return_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(blue_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(blue_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(blue_return_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(blue_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(blue_return_btn, btn_blue_return_cb, LV_EVENT_CLICKED, NULL);


//主页图片
    lv_obj_set_style_bg_img_src(blue_page, &kanna128_mohu, 0);
    lv_obj_set_style_bg_color(blue_page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(blue_page, LV_OPA_COVER, 0);     // 不透明，强制覆盖
}

void Menu_BLUEConnect_Init(void)
{
//connect标题
    connect_title = lv_label_create(blue_page);
    lv_label_set_text(connect_title, "CONNECT");
    lv_obj_align(connect_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(connect_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(connect_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(connect_title, LV_OBJ_FLAG_HIDDEN);

//开关标题    
    connect_switch_label = lv_label_create(blue_page);
    lv_label_set_text(connect_switch_label, "OFF/ON");
    lv_obj_align(connect_switch_label, LV_ALIGN_TOP_MID, -33, 15);
    lv_obj_set_style_text_color(connect_switch_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(connect_switch_label, &lv_font_montserrat_12, 0); 
    lv_obj_add_flag(connect_switch_label, LV_OBJ_FLAG_HIDDEN);

//connect开关
    connect_switch = lv_switch_create(blue_page);
    lv_obj_set_size(connect_switch, 24, 12);
    lv_obj_align(connect_switch, LV_ALIGN_TOP_MID, 40, 16);
    lv_obj_set_style_bg_color(connect_switch, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(connect_switch, LV_OPA_30, 0);
    lv_obj_set_style_bg_grad_dir(connect_switch, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_flag(connect_switch, LV_OBJ_FLAG_HIDDEN);
    if (blue_start) {
        lv_obj_add_state(connect_switch, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(connect_switch, btn_connect_switch, LV_EVENT_VALUE_CHANGED, NULL);

//info下拉框
    connect_info_dd = lv_dropdown_create(blue_page);
    lv_dropdown_set_text(connect_info_dd, "Info");
    lv_obj_set_style_text_font(connect_info_dd, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_align(connect_info_dd, LV_TEXT_ALIGN_LEFT, 0);
    lv_obj_set_size(connect_info_dd, 120, 15);
    
    lv_obj_set_style_pad_left(connect_info_dd, 2, 0);
    lv_obj_set_style_pad_top(connect_info_dd, 1, 0);
    lv_obj_set_style_pad_bottom(connect_info_dd, 0, 0);
    
    lv_obj_align(connect_info_dd, LV_ALIGN_TOP_MID, 0, 31);
    lv_obj_set_style_bg_opa(connect_info_dd, LV_OPA_TRANSP, 0); //背景完全透明
    lv_obj_set_style_border_width(connect_info_dd, 0, 0);       //去掉边框
    lv_obj_set_style_shadow_width(connect_info_dd, 0, 0);       //去掉阴影
    lv_dropdown_clear_options(connect_info_dd);
 
    lv_dropdown_set_selected_highlight(connect_info_dd, false);
    lv_dropdown_add_option(connect_info_dd, "Name:ESP32_BOX", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(connect_info_dd, "No Passwd", LV_DROPDOWN_POS_LAST);

    lv_obj_t *info_dd_list = lv_dropdown_get_list(connect_info_dd);
    lv_obj_set_style_bg_color(info_dd_list, lv_color_hex(0x888888), 0);
    lv_obj_set_style_text_line_space(info_dd_list, 0, LV_PART_MAIN);

    lv_obj_set_style_bg_opa(info_dd_list, LV_OPA_90, 0);   //列表背景
    lv_obj_set_style_border_width(info_dd_list, 0, 0);
    lv_obj_set_style_shadow_width(info_dd_list, 0, 0);
    lv_obj_set_style_pad_all(info_dd_list, 3, 0);

    lv_obj_set_style_outline_width(connect_info_dd, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_color(connect_info_dd, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(connect_info_dd, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(connect_info_dd, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_flag(connect_info_dd, LV_OBJ_FLAG_HIDDEN);

//connect_return_btn返回按键
    connect_return_btn = lv_btn_create(blue_page);
    lv_obj_set_size(connect_return_btn ,120, 15);
    lv_obj_align(connect_return_btn, LV_ALIGN_TOP_MID, 0, 49);
    lv_obj_t *return_label = lv_label_create(connect_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_LEFT_MID, -10, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(connect_return_btn, 0, 0);
    lv_obj_set_style_outline_width(connect_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(connect_return_btn, 0, 0);  
    lv_obj_set_style_bg_opa(connect_return_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(connect_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(connect_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(connect_return_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(connect_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(connect_return_btn, btn_connect_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(connect_return_btn, LV_OBJ_FLAG_HIDDEN);
}

void Menu_BLUESend_Init(void)
{
//connect标题
    send_title = lv_label_create(blue_page);
    lv_label_set_text(send_title, "SEND");
    lv_obj_align(send_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(send_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(send_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(send_title, LV_OBJ_FLAG_HIDDEN);

//开关标题    
    send_switch_label = lv_label_create(blue_page);
    lv_label_set_text(send_switch_label, "OFF/ON");
    lv_obj_align(send_switch_label, LV_ALIGN_TOP_MID, -33, 15);
    lv_obj_set_style_text_color(send_switch_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(send_switch_label, &lv_font_montserrat_12, 0); 
    lv_obj_add_flag(send_switch_label, LV_OBJ_FLAG_HIDDEN);

//send开关
    send_switch = lv_switch_create(blue_page);
    lv_obj_set_size(send_switch, 24, 12);
    lv_obj_align(send_switch, LV_ALIGN_TOP_MID, 40, 16);
    lv_obj_set_style_bg_color(send_switch, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(send_switch, LV_OPA_30, 0);
    lv_obj_set_style_bg_grad_dir(send_switch, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_flag(send_switch, LV_OBJ_FLAG_HIDDEN);
    if (blue_send_flag) {
        lv_obj_add_state(send_switch, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(send_switch, btn_send_switch, LV_EVENT_VALUE_CHANGED, NULL);

//info下拉框
    send_mode_dd = lv_dropdown_create(blue_page);
    lv_dropdown_set_text(send_mode_dd, "Send Mode");
    lv_obj_set_style_text_font(send_mode_dd, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_align(send_mode_dd, LV_TEXT_ALIGN_LEFT, 0);
    lv_obj_set_size(send_mode_dd, 120, 15);
    
    lv_obj_set_style_pad_left(send_mode_dd, 2, 0);
    lv_obj_set_style_pad_top(send_mode_dd, 1, 0);
    lv_obj_set_style_pad_bottom(send_mode_dd, 0, 0);
    
    lv_obj_align(send_mode_dd, LV_ALIGN_TOP_MID, 0, 31);
    lv_obj_set_style_bg_opa(send_mode_dd, LV_OPA_TRANSP, 0); //背景完全透明
    lv_obj_set_style_border_width(send_mode_dd, 0, 0);       //去掉边框
    lv_obj_set_style_shadow_width(send_mode_dd, 0, 0);       //去掉阴影
    lv_dropdown_clear_options(send_mode_dd);
 
    lv_dropdown_set_selected_highlight(send_mode_dd, true);
    lv_dropdown_add_option(send_mode_dd, "Send test", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(send_mode_dd, "Send UART RX", LV_DROPDOWN_POS_LAST);

    lv_obj_t *mode_dd_list = lv_dropdown_get_list(send_mode_dd);
    lv_obj_set_style_bg_color(mode_dd_list, lv_color_hex(0x888888), 0);
    lv_obj_set_style_text_line_space(mode_dd_list, 0, LV_PART_MAIN);

    lv_obj_set_style_bg_opa(mode_dd_list, LV_OPA_90, 0);   //列表背景
    lv_obj_set_style_border_width(mode_dd_list, 0, 0);
    lv_obj_set_style_shadow_width(mode_dd_list, 0, 0);
    lv_obj_set_style_pad_all(mode_dd_list, 3, 0);

    lv_obj_set_style_outline_width(send_mode_dd, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_color(send_mode_dd, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(send_mode_dd, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(send_mode_dd, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(send_mode_dd, dd_open_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(send_mode_dd, key_cb, LV_EVENT_KEY, NULL);
    lv_dropdown_set_selected(send_mode_dd, list_index1);
    lv_obj_add_flag(send_mode_dd, LV_OBJ_FLAG_HIDDEN);

//connect_return_btn返回按键
    send_return_btn = lv_btn_create(blue_page);
    lv_obj_set_size(send_return_btn ,120, 15);
    lv_obj_align(send_return_btn, LV_ALIGN_TOP_MID, 0, 49);
    lv_obj_t *return_label = lv_label_create(send_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_LEFT_MID, -10, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(send_return_btn, 0, 0);
    lv_obj_set_style_outline_width(send_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(send_return_btn, 0, 0);  
    lv_obj_set_style_bg_opa(send_return_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(send_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(send_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(send_return_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(send_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(send_return_btn, btn_send_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(send_return_btn, LV_OBJ_FLAG_HIDDEN);
}

void Menu_BLUERaw_Init(void)
{
//raw标题
    blue_raw_title = lv_label_create(blue_page);
    lv_label_set_text(blue_raw_title, "RAW");
    lv_obj_align(blue_raw_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(blue_raw_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(blue_raw_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(blue_raw_title, LV_OBJ_FLAG_HIDDEN);

//blue_raw_text接收区
    blue_raw_text = lv_textarea_create(blue_page);
    lv_obj_set_size(blue_raw_text, 120, 90);
    lv_obj_align(blue_raw_text, LV_ALIGN_TOP_MID, 0, 15);
    lv_obj_set_style_bg_color(blue_raw_text, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(blue_raw_text, LV_OPA_60, 0);
    // 去掉边框、阴影
    lv_obj_set_style_border_width(blue_raw_text, 0, 0);
    lv_obj_set_style_shadow_width(blue_raw_text, 0, 0);
    // 文字颜色不透明
    lv_obj_set_style_text_color(blue_raw_text,lv_color_hex(0x0066ff), 0);
    lv_obj_set_style_text_font(blue_raw_text, &lv_font_montserrat_10, 0);
    // 关闭光标（不需要编辑）
    // lv_textarea_set_cursor_click_pos(blue_raw_text, false);
    lv_textarea_set_one_line(blue_raw_text, false);
    lv_obj_add_flag(blue_raw_text, LV_OBJ_FLAG_HIDDEN);

//uart_return按钮
    blue_raw_return_btn = lv_btn_create(blue_page);
    lv_obj_set_size(blue_raw_return_btn ,120, 15);
    lv_obj_align(blue_raw_return_btn, LV_ALIGN_BOTTOM_MID, 0, -4);
    lv_obj_t *return_label = lv_label_create(blue_raw_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    // lv_obj_set_style_outline_width(blue_raw_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_border_width(blue_raw_return_btn, 0, 0);
    lv_obj_set_style_shadow_width(blue_raw_return_btn, 0, 0);  
    lv_obj_set_style_bg_color(blue_raw_return_btn, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(blue_raw_return_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(blue_raw_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_event_cb(blue_raw_return_btn, btn_raw_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(blue_raw_return_btn, LV_OBJ_FLAG_HIDDEN);


}

void Menu_BLUEPlot_Init(void)
{
//plot标题
    blue_plot_title = lv_label_create(blue_page);
    lv_label_set_text(blue_plot_title, "PLOT");
    lv_obj_align(blue_plot_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(blue_plot_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(blue_plot_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(blue_plot_title, LV_OBJ_FLAG_HIDDEN);

//plot画布
    blue_plot_canvas = lv_canvas_create(blue_page);
    lv_canvas_set_buffer(blue_plot_canvas, canvas_buf, 120, 90, LV_IMG_CF_TRUE_COLOR);
    lv_obj_set_size(blue_plot_canvas, 120, 90);
    lv_obj_align(blue_plot_canvas, LV_ALIGN_TOP_MID, 0, 15);
    lv_canvas_fill_bg(blue_plot_canvas, lv_color_hex(0x888888), LV_OPA_COVER);
    lv_obj_set_style_img_opa(blue_plot_canvas, LV_OPA_60, 0);
    // 去掉边框、阴影
    lv_obj_set_style_border_width(blue_plot_canvas, 0, 0);
    lv_obj_set_style_shadow_width(blue_plot_canvas, 0, 0);
    lv_obj_add_flag(blue_plot_canvas, LV_OBJ_FLAG_HIDDEN);

//blue_plot_resize_btn按钮
    blue_plot_resize_btn = lv_btn_create(blue_page);
    lv_obj_set_size(blue_plot_resize_btn ,50, 15);
    lv_obj_align(blue_plot_resize_btn, LV_ALIGN_BOTTOM_MID, -32, -4);
    lv_obj_t *resize_label = lv_label_create(blue_plot_resize_btn);
    lv_label_set_text(resize_label, "[ + ]");
    lv_obj_align(resize_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(resize_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(resize_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(blue_plot_resize_btn, 0, 0);
    lv_obj_set_style_shadow_width(blue_plot_resize_btn, 0, 0);  
    lv_obj_set_style_bg_opa(blue_plot_resize_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(blue_plot_resize_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(blue_plot_resize_btn, lv_color_hex(0xB0D8F5), 0);
    lv_obj_add_flag(blue_plot_resize_btn, LV_OBJ_FLAG_HIDDEN);
    // lv_obj_add_event_cb(blue_plot_resize_btn, btn_, LV_EVENT_CLICKED, NULL);

//adc_return按钮
    blue_plot_return_btn = lv_btn_create(blue_page);
    lv_obj_set_size(blue_plot_return_btn ,50, 15);
    lv_obj_align(blue_plot_return_btn, LV_ALIGN_BOTTOM_MID, 32, -4);
    lv_obj_t *return_label = lv_label_create(blue_plot_return_btn);
    lv_label_set_text(return_label, ">");
    lv_obj_align(return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(blue_plot_return_btn, 0, 0);
    lv_obj_set_style_shadow_width(blue_plot_return_btn, 0, 0);  
    lv_obj_set_style_bg_color(blue_plot_return_btn, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(blue_plot_return_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(blue_plot_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_event_cb(blue_plot_return_btn, btn_plot_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(blue_plot_return_btn, LV_OBJ_FLAG_HIDDEN);
}
