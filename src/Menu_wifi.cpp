#include <Menu_wifi.h>

lv_obj_t *wifi_page;
lv_obj_t *wifi_title;
lv_obj_t *wifi_return_btn;
lv_obj_t *wifi_connect_btn;
lv_obj_t *wifi_tcp_btn;
lv_obj_t *wifi_udp_btn;
lv_obj_t *wifi_setting_btn;

lv_obj_t *connect_title;
lv_obj_t *connect_label;
lv_obj_t *connect_switch;
lv_obj_t *connect_return_btn;




static void btn_wifi_return_cb(lv_event_t *e)
{
    lv_group_remove_all_objs(main_group);
    if (wifi_page != NULL) {
        lv_obj_del_async(wifi_page);
        wifi_page = NULL;
    }
    lv_obj_clear_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, wifi_btn);
    lv_group_add_obj(main_group, menu_return_btn);
    lv_group_add_obj(main_group, wave_btn);
    lv_group_add_obj(main_group, i2c_btn);
    lv_group_add_obj(main_group, uart_btn);
    lv_group_add_obj(main_group, blue_btn);
    lv_group_add_obj(main_group, angle_btn);
    lv_group_add_obj(main_group, speed_btn);
    lv_group_add_obj(main_group, clock_btn);
    lv_scr_load(home_page);
}

static void btn_goto_connect(lv_event_t *e)
{
    // lv_obj_add_flag(wifi_title, LV_OBJ_FLAG_HIDDEN);
    // lv_obj_add_flag(wifi_connect_btn, LV_OBJ_FLAG_HIDDEN);
    // lv_obj_add_flag(wifi_tcp_btn, LV_OBJ_FLAG_HIDDEN);
    // lv_obj_add_flag(wifi_udp_btn, LV_OBJ_FLAG_HIDDEN);
    // lv_obj_add_flag(wifi_return_btn, LV_OBJ_FLAG_HIDDEN);
    // lv_obj_add_flag(wifi_setting_btn, LV_OBJ_FLAG_HIDDEN);
    // lv_group_remove_all_objs(main_group);

    // lv_obj_clear_flag(connect_title, LV_OBJ_FLAG_HIDDEN);
    // lv_obj_clear_flag(connect_label, LV_OBJ_FLAG_HIDDEN);
    // lv_obj_clear_flag(connect_switch, LV_OBJ_FLAG_HIDDEN);
    // lv_obj_clear_flag(pwm_switch_label, LV_OBJ_FLAG_HIDDEN);
    // lv_obj_clear_flag(pwm_return_btn, LV_OBJ_FLAG_HIDDEN);

    // lv_group_add_obj(main_group, pwm_duration_dd);
    // lv_group_add_obj(main_group, pwm_switch);
    // lv_group_add_obj(main_group, pwm_return_btn);
}

