#include <clock_fuc.h>

bool clock_warning_flag = false;
char s_buf[8];
char min_buf[8];
char h_buf[8];

void Stopwatch_Refresh_Label(void)
{
    uint32_t total_ms = stopwatch_tick * 20;
    uint32_t min = total_ms / 60000;
    uint32_t sec = (total_ms % 60000) / 1000;
    uint32_t ms  = (total_ms % 1000) / 10;

    if(xSemaphoreTake(lv_mutex, pdMS_TO_TICKS(10)) != pdTRUE)
    {
        return; // LVGL正在跑，抢不到，放弃本次绘制，避免冲突崩溃
    }
    snprintf(stopwatch_buf, sizeof(stopwatch_buf), "%02d:%02d.%02d", min, sec, ms);
    lv_label_set_text(stopwatch_label, stopwatch_buf);
    xSemaphoreGive(lv_mutex);
}

void Countdown_Refresh_Time(void)
{
    // 小时按键
    if(xSemaphoreTake(lv_mutex, pdMS_TO_TICKS(10)) != pdTRUE)
    {
        return; // LVGL正在跑，抢不到，放弃本次绘制，避免冲突崩溃
    }
    snprintf(h_buf, sizeof(h_buf), "%02dh", countdown_h);
    lv_label_set_text(h_label, h_buf);

    // 分钟按键
    snprintf(min_buf, sizeof(min_buf), "%02dmin", countdown_min);
    lv_label_set_text(min_label, min_buf);

    // 秒按键
    snprintf(s_buf, sizeof(s_buf), "%02ds", countdown_s);
    lv_label_set_text(s_label, s_buf);
    xSemaphoreGive(lv_mutex);
}

void Countdown_warning(void)
{
    if (countdown_flag == true && countdown_s == 0 && countdown_min == 0 && countdown_h == 0) {
        clock_warning_flag = true;
    } else {
        clock_warning_flag = false;
    }
}

void Clock_shakeoff(void)
{
    if (shake_off_en && clock_warning_flag) {
        if (mpu_get_linear_acc().mod >= 1)  {
            digitalWrite(13, LOW);
            clock_warning_flag = false;
            countdown_flag = false;
            if (clock_page != nullptr) {
                if(xSemaphoreTake(lv_mutex, pdMS_TO_TICKS(10)) != pdTRUE)
                {
                    return; // LVGL正在跑，抢不到，放弃本次绘制，避免冲突崩溃
                }
                lv_obj_clear_state(countdown_switch, LV_STATE_CHECKED);
                xSemaphoreGive(lv_mutex);
            }
        }
    }
}
