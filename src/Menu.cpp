#include "Menu.h"

TFT_eSPI tft = TFT_eSPI();

SemaphoreHandle_t lv_mutex = NULL;

float bat_voltage = 0;
bool infor_flag = false;
bool dd_opened = false;
bool monitor_flag = false;
bool bat_state = true;
bool world_time = false;
lv_disp_rot_t show_direction = (lv_disp_rot_t)3;
char bat_buff[13];
char cpu_buff[10];
char ram_buff[10];
char infor_buff[30];

// LVGL绘制缓冲区
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[LV_HOR_RES_MAX * 32];      //32行绘制

lv_group_t * main_group;
lv_indev_t * kbd_indev;
uint32_t g_lvkey = 0;

lv_obj_t *home_page;
lv_obj_t *menu_title;
lv_obj_t *menu_return_btn;
lv_obj_t *clock_label;
lv_obj_t *wave_btn;
lv_obj_t *wave_icon;
lv_obj_t *i2c_btn;
lv_obj_t *uart_btn;
lv_obj_t *blue_btn;
lv_obj_t *angle_btn;
lv_obj_t *speed_btn;
lv_obj_t *clock_btn;
lv_obj_t *wifi_btn;
lv_obj_t *wave_label;
lv_obj_t *bat_label;
lv_obj_t *bat_icon;
lv_obj_t *pause_icon;
lv_obj_t *monitor_title;
lv_obj_t *cpu_label;
lv_obj_t *ram_label;
lv_obj_t *cpu_bar;
lv_obj_t *ram_bar;
lv_obj_t *music_bar;
lv_obj_t *monitor_return_btn;
lv_obj_t *music_canvas;
lv_obj_t *music_prev_btn;
lv_obj_t *music_pause_btn;
lv_obj_t *music_title_label;
lv_obj_t *music_time_label;
lv_obj_t *music_next_btn;
lv_obj_t *infor_label;


lv_anim_t clock_label_anim;
lv_anim_t bat_label_anim;
lv_anim_t bat_icon_anim;
lv_anim_t menu_title_anim;
lv_anim_t monitor_title_anim;
lv_anim_t cpu_label_anim;
lv_anim_t ram_label_anim;
lv_anim_t cpu_bar_anim;
lv_anim_t ram_bar_anim;
lv_anim_t monitor_return_anim;
lv_anim_t wave_anim;
lv_anim_t i2c_anim;
lv_anim_t uart_anim;
lv_anim_t blue_anim;
lv_anim_t angle_anim;
lv_anim_t speed_anim;
lv_anim_t clock_anim;
lv_anim_t wifi_anim;
lv_anim_t return_anim;
lv_anim_t infor_label_anim;
lv_anim_t music_prev_anim;
lv_anim_t music_pause_anim;
lv_anim_t music_bar_anim;
lv_anim_t music_canvas_anim;
lv_anim_t music_title_anim;
lv_anim_t music_time_anim;
lv_anim_t music_next_anim;



char time_buff[10] = {0};
uint8_t h_time = 0;
uint8_t min_time = 0;
uint8_t s_time = 0;

void canvas_draw_img40(uint8_t *img40)
{
    for(int y = 0; y < 40; y++) {
        for(int x = 0; x < 40; x++) {
            int src_idx = (y * 40 + x) * 4;
            uint8_t r = img40[src_idx + 0];
            uint8_t g = img40[src_idx + 1];
            uint8_t b = img40[src_idx + 2];
            uint8_t a = img40[src_idx + 3];
            int dst_idx = y * 40 + x;
            canvas_buf[dst_idx].full = (r << 24) | (g << 16) | (b << 8) | a;
        }
    }
    lv_obj_invalidate(music_canvas);
}


static void anim_x_cb(void * obj, int32_t value)
{
    lv_obj_t * p_obj = static_cast<lv_obj_t*>(obj);
    lv_obj_set_x(p_obj, value);
}

static void anim_opa_cb(void * obj, int32_t value)
{
    lv_obj_set_style_opa((lv_obj_t *)obj, value, 0);
}

// 渐入：从透明到完全显示
void infor_show(void)
{
    // lv_anim_t a;
    lv_anim_init(&infor_label_anim);
    lv_anim_set_var(&infor_label_anim, infor_label);
    lv_anim_set_exec_cb(&infor_label_anim, anim_opa_cb);
    lv_anim_set_values(&infor_label_anim, LV_OPA_TRANSP, LV_OPA_COVER);
    lv_anim_set_time(&infor_label_anim, 400);         // 动画时长ms
    lv_anim_set_path_cb(&infor_label_anim, lv_anim_path_ease_out);
    lv_anim_start(&infor_label_anim);
}

// 渐出：从显示到透明
void infor_hide(void)
{
    // lv_anim_t a;
    lv_anim_init(&infor_label_anim);
    lv_anim_set_var(&infor_label_anim, infor_label);
    lv_anim_set_exec_cb(&infor_label_anim, anim_opa_cb);
    lv_anim_set_values(&infor_label_anim, LV_OPA_COVER, LV_OPA_TRANSP);
    lv_anim_set_time(&infor_label_anim, 400);
    lv_anim_set_path_cb(&infor_label_anim, lv_anim_path_ease_in);
    lv_anim_start(&infor_label_anim);
}

void Menu_inforbuffer_clear(void)
{
    for (uint8_t i = 0; i < 30; i++) {
        infor_buff[i] = '\0';
    }
}

// 从左侧弹出：起始x=-120（在屏幕外面），终点x=20
void btn_pop_from_right(lv_anim_t * anim, lv_obj_t * btn, int32_t end_x, uint32_t delay)
{
    lv_anim_init(anim);
    lv_anim_set_var(anim, btn);
    lv_anim_set_exec_cb(anim, anim_x_cb);
    lv_anim_set_values(anim, 140, end_x);   // 起点屏幕外，终点目标位置
    lv_anim_set_time(anim, 350);          // 350ms弹出，速度适中
    lv_anim_set_delay(anim, delay);
    lv_anim_set_path_cb(anim, lv_anim_path_ease_out);; // 先快后慢，弹出感舒服
    lv_anim_set_repeat_count(anim, 0);    // 只播放一次，不循环
    lv_anim_start(anim);
}

// 从左侧弹出：起始x=-120（在屏幕外面），终点x=20
void btn_pop_from_left(lv_anim_t * anim, lv_obj_t * btn, int32_t end_x, uint32_t delay)
{
    lv_anim_init(anim);
    lv_anim_set_var(anim, btn);
    lv_anim_set_exec_cb(anim, anim_x_cb);
    lv_anim_set_values(anim, -200, end_x);   // 起点屏幕外，终点目标位置
    lv_anim_set_time(anim, 350);          // 350ms弹出，速度适中
    lv_anim_set_delay(anim, delay);
    lv_anim_set_path_cb(anim, lv_anim_path_ease_out);; // 先快后慢，弹出感舒服
    lv_anim_set_repeat_count(anim, 0);    // 只播放一次，不循环
    lv_anim_start(anim);
}

