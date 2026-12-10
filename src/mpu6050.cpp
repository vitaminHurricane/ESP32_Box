#include "mpu6050.h"
#include <Wire.h>
#include <math.h>

static mpu_attitude_t g_att = {0, 0, 0};
static mpu_lin_acc_t g_lin_acc = {0};
static float g_gyroOffX = 0, g_gyroOffY = 0, g_gyroOffZ = 0;
static float g_alpha = 0.98f;
static unsigned long g_lastUs = 0;

static void writeReg(uint8_t reg, uint8_t val) {
    Wire1.beginTransmission(MPU_ADDR);
    Wire1.write(reg);
    Wire1.write(val);
    Wire1.endTransmission();
}

static void readRaw(int16_t &ax, int16_t &ay, int16_t &az,
                    int16_t &gx, int16_t &gy, int16_t &gz) {
    Wire1.beginTransmission(MPU_ADDR);
    Wire1.write(ACCEL_XOUT_H);
    Wire1.endTransmission(false);
    Wire1.requestFrom(MPU_ADDR, 14, 1);

    ax = (Wire1.read() << 8) | Wire1.read();
    ay = (Wire1.read() << 8) | Wire1.read();
    az = (Wire1.read() << 8) | Wire1.read();
    Wire1.read(); Wire1.read();  // 温度
    gx = (Wire1.read() << 8) | Wire1.read();
    gy = (Wire1.read() << 8) | Wire1.read();
    gz = (Wire1.read() << 8) | Wire1.read();
}

extern "C" void mpu_init(int sda_pin, int scl_pin) {
    Wire1.begin(sda_pin, scl_pin, 400000);

    writeReg(PWR_MGMT_1, 0x01);
    delay(50);
    writeReg(SMPLRT_DIV, 0x04);   // 200Hz
    writeReg(CONFIG_REG, 0x03);   // DLPF 44Hz
    writeReg(GYRO_CONFIG, 0x08);  // ±500°/s
    writeReg(ACCEL_CONFIG, 0x08); // ±4g
    delay(50);

    g_lastUs = micros();
}

extern "C" void mpu_calibrate(void) {
    const int N = 500;
    float sx = 0, sy = 0, sz = 0;
    for (int i = 0; i < N; i++) {
        int16_t ax, ay, az, gx, gy, gz;
        readRaw(ax, ay, az, gx, gy, gz);
        sx += gx; sy += gy; sz += gz;
        delay(2);
    }
    g_gyroOffX = sx / N;
    g_gyroOffY = sy / N;
    g_gyroOffZ = sz / N;
}

extern "C" void mpu_update(void) {
    int16_t rax, ray, raz, rgx, rgy, rgz;
    readRaw(rax, ray, raz, rgx, rgy, rgz);

    float ax = rax / ACC_SENS;
    float ay = ray / ACC_SENS;
    float az = raz / ACC_SENS;
    float gx = (rgx - g_gyroOffX) / GYRO_SENS;
    float gy = (rgy - g_gyroOffY) / GYRO_SENS;
    float gz = (rgz - g_gyroOffZ) / GYRO_SENS;

    unsigned long now = micros();
    float dt = (now - g_lastUs) * 1e-6f;
    g_lastUs = now;
    if (dt <= 0 || dt > 0.1f) dt = 0.005f;

    float accRoll  = atan2f(ay, az) * 180.0f / PI;
    float accPitch = atan2f(-ax, sqrtf(ay * ay + az * az)) * 180.0f / PI;

    g_att.roll  = g_alpha * (g_att.roll  + gx * dt) + (1.0f - g_alpha) * accRoll;
    g_att.pitch = g_alpha * (g_att.pitch + gy * dt) + (1.0f - g_alpha) * accPitch;
    g_att.yaw  += gz * dt;

    if (g_att.yaw > 180.0f)  g_att.yaw -= 360.0f;
    if (g_att.yaw < -180.0f) g_att.yaw += 360.0f;




    float r = g_att.roll * PI / 180.0f;
    float p = g_att.pitch * PI / 180.0f;

    float bx = ax;
    float by = ay;
    float bz = az;

    float cr = cosf(r);
    float sr = sinf(r);
    float cp = cosf(p);
    float sp = sinf(p);

    float wx = bx * cp + by * sr * sp + bz * cr * sp;
    float wy = by * cr - bz * sr;
    float wz = -bx * sp + by * sr * cp + bz * cr * cp;

    wz -= 1.0f;

    g_lin_acc.ax = wx;
    g_lin_acc.ay = wy;
    g_lin_acc.az = wz;
    g_lin_acc.mod = sqrtf(wx*wx + wy*wy + wz*wz);
}

extern "C" mpu_attitude_t mpu_get_attitude(void) {
    return g_att;
}

extern "C" mpu_lin_acc_t mpu_get_linear_acc(void)
{
    return g_lin_acc;
}

extern "C" void mpu_set_alpha(float alpha) {
    if (alpha > 0.0f && alpha < 1.0f) g_alpha = alpha;
}
