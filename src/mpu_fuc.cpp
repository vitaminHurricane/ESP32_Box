#include <mpu_fuc.h>

uint8_t show_index = 0;
uint8_t warning_side = 0;
uint8_t warning_angle = 10;
uint8_t warning_speed = 1;

float max_acc = 0;

void angle_show(void)
{
    if(xSemaphoreTake(lv_mutex, pdMS_TO_TICKS(10)) != pdTRUE)
    {
        return; // LVGL正在跑，抢不到，放弃本次绘制，避免冲突崩溃
    }
    float pitch = mpu_get_attitude().pitch, roll = mpu_get_attitude().roll;
    snprintf(pitch_buff, sizeof(pitch_buff), "pitch:%.1f", pitch);
    lv_label_set_text(measure_pitch_label, pitch_buff);

    snprintf(roll_buff, sizeof(roll_buff), "roll%.1f", roll);
    lv_label_set_text(measure_roll_label, roll_buff);

    if (show_index == 0) {
        if (trans_flag) {
            snprintf(show_buff, sizeof(show_buff), "%.0f%%", (pitch / 45 * 100));
            lv_label_set_text(measure_show_label, show_buff);
        } else {
            snprintf(show_buff, sizeof(show_buff), "%.1f", pitch);
            lv_label_set_text(measure_show_label, show_buff);
        }
    } else {
        if (trans_flag) {
            snprintf(show_buff, sizeof(show_buff), "%.0f%%", (roll / 45 * 100));
            lv_label_set_text(measure_show_label, show_buff);
        } else {
            snprintf(show_buff, sizeof(show_buff), "%.1f", roll);
            lv_label_set_text(measure_show_label, show_buff);
        }
    }
    xSemaphoreGive(lv_mutex);
}

void speed_show(void)
{
    if(xSemaphoreTake(lv_mutex, pdMS_TO_TICKS(10)) != pdTRUE)
    {
        return; // LVGL正在跑，抢不到，放弃本次绘制，避免冲突崩溃
    }
    float acc = mpu_get_linear_acc().mod;
    if (fabs(acc) < 0.05) {
        acc = 0;
    }
    if (fabs(acc) > fabs(max_acc)) {
        max_acc = acc;
        snprintf(speed_show_max_buff, sizeof(speed_show_max_buff), "Max:%.2f", max_acc);
        lv_label_set_text(speed_measure_show_max_label, speed_show_max_buff);
    }

    snprintf(speed_show_buff, sizeof(speed_show_buff), "%.2f", acc);
    lv_label_set_text(speed_measure_show_label, speed_show_buff);
    xSemaphoreGive(lv_mutex);
}



void angle_warning_setside(uint8_t index) 
{
    warning_side = index;
}

void angle_warning_setangle(uint8_t index)
{
    warning_angle = (index + 1) * 10;
}

void angle_select(void)
{
    show_index++;
    if (show_index >= 2) {
        show_index = 0;
    } 
    if (show_index == 0) {
        lv_obj_set_style_bg_color(measure_pitch_label, lv_color_hex(0x888888), 0);
        lv_obj_set_style_bg_opa(measure_pitch_label, LV_OPA_60, 0);
        lv_obj_set_style_bg_color(measure_roll_label, lv_color_hex(0x888888), 0);
        lv_obj_set_style_bg_opa(measure_roll_label, LV_OPA_0, 0);
    } else if (show_index == 1) {
        lv_obj_set_style_bg_color(measure_pitch_label, lv_color_hex(0x888888), 0);
        lv_obj_set_style_bg_opa(measure_pitch_label, LV_OPA_0, 0);
        lv_obj_set_style_bg_color(measure_roll_label, lv_color_hex(0x888888), 0);
        lv_obj_set_style_bg_opa(measure_roll_label, LV_OPA_60, 0);
    }
}

void mpu_warning(void)
{
    if (warning_flag) {
        float pitch = mpu_get_attitude().pitch, roll = mpu_get_attitude().roll;
        if (warning_side == 0) {
            if (fabs(pitch) > warning_angle) {
                digitalWrite(13, HIGH);
            } else {
                digitalWrite(13, LOW);
            }
        } else {
            if (fabs(roll) > warning_angle) {
                digitalWrite(13, HIGH);
            } else {
                digitalWrite(13, LOW);
            }
        }
    } 
}


