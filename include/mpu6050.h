#ifndef __MPU6050_H
#define __MPU6050_H

#ifdef __cplusplus
extern "C" {
#endif

#define MPU_SDA     25
#define MPU_SCL     26

#define MPU_ADDR      0x68
#define PWR_MGMT_1    0x6B
#define SMPLRT_DIV    0x19
#define CONFIG_REG    0x1A
#define GYRO_CONFIG   0x1B
#define ACCEL_CONFIG  0x1C
#define ACCEL_XOUT_H  0x3B
#define PI 3.14

#define ACC_SENS   8192.0f   // ±4g
#define GYRO_SENS  65.5f     // ±500°/s


typedef struct {
    float ax;   // 东向 g
    float ay;   // 北向 g
    float az;   // 向上 g
    float mod;  // 合加速度 g
} mpu_lin_acc_t;

typedef struct {
    float roll;    // deg
    float pitch;   // deg
    float yaw;     // deg（会漂移）
} mpu_attitude_t;


/* 初始化：指定 Wire1 的 SDA/SCL 引脚，内部完成唤醒+量程配置 */
void mpu_init(int sda_pin, int scl_pin);

/* 陀螺仪零偏校准：调用时保持静止 */
void mpu_calibrate(void);

/* 读取 + 换算 + 互补滤波，更新一次姿态 */
void mpu_update(void);

/* 获取当前姿态 */
mpu_attitude_t mpu_get_attitude(void);

mpu_lin_acc_t mpu_get_linear_acc(void);

/* 可选：动态调整互补滤波系数（0~1，默认 0.98） */
void mpu_set_alpha(float alpha);

#ifdef __cplusplus
}
#endif

#endif
