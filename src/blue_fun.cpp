#include <blue_fun.h>
#include <Arduino.h>
#include "NimBLEDevice.h"

#define SERVICE_UUID "6E400001-B5A3-5378-4D20-FFA127498777"
#define CHAR_RX_UUID "6E400002-B5A3-5378-4D20-FFA127498777"
#define CHAR_TX_UUID "6E400003-B5A3-5378-4D20-FFA127498777"

NimBLECharacteristic *pCharaRx;
NimBLECharacteristic *pCharaTx;
bool blue_connected = false;

NimBLEServer *pServer;

uint8_t send_mode = 0;
int16_t blue_last_y[4] = {CANAVS_MID, CANAVS_MID, CANAVS_MID, CANAVS_MID};
float blue_resize_ratio = 1;
int8_t connected_num = 0;

// char blue_send_buff[50] = "";
std::string receive_buff;

// 特征值读写回调类
class CharaRxCb : public NimBLECharacteristicCallbacks
{
    void onWrite(NimBLECharacteristic *pChara, NimBLEConnInfo &connInfo) override
    {
        receive_buff = pChara->getValue();
        // Serial.print("BLE收到:");
        // Serial.println(data.c_str());
    }
};
CharaRxCb *pRxCb = new CharaRxCb();

// 服务端连接回调
class BleServerCb : public NimBLEServerCallbacks
{
    void onConnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo) override
    {
        blue_connected = true;
        infor_flag = true;
        connected_num++;
        Menu_inforbuffer_clear();
        snprintf(infor_buff, sizeof(infor_buff), "Bluetooth:\nConnected %01d Dev", connected_num);
        lv_label_set_text(infor_label, infor_buff);
        NimBLEDevice::startAdvertising();
    }
    void onDisconnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo, int reason) override
    {
        blue_connected = false;
        infor_flag = true;
        connected_num--;
        Menu_inforbuffer_clear();
        snprintf(infor_buff, sizeof(infor_buff), "Bluetooth:\nConnected %01d Dev", connected_num);
        lv_label_set_text(infor_label, infor_buff);
        NimBLEDevice::startAdvertising();
    }
};

void advCompleteCallback(NimBLEAdvertising *pAdv)
{
    if (blue_start) {
        NimBLEDevice::startAdvertising();
    }
}

void ble_receivebuff_clear(void)
{
    receive_buff.clear();
}

void ble_init()
{
    NimBLEDevice::init("ESP32_BOX");
    pServer = NimBLEDevice::createServer();
    pServer->setCallbacks(new BleServerCb());

    NimBLEService *pService = pServer->createService(SERVICE_UUID);

    pCharaRx = pService->createCharacteristic(CHAR_RX_UUID, NIMBLE_PROPERTY::WRITE);
    pCharaRx->setCallbacks(pRxCb); // 注册回调类

    pCharaTx = pService->createCharacteristic(CHAR_TX_UUID, NIMBLE_PROPERTY::NOTIFY);

    NimBLEAdvertising *pAdv = NimBLEDevice::getAdvertising();
    pAdv->addServiceUUID(SERVICE_UUID);
    pAdv->enableScanResponse(true);   
    pAdv->setAdvertisingInterval(40);
    pAdv->setAdvertisingCompleteCallback(advCompleteCallback);
    pAdv->setName("ESP32_BOX");
}

void ble_sendmodeset(uint8_t index)
{
    send_mode = index;
}

uint8_t ble_getsendmode(void)
{
    return send_mode;
}

void ble_send_uart(void)
{
    static uint8_t buffer_index = 0;
    if (uart_id == 0) {
        if (Serial.available() > 0) {
            char ch = Serial.read();
            if (ch == '\r') { } else if (ch != '\n') {
                if (buffer_index < BUFFER_LENGTH - 2) {
                    uart_buffer[buffer_index++] = ch;
                } else {
                    buffer_index = 0;
                    uart_buffer[buffer_index] = '\0';
                    while (Serial.available() > 0) { Serial.read(); }
                }
            } else {
                uart_buffer[buffer_index] = '\n';
                uart_buffer[buffer_index + 1] = '\0';
                ble_send(uart_buffer);
                buffer_index = 0;
            }
        }
    } else {
        if (Serial1.available() > 0) {
            char ch = Serial1.read();
            if (ch == '\r') { } else if (ch != '\n') {
                if (buffer_index < BUFFER_LENGTH - 2) {
                    uart_buffer[buffer_index++] = ch;
                } else {
                    buffer_index = 0;
                    uart_buffer[buffer_index] = '\0';
                    while (Serial1.available() > 0) { Serial1.read(); }
                }
            } else {
                uart_buffer[buffer_index] = '\n';
                uart_buffer[buffer_index + 1] = '\0';
                ble_send(uart_buffer);
                buffer_index = 0;
            }
        }
    }
}

void ble_send_test(void)
{
    ble_send("send test\r\n");
}

void ble_send(const char *buf)
{
    if (!blue_connected)
        return;
    pCharaTx->setValue(buf);
    pCharaTx->notify();
}

