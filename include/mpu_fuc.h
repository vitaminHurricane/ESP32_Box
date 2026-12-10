#ifndef __MPU_FUC_H
#define __MPU_FUC_H
#include <Menu_angle.h>
#include <mpu6050.h>

extern float max_acc;

void angle_show(void);
void angle_select(void);
void speed_show(void);
void mpu_warning(void);

#endif
