#include "uart_fun.h"

#define IMG_PIX_CNT (40 * 40)
uint8_t frame_state = 0;
uint16_t pic_write_pos = 0;
uint8_t byte_buf[4];
uint8_t byte_idx = 0;



bool uart_connect_flag = false;
bool uart_hex_flag = false;
bool uart_send_flag = false;
bool uart_ble_flag = false;

uint8_t uart_id = 0;
unsigned long bauderate = 115200;
SerialConfig uart_mode = SERIAL_8N1;

char uart_buffer[BUFFER_LENGTH] = {0};
char uart_hex_buffer[BUFFER_LENGTH] = {0};
int16_t last_y[4] = {CANAVS_MID, CANAVS_MID, CANAVS_MID, CANAVS_MID};
float resize_ratio = 1;

void UART_Start(void)
{
    if (uart_id == 0) {
        Serial.begin(bauderate, uart_mode);
    } else {
        Serial1.begin(bauderate, uart_mode, UART1_RX, UART1_TX);
    }
}

void UART_Stop(void)
{
    uart_connect_flag = false;
}

static void str2hex(const char *in, char *out, uint16_t in_len)
{
    uint16_t i;
    uint16_t p = 0;
    for(i = 0; i < in_len; i++) {
        sprintf(out + p, "%02X ", in[i]);
        p += 3;
    }
    if(p > 0) out[p-1] = '\0'; // 去掉最后多余空格
}

void ta_limit_7line(lv_obj_t * ta)
{
    const char *txt = lv_textarea_get_text(ta);
    int line_cnt = 0;
    const char *cut_ptr = NULL;
    const char *p = txt;
    while (*p != '\0') {
        if (*p == '\n') {
            line_cnt++;
            if (line_cnt == 1) {
                cut_ptr = p + 1;
            } if (line_cnt >= TA_MAX_LINE) {
                break;
            }
        }
        p++;
    }
    if (line_cnt >= TA_MAX_LINE && cut_ptr) {
        size_t len = strlen(cut_ptr);
        char *tmp = (char *)lv_mem_alloc(len + 1);
        if (!tmp) return;
        memcpy(tmp, cut_ptr, len + 1);
        lv_textarea_set_text(ta, tmp);
        lv_mem_free(tmp);
    }

}

void UART_Show(void)
{
    if(xSemaphoreTake(lv_mutex, pdMS_TO_TICKS(10)) != pdTRUE)
    {
        return; // LVGL正在跑，抢不到，放弃本次绘制，避免冲突崩溃
    }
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
                uart_buffer[buffer_index] = '\0';
                if (!uart_hex_flag) {
                    lv_textarea_add_text(raw_text, uart_buffer);
                    lv_textarea_add_text(raw_text, "\n");
                } else {
                    str2hex(uart_buffer, uart_hex_buffer, buffer_index);
                    lv_textarea_add_text(raw_text, uart_hex_buffer);
                    lv_textarea_add_text(raw_text, "\n");
                }
                
                ta_limit_7line(raw_text);
                lv_textarea_set_cursor_pos(raw_text, LV_TEXTAREA_CURSOR_LAST);            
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
                uart_buffer[buffer_index] = '\0';
                if (!uart_hex_flag) {
                    lv_textarea_add_text(raw_text, uart_buffer);
                    lv_textarea_add_text(raw_text, "\n");
                } else {
                    str2hex(uart_buffer, uart_hex_buffer, buffer_index);
                    lv_textarea_add_text(raw_text, uart_hex_buffer);
                    lv_textarea_add_text(raw_text, "\n");
                }
                
                ta_limit_7line(raw_text);
                lv_textarea_set_cursor_pos(raw_text, LV_TEXTAREA_CURSOR_LAST);            
                buffer_index = 0;
            }
        }
    }
    xSemaphoreGive(lv_mutex);
}

void UART_Draw_Clear(void)
{
    for (uint8_t i = 0; i < 4; i++) {
        last_y[i] = CANAVS_MID;
    }
}