void Ble_Draw_Resize(void)
{
    if (blue_connected) {
        int16_t max_offset = abs(CANAVS_MID - blue_last_y[0]);
        for (uint8_t i = 0; i < 4; i++) {
            if (abs((CANAVS_MID - blue_last_y[i])) > max_offset) {
                max_offset = abs(CANAVS_MID - blue_last_y[i]);
            }
        }
        if (max_offset >= 45) {
            blue_resize_ratio -= 0.2 * (max_offset / 45);
            for (uint8_t col = 0; col < 90; col++) {
                lv_canvas_set_px(blue_plot_canvas, 119, col, lv_color_hex(0xffffff)); 
            }
        } else if (max_offset < 20 && max_offset != 0) {
            blue_resize_ratio += 0.2;
            for (uint8_t col = 0; col < 90; col++) {
                lv_canvas_set_px(blue_plot_canvas, 119, col, lv_color_hex(0xffffff)); 
            }
        }
    }
}

void ble_draw_clear(void)
{
    for (uint8_t i = 0; i < 4; i++) {
        blue_last_y[i] = CANAVS_MID;
    }
}

void ble_Receive(void)
{
    if (!receive_buff.empty()) {
        if(xSemaphoreTake(lv_mutex, pdMS_TO_TICKS(10)) != pdTRUE)
        {
            return; // LVGL正在跑，抢不到，放弃本次绘制，避免冲突崩溃
        }
        if (uart_ble_flag) {        //将ble接受得到的数据通过串口发送
            // const char* temp_buff = receive_buff.c_str();
            if (uart_id == 0) {
                Serial.println(receive_buff.c_str());
            } else {
                Serial1.println(receive_buff.c_str());
            }
        }
        if (blue_page != nullptr) {
            if (!lv_obj_has_flag(blue_raw_text, LV_OBJ_FLAG_HIDDEN)) {
                lv_textarea_add_text(blue_raw_text, receive_buff.c_str());
                lv_textarea_add_text(blue_raw_text, "\n");

                ta_limit_7line(blue_raw_text);
                lv_textarea_set_cursor_pos(blue_raw_text, LV_TEXTAREA_CURSOR_LAST);  
                // receive_buff.clear();     
            } else if (!lv_obj_has_flag(blue_plot_canvas, LV_OBJ_FLAG_HIDDEN)) {
                uint8_t draw_x = 119, line_index = 0;
                int16_t new_y[4] = {CANAVS_MID, CANAVS_MID, CANAVS_MID, CANAVS_MID};
                int16_t num[4] = {0};       //最多显示四条线

                for(int y = 0; y < 90; y++) {
                    for(int x = 0; x < 120 - 1; x++) {
                        canvas_buf[y * 120 + x] = canvas_buf[y * 120 + x + 1];
                    }
                    canvas_buf[y * 120 + 119] = lv_color_hex(0x888888);
                }
                    
                const char* temp_string = receive_buff.c_str();
                if (temp_string[receive_buff.length() - 1] >= '0' && temp_string[receive_buff.length() - 1] <= '9') {
                    uint8_t offset_index = 0;
                    for (int8_t i = receive_buff.length() - 1; i >= 0; i--) {
                        if (temp_string[i] == ' ' || temp_string[i] == ',') {    //间隔
                            offset_index = receive_buff.length() - i;
                            line_index++;
                        } else if (temp_string[i] == '-') {    //负数判断
                            num[line_index] = -num[line_index];
                        } else {
                            num[line_index] += (int16_t)((float)(temp_string[i] - '0') * pow(10, receive_buff.length() - i - 1 - offset_index) * blue_resize_ratio);
                        }
                    }
                }        
                for (uint8_t i = 0; i < line_index + 1; i++) {
                    new_y[i] = CANAVS_MID - num[line_index - i];
                    if (new_y[i] < 0) new_y[i] = 0;
                    if(new_y[i] >= 90) new_y[i] = 90 - 1;
                    lv_draw_line_dsc_t wave_dsc;
                    lv_draw_line_dsc_init(&wave_dsc);
                    switch (i)
                    {
                    case 0:
                        wave_dsc.color = lv_color_hex(0xFF0000);
                        break;
                    case 1:
                        wave_dsc.color = lv_color_hex(0x00cc00);
                        break;
                    case 2:
                        wave_dsc.color = lv_color_hex(0x0058b8);
                        break;
                    case 3:
                        wave_dsc.color = lv_color_hex(0x722fb8);
                        break;
                    default:
                        break;
                    }
                    wave_dsc.width = 2;

                    lv_point_t pts[2] = {
                        {118, blue_last_y[i]},
                        {119, new_y[i]}
                    };
                    lv_canvas_draw_line(blue_plot_canvas, pts, 2, &wave_dsc);
                    blue_last_y[i] = new_y[i];
                }
                // receive_buff.clear();     
            }
        }
        receive_buff.clear();     
        xSemaphoreGive(lv_mutex);
    }
}

// 关闭广播（不销毁BLE栈，速度快，无内存碎片）
void ble_stop()
{
    NimBLEDevice::stopAdvertising();
// 遍历并断开所有已连接的客户端
    uint8_t connCnt = pServer->getConnectedCount();
    for(uint8_t i = 0; i < connCnt; i++)
    {
        NimBLEConnInfo connInfo = pServer->getPeerInfo(i);
        pServer->disconnect(connInfo, BLE_ERR_REM_USER_CONN_TERM);
    }
    if (connected_num != 0) {
        connected_num = 0;
        infor_flag = true;
        Menu_inforbuffer_clear();
        snprintf(infor_buff, sizeof(infor_buff), "Bluetooth:\nConnected %01d Dev", connected_num);
        lv_label_set_text(infor_label, infor_buff);
    }
    blue_connected = false;
    uart_ble_flag = false;
}
// 打开广播
void ble_start()
{
    NimBLEDevice::startAdvertising();
}


