#include <Menu_clock.h>

lv_obj_t *clock_page;
lv_obj_t *clock_title;
lv_obj_t *clock_stopwatch_btn;
lv_obj_t *clock_countdown_btn;
lv_obj_t *clock_return_btn;

lv_obj_t *stopwatch_title;
lv_obj_t *stopwatch_label;
lv_obj_t *stopwatch_start_btn;
lv_obj_t *stopwatch_start_label;
lv_obj_t *stopwatch_return_btn;

lv_obj_t *countdown_title;
lv_obj_t *countdown_mode_dd;
lv_obj_t *countdown_h_btn;
lv_obj_t *countdown_min_btn;
lv_obj_t *countdown_s_btn;
lv_obj_t *h_label;
lv_obj_t *min_label;
lv_obj_t *s_label;
lv_obj_t *countdown_switch;
lv_obj_t *countdown_switch_label;
lv_obj_t *countdown_shake_switch;
lv_obj_t *countdown_shake_switch_label;
lv_obj_t *countdown_return_btn;
static lv_obj_t *g_focused_cd_obj = NULL;

uint32_t stopwatch_tick = 0;
uint32_t stopwatch_lasttick = 0;
bool stopwatch_flag = false;
bool countdown_flag = false;
bool time_choose = false;
bool shake_off_en = false;
uint8_t list_index = 0;
uint8_t countdown_cnt = 0;
int8_t countdown_h;
int8_t countdown_min;
int8_t countdown_s;
int8_t countdown_last_s;

char stopwatch_buf[10] = "";

static void dd_open_cb(lv_event_t *e)
{
    dd_opened = !dd_opened;
    if (!dd_opened) {
        uint16_t selected = lv_dropdown_get_selected(lv_event_get_target(e));
        
    }
}

static void key_cb(lv_event_t *e)
{
    uint32_t key = lv_event_get_key(e);
    lv_obj_t *dd = lv_event_get_target(e);
    
    if (dd == countdown_mode_dd) {
        if(key == LV_KEY_UP) {
            list_index++;
            if (list_index >= 4) {
                list_index = 0;
            } 
            lv_dropdown_set_selected(dd, list_index);
        } else if(key == LV_KEY_DOWN) {
            if (list_index == 0) {
                list_index = 4 - 1;
            } else {
                list_index--;
            }
            lv_dropdown_set_selected(dd, list_index);
        } 
    }
}

static void btn_time_choose(lv_event_t *e)
{
    lv_obj_t *target = lv_event_get_target(e);
    // lv_group_focus_obj(target);

    if(time_choose) {
        // 解锁
        // lv_group_focus_freeze(main_group, false);
        time_choose = false;
        // lv_obj_set_style_bg_opa(g_focused_cd_obj, LV_OPA_30, LV_STATE_FOCUS_KEY);
        lv_obj_set_style_outline_width(g_focused_cd_obj, 0, LV_STATE_FOCUS_KEY);
        if (g_focused_cd_obj == countdown_h_btn) {
            lv_group_add_obj(main_group, countdown_min_btn);
            lv_group_add_obj(main_group, countdown_s_btn);
            lv_group_add_obj(main_group, countdown_switch);
            lv_group_add_obj(main_group, countdown_shake_switch);
            lv_group_add_obj(main_group, countdown_return_btn);
            lv_group_add_obj(main_group, countdown_mode_dd);
        } else if (g_focused_cd_obj == countdown_min_btn) {
            lv_group_add_obj(main_group, countdown_s_btn);
            lv_group_add_obj(main_group, countdown_switch);
            lv_group_add_obj(main_group, countdown_shake_switch);
            lv_group_add_obj(main_group, countdown_return_btn);
            lv_group_add_obj(main_group, countdown_mode_dd);
            lv_group_add_obj(main_group, countdown_h_btn);
        } else if (g_focused_cd_obj == countdown_s_btn) {
            lv_group_add_obj(main_group, countdown_switch);
            lv_group_add_obj(main_group, countdown_shake_switch);
            lv_group_add_obj(main_group, countdown_return_btn);
            lv_group_add_obj(main_group, countdown_mode_dd);
            lv_group_add_obj(main_group, countdown_h_btn);
            lv_group_add_obj(main_group, countdown_min_btn);
        }
        g_focused_cd_obj = NULL;
    } else {
        // 锁定
        time_choose = true;
        g_focused_cd_obj = target;
        lv_group_remove_all_objs(main_group);
        lv_group_add_obj(main_group, g_focused_cd_obj);
        lv_obj_set_style_outline_width(g_focused_cd_obj, 2, LV_STATE_FOCUS_KEY);
        lv_group_focus_obj(g_focused_cd_obj);
        lv_obj_invalidate(g_focused_cd_obj);
    }
}

