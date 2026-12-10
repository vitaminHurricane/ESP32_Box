#ifndef __I2C_FUC_H
#define __I2C_FUC_H
#include <Menu_i2c.h>
#include <Wire.h>

extern bool scan_flag;

#define SDA_PIN     21
#define SCL_PIN     22

void I2C_Scan();

#endif