void UART_Draw_Resize(void)
{
    if (uart_connect_flag) {
        int16_t max_offset = abs(CANAVS_MID - last_y[0]);
        for (uint8_t i = 0; i < 4; i++) {
            if (abs((CANAVS_MID - last_y[i])) > max_offset) {
                max_offset = abs(CANAVS_MID - last_y[i]);
            }
        }
        if (max_offset >= 45) {
            resize_ratio -= 0.2 * (max_offset / 45);
            for (uint8_t col = 0; col < 90; col++) {
                lv_canvas_set_px(plot_canvas, 119, col, lv_color_hex(0xffffff)); 
            }
        } else if (max_offset < 20 && max_offset != 0) {
            resize_ratio += 0.2;
            for (uint8_t col = 0; col < 90; col++) {
                lv_canvas_set_px(plot_canvas, 119, col, lv_color_hex(0xffffff)); 
            }
        }
    }
}

void UART_Draw(void)
{
    if(xSemaphoreTake(lv_mutex, pdMS_TO_TICKS(10)) != pdTRUE)
    {
        return; // LVGL正在跑，抢不到，放弃本次绘制，避免冲突崩溃
    }
    uint8_t draw_x = 119, line_index = 0;
    int16_t new_y[4] = {CANAVS_MID, CANAVS_MID, CANAVS_MID, CANAVS_MID};
    int16_t num[4] = {0};       //最多显示四条线

    for(int y = 0; y < 90; y++) {
        for(int x = 0; x < 120 - 1; x++) {
            canvas_buf[y * 120 + x] = canvas_buf[y * 120 + x + 1];
        }
        canvas_buf[y * 120 + 119] = lv_color_hex(0x888888);
    }
    if (uart_id == 0) {
        while (Serial.available() > 0) {    //串口读取
            static uint8_t buffer_index = 0;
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
                uart_buffer[buffer_index] = '\0';
                if (uart_buffer[buffer_index - 1] >= '0' && uart_buffer[buffer_index - 1] <= '9') {
                    uint8_t offset_index = 0;
                    for (int8_t i = buffer_index - 1; i >= 0; i--) {
                        if (uart_buffer[i] == ' ' || uart_buffer[i] == ',') {    //间隔
                            offset_index = buffer_index - i;
                            line_index++;
                        } else if (uart_buffer[i] == '-') {    //负数判断
                            num[line_index] = -num[line_index];
                        } else {
                            num[line_index] += (int16_t)((float)(uart_buffer[i] - '0') * pow(10, buffer_index - i - 1 - offset_index) * resize_ratio);
                        }
                    }
                }
                buffer_index = 0;
            }
        }
    } else {
        while (Serial1.available() > 0) {    //串口读取
            static uint8_t buffer_index = 0;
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
                uart_buffer[buffer_index] = '\0';
                if (uart_buffer[buffer_index - 1] >= '0' && uart_buffer[buffer_index - 1] <= '9') {
                    uint8_t offset_index = 0;
                    for (int8_t i = buffer_index - 1; i >= 0; i--) {
                        if (uart_buffer[i] == ' ' || uart_buffer[i] == ',') {    //间隔
                            offset_index = buffer_index - i;
                            line_index++;
                        } else if (uart_buffer[i] == '-') {    //负数判断
                            num[line_index] = -num[line_index];
                        } else {
                            num[line_index] += (int16_t)((float)(uart_buffer[i] - '0') * pow(10, buffer_index - i - 1 - offset_index) * resize_ratio);
                        }
                    }
                }
                buffer_index = 0;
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
            {118, last_y[i]},
            {119, new_y[i]}
        };
        lv_canvas_draw_line(plot_canvas, pts, 2, &wave_dsc);
        last_y[i] = new_y[i];
    }
    xSemaphoreGive(lv_mutex);
}

void UART_Receive(void)
{
    if (uart_page != nullptr) {
        if (!lv_obj_has_flag(plot_canvas, LV_OBJ_FLAG_HIDDEN)) {
            if (uart_id == 0) {
                if (Serial.available() > 0) {
                    UART_Draw();
                }
            } else {
                if (Serial1.available() > 0) {
                    UART_Draw();
                }
            }
        } else if (!lv_obj_has_flag(raw_text, LV_OBJ_FLAG_HIDDEN)) {
            UART_Show();
        } 
    } else if (monitor_flag) {
        UART_Monitor();
    }
}