static void countdown_time_key_cb(lv_event_t *e)
{
    if(!time_choose || g_focused_cd_obj == NULL) {
        return;
    }

    uint32_t key = lv_event_get_key(e);
    char buf[8];

    if(key == LV_KEY_DOWN) {
        if(g_focused_cd_obj == countdown_h_btn) {
            countdown_h ++;
            if(countdown_h > 23) countdown_h = 0;
            snprintf(buf, sizeof(buf), "%02dh", countdown_h);
            lv_label_set_text(h_label, buf);
        } else if(g_focused_cd_obj == countdown_min_btn) {
            countdown_min ++;
            if(countdown_min > 59) countdown_min = 0;
            snprintf(buf, sizeof(buf), "%02dmin", countdown_min);
            lv_label_set_text(min_label, buf);
        } else if(g_focused_cd_obj == countdown_s_btn) {
            countdown_s ++;
            if(countdown_s > 59) countdown_s = 0;
            snprintf(buf, sizeof(buf), "%02ds", countdown_s);
            lv_label_set_text(s_label, buf);
        }
    } else if(key == LV_KEY_UP) {
        if(g_focused_cd_obj == countdown_h_btn) {
            if(countdown_h == 0) countdown_h = 23;
            else countdown_h --;
            snprintf(buf, sizeof(buf), "%02dh", countdown_h);
            lv_label_set_text(h_label, buf);
        } else if(g_focused_cd_obj == countdown_min_btn) {
            if(countdown_min == 0) countdown_min = 59;
            else countdown_min --;
            snprintf(buf, sizeof(buf), "%02dmin", countdown_min);
            lv_label_set_text(min_label, buf);
        } else if(g_focused_cd_obj == countdown_s_btn) {
            if(countdown_s == 0) countdown_s = 59;
            else countdown_s --;
            snprintf(buf, sizeof(buf), "%02ds", countdown_s);
            lv_label_set_text(s_label, buf);
        }
    }
}


static void btn_countdown_switch(lv_event_t *e)
{
    lv_obj_t * sw = lv_event_get_target(e);
    bool on = lv_obj_has_state(sw, LV_STATE_CHECKED);
    if (on) {
        if (list_index == 0 && (countdown_h != 0 || countdown_min != 0 || countdown_s != 0)) {
            countdown_flag = true;
            warning_flag = false;
            digitalWrite(13, LOW);
            countdown_last_s = countdown_s;
        } else {
            if (list_index == 0) {
                infor_flag = true;
                Menu_inforbuffer_clear();
                lv_label_set_text(infor_label, "Set Time First!");
                lv_obj_clear_state(countdown_switch, LV_STATE_CHECKED);
            } else {
                infor_flag = true;
                Menu_inforbuffer_clear();
                lv_label_set_text(infor_label, "Turn to hand mode");
                lv_obj_clear_state(countdown_switch, LV_STATE_CHECKED);
            }
        }
    } else {
        digitalWrite(13, LOW);
        countdown_flag = false;
        countdown_cnt = 0;
        countdown_h = countdown_min = countdown_s = 0;
        lv_label_set_text(s_label, "00s");
        lv_label_set_text(min_label, "00min");
        lv_label_set_text(h_label, "00h");
    }
}

static void btn_shake_switch(lv_event_t *e)
{
    lv_obj_t * sw = lv_event_get_target(e);
    shake_off_en = lv_obj_has_state(sw, LV_STATE_CHECKED);
}

