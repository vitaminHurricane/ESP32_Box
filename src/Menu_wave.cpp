#include <Menu_wave.h>

lv_obj_t *wave_page;
lv_obj_t *wave_title;
lv_obj_t *wave_pwm_btn;
lv_obj_t *wave_adc_btn;
lv_obj_t *wave_return_btn;

lv_obj_t *wave_pwm_title;
lv_obj_t *pwm_duration_dd;
lv_obj_t *pwm_switch_label;
lv_obj_t *pwm_switch;
lv_obj_t *pwm_return_btn;

lv_obj_t *wave_adc_title;
lv_obj_t *adc_canvas;
lv_obj_t *adc_label;
lv_obj_t *adc_val_label;
lv_obj_t *adc_start_btn;
lv_obj_t *adc_return_btn;


bool pwm_flag = false;
char voltage_buff[10];

static uint8_t list_index1 = 0;

static void dd_open_cb(lv_event_t *e)
{
    dd_opened = !dd_opened;
    if (!dd_opened) {
        uint16_t selected = lv_dropdown_get_selected(lv_event_get_target(e));
        PWM_DutySet(selected);
    }
}

static void key_cb(lv_event_t *e)
{
    uint32_t key = lv_event_get_key(e);
    lv_obj_t *dd = lv_event_get_target(e);
    
    if (dd == pwm_duration_dd) {
        if(key == LV_KEY_UP) {
            list_index1++;
            if (list_index1 >= 6) {
                list_index1 = 0;
            } 
            lv_dropdown_set_selected(dd, list_index1);
        } else if(key == LV_KEY_DOWN) {
            if (list_index1 == 0) {
                list_index1 = 6 - 1;
            } else {
                list_index1--;
            }
            lv_dropdown_set_selected(dd, list_index1);
        } 
    }
}

static void btn_pwm_switch(lv_event_t *e)
{
    lv_obj_t * sw = lv_event_get_target(e);
    bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
    if (on) {
        pwm_flag = true;
        PWM_Start();
    } else {
        pwm_flag = false;
        PWM_Stop();
    }
}