// 从左侧弹出：起始x=-120（在屏幕外面），终点x=20
void btn_pop_out_right(lv_anim_t * anim, lv_obj_t * btn, int32_t start_x, uint32_t delay)
{
    lv_anim_init(anim);
    lv_anim_set_var(anim, btn);
    lv_anim_set_exec_cb(anim, anim_x_cb);
    lv_anim_set_values(anim, start_x, 140);   // 起点屏幕外，终点目标位置
    lv_anim_set_time(anim, 350);          // 350ms弹出，速度适中
    lv_anim_set_delay(anim, delay);
    lv_anim_set_path_cb(anim, lv_anim_path_ease_out);; // 先快后慢，弹出感舒服
    lv_anim_set_repeat_count(anim, 0);    // 只播放一次，不循环
    lv_anim_start(anim);
}

void btn_pop_out_left(lv_anim_t * anim, lv_obj_t * btn, int32_t start_x, uint32_t delay)
{
    lv_anim_init(anim);
    lv_anim_set_var(anim, btn);
    lv_anim_set_exec_cb(anim, anim_x_cb);
    lv_anim_set_values(anim, start_x, -200);   // 起点屏幕外，终点目标位置
    lv_anim_set_time(anim, 350);          // 350ms弹出，速度适中
    lv_anim_set_delay(anim, delay);
    lv_anim_set_path_cb(anim, lv_anim_path_ease_out);; // 先快后慢，弹出感舒服
    lv_anim_set_repeat_count(anim, 0);    // 只播放一次，不循环
    lv_anim_start(anim);
}

static void music_btn_cb(lv_event_t *e)
{
    lv_obj_t *btn = lv_event_get_target(e);
    if (btn == music_prev_btn) {
        uint8_t send_buff[] = {0xAA, 0x00, 0x55};
        Serial.write(send_buff, 3);
    } else if (btn == music_pause_btn) {
        uint8_t send_buff[] = {0xAA, 0x01, 0x55};        
        Serial.write(send_buff, 3);
    } else {
        uint8_t send_buff[] = {0xAA, 0x02, 0x55};
        Serial.write(send_buff, 3);
    }
}

uint8_t voltage_to_soc(float vadc)
{
    // vadc：ADC读到的、二极管压降之后的电压
    // 标定：vadc等于压降后的满电电压时，旧查表得到56%，对应真实电池100%
    const float scale = 100.0f / 56.0f;

    float old_soc = 0.0f;

    if(vadc >= 4.20f) {
        old_soc = 100;
    } else if(vadc <= 3.00f) {
        old_soc = 0;
    } else {
        for(int i = 0; i < SOC_CNT-1; i++) {
            if(vadc >= vol_table[i] && vadc < vol_table[i+1]) {
                float t = (vadc - vol_table[i]) / (vol_table[i+1] - vol_table[i]);
                old_soc = soc_table[i] + t * (soc_table[i+1] - soc_table[i]);
                break;
            }
        }
    }
    float new_soc = old_soc * scale;
    if(new_soc > 100.0f) new_soc = 100.0f;
    if(new_soc < 0.0f) new_soc = 0.0f;

    return (uint8_t)(new_soc + 0.5f);
}

static void keyboard_read_cb(lv_indev_drv_t * indev_drv, lv_indev_data_t * data)
{
    Key_GetState();
    if (pre3 == 1 && cur3 == 0) {
        data->key = LV_KEY_ENTER;
        count_flag = true;
    } else if (pre1 == 1 && cur1 == 0) {
        if (dd_opened || time_choose) {
            data->key = LV_KEY_UP;
        } else {
            data->key = LV_KEY_NEXT;
        }
        count_flag = true;
    } else if (pre2 == 1 && cur2 == 0) {
        if (dd_opened || time_choose) {
            data->key = LV_KEY_DOWN;
        } else {
            data->key = LV_KEY_PREV;
        }
        count_flag = true;
    } 
    if (time_cnt >= 15) {
        count_flag = false;
        if (data->key == LV_KEY_ENTER) {
            data->key = 0;
            show_direction = (lv_disp_rot_t)((show_direction + 1) % 4);
            lv_disp_set_rotation(NULL, show_direction);
        } else {
            data->state = LV_INDEV_STATE_PRESSED;
        }
    }
    if ((pre1 == 0 && cur1 == 1) || (pre2 == 0 && cur2 == 1) || (pre3 == 0 && cur3 == 1)) {
        count_flag = false;
        time_cnt = 0;
        data->state = LV_INDEV_STATE_PRESSED;
    }
    if ((pre1 == 1 && cur1 == 1) && (pre2 == 1 && cur2 == 1) && (pre3 == 1 && cur3 == 1)) {
        data->key = 0;
        data->state = LV_INDEV_STATE_RELEASED;
    }
}

// 清除group当前焦点，保留group内所有控件，只是取消选中状态
void group_clear_focus(lv_group_t *g)
{
    lv_obj_t * focused = lv_group_get_focused(g);
    if(focused != NULL)
    {
        lv_group_remove_obj(focused);
        lv_group_add_obj(g, focused);
    }
}

static void wave_focused(lv_event_t *e)
{
    lv_obj_scroll_to_y(home_page, 0, LV_ANIM_ON);
}

static void menu_focused(lv_event_t *e)
{
    if (clock_label->spec_attr != NULL && clock_label->spec_attr->group_p == main_group) {
        lv_group_remove_obj(monitor_title);
        lv_group_remove_obj(clock_label);
        lv_group_remove_obj(menu_title);
    }

    lv_group_add_obj(main_group, wave_btn);
    lv_group_add_obj(main_group, i2c_btn);
    lv_group_add_obj(main_group, uart_btn);
    lv_group_add_obj(main_group, blue_btn);
    lv_group_add_obj(main_group, angle_btn);
    lv_group_add_obj(main_group, speed_btn);
    lv_group_add_obj(main_group, clock_btn);
    lv_group_add_obj(main_group, wifi_btn);
    lv_group_add_obj(main_group, menu_return_btn);

    btn_pop_out_left(&clock_label_anim, clock_label, 30, 0);
    btn_pop_out_left(&bat_icon_anim, bat_icon, 55, 0);
    btn_pop_out_left(&bat_label_anim, bat_label, 30, 0);

    btn_pop_from_right(&menu_title_anim, menu_title, 50, 20);
    btn_pop_from_right(&wave_anim, wave_btn, 9, 30);
    btn_pop_from_right(&i2c_anim, i2c_btn, 9, 40);
    btn_pop_from_right(&uart_anim, uart_btn, 9, 50);
    btn_pop_from_right(&blue_anim, blue_btn, 9, 60);
    btn_pop_from_right(&angle_anim, angle_btn, 9, 70);
    btn_pop_from_right(&speed_anim, speed_btn, 9, 80);
    btn_pop_from_right(&clock_anim, clock_btn, 9, 90);
    btn_pop_from_right(&wifi_anim, wifi_btn, 9, 100);
    btn_pop_from_right(&return_anim, menu_return_btn, 9, 110);
}