void UART_Send(void)
{
    if (uart_id == 0) {
        Serial.printf("send test\r\n");
    } else {
        Serial1.printf("send test\r\n");
    }
}

void UART_SetUARTID(uint8_t id)
{
    uart_id = id;
}

void UART_Setbauderate(uint8_t index)
{
    switch (index)
    {
    case 0:
        bauderate = 115200;
        break;
    case 1:
        bauderate = 57600;
        break;
    case 2:
        bauderate = 38400;
        break;
    case 3:
        bauderate = 19200;
        break;
    case 4:
        bauderate = 9600;
        break;
    default:
        break;
    }
    if (uart_id == 0) {
        Serial.updateBaudRate(bauderate);
    } else {
        Serial1.updateBaudRate(bauderate);
    }
}

void UART_Setmode(uint8_t index)
{
    switch (index)
    {
    case 0:
        uart_mode = SERIAL_8N1;
        break;
    case 1:
        uart_mode = SERIAL_8E1;
        break;
    case 2:
        uart_mode = SERIAL_8O1;
        break;
    case 3:
        uart_mode = SERIAL_8N2;
        break;
    default:
        break;
    }
    if (uart_id == 0) {
        Serial.begin(bauderate, uart_mode);
    } else {
        Serial1.begin(bauderate, uart_mode);
    }
}