void Menu_WIFI_Init(void)
{
    wifi_page = lv_obj_create(NULL);

    //wifi标题
    wifi_title = lv_label_create(wifi_page);
    lv_label_set_text(wifi_title, "WIFI");
    lv_obj_align(wifi_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(wifi_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(wifi_title, &lv_font_montserrat_10, 0);

    //wifi_connect按钮
    wifi_connect_btn = lv_btn_create(wifi_page);
    lv_obj_set_size(wifi_connect_btn ,120, 15);
    lv_obj_align(wifi_connect_btn, LV_ALIGN_TOP_MID, 0, 15);
    lv_obj_t *connect_label = lv_label_create(wifi_connect_btn);
    lv_label_set_text(connect_label, "Connect");
    lv_obj_align(connect_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(connect_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(connect_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(wifi_connect_btn, 0, 0);
    lv_obj_set_style_outline_width(wifi_connect_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(wifi_connect_btn, 0, 0);
    lv_obj_set_style_bg_opa(wifi_connect_btn, LV_OPA_0, 0);
    lv_obj_set_style_bg_grad_dir(wifi_connect_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(wifi_connect_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(wifi_connect_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(wifi_connect_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(wifi_connect_btn, btn_goto_connect, LV_EVENT_CLICKED, NULL);

    //wifi_tcp按钮
    wifi_tcp_btn = lv_btn_create(wifi_page);
    lv_obj_set_size(wifi_tcp_btn ,120, 15);
    lv_obj_align(wifi_tcp_btn, LV_ALIGN_TOP_MID, 0, 32);
    lv_obj_t *tcp_label = lv_label_create(wifi_tcp_btn);
    lv_label_set_text(tcp_label, "TCP Mode");
    lv_obj_align(tcp_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(tcp_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(tcp_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(wifi_tcp_btn, 0, 0);
    lv_obj_set_style_outline_width(wifi_tcp_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(wifi_tcp_btn, 0, 0);
    lv_obj_set_style_bg_opa(wifi_tcp_btn, LV_OPA_0, 0);
    lv_obj_set_style_bg_grad_dir(wifi_tcp_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(wifi_tcp_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(wifi_tcp_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(wifi_tcp_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    // lv_obj_add_event_cb(wifi_tcp_btn, btn_wifi_tcp, LV_EVENT_CLICKED, NULL);

    //wifi_udp按钮
    wifi_udp_btn = lv_btn_create(wifi_page);
    lv_obj_set_size(wifi_udp_btn ,120, 15);
    lv_obj_align(wifi_udp_btn, LV_ALIGN_TOP_MID, 0, 49);
    lv_obj_t *udp_label = lv_label_create(wifi_udp_btn);
    lv_label_set_text(udp_label, "UDP Mode");
    lv_obj_align(udp_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(udp_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(udp_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(wifi_udp_btn, 0, 0);
    lv_obj_set_style_outline_width(wifi_udp_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(wifi_udp_btn, 0, 0);
    lv_obj_set_style_bg_opa(wifi_udp_btn, LV_OPA_0, 0);
    lv_obj_set_style_bg_grad_dir(wifi_udp_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(wifi_udp_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(wifi_udp_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(wifi_udp_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    // lv_obj_add_event_cb(wifi_udp_btn, btn_wifi_udp, LV_EVENT_CLICKED, NULL);

    //wifi_setting按钮
    wifi_setting_btn = lv_btn_create(wifi_page);
    lv_obj_set_size(wifi_setting_btn ,120, 15);
    lv_obj_align(wifi_setting_btn, LV_ALIGN_TOP_MID, 0, 66);
    lv_obj_t *setting_label = lv_label_create(wifi_setting_btn);
    lv_label_set_text(setting_label, "Setting");
    lv_obj_align(setting_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(setting_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(setting_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(wifi_setting_btn, 0, 0);
    lv_obj_set_style_outline_width(wifi_setting_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(wifi_setting_btn, 0, 0);
    lv_obj_set_style_bg_opa(wifi_setting_btn, LV_OPA_0, 0);
    lv_obj_set_style_bg_grad_dir(wifi_setting_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(wifi_setting_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(wifi_setting_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(wifi_setting_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    // lv_obj_add_event_cb(wifi_setting_btn, btn_wifi_setting, LV_EVENT_CLICKED, NULL);

    //wifi_return按钮
    wifi_return_btn = lv_btn_create(wifi_page);
    lv_obj_set_size(wifi_return_btn ,120, 15);
    lv_obj_align(wifi_return_btn, LV_ALIGN_TOP_MID, 0, 83);
    lv_obj_t *return_label = lv_label_create(wifi_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(wifi_return_btn, 0, 0);
    lv_obj_set_style_outline_width(wifi_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(wifi_return_btn, 0, 0);
    lv_obj_set_style_bg_opa(wifi_return_btn, LV_OPA_0, 0);
    lv_obj_set_style_bg_grad_dir(wifi_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(wifi_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(wifi_return_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(wifi_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(wifi_return_btn, btn_wifi_return_cb, LV_EVENT_CLICKED, NULL);

    //背景图
    lv_obj_set_style_bg_img_src(wifi_page, &kanna128_mohu, 0);
    lv_obj_set_style_bg_color(wifi_page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(wifi_page, LV_OPA_COVER, 0);
}

void Menu_WIFIConnect_Init(void)
{

}