static void monitor_focused(lv_event_t *e)
{
    monitor_flag = true;
    uart_connect_flag = true;
    if (clock_label->spec_attr != NULL && clock_label->spec_attr->group_p == main_group) {
        lv_group_remove_obj(menu_title);
        lv_group_remove_obj(clock_label);
        lv_group_remove_obj(monitor_title);
    }

    lv_group_add_obj(main_group, music_prev_btn);
    lv_group_add_obj(main_group, music_pause_btn);
    lv_group_add_obj(main_group, music_next_btn);
    lv_group_add_obj(main_group, monitor_return_btn);

    btn_pop_out_right(&clock_label_anim, clock_label, 30, 0);
    btn_pop_out_right(&bat_icon_anim, bat_icon, 55, 0);
    btn_pop_out_right(&bat_label_anim, bat_label, 30, 0);

    btn_pop_from_left(&monitor_title_anim, monitor_title, 39, 20);
    btn_pop_from_left(&cpu_label_anim, cpu_label, 6, 20);
    btn_pop_from_left(&cpu_bar_anim, cpu_bar, 4, 20);
    btn_pop_from_left(&ram_label_anim, ram_label, 6, 20);
    btn_pop_from_left(&ram_bar_anim, ram_bar, 4, 20);

    btn_pop_from_left(&music_bar_anim, music_bar, 51, 20);
    btn_pop_from_left(&music_title_anim, music_title_label, 51, 20);
    btn_pop_from_left(&music_time_anim, music_time_label, 51, 20);
    btn_pop_from_left(&music_canvas_anim, music_canvas, 4, 20);

    btn_pop_from_left(&music_prev_anim, music_prev_btn, 4, 20);
    btn_pop_from_left(&music_pause_anim, music_pause_btn, 45, 20);
    btn_pop_from_left(&music_next_anim, music_next_btn, 86, 20);
    btn_pop_from_left(&monitor_return_anim, monitor_return_btn, 4, 30);

    uint8_t send_buff[] = {0xAA, 0xFF, 0x55};
    Serial.write(send_buff, 3);
}

