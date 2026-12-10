#include <Menu_speed.h>

bool speed_flag = false;

lv_obj_t *speed_page;
lv_obj_t *speed_title;
lv_obj_t *speed_measure_btn;
lv_obj_t *speed_return_btn;

lv_obj_t *speed_measure_title;
lv_obj_t *speed_measure_show_label;
lv_obj_t *speed_measure_show_max_label;
lv_obj_t *speed_measure_return_btn;

char speed_show_buff[10] = "";
char speed_show_max_buff[12] = "";


static void btn_goto_measure(lv_event_t *e)
{
    speed_flag = true;

    lv_obj_add_flag(speed_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(speed_measure_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(speed_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(speed_measure_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(speed_measure_show_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(speed_measure_show_max_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(speed_measure_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, speed_measure_return_btn);
}

static void btn_measure_return(lv_event_t *e)
{
    speed_flag = false;
    digitalWrite(13, LOW);

    lv_obj_add_flag(speed_measure_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(speed_measure_show_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(speed_measure_show_max_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(speed_measure_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(speed_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(speed_measure_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(speed_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, speed_measure_btn);
    lv_group_add_obj(main_group, speed_return_btn);
}

static void btn_speed_return_cb(lv_event_t *e)
{
    lv_group_remove_all_objs(main_group);
    if (speed_page != NULL) {
        lv_obj_del_async(speed_page);
        speed_page = NULL;
    }
    max_acc = 0;
    lv_obj_clear_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, speed_btn);
    lv_group_add_obj(main_group, clock_btn);
    lv_group_add_obj(main_group, wifi_btn);
    lv_group_add_obj(main_group, menu_return_btn);
    lv_group_add_obj(main_group, wave_btn);
    lv_group_add_obj(main_group, i2c_btn);
    lv_group_add_obj(main_group, uart_btn);
    lv_group_add_obj(main_group, blue_btn);
    lv_group_add_obj(main_group, angle_btn);
    lv_scr_load(home_page);
}



void Menu_Speed_Init(void)
{
    speed_page = lv_obj_create(NULL);

//blue标题
    speed_title = lv_label_create(speed_page);
    lv_label_set_text(speed_title, "SPEED");
    lv_obj_align(speed_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(speed_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(speed_title, &lv_font_montserrat_10, 0); //10号字体

//blue_send按钮
    speed_measure_btn = lv_btn_create(speed_page);
    lv_obj_set_size(speed_measure_btn ,120, 15);
    lv_obj_align(speed_measure_btn, LV_ALIGN_TOP_MID, 0, 15);
    lv_obj_t *speed_measure_label = lv_label_create(speed_measure_btn);
    lv_label_set_text(speed_measure_label, "Speed Measure");
    lv_obj_align(speed_measure_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(speed_measure_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(speed_measure_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(speed_measure_btn, 0, 0);
    lv_obj_set_style_outline_width(speed_measure_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(speed_measure_btn, 0, 0);  
    lv_obj_set_style_bg_opa(speed_measure_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(speed_measure_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(speed_measure_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(speed_measure_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(speed_measure_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(speed_measure_btn, btn_goto_measure, LV_EVENT_CLICKED, NULL);

//blue_return按钮
    speed_return_btn = lv_btn_create(speed_page);
    lv_obj_set_size(speed_return_btn ,120, 15);
    lv_obj_align(speed_return_btn, LV_ALIGN_TOP_MID, 0, 32);
    lv_obj_t *speed_return_label = lv_label_create(speed_return_btn);
    lv_label_set_text(speed_return_label, "Back");
    lv_obj_align(speed_return_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(speed_return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(speed_return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(speed_return_btn, 0, 0);
    lv_obj_set_style_outline_width(speed_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(speed_return_btn, 0, 0);  
    lv_obj_set_style_bg_opa(speed_return_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(speed_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(speed_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(speed_return_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(speed_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(speed_return_btn, btn_speed_return_cb, LV_EVENT_CLICKED, NULL);

//主页图片
    lv_obj_set_style_bg_img_src(speed_page, &kanna128_mohu, 0);
    lv_obj_set_style_bg_color(speed_page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(speed_page, LV_OPA_COVER, 0);     // 不透明，强制覆盖
}

void Menu_SpeedMeasure_Init(void)
{
//connect标题
    speed_measure_title = lv_label_create(speed_page);
    lv_label_set_text(speed_measure_title, "MEASURE");
    lv_obj_align(speed_measure_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(speed_measure_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(speed_measure_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(speed_measure_title, LV_OBJ_FLAG_HIDDEN);

//label标题    
    speed_measure_show_label = lv_label_create(speed_page);
    lv_label_set_text(speed_measure_show_label, "0.00");
    lv_obj_align(speed_measure_show_label, LV_ALIGN_TOP_MID, 0, 32);
    lv_obj_set_style_text_color(speed_measure_show_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(speed_measure_show_label, &lv_font_montserrat_26, 0); 
    lv_obj_add_flag(speed_measure_show_label, LV_OBJ_FLAG_HIDDEN);

//label标题    
    speed_measure_show_max_label = lv_label_create(speed_page);
    lv_label_set_text(speed_measure_show_max_label, "Max:0.00");
    lv_obj_align(speed_measure_show_max_label, LV_ALIGN_TOP_MID, 0, 80);
    lv_obj_set_style_text_color(speed_measure_show_max_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(speed_measure_show_max_label, &lv_font_montserrat_12, 0); 
    lv_obj_add_flag(speed_measure_show_max_label, LV_OBJ_FLAG_HIDDEN);

//adc_return按钮
    speed_measure_return_btn = lv_btn_create(speed_page);
    lv_obj_set_size(speed_measure_return_btn ,120, 15);
    lv_obj_align(speed_measure_return_btn, LV_ALIGN_BOTTOM_MID, 0, -5);
    lv_obj_t *return_label = lv_label_create(speed_measure_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(speed_measure_return_btn, 0, 0);
    lv_obj_set_style_shadow_width(speed_measure_return_btn, 0, 0);  
    lv_obj_set_style_bg_color(speed_measure_return_btn, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(speed_measure_return_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(speed_measure_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_event_cb(speed_measure_return_btn, btn_measure_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(speed_measure_return_btn, LV_OBJ_FLAG_HIDDEN);
}
