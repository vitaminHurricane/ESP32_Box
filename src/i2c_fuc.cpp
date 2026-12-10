#include <i2c_fuc.h>


bool scan_flag = false;


void I2C_Scan()
{
    byte error, address;
    int nDevices = 0;
    char buf[32];
    // 先清空或者开头提示
    // lv_label_set_text(add_add_label, "Scanning I2C...");
    lv_obj_set_style_bg_color(add_scan_btn, lv_color_hex(0xB0D8F5), 0);
    delay(10);

    for(address = 1; address < 127; address++ ) {
        Wire.beginTransmission(address);
        error = Wire.endTransmission();
        if (error == 0) {
            lv_obj_set_style_bg_color(add_scan_btn, lv_color_hex(0x39b54a), 0);
            sprintf(buf, "0x%02X", address);
            lv_label_set_text(add_add_label, buf);
            nDevices++;
        } else if (error == 4) {
            lv_obj_set_style_bg_color(add_scan_btn, lv_color_hex(0xffcc00), 0);
            sprintf(buf, "0x%02X", address);
            lv_label_set_text(add_add_label, buf);
        }
    }
    if(nDevices == 0) {
        lv_obj_set_style_bg_color(add_scan_btn, lv_color_hex(0xff3333), 0);
        lv_label_set_text(add_add_label, "No I2C");
    } /*else {
        char res_buf[32];
        sprintf(res_buf, "Scan done, dev:%d", nDevices);
        lv_label_set_text(add_add_label, res_buf);
    }*/
   scan_flag = false;
}