static void monitor_return(lv_event_t *e)
{
    lv_obj_scroll_to_y(home_page, 0, LV_ANIM_ON);

    monitor_flag = false;
    uart_connect_flag = false; 
    lv_label_set_text(cpu_label, "CPU: 00%");
    lv_label_set_text(ram_label, "RAM: 00%");
    lv_bar_set_value(cpu_bar, 0, LV_ANIM_ON);
    lv_bar_set_value(ram_bar, 0, LV_ANIM_ON);

    btn_pop_out_left(&monitor_title_anim, monitor_title, 39, 0);
    btn_pop_out_left(&cpu_label_anim, cpu_label, 6, 20);
    btn_pop_out_left(&cpu_bar_anim, cpu_bar, 4, 20);
    btn_pop_out_left(&ram_label_anim, ram_label, 6, 20);
    btn_pop_out_left(&ram_bar_anim, ram_bar, 4, 20);

    btn_pop_out_left(&music_bar_anim, music_bar, 51, 20);
    btn_pop_out_left(&music_title_anim, music_title_label, 51, 20);
    btn_pop_out_left(&music_time_anim, music_time_label, 51, 20);
    btn_pop_out_left(&music_canvas_anim, music_canvas, 4, 20);

    btn_pop_out_left(&music_prev_anim, music_prev_btn, 4, 20);
    btn_pop_out_left(&music_pause_anim, music_pause_btn, 45, 20);
    btn_pop_out_left(&music_next_anim, music_next_btn, 86, 20);
    btn_pop_out_left(&monitor_return_anim, monitor_return_btn, 4, 20);

    btn_pop_from_right(&clock_label_anim, clock_label, 30, 30);
    btn_pop_from_right(&bat_icon_anim, bat_icon, 55, 40);
    btn_pop_from_right(&bat_label_anim, bat_label, 30, 50);

    lv_group_remove_obj(music_prev_btn);
    lv_group_remove_obj(music_pause_btn);
    lv_group_remove_obj(music_next_btn);
    lv_group_remove_obj(monitor_return_btn);

    if (clock_label->spec_attr == NULL || clock_label->spec_attr->group_p != main_group) {
        lv_group_remove_obj(monitor_title);
        lv_group_add_obj(main_group, clock_label);
        lv_group_add_obj(main_group, menu_title);
        lv_group_add_obj(main_group, monitor_title);
    }

    lv_obj_set_style_bg_img_src(home_page, &kanna128, 0);
    lv_obj_set_style_bg_color(home_page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(home_page, LV_OPA_COVER, 0);     // 不透明，强制覆盖
}

static void menu_return(lv_event_t *e)
{
    lv_obj_scroll_to_y(home_page, 0, LV_ANIM_ON);

    btn_pop_out_right(&menu_title_anim, menu_title, 50, 40);
    btn_pop_out_right(&wave_anim, wave_btn, 9, 50);
    btn_pop_out_right(&i2c_anim, i2c_btn, 9, 60);
    btn_pop_out_right(&uart_anim, uart_btn, 9, 70);
    btn_pop_out_right(&blue_anim, blue_btn, 9, 80);
    btn_pop_out_right(&angle_anim, angle_btn, 9, 90);
    btn_pop_out_right(&speed_anim, speed_btn, 9, 100);
    btn_pop_out_right(&clock_anim, clock_btn, 9, 110);
    btn_pop_out_right(&wifi_anim, wifi_btn, 9, 120);
    btn_pop_out_right(&return_anim, menu_return_btn, 9, 130);

    btn_pop_from_left(&clock_label_anim, clock_label, 30, 140);
    btn_pop_from_left(&bat_icon_anim, bat_icon, 55, 140);
    btn_pop_from_left(&bat_label_anim, bat_label, 30, 140);

    
    lv_group_remove_obj(wave_btn);
    lv_group_remove_obj(i2c_btn);
    lv_group_remove_obj(uart_btn);
    lv_group_remove_obj(blue_btn);
    lv_group_remove_obj(angle_btn);
    lv_group_remove_obj(speed_btn);
    lv_group_remove_obj(clock_btn);
    lv_group_remove_obj(wifi_btn);
    lv_group_remove_obj(menu_return_btn);

    if (clock_label->spec_attr == NULL || clock_label->spec_attr->group_p != main_group) {
        lv_group_remove_obj(menu_title);
        lv_group_add_obj(main_group, clock_label);
        lv_group_add_obj(main_group, menu_title);
        lv_group_add_obj(main_group, monitor_title);
    }

    //主页图片
    lv_obj_set_style_bg_img_src(home_page, &kanna128, 0);
    lv_obj_set_style_bg_color(home_page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(home_page, LV_OPA_COVER, 0);     // 不透明，强制覆盖
}

static void menu_show_list(lv_event_t *e)
{
    //主页图片
    lv_obj_set_style_bg_img_src(home_page, &kanna128_mohu, 0);
    lv_obj_set_style_bg_color(home_page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(home_page, LV_OPA_COVER, 0);     // 不透明，强制覆盖
}

static void menu_group_remove_all(lv_obj_t* page, lv_group_t* group)
{
    uint32_t cnt = lv_obj_get_child_cnt(page);
    for(int i = cnt -1; i >=0; i--)
    {
        lv_obj_t* child = lv_obj_get_child(page, i);
        lv_group_remove_obj(child);
    }
}

static void btn_goto_wave_cb(lv_event_t *e)
{
    lv_obj_add_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    if (wave_page == NULL) {
        Menu_Wave_Init();
        Menu_WavePWM_Init();
        Menu_WaveADC_Init();
    }
    lv_obj_clear_flag(wave_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, wave_pwm_btn);
    lv_group_add_obj(main_group, wave_adc_btn);
    lv_group_add_obj(main_group, wave_return_btn);

    lv_scr_load(wave_page);
}

static void btn_goto_clock_cb(lv_event_t *e)
{
    lv_obj_add_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    if (clock_page == NULL) {
        Menu_Clock_Init();
        Menu_Stopwatch_Init();
        Menu_Countdown_Init();
    }
    lv_obj_clear_flag(clock_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, clock_stopwatch_btn);
    lv_group_add_obj(main_group, clock_countdown_btn);
    lv_group_add_obj(main_group, clock_return_btn);

    lv_scr_load(clock_page);
}

static void btn_goto_wifi_cb(lv_event_t *e)
{
    lv_obj_add_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    if (wifi_page == NULL) {
        Menu_WIFI_Init();
    }
    lv_obj_clear_flag(wifi_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, wifi_connect_btn);
    lv_group_add_obj(main_group, wifi_tcp_btn);
    lv_group_add_obj(main_group, wifi_udp_btn);
    lv_group_add_obj(main_group, wifi_setting_btn);
    lv_group_add_obj(main_group, wifi_return_btn);

    lv_scr_load(wifi_page);
}


static void btn_goto_i2c_cb(lv_event_t *e)
{
    lv_obj_add_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    if (i2c_page == NULL) {
        Menu_I2C_Init();
        Menu_I2CAddress_Init();
    }
    lv_obj_clear_flag(i2c_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, i2c_address_btn);
    lv_group_add_obj(main_group, i2c_return_btn);

    lv_scr_load(i2c_page);
}

static void btn_goto_blue_cb(lv_event_t *e)
{
    lv_obj_add_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    if (blue_page == NULL) {
        Menu_BLUE_Init();
        Menu_BLUEConnect_Init();
        Menu_BLUESend_Init();
        Menu_BLUERaw_Init();
        Menu_BLUEPlot_Init();
    }
    lv_obj_clear_flag(blue_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, blue_connect_btn);
    lv_group_add_obj(main_group, blue_tx_btn);
    lv_group_add_obj(main_group, blue_rx_raw_btn);
    lv_group_add_obj(main_group, blue_rx_plot_btn);
    lv_group_add_obj(main_group, blue_return_btn);

    lv_scr_load(blue_page);
}

static void btn_goto_uart_cb(lv_event_t *e)
{
    lv_obj_add_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    if (uart_page == NULL) {
        Menu_UART_Init();
        Menu_UARTRAW_Init();
        Menu_UARTPLOT_Init();
        Menu_UARTSetting_Init();
    }
    lv_obj_clear_flag(uart_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, uart_raw_btn);
    lv_group_add_obj(main_group, uart_plot_btn);
    lv_group_add_obj(main_group, uart_setting_btn);
    lv_group_add_obj(main_group, uart_return_btn);

    lv_scr_load(uart_page);
}

static void btn_goto_angle_cb(lv_event_t *e)
{
    lv_obj_add_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    if (angle_page == NULL) {
        Menu_Angle_Init();
        Menu_AngleMeasure_Init();
        Menu_AngleWarning_Init();
    }
    lv_obj_clear_flag(angle_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, angle_measure_btn);
    lv_group_add_obj(main_group, angle_warning_btn);
    lv_group_add_obj(main_group, angle_return_btn);

    lv_scr_load(angle_page);
}

static void btn_goto_speed_cb(lv_event_t *e)
{
    lv_obj_add_flag(home_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_remove_all_objs(main_group);

    if (speed_page == NULL) {
        Menu_Speed_Init();
        Menu_SpeedMeasure_Init();
    }
    lv_obj_clear_flag(speed_page, LV_OBJ_FLAG_HIDDEN);
    lv_group_add_obj(main_group, speed_measure_btn);
    lv_group_add_obj(main_group, speed_return_btn);

    lv_scr_load(speed_page);
}

void disp_flush(lv_disp_drv_t * disp, const lv_area_t * area, lv_color_t * color_p)
{
    int32_t x1 = area->x1;
    int32_t y1 = area->y1;
    int32_t x2 = area->x2;
    int32_t y2 = area->y2;

    int32_t w = x2 - x1 + 1;
    int32_t h = y2 - y1 + 1;

    tft.startWrite();
    tft.setAddrWindow(x1, y1, w, h);
    tft.pushColors((uint16_t *)&color_p->full, w * h, true);

    tft.endWrite();

    lv_disp_flush_ready(disp);
}

void Menu_Task(void *pvParameters) 
{
    lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_KEYPAD;
    indev_drv.read_cb = keyboard_read_cb;
    kbd_indev = lv_indev_drv_register(&indev_drv);
    lv_indev_set_group(kbd_indev, main_group);
    while (1) {
        if(xSemaphoreTake(lv_mutex, pdMS_TO_TICKS(3)) == pdTRUE) {
            lv_timer_handler();
            xSemaphoreGive(lv_mutex);
        }
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

void Menu_Home_Init(void)
{
    infor_label = lv_label_create(lv_layer_top());
    lv_label_set_long_mode(infor_label, LV_LABEL_LONG_WRAP);// 设置自动换行模式
    lv_obj_set_width(infor_label, 110);
    lv_obj_set_height(infor_label, LV_SIZE_CONTENT);    // 高度设为内容自适应，文字多行后label自动加高，不会截断
    lv_obj_align(infor_label, LV_ALIGN_BOTTOM_MID, 0, -5);
    lv_obj_set_style_text_color(infor_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(infor_label, &lv_font_montserrat_10, 0); //10号字体
    lv_label_set_text(infor_label, "Infor Label text\ntest");
    lv_obj_set_style_radius(infor_label, 4, 0);
    lv_obj_set_style_bg_opa(infor_label, LV_OPA_80, 0);
    lv_obj_set_style_bg_color(infor_label, lv_color_hex(0xAAAAAA), 0);
    lv_obj_set_style_text_align(infor_label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_opa(infor_label, LV_OPA_0, 0);    //先设置透明

    home_page = lv_obj_create(NULL);
    // 只允许垂直滚动，禁止水平滚动
    lv_obj_set_scroll_dir(home_page, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(home_page, LV_SCROLLBAR_MODE_OFF);

    clock_label = lv_label_create(home_page);
    lv_label_set_text(clock_label, "00:00");
    lv_obj_set_pos(clock_label, 29, 2);
    lv_obj_set_style_text_color(clock_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(clock_label, &lv_font_montserrat_26, 0); //10号字体
    lv_obj_add_flag(clock_label, LV_OBJ_FLAG_CLICK_FOCUSABLE);
    lv_obj_add_event_cb(clock_label, menu_show_list, LV_EVENT_DEFOCUSED, NULL);

    bat_icon = lv_img_create(home_page);
    lv_img_set_src(bat_icon, &bat);  // 你的小图片资源
    lv_obj_set_pos(bat_icon, 55, 100);
    lv_obj_set_size(bat_icon, 18, 10);         // 图标大小，和图片资源匹配

    bat_label = lv_label_create(home_page);
    lv_label_set_text(bat_label, "BAT Power");
    lv_obj_set_pos(bat_label, 30, 110);
    lv_obj_set_style_text_color(bat_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(bat_label, &lv_font_montserrat_12, 0); //10号字体

//menu标题
    menu_title = lv_label_create(home_page);
    lv_label_set_text(menu_title, "MENU");
    lv_obj_set_pos(menu_title, 140, 2);
    lv_obj_set_style_text_color(menu_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(menu_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(menu_title, LV_OBJ_FLAG_CLICK_FOCUSABLE);
    lv_obj_add_event_cb(menu_title, menu_focused, LV_EVENT_FOCUSED, NULL);

//wave按钮
    wave_btn = lv_btn_create(home_page);     
    lv_obj_set_size(wave_btn ,110, 22);
    lv_obj_set_pos(wave_btn, 140, 15);
    wave_label = lv_label_create(wave_btn);
    lv_label_set_text(wave_label, "ADC");
    lv_obj_align(wave_label, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_text_color(wave_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(wave_label, &lv_font_montserrat_12, 0); 
    wave_icon = lv_img_create(wave_btn);
    lv_img_set_src(wave_icon, &wave);
    lv_obj_align(wave_icon, LV_ALIGN_LEFT_MID, -7, 0);
    lv_obj_set_style_bg_color(wave_btn, lv_color_hex(0xAAAAAA), 0);
    lv_obj_set_style_bg_opa(wave_btn, LV_OPA_0, 0); //白色40%透明度
    lv_obj_set_style_bg_grad_dir(wave_btn, LV_GRAD_DIR_NONE, 0); 
    lv_obj_set_style_border_width(wave_btn, 0, 0);
    lv_obj_set_style_outline_width(wave_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(wave_btn, 0, 0);  
    lv_obj_set_style_border_color(wave_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(wave_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(wave_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(wave_btn, btn_goto_wave_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(wave_btn, wave_focused, LV_EVENT_FOCUSED, NULL);

    i2c_btn = lv_btn_create(home_page);     //bluetooth按钮
    lv_obj_set_size(i2c_btn ,110, 22);
    lv_obj_set_pos(i2c_btn, 140, 40);
    lv_obj_t *i2c_label = lv_label_create(i2c_btn);
    lv_label_set_text(i2c_label, "I2C");
    lv_obj_align(i2c_label, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_text_color(i2c_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(i2c_label, &lv_font_montserrat_12, 0); 
    lv_obj_t * i2c_icon = lv_img_create(i2c_btn);
    lv_img_set_src(i2c_icon, &i2c);
    lv_obj_align(i2c_icon, LV_ALIGN_LEFT_MID, -7, 0); //图标居中在按钮内
    lv_obj_set_style_bg_color(i2c_btn, lv_color_hex(0xAAAAAA), 0);
    lv_obj_set_style_bg_opa(i2c_btn, LV_OPA_0, 0); //白色40%透明度
    lv_obj_set_style_bg_grad_dir(i2c_btn, LV_GRAD_DIR_NONE, 0); 
    lv_obj_set_style_border_width(i2c_btn, 0, 0);
    lv_obj_set_style_outline_width(i2c_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(i2c_btn, 0, 0);  
    lv_obj_set_style_border_color(i2c_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(i2c_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(i2c_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(i2c_btn, btn_goto_i2c_cb, LV_EVENT_CLICKED, NULL);

    uart_btn = lv_btn_create(home_page);     //uart按钮
    lv_obj_set_size(uart_btn ,110, 22);
    lv_obj_set_pos(uart_btn, 140, 65);
    lv_obj_t *uart_label = lv_label_create(uart_btn);
    lv_label_set_text(uart_label, "UART");
    lv_obj_align(uart_label, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_text_color(uart_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(uart_label, &lv_font_montserrat_12, 0); 
    lv_obj_t * uart_icon = lv_img_create(uart_btn);
    lv_img_set_src(uart_icon, &uart);
    lv_obj_align(uart_icon, LV_ALIGN_LEFT_MID, -7, 0); //图标居中在按钮内
    lv_obj_set_style_bg_color(uart_btn, lv_color_hex(0xAAAAAA), 0);
    lv_obj_set_style_bg_opa(uart_btn, LV_OPA_0, 0); //白色40%透明度
    lv_obj_set_style_bg_grad_dir(uart_btn, LV_GRAD_DIR_NONE, 0); 
    lv_obj_set_style_border_width(uart_btn, 0, 0);
    lv_obj_set_style_outline_width(uart_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(uart_btn, 0, 0);  
    lv_obj_set_style_border_color(uart_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(uart_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(uart_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(uart_btn, btn_goto_uart_cb, LV_EVENT_CLICKED, NULL);

    blue_btn = lv_btn_create(home_page);     //ble低功耗蓝牙按钮
    lv_obj_set_size(blue_btn ,110, 22);
    lv_obj_set_pos(blue_btn, 140, 90);
    lv_obj_t *blue_label = lv_label_create(blue_btn);
    lv_label_set_text(blue_label, "BLE");
    lv_obj_align(blue_label, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_text_color(blue_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(blue_label, &lv_font_montserrat_12, 0); 
    lv_obj_t * blue_icon = lv_img_create(blue_btn);
    lv_img_set_src(blue_icon, &blue);
    lv_obj_align(blue_icon, LV_ALIGN_LEFT_MID, -4, 0); //图标居中在按钮内
    lv_obj_set_style_bg_color(blue_btn, lv_color_hex(0xAAAAAA), 0);
    lv_obj_set_style_bg_opa(blue_btn, LV_OPA_0, 0); //白色40%透明度
    lv_obj_set_style_bg_grad_dir(blue_btn, LV_GRAD_DIR_NONE, 0); 
    lv_obj_set_style_border_width(blue_btn, 0, 0);
    lv_obj_set_style_outline_width(blue_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(blue_btn, 0, 0);  
    lv_obj_set_style_border_color(blue_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(blue_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(blue_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(blue_btn, btn_goto_blue_cb, LV_EVENT_CLICKED, NULL);

    angle_btn = lv_btn_create(home_page);     //angle按钮
    lv_obj_set_size(angle_btn ,110, 22);
    lv_obj_set_pos(angle_btn, 140, 115);
    lv_obj_t *angle_label = lv_label_create(angle_btn);
    lv_label_set_text(angle_label, "Angle");
    lv_obj_align(angle_label, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_text_color(angle_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(angle_label, &lv_font_montserrat_12, 0); 
    lv_obj_t * angle_icon = lv_img_create(angle_btn);
    lv_img_set_src(angle_icon, &angle);
    lv_obj_align(angle_icon, LV_ALIGN_LEFT_MID, -4, 0); //图标居中在按钮内
    lv_obj_set_style_bg_color(angle_btn, lv_color_hex(0xAAAAAA), 0);
    lv_obj_set_style_bg_opa(angle_btn, LV_OPA_0, 0); //白色40%透明度
    lv_obj_set_style_bg_grad_dir(angle_btn, LV_GRAD_DIR_NONE, 0); 
    lv_obj_set_style_border_width(angle_btn, 0, 0);
    lv_obj_set_style_outline_width(angle_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(angle_btn, 0, 0);  
    lv_obj_set_style_border_color(angle_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(angle_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(angle_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(angle_btn, btn_goto_angle_cb, LV_EVENT_CLICKED, NULL);

    speed_btn = lv_btn_create(home_page);     //angle按钮
    lv_obj_set_size(speed_btn ,110, 22);
    lv_obj_set_pos(speed_btn, 140, 140);
    lv_obj_t *speed_label = lv_label_create(speed_btn);
    lv_label_set_text(speed_label, "Speed");
    lv_obj_align(speed_label, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_text_color(speed_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(speed_label, &lv_font_montserrat_12, 0); 
    lv_obj_t * speed_icon = lv_img_create(speed_btn);
    lv_img_set_src(speed_icon, &speed);
    lv_obj_align(speed_icon, LV_ALIGN_LEFT_MID, -4, 0); //图标居中在按钮内
    lv_obj_set_style_bg_color(speed_btn, lv_color_hex(0xAAAAAA), 0);
    lv_obj_set_style_bg_opa(speed_btn, LV_OPA_0, 0); //白色40%透明度
    lv_obj_set_style_bg_grad_dir(speed_btn, LV_GRAD_DIR_NONE, 0); 
    lv_obj_set_style_border_width(speed_btn, 0, 0);
    lv_obj_set_style_outline_width(speed_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(speed_btn, 0, 0);  
    lv_obj_set_style_border_color(speed_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(speed_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(speed_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(speed_btn, btn_goto_speed_cb, LV_EVENT_CLICKED, NULL);

    clock_btn = lv_btn_create(home_page);     //angle按钮
    lv_obj_set_size(clock_btn ,110, 22);
    lv_obj_set_pos(clock_btn, 140, 165);
    lv_obj_t *clock_label = lv_label_create(clock_btn);
    lv_label_set_text(clock_label, "Clock");
    lv_obj_align(clock_label, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_text_color(clock_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(clock_label, &lv_font_montserrat_12, 0); 
    lv_obj_t * clock_icon = lv_img_create(clock_btn);
    lv_img_set_src(clock_icon, &clock_);
    lv_obj_align(clock_icon, LV_ALIGN_LEFT_MID, -4, 0); //图标居中在按钮内
    lv_obj_set_style_bg_color(clock_btn, lv_color_hex(0xAAAAAA), 0);
    lv_obj_set_style_bg_opa(clock_btn, LV_OPA_0, 0); //白色40%透明度
    lv_obj_set_style_bg_grad_dir(clock_btn, LV_GRAD_DIR_NONE, 0); 
    lv_obj_set_style_border_width(clock_btn, 0, 0);
    lv_obj_set_style_outline_width(clock_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(clock_btn, 0, 0);  
    lv_obj_set_style_border_color(clock_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(clock_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(clock_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(clock_btn, btn_goto_clock_cb, LV_EVENT_CLICKED, NULL);

    wifi_btn = lv_btn_create(home_page);
    lv_obj_set_size(wifi_btn ,110, 22);
    lv_obj_set_pos(wifi_btn, 140, 190);
    lv_obj_t *wifi_label = lv_label_create(wifi_btn);
    lv_label_set_text(wifi_label, "WIFI");
    lv_obj_align(wifi_label, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_text_color(wifi_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(wifi_label, &lv_font_montserrat_12, 0);
    lv_obj_t * wifi_icon = lv_img_create(wifi_btn);
    lv_img_set_src(wifi_icon, &wifi);
    lv_obj_align(wifi_icon, LV_ALIGN_LEFT_MID, -7, 0);
    lv_obj_set_style_bg_color(wifi_btn, lv_color_hex(0xAAAAAA), 0);
    lv_obj_set_style_bg_opa(wifi_btn, LV_OPA_0, 0);
    lv_obj_set_style_bg_grad_dir(wifi_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_border_width(wifi_btn, 0, 0);
    lv_obj_set_style_outline_width(wifi_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(wifi_btn, 0, 0);
    lv_obj_set_style_border_color(wifi_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(wifi_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(wifi_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(wifi_btn, btn_goto_wifi_cb, LV_EVENT_CLICKED, NULL);

    menu_return_btn = lv_btn_create(home_page);     //return按钮
    lv_obj_set_size(menu_return_btn ,110, 22);
    lv_obj_set_pos(menu_return_btn, 140, 215);
    lv_obj_t *return_label = lv_label_create(menu_return_btn);
    lv_label_set_text(return_label, "BACK");
    lv_obj_align(return_label, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_text_color(return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_12, 0); 
    lv_obj_t * return_icon = lv_img_create(menu_return_btn);
    lv_img_set_src(return_icon, &return_);
    lv_obj_align(return_icon, LV_ALIGN_LEFT_MID, -4, 0); //图标居中在按钮内
    lv_obj_set_style_bg_color(menu_return_btn, lv_color_hex(0xAAAAAA), 0);
    lv_obj_set_style_bg_opa(menu_return_btn, LV_OPA_0, 0); //白色40%透明度
    lv_obj_set_style_bg_grad_dir(menu_return_btn, LV_GRAD_DIR_NONE, 0); 
    lv_obj_set_style_border_width(menu_return_btn, 0, 0);
    lv_obj_set_style_outline_width(menu_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(menu_return_btn, 0, 0);  
    lv_obj_set_style_border_color(menu_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_opa(menu_return_btn, LV_OPA_30, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_bg_grad_dir(menu_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUS_KEY);
    lv_obj_add_event_cb(menu_return_btn, menu_return, LV_EVENT_CLICKED, NULL);

//monitor标题
    monitor_title = lv_label_create(home_page);
    lv_label_set_text(monitor_title, "MONITOR");
    lv_obj_set_pos(monitor_title, -200, 2);
    lv_obj_set_style_text_color(monitor_title, lv_color_black(), 0);
    lv_obj_set_style_text_font(monitor_title, &lv_font_montserrat_10, 0); //10号字体
    lv_obj_add_flag(monitor_title, LV_OBJ_FLAG_CLICK_FOCUSABLE);
    lv_obj_add_event_cb(monitor_title, monitor_focused, LV_EVENT_FOCUSED, NULL);

    //monitor_return按钮
    monitor_return_btn = lv_btn_create(home_page);
    lv_obj_set_size(monitor_return_btn ,120, 15);
    lv_obj_set_pos(monitor_return_btn, -200, 130);
    lv_obj_t *monitor_return_label = lv_label_create(monitor_return_btn);
    lv_label_set_text(monitor_return_label, "Back");
    lv_obj_align(monitor_return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(monitor_return_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(monitor_return_label, &lv_font_montserrat_12, 0);
    lv_obj_set_style_border_width(monitor_return_btn, 0, 0);
    // lv_obj_set_style_outline_width(monitor_return_btn, 0, LV_STATE_FOCUS_KEY);
    lv_obj_set_style_shadow_width(monitor_return_btn, 0, 0);
    lv_obj_set_style_bg_opa(monitor_return_btn, LV_OPA_30, 0);
    lv_obj_set_style_bg_grad_dir(monitor_return_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(monitor_return_btn, lv_color_hex(0xAAAAAA), 0);
    lv_obj_set_style_bg_color(monitor_return_btn, lv_color_hex(0xAAAAAA), LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(monitor_return_btn, LV_OPA_50, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_grad_dir(monitor_return_btn, LV_GRAD_DIR_NONE, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(monitor_return_btn, monitor_return, LV_EVENT_CLICKED, NULL);

    //开关标题    
    cpu_label = lv_label_create(home_page);
    lv_label_set_text(cpu_label, "CPU: 00%");
    lv_obj_set_pos(cpu_label, -200, 15);
    lv_obj_set_style_text_color(cpu_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(cpu_label, &lv_font_montserrat_10, 0); 

    //开关标题    
    ram_label = lv_label_create(home_page);
    lv_label_set_text(ram_label, "RAM: 00%");
    lv_obj_set_pos(ram_label, -200, 34);
    lv_obj_set_style_text_color(ram_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(ram_label, &lv_font_montserrat_10, 0); 

    //music标题    
    music_title_label = lv_label_create(home_page);
    lv_obj_set_width(music_title_label, 70);
    lv_label_set_long_mode(music_title_label, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_label_set_text(music_title_label, "Unknown");
    lv_obj_set_pos(music_title_label, -200, 55);
    lv_obj_set_style_text_color(music_title_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(music_title_label, &font_cjk12, 0); 

    //music标题    
    music_time_label = lv_label_create(home_page);
    lv_label_set_text(music_time_label, "00:00|00:00");
    lv_obj_set_pos(music_time_label, -200, 75);
    lv_obj_set_style_text_color(music_time_label, lv_color_black(), 0);
    lv_obj_set_style_text_font(music_time_label, &lv_font_montserrat_10, 0);

    cpu_bar = lv_bar_create(home_page);
    lv_obj_set_size(cpu_bar, 120, 4);           //宽、高，按你屏幕改
    lv_obj_set_pos(cpu_bar, -200, 27);
    lv_bar_set_range(cpu_bar, 0, 100);           //范围 0~100
    lv_obj_set_style_bg_opa(cpu_bar, LV_OPA_40, LV_PART_MAIN);
    lv_bar_set_value(cpu_bar, 0, LV_ANIM_OFF);   //初始值0，关闭动画
    lv_obj_set_style_bg_color(cpu_bar, lv_color_hex(0xAAAAAA), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(cpu_bar, LV_OPA_40, LV_PART_MAIN);
    lv_obj_set_style_bg_color(cpu_bar, lv_color_hex(0x33cc55), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(cpu_bar, LV_OPA_COVER, LV_PART_INDICATOR);

    ram_bar = lv_bar_create(home_page);
    lv_obj_set_size(ram_bar, 120, 4);           //宽、高，按你屏幕改
    lv_obj_set_pos(ram_bar, -200, 46);
    lv_bar_set_range(ram_bar, 0, 100);           //范围 0~100
    lv_obj_set_style_bg_opa(ram_bar, LV_OPA_40, LV_PART_MAIN);
    lv_bar_set_value(ram_bar, 0, LV_ANIM_OFF);   //初始值0，关闭动画
    lv_obj_set_style_bg_color(ram_bar, lv_color_hex(0xAAAAAA), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ram_bar, LV_OPA_40, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ram_bar, lv_color_hex(0x33cc55), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(ram_bar, LV_OPA_COVER, LV_PART_INDICATOR);

    music_bar = lv_bar_create(home_page);
    lv_obj_set_size(music_bar, 73, 4);           //宽、高，按你屏幕改
    lv_obj_set_pos(music_bar, -200, 91);
    lv_bar_set_range(music_bar, 0, 100);           //范围 0~100
    lv_obj_set_style_bg_opa(music_bar, LV_OPA_40, LV_PART_MAIN);
    lv_bar_set_value(music_bar, 0, LV_ANIM_OFF);   //初始值0，关闭动画
    lv_obj_set_style_bg_color(music_bar, lv_color_hex(0xAAAAAA), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(music_bar, LV_OPA_40, LV_PART_MAIN);
    lv_obj_set_style_bg_color(music_bar, lv_color_hex(0x33cc55), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(music_bar, LV_OPA_COVER, LV_PART_INDICATOR);
    

    music_prev_btn = lv_btn_create(home_page);
    lv_obj_set_size(music_prev_btn ,35, 20);
    lv_obj_set_pos(music_prev_btn, -200, 103);
    lv_obj_t * prev_icon = lv_img_create(music_prev_btn);
    lv_img_set_src(prev_icon, &prev);
    lv_obj_align(prev_icon, LV_ALIGN_CENTER, 0, 0); //图标居中在按钮内
    lv_obj_set_style_border_width(music_prev_btn, 0, 0);
    lv_obj_set_style_shadow_width(music_prev_btn, 0, 0);  
    lv_obj_set_style_bg_opa(music_prev_btn, LV_OPA_40, 0); 
    lv_obj_set_style_bg_grad_dir(music_prev_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(music_prev_btn, lv_color_hex(0xAAAAAA), 0);
    lv_obj_add_event_cb(music_prev_btn, music_btn_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(music_prev_btn, wave_focused, LV_EVENT_FOCUSED, NULL);

    music_pause_btn = lv_btn_create(home_page);
    lv_obj_set_size(music_pause_btn ,35, 20);
    lv_obj_set_pos(music_pause_btn, -200, 103);
    pause_icon = lv_img_create(music_pause_btn);
    lv_img_set_src(pause_icon, &start);
    lv_obj_align(pause_icon, LV_ALIGN_CENTER, 0, 0); //图标居中在按钮内
    lv_obj_set_style_border_width(music_pause_btn, 0, 0);
    lv_obj_set_style_shadow_width(music_pause_btn, 0, 0);  
    lv_obj_set_style_bg_opa(music_pause_btn, LV_OPA_40, 0); 
    lv_obj_set_style_bg_grad_dir(music_pause_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_set_style_bg_color(music_pause_btn, lv_color_hex(0xAAAAAA), 0);
    lv_obj_add_event_cb(music_pause_btn, music_btn_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(music_pause_btn, wave_focused, LV_EVENT_FOCUSED, NULL);

    music_next_btn = lv_btn_create(home_page);
    lv_obj_set_size(music_next_btn ,35, 20);
    lv_obj_set_pos(music_next_btn, -200, 103);
    lv_obj_t * next_icon = lv_img_create(music_next_btn);
    lv_img_set_src(next_icon, &next);
    lv_obj_align(next_icon, LV_ALIGN_CENTER, 0, 0); //图标居中在按钮内
    lv_obj_set_style_border_width(music_next_btn, 0, 0);
    lv_obj_set_style_shadow_width(music_next_btn, 0, 0);  
    lv_obj_set_style_bg_color(music_next_btn, lv_color_hex(0xAAAAAA), 0);
    lv_obj_set_style_bg_opa(music_next_btn, LV_OPA_40, 0); 
    lv_obj_set_style_bg_grad_dir(music_next_btn, LV_GRAD_DIR_NONE, 0);
    lv_obj_add_event_cb(music_next_btn, music_btn_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(music_next_btn, wave_focused, LV_EVENT_FOCUSED, NULL);

//music画布
    music_canvas = lv_canvas_create(home_page);
    lv_canvas_set_buffer(music_canvas, canvas_buf, 40, 40, LV_IMG_CF_TRUE_COLOR);
    lv_obj_set_pos(music_canvas, -200, 57);
    lv_canvas_fill_bg(music_canvas, lv_color_hex(0xAAAAAA), 0);
    // 去掉边框、阴影
    lv_obj_set_style_border_width(music_canvas, 0, 0);
    lv_obj_set_style_shadow_width(music_canvas, 0, 0);

//主页图片
    lv_obj_set_style_bg_img_src(home_page, &kanna128, 0);
    lv_obj_set_style_bg_color(home_page, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(home_page, LV_OPA_COVER, 0);     // 不透明，强制覆盖
}

void Menu_Home_SetClock(void)
{
    static uint8_t bat_check_cnt = 0;
    bat_check_cnt++;
    if(xSemaphoreTake(lv_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        if (bat_check_cnt >= 5) {   //每隔5s检测一次电池
            if (bat_state) {        //连接电池
                float cur_voltage = (float)analogRead(BAT_ADC_PIN) / 4095 * 3.3;
                if (fabs(bat_voltage - cur_voltage) >= 0.2) {
                    bat_state = false;
                    bat_voltage = 0;
                    lv_label_set_text(bat_label, "USB Power");
                    lv_img_set_src(bat_icon, &no_bat);  
                } else {
                    uint8_t capacity = voltage_to_soc(cur_voltage * 2);
                    snprintf(bat_buff, sizeof(bat_buff), "BAT -- %d%%", capacity);
                    lv_label_set_text(bat_label, bat_buff);
                    bat_voltage = cur_voltage;
                }
            } else {                //未连接电池
                float cur_voltage1 = (float)analogRead(BAT_ADC_PIN) / 4095 * 3.3;
                float cur_voltage2 = (float)analogRead(BAT_ADC_PIN) / 4095 * 3.3;
                float cur_voltage3 = (float)analogRead(BAT_ADC_PIN) / 4095 * 3.3;
                float cur_voltage4 = (float)analogRead(BAT_ADC_PIN) / 4095 * 3.3;
                if ((fabs(cur_voltage1 - cur_voltage2) <= 0.05) && (fabs(cur_voltage3 - cur_voltage4) <= 0.05)
                && (fabs(cur_voltage1 - cur_voltage4) <= 0.05)) {
                    bat_state = true;
                    lv_label_set_text(bat_label, "BAT Power");
                    lv_img_set_src(bat_icon, &bat); 
                    bat_voltage = cur_voltage2;
                }
            }
            bat_check_cnt = 0;
        }
        if (!world_time) {
            snprintf(time_buff, sizeof(time_buff), "%02d:%02d", min_time, s_time);
        } else {
            snprintf(time_buff, sizeof(time_buff), "%02d:%02d", h_time, min_time);
        }
        lv_label_set_text(clock_label, time_buff);
        xSemaphoreGive(lv_mutex);
    }
}

void Menu_Init(void)
{    
    tft.init();
    tft.fillScreen(TFT_BLACK);

    lv_init();
    lv_disp_draw_buf_init(&draw_buf, buf, NULL, LV_HOR_RES_MAX * 32);
    
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.sw_rotate = true;
    disp_drv.hor_res = LV_HOR_RES_MAX;
    disp_drv.ver_res = LV_VER_RES_MAX;
    disp_drv.flush_cb = disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);
    
    main_group = lv_group_create();
    lv_group_set_wrap(main_group, true);
    lv_disp_set_rotation(NULL, show_direction);
    
    Menu_Home_Init();
    
    ble_init();
    
    analogSetPinAttenuation(ADC_PIN, ADC_11db);
    analogSetPinAttenuation(BAT_ADC_PIN, ADC_11db);
    ledcSetup(PWM_CH, 50, 16);
    ledcAttachPin(PWM_PIN, PWM_CH);
    ledcDetachPin(PWM_PIN);

    ledcSetup(1, 5000, 8);
    ledcAttachPin(TFT_BL, 1);
    ledcWrite(1, 180);
    
    Serial1.begin(115200, SERIAL_8N1, UART1_RX, UART1_TX);
    Serial.begin(115200, SERIAL_8N1);
    
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(400000); // 400K，高速；默认100000也就是100K
    
    lv_scr_load(home_page);
    lv_group_add_obj(main_group, clock_label);
    lv_group_add_obj(main_group, menu_title);
    lv_group_add_obj(main_group, monitor_title);

    delay(500);
    bat_voltage = (float)analogRead(BAT_ADC_PIN) / 4095 * 3.3;
    delay(500);
    for (uint8_t i = 0; i < 5; i++) {
        float compare_voltage = (float)analogRead(BAT_ADC_PIN) / 4095 * 3.3;
        if (fabs(bat_voltage - compare_voltage) >= 0.1) {
            lv_img_set_src(bat_icon, &no_bat); 
            lv_label_set_text(bat_label, "USB Power");
            bat_voltage = 0;
            bat_state = false;
            break;
        }
        delay(10);
    }
}




