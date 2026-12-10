#include <Menu_angle.h>

bool xyz_flag = false;
bool warning_flag = false;
bool trans_flag = false;

lv_obj_t *angle_page;
lv_obj_t *angle_title;
lv_obj_t *angle_measure_btn;
lv_obj_t *angle_warning_btn;
lv_obj_t *angle_return_btn;

lv_obj_t *measure_title;
lv_obj_t *measure_show_label;
lv_obj_t *measure_pitch_label;
lv_obj_t *measure_roll_label;
lv_obj_t *measure_select_btn;
lv_obj_t *measure_return_btn;

lv_obj_t *warning_title;
lv_obj_t *warning_switch;
lv_obj_t *warning_switch_label;
lv_obj_t *warning_select_dd;
lv_obj_t *warning_angle_dd;
lv_obj_t *warning_trans_switch;
lv_obj_t *warning_trans_switch_label;
lv_obj_t *warning_return_btn;

static uint8_t list_index1 = 0;
static uint8_t list_index2 = 0;

char pitch_buff[15] = "";
char roll_buff[15] = "";
char show_buff[10] = "";

static void dd_open_cb(lv_event_t *e)
{
    dd_opened = !dd_opened;
    if (!dd_opened) {
        uint16_t selected = lv_dropdown_get_selected(lv_event_get_target(e));
        if (lv_event_get_target(e) == warning_angle_dd) {
            angle_warning_setangle(selected);
        } else {
            angle_warning_setside(selected);
        } 
    }
}

static void key_cb(lv_event_t *e)
{
    uint32_t key = lv_event_get_key(e);
    lv_obj_t *dd = lv_event_get_target(e);
    
    if (dd == warning_select_dd) {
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
    } else if (dd == warning_angle_dd) {
        if(key == LV_KEY_UP) {
            list_index2++;
            if (list_index2 >= 8) {
                list_index2 = 0;
            } 
            lv_dropdown_set_selected(dd, list_index2);
        } else if(key == LV_KEY_DOWN) {
            if (list_index2 == 0) {
                list_index2 = 8 - 1;
            } else {
                list_index2--;
            }
            lv_dropdown_set_selected(dd, list_index2);
        } 
    }
}

static void btn_warning_switch(lv_event_t *e)
{
    lv_obj_t * sw = lv_event_get_target(e);
    bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
    if (on) {
        if (countdown_flag) {
            lv_obj_clear_state(warning_switch, LV_STATE_CHECKED);
        } else {
            warning_flag = true;
        }
    } else {
        warning_flag = false;
    }
    digitalWrite(13, LOW);
}

static void btn_trans_switch(lv_event_t *e)
{
    lv_obj_t * sw = lv_event_get_target(e);
    bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
    if (on) {
        trans_flag = true;
    } else {
        trans_flag = false;
    }
}

static void btn_angle_return_cb(lv_event_t *e)
{
    lv_group_remove_all_objs(main_group);
    if (angle_page != NULL) {
        lv_obj_del_async(angle_page);
        angle_page = NULL;
    }
    lv_obj_clear_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, angle_btn);
    lv_group_add_obj(main_group, speed_btn);
    lv_group_add_obj(main_group, clock_btn);
    lv_group_add_obj(main_group, wifi_btn);
    lv_group_add_obj(main_group, menu_return_btn);
    lv_group_add_obj(main_group, wave_btn);
    lv_group_add_obj(main_group, i2c_btn);
    lv_group_add_obj(main_group, uart_btn);
    lv_group_add_obj(main_group, blue_btn);
    lv_scr_load(home_page);
}