static void btn_goto_pwm(lv_event_t *e)
{
    lv_obj_add_flag(wave_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(wave_pwm_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(wave_adc_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(wave_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(wave_pwm_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(pwm_duration_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(pwm_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(pwm_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(pwm_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, pwm_duration_dd);
    lv_group_add_obj(main_group, pwm_switch);
    lv_group_add_obj(main_group, pwm_return_btn);
}

static void btn_goto_adc(lv_event_t *e)
{
    lv_obj_add_flag(wave_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(wave_pwm_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(wave_adc_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(wave_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(wave_adc_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(adc_canvas, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(adc_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(adc_val_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(adc_start_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(adc_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, adc_start_btn);
    lv_group_add_obj(main_group, adc_return_btn);
}

static void btn_pwm_return(lv_event_t *e)
{
    lv_obj_add_flag(wave_pwm_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(pwm_duration_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(pwm_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(pwm_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(pwm_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(wave_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(wave_pwm_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(wave_adc_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(wave_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, wave_pwm_btn);
    lv_group_add_obj(main_group, wave_adc_btn);
    lv_group_add_obj(main_group, wave_return_btn);
}

static void btn_adc_return(lv_event_t *e)
{
    lv_canvas_fill_bg(adc_canvas, lv_color_hex(0x888888), LV_OPA_COVER);
    adc_flag = false;
    lv_label_set_text(adc_val_label, "0.00 V");
    lv_obj_set_style_bg_color(adc_start_btn, lv_color_hex(0xff3333), 0);

    lv_obj_add_flag(wave_adc_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(adc_canvas, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(adc_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(adc_val_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(adc_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(adc_start_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(wave_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(wave_pwm_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(wave_adc_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(wave_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, wave_adc_btn);
    lv_group_add_obj(main_group, wave_return_btn);
    lv_group_add_obj(main_group, wave_pwm_btn);
}

static void btn_adc_start(lv_event_t *e)
{
    adc_flag = !adc_flag;
    if (adc_flag) {
        lv_obj_set_style_bg_color(adc_start_btn, lv_color_hex(0x39b54a), 0);
    } else {
        lv_obj_set_style_bg_color(adc_start_btn, lv_color_hex(0xff3333), 0);
    }
}

static void btn_wave_return_cb(lv_event_t *e)
{
    lv_group_remove_all_objs(main_group);
    if (wave_page != NULL) {
        lv_obj_del_async(wave_page);
        wave_page = NULL;
    }
    lv_obj_clear_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, wave_btn);
    lv_group_add_obj(main_group, i2c_btn);
    lv_group_add_obj(main_group, uart_btn);
    lv_group_add_obj(main_group, blue_btn);
    lv_group_add_obj(main_group, angle_btn);
    lv_group_add_obj(main_group, speed_btn);
    lv_group_add_obj(main_group, clock_btn);
    lv_group_add_obj(main_group, wifi_btn);
    lv_group_add_obj(main_group, menu_return_btn);
    lv_scr_load(home_page);
}

void Menu_Wave_Init(void)
{


    wave_page = lv_obj_create(NULL);

//wave标题
    wave_title = lv_label_create(wave_page);
    lv_label_set_text(wave_title, "WAVE");
    lv_obj_align(wave_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(wave_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(wave_title, &lv_font_montserrat_10, 0); //10号字体

//wave_pwm按钮
    wave_pwm_btn = lv_btn_create(wave_page);
    lv_obj_set_size(wave_pwm_btn ,120, 15);
    lv_obj_align(wave_pwm_btn, LV_ALIGN_TOP_MID, 0, 15);
    lv_obj_t *pwm_label = lv_label_create(wave_pwm_btn);
    lv_label_set_text(pwm_label, "PWM_Output");
    lv_obj_align(pwm_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(pwm_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(pwm_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(wave_pwm_btn, 0, 0);
    lv_obj_set_style_outline_width(wave_pwm_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(wave_pwm_btn, 0, 0);  
    lv_obj_set_style_bg_opa(wave_pwm_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(wave_pwm_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(wave_pwm_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(wave_pwm_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(wave_pwm_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(wave_pwm_btn, btn_goto_pwm, LV_EVENT_CLICKED, NULL);

//wave_adc按钮
    wave_adc_btn = lv_btn_create(wave_page);
    lv_obj_set_size(wave_adc_btn ,120, 15);
    lv_obj_align(wave_adc_btn, LV_ALIGN_TOP_MID, 0, 32);
    lv_obj_t *adc_label = lv_label_create(wave_adc_btn);
    lv_label_set_text(adc_label, "ADC");
    lv_obj_align(adc_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(adc_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(adc_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(wave_adc_btn, 0, 0);
    lv_obj_set_style_outline_width(wave_adc_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(wave_adc_btn, 0, 0);  
    lv_obj_set_style_bg_opa(wave_adc_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(wave_adc_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(wave_adc_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(wave_adc_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(wave_adc_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(wave_adc_btn, btn_goto_adc, LV_EVENT_CLICKED, NULL);

//wave_return按钮
    wave_return_btn = lv_btn_create(wave_page);
    lv_obj_set_size(wave_return_btn ,120, 15);
    lv_obj_align(wave_return_btn, LV_ALIGN_TOP_MID, 0, 49);
    lv_obj_t *return_label = lv_label_create(wave_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(wave_return_btn, 0, 0);
    lv_obj_set_style_outline_width(wave_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(wave_return_btn, 0, 0);  
    lv_obj_set_style_bg_opa(wave_return_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(wave_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(wave_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(wave_return_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(wave_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(wave_return_btn, btn_wave_return_cb, LV_EVENT_CLICKED, NULL);

//主页图片
    lv_obj_set_style_bg_img_src(wave_page, &kanna128_mohu, 0);
    lv_obj_set_style_bg_color(wave_page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(wave_page, LV_OPA_COVER, 0);     // 不透明，强制覆盖
}


void Menu_WavePWM_Init(void)
{
//pwm标题
    wave_pwm_title = lv_label_create(wave_page);
    lv_label_set_text(wave_pwm_title, "PWM");
    lv_obj_align(wave_pwm_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(wave_pwm_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(wave_pwm_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(wave_pwm_title, LV_OBJ_FLAG_HIDDEN);

//duty下拉框
    pwm_duration_dd = lv_dropdown_create(wave_page);
    lv_dropdown_set_text(pwm_duration_dd, "Duty select");
    lv_obj_set_style_text_font(pwm_duration_dd, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_align(pwm_duration_dd, LV_TEXT_ALIGN_LEFT, 0);
    lv_obj_set_size(pwm_duration_dd, 120, 15);
    
    lv_obj_set_style_pad_left(pwm_duration_dd, 2, 0);
    lv_obj_set_style_pad_top(pwm_duration_dd, 1, 0);
    lv_obj_set_style_pad_bottom(pwm_duration_dd, 0, 0);
    
    lv_obj_align(pwm_duration_dd, LV_ALIGN_TOP_MID, 0, 14);
    lv_obj_set_style_bg_opa(pwm_duration_dd, LV_OPA_TRANSP, 0); //背景完全透明
    lv_obj_set_style_border_width(pwm_duration_dd, 0, 0);       //去掉边框
    lv_obj_set_style_shadow_width(pwm_duration_dd, 0, 0);       //去掉阴影
    lv_dropdown_clear_options(pwm_duration_dd);
 
    lv_dropdown_set_selected_highlight(pwm_duration_dd, true);
    lv_dropdown_add_option(pwm_duration_dd, "2.5%", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(pwm_duration_dd, "7.5%", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(pwm_duration_dd, "12.5%", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(pwm_duration_dd, "25%", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(pwm_duration_dd, "50%", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(pwm_duration_dd, "100%", LV_DROPDOWN_POS_LAST);
    lv_obj_add_event_cb(pwm_duration_dd, dd_open_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(pwm_duration_dd, key_cb, LV_EVENT_KEY, NULL);

    lv_obj_t *duration_dd_list = lv_dropdown_get_list(pwm_duration_dd);
    lv_obj_set_style_bg_color(duration_dd_list, lv_color_hex(0xAAAAAA), 0);
    lv_obj_set_style_text_line_space(duration_dd_list, 0, LV_PART_MAIN);

    lv_obj_set_style_bg_opa(duration_dd_list, LV_OPA_90, 0);   //列表背景
    lv_obj_set_style_border_width(duration_dd_list, 0, 0);
    lv_obj_set_style_shadow_width(duration_dd_list, 0, 0);
    lv_obj_set_style_pad_all(duration_dd_list, 3, 0);

    lv_obj_set_style_outline_width(pwm_duration_dd, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_color(pwm_duration_dd, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(pwm_duration_dd, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(pwm_duration_dd, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_dropdown_set_selected(pwm_duration_dd, list_index1);
    lv_obj_add_flag(pwm_duration_dd, LV_OBJ_FLAG_HIDDEN);

//开关标题    
    pwm_switch_label = lv_label_create(wave_page);
    lv_label_set_text(pwm_switch_label, "OFF/ON");
    lv_obj_align(pwm_switch_label, LV_ALIGN_TOP_MID, -34, 31);
    lv_obj_set_style_text_color(pwm_switch_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(pwm_switch_label, &lv_font_montserrat_12, 0); 
    lv_obj_add_flag(pwm_switch_label, LV_OBJ_FLAG_HIDDEN);

//pwm_switch开关
    pwm_switch = lv_switch_create(wave_page);
    lv_obj_set_size(pwm_switch, 24, 12);
    lv_obj_align(pwm_switch, LV_ALIGN_TOP_MID, 40, 32);
    lv_obj_set_style_bg_color(pwm_switch, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(pwm_switch, LV_OPA_30, 0);
    lv_obj_set_style_bg_grad_dir(pwm_switch, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_flag(pwm_switch, LV_OBJ_FLAG_HIDDEN);
    if (pwm_flag) {
        lv_obj_add_state(pwm_switch, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(pwm_switch, btn_pwm_switch, LV_EVENT_VALUE_CHANGED, NULL);


//pwm_return_btn返回按键
    pwm_return_btn = lv_btn_create(wave_page);
    lv_obj_set_size(pwm_return_btn ,120, 15);
    lv_obj_align(pwm_return_btn, LV_ALIGN_TOP_MID, 0, 45);
    lv_obj_t *return_label = lv_label_create(pwm_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_LEFT_MID, -10, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(pwm_return_btn, 0, 0);
    lv_obj_set_style_outline_width(pwm_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(pwm_return_btn, 0, 0);  
    lv_obj_set_style_bg_opa(pwm_return_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(pwm_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(pwm_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(pwm_return_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(pwm_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(pwm_return_btn, btn_pwm_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(pwm_return_btn, LV_OBJ_FLAG_HIDDEN);
}

void Menu_WaveADC_Init(void)
{
//adc标题
    wave_adc_title = lv_label_create(wave_page);
    lv_label_set_text(wave_adc_title, "ADC");
    lv_obj_align(wave_adc_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(wave_adc_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(wave_adc_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(wave_adc_title, LV_OBJ_FLAG_HIDDEN);

//voltage标题
    adc_label = lv_label_create(wave_page);
    lv_label_set_text(adc_label, "voltage:");
    lv_obj_align(adc_label, LV_ALIGN_TOP_MID, -36, 90);
    lv_obj_set_style_text_color(adc_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(adc_label, &lv_font_montserrat_12, 0); //10号字体
    lv_obj_add_flag(adc_label, LV_OBJ_FLAG_HIDDEN);

//voltage_val
    adc_val_label = lv_label_create(wave_page);
    lv_label_set_text(adc_val_label, "0.00 V");
    lv_obj_align(adc_val_label, LV_ALIGN_TOP_MID, 20, 90);
    lv_obj_set_style_text_color(adc_val_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(adc_val_label, &lv_font_montserrat_12, 0); //10号字体
    lv_obj_add_flag(adc_val_label, LV_OBJ_FLAG_HIDDEN);

//adc画布
    adc_canvas = lv_canvas_create(wave_page);
    lv_canvas_set_buffer(adc_canvas, canvas_buf, 120, 70, LV_IMG_CF_TRUE_COLOR);
    lv_obj_set_size(adc_canvas, 120, 70);
    lv_obj_align(adc_canvas, LV_ALIGN_TOP_MID, 0, 15);
    lv_canvas_fill_bg(adc_canvas, lv_color_hex(0x888888), LV_OPA_COVER);
    lv_obj_set_style_img_opa(adc_canvas, LV_OPA_60, 0);
    // 去掉边框、阴影
    lv_obj_set_style_border_width(adc_canvas, 0, 0);
    lv_obj_set_style_shadow_width(adc_canvas, 0, 0);
    lv_obj_add_flag(adc_canvas, LV_OBJ_FLAG_HIDDEN);

//adc_start_btn按钮
    adc_start_btn = lv_btn_create(wave_page);
    lv_obj_set_size(adc_start_btn ,50, 15);
    lv_obj_align(adc_start_btn, LV_ALIGN_BOTTOM_MID, -32, -4);
    lv_obj_t *start_label = lv_label_create(adc_start_btn);
    lv_label_set_text(start_label, "~");
    lv_obj_align(start_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(start_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(start_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(adc_start_btn, 0, 0);
    lv_obj_set_style_shadow_width(adc_start_btn, 0, 0);  
    lv_obj_set_style_bg_opa(adc_start_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(adc_start_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(adc_start_btn, lv_color_hex(0xff3333), 0);
    lv_obj_add_flag(adc_start_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(adc_start_btn, btn_adc_start, LV_EVENT_CLICKED, NULL);

//adc_return按钮
    adc_return_btn = lv_btn_create(wave_page);
    lv_obj_set_size(adc_return_btn ,50, 15);
    lv_obj_align(adc_return_btn, LV_ALIGN_BOTTOM_MID, 32, -4);
    lv_obj_t *return_label = lv_label_create(adc_return_btn);
    lv_label_set_text(return_label, ">");
    lv_obj_align(return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(adc_return_btn, 0, 0);
    lv_obj_set_style_shadow_width(adc_return_btn, 0, 0);  
    lv_obj_set_style_bg_color(adc_return_btn, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(adc_return_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(adc_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_event_cb(adc_return_btn, btn_adc_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(adc_return_btn, LV_OBJ_FLAG_HIDDEN);
}
