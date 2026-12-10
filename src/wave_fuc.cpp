#include <wave_fuc.h>


uint16_t pwm_duty = 0;

bool adc_flag = false;
int16_t last_y1 = 60;

void PWM_DutySet(uint8_t index)
{
    switch (index)
    {
    case 0:
        pwm_duty = 1638;
        break;
    case 1:
        pwm_duty = 4915;
        break;
    case 2:
        pwm_duty = 8191;
        break;
    case 3:
        pwm_duty = 16383;
        break;
    case 4:
        pwm_duty = 32767;
        break;
    case 5:
        pwm_duty = 65535;
        break; 
    default:
        break;
    }
    ledcWrite(PWM_CH, pwm_duty);
}

void PWM_Start(void)
{
    ledcAttachPin(PWM_PIN, PWM_CH);
    ledcWrite(PWM_CH, pwm_duty);
}

void PWM_Stop(void)
{
    ledcDetachPin(PWM_PIN);
}

void ADC_Draw(void)
{
    if(xSemaphoreTake(lv_mutex, pdMS_TO_TICKS(10)) != pdTRUE)
    {
        return; // LVGL正在跑，抢不到，放弃本次绘制，避免冲突崩溃
    }
    uint8_t draw_x = 119, line_index = 0;
    int16_t new_y = 65;
    // int16_t val = analogRead(BAT_ADC_PIN);       //最多显示四条线
    int16_t val = analogRead(ADC_PIN);       //最多显示四条线
    float voltage = ((float)val / 4095) * 3.3;

    snprintf(voltage_buff, sizeof(voltage_buff), "%.2f V", voltage);
    lv_label_set_text(adc_val_label, voltage_buff);

    for(int y = 0; y < 90; y++) {
        for(int x = 0; x < 120 - 1; x++) {
            canvas_buf[y * 120 + x] = canvas_buf[y * 120 + x + 1];
        }
        canvas_buf[y * 120 + 119] = lv_color_hex(0x888888);
    }
    int16_t draw_val = 60 * (float)val / 4095;

    new_y = 65 - draw_val;
    if (new_y < 0) new_y = 0;
    if (new_y >= 65) new_y = 65 - 1;
    lv_draw_line_dsc_t wave_dsc;
    lv_draw_line_dsc_init(&wave_dsc);
    wave_dsc.color = lv_color_hex(0xFF0000);
    wave_dsc.width = 2;
    lv_point_t pts[2] = {
        {118, last_y1},
        {119, new_y}
    };
    lv_canvas_draw_line(adc_canvas, pts, 2, &wave_dsc);
    last_y1 = new_y;

    xSemaphoreGive(lv_mutex);
}