static void btn_warning_return(lv_event_t *e)
{
    lv_obj_add_flag(warning_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(warning_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(warning_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(warning_select_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(warning_angle_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(warning_trans_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(warning_trans_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(warning_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(angle_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(angle_measure_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(angle_warning_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(angle_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, angle_warning_btn);
    lv_group_add_obj(main_group, angle_return_btn);
    lv_group_add_obj(main_group, angle_measure_btn);
}

static void btn_goto_measure(lv_event_t *e)
{
    xyz_flag = true;

    lv_obj_add_flag(angle_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(angle_measure_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(angle_warning_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(angle_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(measure_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(measure_show_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(measure_pitch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(measure_roll_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(measure_select_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(measure_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, measure_select_btn);
    lv_group_add_obj(main_group, measure_return_btn);
}

static void btn_goto_warning(lv_event_t *e)
{
    lv_obj_add_flag(angle_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(angle_measure_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(angle_warning_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(angle_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(warning_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(warning_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(warning_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(warning_select_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(warning_angle_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(warning_trans_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(warning_trans_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(warning_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, warning_switch);
    lv_group_add_obj(main_group, warning_select_dd);
    lv_group_add_obj(main_group, warning_angle_dd);
    lv_group_add_obj(main_group, warning_trans_switch);
    lv_group_add_obj(main_group, warning_return_btn);
}

static void btn_measure_select(lv_event_t *e)
{
    angle_select();
}

static void btn_measure_return(lv_event_t *e)
{
    xyz_flag = false;
    digitalWrite(13, LOW);

    lv_obj_add_flag(measure_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(measure_show_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(measure_pitch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(measure_roll_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(measure_select_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(measure_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(angle_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(angle_measure_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(angle_warning_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(angle_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, angle_measure_btn);
    lv_group_add_obj(main_group, angle_warning_btn);
    lv_group_add_obj(main_group, angle_return_btn);
}

void Menu_Angle_Init(void)
{
    angle_page = lv_obj_create(NULL);

//blue标题
    angle_title = lv_label_create(angle_page);
    lv_label_set_text(angle_title, "ANGLE");
    lv_obj_align(angle_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(angle_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(angle_title, &lv_font_montserrat_10, 0); //10号字体

//blue_send按钮
    angle_measure_btn = lv_btn_create(angle_page);
    lv_obj_set_size(angle_measure_btn ,120, 15);
    lv_obj_align(angle_measure_btn, LV_ALIGN_TOP_MID, 0, 15);
    lv_obj_t *angle_measure_label = lv_label_create(angle_measure_btn);
    lv_label_set_text(angle_measure_label, "Angle Measure");
    lv_obj_align(angle_measure_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(angle_measure_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(angle_measure_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(angle_measure_btn, 0, 0);
    lv_obj_set_style_outline_width(angle_measure_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(angle_measure_btn, 0, 0);  
    lv_obj_set_style_bg_opa(angle_measure_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(angle_measure_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(angle_measure_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(angle_measure_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(angle_measure_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(angle_measure_btn, btn_goto_measure, LV_EVENT_CLICKED, NULL);

//blue_return按钮
    angle_warning_btn = lv_btn_create(angle_page);
    lv_obj_set_size(angle_warning_btn ,120, 15);
    lv_obj_align(angle_warning_btn, LV_ALIGN_TOP_MID, 0, 32);
    lv_obj_t *angle_warning_label = lv_label_create(angle_warning_btn);
    lv_label_set_text(angle_warning_label, "Angle Warning");
    lv_obj_align(angle_warning_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(angle_warning_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(angle_warning_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(angle_warning_btn, 0, 0);
    lv_obj_set_style_outline_width(angle_warning_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(angle_warning_btn, 0, 0);  
    lv_obj_set_style_bg_opa(angle_warning_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(angle_warning_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(angle_warning_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(angle_warning_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(angle_warning_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(angle_warning_btn, btn_goto_warning, LV_EVENT_CLICKED, NULL);

//blue_return按钮
    angle_return_btn = lv_btn_create(angle_page);
    lv_obj_set_size(angle_return_btn ,120, 15);
    lv_obj_align(angle_return_btn, LV_ALIGN_TOP_MID, 0, 49);
    lv_obj_t *angle_return_label = lv_label_create(angle_return_btn);
    lv_label_set_text(angle_return_label, "Back");
    lv_obj_align(angle_return_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(angle_return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(angle_return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(angle_return_btn, 0, 0);
    lv_obj_set_style_outline_width(angle_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(angle_return_btn, 0, 0);  
    lv_obj_set_style_bg_opa(angle_return_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(angle_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(angle_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(angle_return_btn, LV_OPA_30, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(angle_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(angle_return_btn, btn_angle_return_cb, LV_EVENT_CLICKED, NULL);

//主页图片
    lv_obj_set_style_bg_img_src(angle_page, &kanna128_mohu, 0);
    lv_obj_set_style_bg_color(angle_page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(angle_page, LV_OPA_COVER, 0);     // 不透明，强制覆盖
}

void Menu_AngleMeasure_Init(void)
{
//connect标题
    measure_title = lv_label_create(angle_page);
    lv_label_set_text(measure_title, "MEASURE");
    lv_obj_align(measure_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(measure_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(measure_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(measure_title, LV_OBJ_FLAG_HIDDEN);

//label标题    
    measure_show_label = lv_label_create(angle_page);
    lv_label_set_text(measure_show_label, "0.0");
    lv_obj_align(measure_show_label, LV_ALIGN_TOP_MID, 0, 32);
    lv_obj_set_style_text_color(measure_show_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(measure_show_label, &lv_font_montserrat_26, 0); 
    lv_obj_add_flag(measure_show_label, LV_OBJ_FLAG_HIDDEN);

//pitch标题    
    measure_pitch_label = lv_label_create(angle_page);
    lv_label_set_text(measure_pitch_label, "pitch:0.0");
    lv_obj_align(measure_pitch_label, LV_ALIGN_TOP_MID, -30, 80);
    lv_obj_set_style_text_color(measure_pitch_label, lv_color_black(), 0);

    lv_obj_set_style_bg_color(measure_pitch_label, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(measure_pitch_label, LV_OPA_60, 0);

    lv_obj_set_style_text_font(measure_pitch_label, &lv_font_montserrat_12, 0); 
    lv_obj_add_flag(measure_pitch_label, LV_OBJ_FLAG_HIDDEN);

//roll标题    
    measure_roll_label = lv_label_create(angle_page);
    lv_label_set_text(measure_roll_label, "roll:0.0");
    lv_obj_align(measure_roll_label, LV_ALIGN_TOP_MID, 30, 80);
    lv_obj_set_style_text_color(measure_roll_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(measure_roll_label, &lv_font_montserrat_12, 0); 
    lv_obj_add_flag(measure_roll_label, LV_OBJ_FLAG_HIDDEN);

//measure_select_btn按钮
    measure_select_btn = lv_btn_create(angle_page);
    lv_obj_set_size(measure_select_btn ,50, 15);
    lv_obj_align(measure_select_btn, LV_ALIGN_BOTTOM_MID, -32, -4);
    lv_obj_t *select_label = lv_label_create(measure_select_btn);
    lv_label_set_text(select_label, "Select");
    lv_obj_align(select_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(select_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(select_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(measure_select_btn, 0, 0);
    lv_obj_set_style_shadow_width(measure_select_btn, 0, 0);  
    lv_obj_set_style_bg_opa(measure_select_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(measure_select_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(measure_select_btn, lv_color_hex(0xB0D8F5), 0);
    lv_obj_add_flag(measure_select_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(measure_select_btn, btn_measure_select, LV_EVENT_CLICKED, NULL);

//adc_return按钮
    measure_return_btn = lv_btn_create(angle_page);
    lv_obj_set_size(measure_return_btn ,50, 15);
    lv_obj_align(measure_return_btn, LV_ALIGN_BOTTOM_MID, 32, -4);
    lv_obj_t *return_label = lv_label_create(measure_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(measure_return_btn, 0, 0);
    lv_obj_set_style_shadow_width(measure_return_btn, 0, 0);  
    lv_obj_set_style_bg_color(measure_return_btn, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(measure_return_btn, LV_OPA_60, 0); 
    lv_obj_set_style_bg_grad_dir(measure_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_event_cb(measure_return_btn, btn_measure_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(measure_return_btn, LV_OBJ_FLAG_HIDDEN);
}

void Menu_AngleWarning_Init(void)
{
//connect标题
    warning_title = lv_label_create(angle_page);
    lv_label_set_text(warning_title, "WARNING");
    lv_obj_align(warning_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(warning_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(warning_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(warning_title, LV_OBJ_FLAG_HIDDEN);

//开关标题    
    warning_switch_label = lv_label_create(angle_page);
    lv_label_set_text(warning_switch_label, "OFF/ON");
    lv_obj_align(warning_switch_label, LV_ALIGN_TOP_MID, -33, 15);
    lv_obj_set_style_text_color(warning_switch_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(warning_switch_label, &lv_font_montserrat_12, 0); 
    lv_obj_add_flag(warning_switch_label, LV_OBJ_FLAG_HIDDEN);

//send开关
    warning_switch = lv_switch_create(angle_page);
    lv_obj_set_size(warning_switch, 24, 12);
    lv_obj_align(warning_switch, LV_ALIGN_TOP_MID, 40, 16);
    lv_obj_set_style_bg_color(warning_switch, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(warning_switch, LV_OPA_30, 0);
    lv_obj_set_style_bg_grad_dir(warning_switch, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_flag(warning_switch, LV_OBJ_FLAG_HIDDEN);
    if (warning_flag) {
        lv_obj_add_state(warning_switch, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(warning_switch, btn_warning_switch, LV_EVENT_VALUE_CHANGED, NULL);

//info下拉框
    warning_select_dd = lv_dropdown_create(angle_page);
    lv_dropdown_set_text(warning_select_dd, "Side Select");
    lv_obj_set_style_text_font(warning_select_dd, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_align(warning_select_dd, LV_TEXT_ALIGN_LEFT, 0);
    lv_obj_set_size(warning_select_dd, 120, 15);
    
    lv_obj_set_style_pad_left(warning_select_dd, 2, 0);
    lv_obj_set_style_pad_top(warning_select_dd, 1, 0);
    lv_obj_set_style_pad_bottom(warning_select_dd, 0, 0);
    
    lv_obj_align(warning_select_dd, LV_ALIGN_TOP_MID, 0, 31);
    lv_obj_set_style_bg_opa(warning_select_dd, LV_OPA_TRANSP, 0); //背景完全透明
    lv_obj_set_style_border_width(warning_select_dd, 0, 0);       //去掉边框
    lv_obj_set_style_shadow_width(warning_select_dd, 0, 0);       //去掉阴影
    lv_dropdown_clear_options(warning_select_dd);
 
    lv_dropdown_set_selected_highlight(warning_select_dd, true);
    lv_dropdown_add_option(warning_select_dd, "Pitch", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(warning_select_dd, "Roll", LV_DROPDOWN_POS_LAST);

    lv_obj_t *select_dd_list = lv_dropdown_get_list(warning_select_dd);
    lv_obj_set_style_bg_color(select_dd_list, lv_color_hex(0x888888), 0);
    lv_obj_set_style_text_line_space(select_dd_list, 0, LV_PART_MAIN);

    lv_obj_set_style_bg_opa(select_dd_list, LV_OPA_90, 0);   //列表背景
    lv_obj_set_style_border_width(select_dd_list, 0, 0);
    lv_obj_set_style_shadow_width(select_dd_list, 0, 0);
    lv_obj_set_style_pad_all(select_dd_list, 3, 0);

    lv_obj_set_style_outline_width(warning_select_dd, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_color(warning_select_dd, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(warning_select_dd, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(warning_select_dd, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(warning_select_dd, dd_open_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(warning_select_dd, key_cb, LV_EVENT_KEY, NULL);
    lv_dropdown_set_selected(warning_select_dd, list_index1);
    lv_obj_add_flag(warning_select_dd, LV_OBJ_FLAG_HIDDEN);

//info下拉框
    warning_angle_dd = lv_dropdown_create(angle_page);
    lv_dropdown_set_text(warning_angle_dd, "Angle Select");
    lv_obj_set_style_text_font(warning_angle_dd, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_align(warning_angle_dd, LV_TEXT_ALIGN_LEFT, 0);
    lv_obj_set_size(warning_angle_dd, 120, 15);
    
    lv_obj_set_style_pad_left(warning_angle_dd, 2, 0);
    lv_obj_set_style_pad_top(warning_angle_dd, 1, 0);
    lv_obj_set_style_pad_bottom(warning_angle_dd, 0, 0);
    
    lv_obj_align(warning_angle_dd, LV_ALIGN_TOP_MID, 0, 48);
    lv_obj_set_style_bg_opa(warning_angle_dd, LV_OPA_TRANSP, 0); //背景完全透明
    lv_obj_set_style_border_width(warning_angle_dd, 0, 0);       //去掉边框
    lv_obj_set_style_shadow_width(warning_angle_dd, 0, 0);       //去掉阴影
    lv_dropdown_clear_options(warning_angle_dd);
 
    lv_dropdown_set_selected_highlight(warning_angle_dd, true);
    lv_dropdown_add_option(warning_angle_dd, "10", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(warning_angle_dd, "20", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(warning_angle_dd, "30", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(warning_angle_dd, "40", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(warning_angle_dd, "50", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(warning_angle_dd, "60", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(warning_angle_dd, "70", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(warning_angle_dd, "80", LV_DROPDOWN_POS_LAST);

    lv_obj_t *angle_dd_list = lv_dropdown_get_list(warning_angle_dd);
    lv_obj_set_style_bg_color(angle_dd_list, lv_color_hex(0x888888), 0);
    lv_obj_set_style_text_line_space(angle_dd_list, 0, LV_PART_MAIN);

    lv_obj_set_style_bg_opa(angle_dd_list, LV_OPA_90, 0);   //列表背景
    lv_obj_set_style_border_width(angle_dd_list, 0, 0);
    lv_obj_set_style_shadow_width(angle_dd_list, 0, 0);
    lv_obj_set_style_pad_all(angle_dd_list, 3, 0);

    lv_obj_set_style_outline_width(warning_angle_dd, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_color(warning_angle_dd, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(warning_angle_dd, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(warning_angle_dd, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(warning_angle_dd, dd_open_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(warning_angle_dd, key_cb, LV_EVENT_KEY, NULL);
    lv_dropdown_set_selected(warning_angle_dd, list_index2);
    lv_obj_add_flag(warning_angle_dd, LV_OBJ_FLAG_HIDDEN);
    
//开关标题    
    warning_trans_switch_label = lv_label_create(angle_page);
    lv_label_set_text(warning_trans_switch_label, "Trans Slope");
    lv_obj_align(warning_trans_switch_label, LV_ALIGN_TOP_MID, -23, 65);
    lv_obj_set_style_text_color(warning_trans_switch_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(warning_trans_switch_label, &lv_font_montserrat_12, 0); 
    lv_obj_add_flag(warning_trans_switch_label, LV_OBJ_FLAG_HIDDEN);

//send开关
    warning_trans_switch = lv_switch_create(angle_page);
    lv_obj_set_size(warning_trans_switch, 24, 12);
    lv_obj_align(warning_trans_switch, LV_ALIGN_TOP_MID, 40, 66);
    lv_obj_set_style_bg_color(warning_trans_switch, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(warning_trans_switch, LV_OPA_30, 0);
    lv_obj_set_style_bg_grad_dir(warning_trans_switch, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_flag(warning_trans_switch, LV_OBJ_FLAG_HIDDEN);
    if (trans_flag) {
        lv_obj_add_state(warning_trans_switch, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(warning_trans_switch, btn_trans_switch, LV_EVENT_VALUE_CHANGED, NULL);

//connect_return_btn返回按键
    warning_return_btn = lv_btn_create(angle_page);
    lv_obj_set_size(warning_return_btn ,120, 15);
    lv_obj_align(warning_return_btn, LV_ALIGN_TOP_MID, 0, 82);
    lv_obj_t *return_label = lv_label_create(warning_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_LEFT_MID, -10, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_set_style_border_width(warning_return_btn, 0, 0);
    lv_obj_set_style_outline_width(warning_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(warning_return_btn, 0, 0);  
    lv_obj_set_style_bg_opa(warning_return_btn, LV_OPA_0, 0); 
    lv_obj_set_style_bg_grad_dir(warning_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(warning_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(warning_return_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(warning_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(warning_return_btn, btn_warning_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(warning_return_btn, LV_OBJ_FLAG_HIDDEN);
}