void UART_Monitor(void)
{
    static bool first_in = true;
    if(xSemaphoreTake(lv_mutex, pdMS_TO_TICKS(10)) != pdTRUE)
    {
        return;
    }
    static uint8_t buffer_index = 0;
    static uint16_t pic_byte_count = 0;
    const uint16_t MAX_PIC_BYTE = 2 + 2 + 1600*4 + 2;

    static uint8_t name_state = 0;
    static uint8_t name_len = 0;
    static uint8_t name_recv_cnt = 0;
    static char name_buf[100] = {0};
    static char music_time_buf[15] = {0};
    static uint16_t music_total_time = 0;
    static uint16_t music_current_time = 0;

    while(Serial.available() > 0)
    {
        char ch = Serial.read();
        uint8_t b = (uint8_t)ch;

        if(frame_state != 0) {
            pic_byte_count ++;
            if(pic_byte_count > MAX_PIC_BYTE)
            {
                frame_state = 0;
                pic_byte_count = 0;
                byte_idx = 0;
                continue;
            }
            if(frame_state == 10)
            {
                if(b == 0xCD) {
                    frame_state = 11;
                } else {
                    frame_state = 0;
                    pic_byte_count = 0;
                }
                continue;
            }
            else if(frame_state == 11)
            {
                static uint8_t skip_cnt = 0;
                skip_cnt++;
                if(skip_cnt >= 2) {
                    skip_cnt = 0;
                    frame_state = 13;
                    pic_write_pos = 0;
                    byte_idx = 0;
                }
                continue;
            }
            else if(frame_state == 13)
            {
                byte_buf[byte_idx++] = b;
                if(byte_idx >= 4) {
                    uint8_t bb = byte_buf[2];
                    uint8_t g = byte_buf[1];
                    uint8_t r = byte_buf[0];
                    canvas_buf[pic_write_pos] = lv_color_make(r, g, bb);
                    pic_write_pos++;
                    byte_idx = 0;

                    if(pic_write_pos >= IMG_PIX_CNT) {
                        frame_state = 14;
                    }
                }
                continue;
            }
            else if(frame_state == 14)
            {
                static uint8_t tail_cnt = 0;
                if(b == 0xCC && tail_cnt == 0) {
                    tail_cnt = 1;
                } else if(b == 0xDD && tail_cnt == 1) {
                    lv_obj_invalidate(music_canvas);
                    tail_cnt = 0;
                    frame_state = 0;
                    pic_byte_count = 0;
                } else {
                    tail_cnt = 0;
                    frame_state = 0;
                    pic_byte_count = 0;
                }
                continue;
            }
        }
        if(b == 0xAB) {
        // 正在收歌名，不打断
            if(name_state != 0) {
                continue;
            }

            // 如果已经在收图片，不允许新的 AB 重置，避免粘包或图片数据含 AB 时翻车
            if(frame_state == 10 || frame_state == 11 || frame_state == 13 || frame_state == 14) {
                continue;
            }
            
            frame_state = 10;
            pic_byte_count = 1;
            memset(canvas_buf, 0, sizeof(canvas_buf));
            pic_write_pos = 0;
            byte_idx = 0;
            // 只有不在接收歌名的时候才清零name_state
            if(name_state == 0) {
                name_state = 0;
            }
            continue;
        }
        if(b == 0xAA) {
            // 重点：正在收歌名（name_state != 0），直接跳过，不处理这个AA
            if(name_state != 0) {
                continue;
            }
            if(frame_state == 10 || frame_state == 11 || frame_state == 13 || frame_state == 14) {
                continue;
            }
            buffer_index = 0;
            name_state = 1;
            continue;
        }
        if(name_state > 0) {
            if(name_state == 1) {
                uint8_t type = b;
                if(type == 0) {
                    name_state = 2;
                    name_recv_cnt = 0;
                } else if(type == 1) {
                    name_state = 3;
                } else {
                    name_state = 0;
                }
                continue;
            } else if(name_state == 2) {
                uart_buffer[name_recv_cnt++] = b;
                if(name_recv_cnt >= 9) {
                    snprintf(cpu_buff, sizeof(cpu_buff), "CPU: %02d%%", uart_buffer[0]);
                    lv_label_set_text(cpu_label, cpu_buff);
                    snprintf(ram_buff, sizeof(ram_buff), "RAM: %02d%%", uart_buffer[1]);
                    lv_label_set_text(ram_label, ram_buff);
                    lv_bar_set_value(cpu_bar, uart_buffer[0], LV_ANIM_OFF);
                    lv_bar_set_value(ram_bar, uart_buffer[1], LV_ANIM_OFF);

                    if (uart_buffer[2] == 0) {
                        lv_img_set_src(pause_icon, &start);
                    } else {
                        lv_img_set_src(pause_icon, &pause_);
                    }
                    snprintf(music_time_buf, sizeof(music_time_buf), "%02d:%02d|%02d:%02d", uart_buffer[5], uart_buffer[6], uart_buffer[3], uart_buffer[4]);
                    lv_label_set_text(music_time_label, music_time_buf);
                    music_total_time = (uint16_t)uart_buffer[3] * 60 + (uint16_t)uart_buffer[4];
                    music_current_time = (uint16_t)uart_buffer[5] * 60 + (uint16_t)uart_buffer[6];
                    if (music_total_time != 0) {
                        lv_bar_set_value(music_bar, music_current_time * 100 / music_total_time, LV_ANIM_OFF);
                    } else {
                        lv_bar_set_value(music_bar, 0, LV_ANIM_OFF);
                    }
                    if (first_in) {
                        s_time = 0;
                        infor_flag = true;
                        Menu_inforbuffer_clear();
                        lv_label_set_text(infor_label, "Calibrated Time!");
                        world_time = true;
                        first_in = false;
                    }
                    h_time = uart_buffer[7];
                    min_time = uart_buffer[8];
                    name_state = 0;
                    name_recv_cnt = 0;
                }
                continue;
            } else if(name_state == 3) {
                name_len = b;
                name_recv_cnt = 0;
                memset(name_buf, 0, sizeof(name_buf));
                name_state = 4;
                continue;
            } else if(name_state == 4) {
                name_buf[name_recv_cnt++] = b;
                if(name_recv_cnt >= name_len) {
                    lv_label_set_text(music_title_label, name_buf);
                    name_state = 0;
                }
                continue;
            }
        }
    }
    xSemaphoreGive(lv_mutex);
}

