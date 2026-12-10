#include <Arduino.h>
#include <Menu.h>
#include <Key.h>
#include <Wire.h>
#include <Timer.h>
#include <blue_fun.h>
#include <uart_fun.h>
#include <wave_fuc.h>
#include <clock_fuc.h>
#include <i2c_fuc.h>
#include <mpu_fuc.h>
#include <mpu6050.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "font_cjk12.h"

unsigned long now, last;
unsigned long tmr = 0;

LV_FONT_DECLARE(font_cjk12);

void setup() {
    pinMode(13, OUTPUT);
    digitalWrite(13, LOW);
    Key_Init();
    Menu_Init();
    xTaskCreate(Menu_Task, "MenuTask", 4096, NULL, 2, NULL);
    lv_mutex = xSemaphoreCreateMutex();
    
    mpu_init(MPU_SDA, MPU_SCL);
    mpu_calibrate();
    now = micros();
    last = micros();
    delay(100);
    Timer_Init();
}

void loop() {
    now = micros();
    mpu_update();
    mpu_warning();
    Countdown_warning();
    Clock_shakeoff();
    if (lv_obj_has_flag(home_page, LV_OBJ_FLAG_HIDDEN)) {
        if (adc_flag) {
            ADC_Draw();
        } 
        if (scan_flag) {
            I2C_Scan();
        }
        if (xyz_flag) {
            angle_show();
        }
        if (speed_flag) {
            speed_show();
        }
        if (stopwatch_flag) {
            if (stopwatch_tick != stopwatch_lasttick) {
                stopwatch_lasttick = stopwatch_tick;
                Stopwatch_Refresh_Label();
            }
        }
        if (countdown_flag && clock_page != nullptr) {
            if (countdown_last_s != countdown_s) {
                Countdown_Refresh_Time();
            }
        }
    }
    if (blue_send_flag && ble_getsendmode() == 1 && blue_connected) {       //将串口rx接收到的通过蓝牙发送出去
        ble_send_uart();
    }
    if (uart_connect_flag) {
        UART_Receive();
    } else if (!blue_send_flag || ble_getsendmode() == 0 || !blue_connected || !blue_start) {
        while (Serial.available() > 0) { Serial.read(); }
        while (Serial1.available() > 0) { Serial1.read(); }     //清空串口缓存
    }        
    if (blue_connected) {
        ble_Receive();
    }
    if (now - last >= 1000000ULL) {
        last = now;
        s_time ++;
        if(s_time >= 60) {
            s_time = 0;
            min_time ++;
            if(min_time >= 60) {
                min_time = 0;
                h_time++;
                if (h_time >= 24) {
                    h_time = 0;
                }
            }
        }
        Menu_Home_SetClock();
        if (uart_send_flag) {
            UART_Send();
        }
        if (blue_send_flag && ble_getsendmode() == 0 && blue_connected) {
            ble_send_test();
        }
    }
}

