#include <Timer.h>

hw_timer_t *timer = NULL;
portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

void IRAM_ATTR timerCallback(void)
{       //20ms一中断
    portENTER_CRITICAL_ISR(&timerMux);
    static uint8_t warning_cnt = 0;
    static uint8_t infor_cnt = 0;
    if (infor_flag) {
        if (!infor_cnt) {
            infor_show();
            infor_cnt = 1;
        } else if (infor_cnt >= 120) {
            infor_hide();
            infor_flag = false;
            infor_cnt = 0;
        } else {
            infor_cnt++;
        }
    }
    if (stopwatch_flag) {
        stopwatch_tick++;
    }
    if (countdown_flag) {
        countdown_cnt++;
        if (countdown_cnt >= 50) {
            countdown_cnt = 0;
            countdown_s--;
            if (countdown_s < 0) {
                countdown_s = 59;
                countdown_min--;
                if (countdown_min < 0) {
                    countdown_min = 59;
                    countdown_h--;
                    if (countdown_h < 0) {
                        // 全部到0，结束
                        // countdown_flag = false;
                        countdown_h = 0;
                        countdown_min = 0;
                        countdown_s = 0;
                    }
                }
            }
        }
    }
    if (clock_warning_flag) {
        warning_cnt++;
        if (warning_cnt >= 10) {
            digitalWrite(13, !digitalRead(13));
            warning_cnt = 0;
        }
    }
    if (count_flag) {
        time_cnt++;
    }
    portEXIT_CRITICAL_ISR(&timerMux);
}

void Timer_Init(void)
{
    // 选择定时器0，分频80，向上计数
    timer = timerBegin(0, 80, true);
    // 绑定中断回调
    timerAttachInterrupt(timer, &timerCallback, true);
    // // 设置触发周期：1000000 = 1秒；80M主频，分频80 → 1tick=1us
    // timerAlarmWrite(timer, 1000000, true); //true=自动重装载循环触发
    timerAlarmWrite(timer, 20000, true); //true=自动重装载循环触发

    timerAlarmEnable(timer); //开启定时器
}