static void btn_stopwatch_start(lv_event_t *e)
{
    stopwatch_flag = !stopwatch_flag;
    if (!stopwatch_flag) {
        lv_obj_set_style_bg_color(stopwatch_start_btn, lv_color_hex(0x39b54a), 0);
        lv_label_set_text(stopwatch_start_label, "Start");
    } else {
        lv_obj_set_style_bg_color(stopwatch_start_btn, lv_color_hex(0xff3333), 0);
        lv_label_set_text(stopwatch_start_label, "Stop");
    }
}

static void btn_goto_countdown(lv_event_t *e)
{
    lv_obj_add_flag(clock_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(clock_stopwatch_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(clock_countdown_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(clock_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(countdown_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(countdown_mode_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(countdown_h_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(countdown_min_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(countdown_s_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(countdown_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(countdown_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(countdown_shake_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(countdown_shake_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(countdown_return_btn, LV_OBJ_FLAG_HIDDEN);


    lv_group_add_obj(main_group, countdown_mode_dd);
    lv_group_add_obj(main_group, countdown_h_btn);
    lv_group_add_obj(main_group, countdown_min_btn);
    lv_group_add_obj(main_group, countdown_s_btn);
    lv_group_add_obj(main_group, countdown_switch);
    lv_group_add_obj(main_group, countdown_shake_switch);
    lv_group_add_obj(main_group, countdown_return_btn);
}


static void btn_goto_stopwatch(lv_event_t *e)
{
    lv_obj_add_flag(clock_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(clock_stopwatch_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(clock_countdown_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(clock_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(stopwatch_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(stopwatch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(stopwatch_start_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(stopwatch_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, stopwatch_start_btn);
    lv_group_add_obj(main_group, stopwatch_return_btn);
}

static void btn_stopwatch_return(lv_event_t *e)
{
    stopwatch_flag = false;
    stopwatch_tick = 0;
    lv_label_set_text(stopwatch_label, "00:00.00");
    lv_obj_set_style_bg_color(stopwatch_start_btn, lv_color_hex(0x39b54a), 0);
    lv_label_set_text(stopwatch_start_label, "Start");

    lv_obj_add_flag(stopwatch_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(stopwatch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(stopwatch_start_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(stopwatch_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(clock_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(clock_stopwatch_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(clock_countdown_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(clock_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, clock_stopwatch_btn);
    lv_group_add_obj(main_group, clock_countdown_btn);
    lv_group_add_obj(main_group, clock_return_btn);
}

static void btn_countdown_return(lv_event_t *e)
{
    // countdown_flag = false;
    // countdown_tick = 0;
    // 回到初始 00h 00min 00s
    // lv_label_set_text(h_label, "00h");
    // lv_label_set_text(min_label, "00min");
    // lv_label_set_text(s_label, "00s");
    lv_group_focus_freeze(main_group, false);
    time_choose = false;
    g_focused_cd_obj = NULL;

    lv_obj_add_flag(countdown_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(countdown_mode_dd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(countdown_h_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(countdown_min_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(countdown_s_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(countdown_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(countdown_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(countdown_shake_switch_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(countdown_shake_switch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(countdown_return_btn, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    lv_obj_clear_flag(clock_title, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(clock_stopwatch_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(clock_countdown_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(clock_return_btn, LV_OBJ_FLAG_HIDDEN);

    lv_group_add_obj(main_group, clock_countdown_btn);
    lv_group_add_obj(main_group, clock_return_btn);
    lv_group_add_obj(main_group, clock_stopwatch_btn);
}


static void btn_clock_return_cb(lv_event_t *e)
{
    lv_group_remove_all_objs(main_group);
    if (clock_page != NULL) {
        lv_obj_del_async(clock_page);
        clock_page = NULL;
    }
    lv_obj_clear_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, clock_btn);
    lv_group_add_obj(main_group, wifi_btn);
    lv_group_add_obj(main_group, menu_return_btn);
    lv_group_add_obj(main_group, wave_btn);
    lv_group_add_obj(main_group, i2c_btn);
    lv_group_add_obj(main_group, uart_btn);
    lv_group_add_obj(main_group, blue_btn);
    lv_group_add_obj(main_group, angle_btn);
    lv_group_add_obj(main_group, speed_btn);
    lv_scr_load(home_page);
}


void Menu_Clock_Init(void)
{
    clock_page = lv_obj_create(NULL);

    //clock标题
    clock_title = lv_label_create(clock_page);
    lv_label_set_text(clock_title, "CLOCK");
    lv_obj_align(clock_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(clock_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(clock_title, &lv_font_montserrat_10, 0); //10号字体

    //秒表按钮
    clock_stopwatch_btn = lv_btn_create(clock_page);
    lv_obj_set_size(clock_stopwatch_btn ,120, 15);
    lv_obj_align(clock_stopwatch_btn, LV_ALIGN_TOP_MID, 0, 15);
    lv_obj_t *stopwatch_label = lv_label_create(clock_stopwatch_btn);
    lv_label_set_text(stopwatch_label, "Stopwatch");
    lv_obj_align(stopwatch_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(stopwatch_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(stopwatch_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(clock_stopwatch_btn, 0, 0);
    lv_obj_set_style_outline_width(clock_stopwatch_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(clock_stopwatch_btn, 0, 0);
    lv_obj_set_style_bg_opa(clock_stopwatch_btn, LV_OPA_0, 0);
    lv_obj_set_style_bg_grad_dir(clock_stopwatch_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(clock_stopwatch_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(clock_stopwatch_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(clock_stopwatch_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(clock_stopwatch_btn, btn_goto_stopwatch, LV_EVENT_CLICKED, NULL);

    //倒计时按钮
    clock_countdown_btn = lv_btn_create(clock_page);
    lv_obj_set_size(clock_countdown_btn ,120, 15);
    lv_obj_align(clock_countdown_btn, LV_ALIGN_TOP_MID, 0, 32);
    lv_obj_t *countdown_label = lv_label_create(clock_countdown_btn);
    lv_label_set_text(countdown_label, "Countdown");
    lv_obj_align(countdown_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(countdown_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(countdown_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(clock_countdown_btn, 0, 0);
    lv_obj_set_style_outline_width(clock_countdown_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(clock_countdown_btn, 0, 0);
    lv_obj_set_style_bg_opa(clock_countdown_btn, LV_OPA_0, 0);
    lv_obj_set_style_bg_grad_dir(clock_countdown_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(clock_countdown_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(clock_countdown_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(clock_countdown_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(clock_countdown_btn, btn_goto_countdown, LV_EVENT_CLICKED, NULL);

    //返回按钮
    clock_return_btn = lv_btn_create(clock_page);
    lv_obj_set_size(clock_return_btn ,120, 15);
    lv_obj_align(clock_return_btn, LV_ALIGN_TOP_MID, 0, 49);
    lv_obj_t *return_label = lv_label_create(clock_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(clock_return_btn, 0, 0);
    lv_obj_set_style_outline_width(clock_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(clock_return_btn, 0, 0);
    lv_obj_set_style_bg_opa(clock_return_btn, LV_OPA_0, 0);
    lv_obj_set_style_bg_grad_dir(clock_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(clock_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(clock_return_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(clock_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(clock_return_btn, btn_clock_return_cb, LV_EVENT_CLICKED, NULL);

    //背景图，和wave页面保持一致
    lv_obj_set_style_bg_img_src(clock_page, &kanna128_mohu, 0);
    lv_obj_set_style_bg_color(clock_page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(clock_page, LV_OPA_COVER, 0);
}


void Menu_Stopwatch_Init(void)
{
//stopwatch标题
    stopwatch_title = lv_label_create(clock_page);
    lv_label_set_text(stopwatch_title, "STOPWATCH");
    lv_obj_align(stopwatch_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(stopwatch_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(stopwatch_title, &lv_font_montserrat_10, 0);
    lv_obj_add_flag(stopwatch_title, LV_OBJ_FLAG_HIDDEN);

//主计时显示label
    stopwatch_label = lv_label_create(clock_page);
    lv_label_set_text(stopwatch_label, "00:00.00");
    lv_obj_align(stopwatch_label, LV_ALIGN_TOP_MID, 0, 32);
    lv_obj_set_style_text_color(stopwatch_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(stopwatch_label, &lv_font_montserrat_26, 0);
    lv_obj_add_flag(stopwatch_label, LV_OBJ_FLAG_HIDDEN);

//start按钮
    stopwatch_start_btn = lv_btn_create(clock_page);
    lv_obj_set_size(stopwatch_start_btn ,50, 15);
    lv_obj_align(stopwatch_start_btn, LV_ALIGN_BOTTOM_MID, -32, -4);
    stopwatch_start_label = lv_label_create(stopwatch_start_btn);
    lv_label_set_text(stopwatch_start_label, "Start");
    lv_obj_align(stopwatch_start_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(stopwatch_start_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(stopwatch_start_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(stopwatch_start_btn, 0, 0);
    lv_obj_set_style_shadow_width(stopwatch_start_btn, 0, 0);
    lv_obj_set_style_bg_opa(stopwatch_start_btn, LV_OPA_60, 0);
    lv_obj_set_style_bg_grad_dir(stopwatch_start_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(stopwatch_start_btn, lv_color_hex(0x39b54a), 0);
    lv_obj_add_flag(stopwatch_start_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(stopwatch_start_btn, btn_stopwatch_start, LV_EVENT_CLICKED, NULL);

//stopwatch返回按键
    stopwatch_return_btn = lv_btn_create(clock_page);
    lv_obj_set_size(stopwatch_return_btn ,50, 15);
    lv_obj_align(stopwatch_return_btn, LV_ALIGN_BOTTOM_MID, 32, -4);
    lv_obj_t *return_label = lv_label_create(stopwatch_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(stopwatch_return_btn, 0, 0);
    lv_obj_set_style_shadow_width(stopwatch_return_btn, 0, 0);
    lv_obj_set_style_bg_color(stopwatch_return_btn, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(stopwatch_return_btn, LV_OPA_60, 0);
    lv_obj_set_style_bg_grad_dir(stopwatch_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_event_cb(stopwatch_return_btn, btn_stopwatch_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(stopwatch_return_btn, LV_OBJ_FLAG_HIDDEN);
}



void Menu_Countdown_Init(void)
{
//countdown标题
    countdown_title = lv_label_create(clock_page);
    lv_label_set_text(countdown_title, "COUNTDOWN");
    lv_obj_align(countdown_title, LV_ALIGN_TOP_MID, 0, 2);
    lv_obj_set_style_text_color(countdown_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(countdown_title, &lv_font_montserrat_10, 0);
    lv_obj_add_flag(countdown_title, LV_OBJ_FLAG_HIDDEN);

//mode下拉框
    countdown_mode_dd = lv_dropdown_create(clock_page);
    lv_dropdown_set_text(countdown_mode_dd, "Mode select");
    lv_obj_set_style_text_font(countdown_mode_dd, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_align(countdown_mode_dd, LV_TEXT_ALIGN_LEFT, 0);
    lv_obj_set_size(countdown_mode_dd, 120, 15);
    
    lv_obj_set_style_pad_left(countdown_mode_dd, 2, 0);
    lv_obj_set_style_pad_top(countdown_mode_dd, 1, 0);
    lv_obj_set_style_pad_bottom(countdown_mode_dd, 0, 0);
    
    lv_obj_align(countdown_mode_dd, LV_ALIGN_TOP_MID, 0, 14);
    lv_obj_set_style_bg_opa(countdown_mode_dd, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(countdown_mode_dd, 0, 0);
    lv_obj_set_style_shadow_width(countdown_mode_dd, 0, 0);
    lv_dropdown_clear_options(countdown_mode_dd);

    lv_dropdown_set_selected_highlight(countdown_mode_dd, true);
    lv_dropdown_add_option(countdown_mode_dd, "hand", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(countdown_mode_dd, "adc", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(countdown_mode_dd, "ble", LV_DROPDOWN_POS_LAST);
    lv_dropdown_add_option(countdown_mode_dd, "wifi", LV_DROPDOWN_POS_LAST);
    lv_obj_add_event_cb(countdown_mode_dd, dd_open_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(countdown_mode_dd, key_cb, LV_EVENT_KEY, NULL);

    lv_obj_t *mode_dd_list = lv_dropdown_get_list(countdown_mode_dd);
    lv_obj_set_style_bg_color(mode_dd_list, lv_color_hex(0x888888), 0);
    lv_obj_set_style_text_line_space(mode_dd_list, 0, LV_PART_MAIN);

    lv_obj_set_style_bg_opa(mode_dd_list, LV_OPA_90, 0);
    lv_obj_set_style_border_width(mode_dd_list, 0, 0);
    lv_obj_set_style_shadow_width(mode_dd_list, 0, 0);
    lv_obj_set_style_pad_all(mode_dd_list, 3, 0);

    lv_obj_set_style_outline_width(countdown_mode_dd, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_color(countdown_mode_dd, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(countdown_mode_dd, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(countdown_mode_dd, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_dropdown_set_selected(countdown_mode_dd, list_index);
    lv_obj_add_flag(countdown_mode_dd, LV_OBJ_FLAG_HIDDEN);

//h min s 一行按钮
    countdown_h_btn = lv_btn_create(clock_page);
    lv_obj_set_size(countdown_h_btn, 36, 15);
    lv_obj_align(countdown_h_btn, LV_ALIGN_TOP_MID, -44, 31);
    h_label = lv_label_create(countdown_h_btn);
    snprintf(h_buf, sizeof(h_buf), "%02dh", countdown_h);
    lv_label_set_text(h_label, h_buf);
    lv_obj_align(h_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(h_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(h_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(countdown_h_btn, 0, 0);
    lv_obj_set_style_outline_width(countdown_h_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(countdown_h_btn, 0, 0);
    lv_obj_set_style_bg_opa(countdown_h_btn, LV_OPA_0, 0);
    lv_obj_set_style_bg_grad_dir(countdown_h_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(countdown_h_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(countdown_h_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(countdown_h_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(countdown_h_btn, btn_time_choose, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(countdown_h_btn, countdown_time_key_cb, LV_EVENT_KEY, NULL);
    lv_obj_add_flag(countdown_h_btn, LV_OBJ_FLAG_HIDDEN);

    countdown_min_btn = lv_btn_create(clock_page);
    lv_obj_set_size(countdown_min_btn, 42, 15);
    lv_obj_align(countdown_min_btn, LV_ALIGN_TOP_MID, 0, 31);
    min_label = lv_label_create(countdown_min_btn);
    snprintf(min_buf, sizeof(min_buf), "%02dmin", countdown_min);
    lv_label_set_text(min_label, min_buf);
    lv_obj_align(min_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(min_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(min_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(countdown_min_btn, 0, 0);
    lv_obj_set_style_outline_width(countdown_min_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(countdown_min_btn, 0, 0);
    lv_obj_set_style_bg_opa(countdown_min_btn, LV_OPA_0, 0);
    lv_obj_set_style_bg_grad_dir(countdown_min_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(countdown_min_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(countdown_min_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(countdown_min_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(countdown_min_btn, btn_time_choose, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(countdown_min_btn, countdown_time_key_cb, LV_EVENT_KEY, NULL);
    lv_obj_add_flag(countdown_min_btn, LV_OBJ_FLAG_HIDDEN);

    countdown_s_btn = lv_btn_create(clock_page);
    lv_obj_set_size(countdown_s_btn, 36, 15);
    lv_obj_align(countdown_s_btn, LV_ALIGN_TOP_MID, 44, 31);
    s_label = lv_label_create(countdown_s_btn);
    snprintf(s_buf, sizeof(s_buf), "%02ds", countdown_s);
    lv_label_set_text(s_label, s_buf);
    lv_obj_align(s_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(s_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(s_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(countdown_s_btn, 0, 0);
    lv_obj_set_style_outline_width(countdown_s_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(countdown_s_btn, 0, 0);
    lv_obj_set_style_bg_opa(countdown_s_btn, LV_OPA_0, 0);
    lv_obj_set_style_bg_grad_dir(countdown_s_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(countdown_s_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(countdown_s_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(countdown_s_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(countdown_s_btn, btn_time_choose, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(countdown_s_btn, countdown_time_key_cb, LV_EVENT_KEY, NULL);
    lv_obj_add_flag(countdown_s_btn, LV_OBJ_FLAG_HIDDEN);

//开关标题
    countdown_switch_label = lv_label_create(clock_page);
    lv_label_set_text(countdown_switch_label, "OFF/ON");
    lv_obj_align(countdown_switch_label, LV_ALIGN_TOP_MID, -34, 46);
    lv_obj_set_style_text_color(countdown_switch_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(countdown_switch_label, &lv_font_montserrat_12, 0);
    lv_obj_add_flag(countdown_switch_label, LV_OBJ_FLAG_HIDDEN);
    
//countdown开关
    countdown_switch = lv_switch_create(clock_page);
    lv_obj_set_size(countdown_switch, 24, 12);
    lv_obj_align(countdown_switch, LV_ALIGN_TOP_MID, 40, 47);
    lv_obj_set_style_bg_color(countdown_switch, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(countdown_switch, LV_OPA_30, 0);
    lv_obj_set_style_bg_grad_dir(countdown_switch, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_flag(countdown_switch, LV_OBJ_FLAG_HIDDEN);
    if (countdown_flag && list_index == 0) {
        lv_obj_add_state(countdown_switch, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(countdown_switch, btn_countdown_switch, LV_EVENT_VALUE_CHANGED, NULL);

//Shake to turn off 标签
    countdown_shake_switch_label = lv_label_create(clock_page);
    lv_label_set_text(countdown_shake_switch_label, "Shake off");
    lv_obj_align(countdown_shake_switch_label, LV_ALIGN_TOP_MID, -30, 60);
    lv_obj_set_style_text_color(countdown_shake_switch_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(countdown_shake_switch_label, &lv_font_montserrat_12, 0);
    lv_obj_add_flag(countdown_shake_switch_label, LV_OBJ_FLAG_HIDDEN);

//Shake to turn off 开关
    countdown_shake_switch = lv_switch_create(clock_page);
    lv_obj_set_size(countdown_shake_switch, 24, 12);
    lv_obj_align(countdown_shake_switch, LV_ALIGN_TOP_MID, 40, 63);
    lv_obj_set_style_bg_color(countdown_shake_switch, lv_color_hex(0x888888), 0);
    lv_obj_set_style_bg_opa(countdown_shake_switch, LV_OPA_30, 0);
    lv_obj_set_style_bg_grad_dir(countdown_shake_switch, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_flag(countdown_shake_switch, LV_OBJ_FLAG_HIDDEN);
    if(shake_off_en) {
        lv_obj_add_state(countdown_shake_switch, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(countdown_shake_switch, btn_shake_switch, LV_EVENT_VALUE_CHANGED, NULL);

//countdown返回按键
    countdown_return_btn = lv_btn_create(clock_page);
    lv_obj_set_size(countdown_return_btn ,120, 15);
    lv_obj_align(countdown_return_btn, LV_ALIGN_TOP_MID, 0, 76);
    lv_obj_t *return_label = lv_label_create(countdown_return_btn);
    lv_label_set_text(return_label, "Back");
    lv_obj_align(return_label, LV_ALIGN_LEFT_MID, -10, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(countdown_return_btn, 0, 0);
    lv_obj_set_style_outline_width(countdown_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(countdown_return_btn, 0, 0);
    lv_obj_set_style_bg_opa(countdown_return_btn, LV_OPA_0, 0);
    lv_obj_set_style_bg_grad_dir(countdown_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(countdown_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(countdown_return_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(countdown_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(countdown_return_btn, btn_countdown_return, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(countdown_return_btn, LV_OBJ_FLAG_HIDDEN);
}







