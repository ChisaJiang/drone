#include "port_mpu6050.h"

void port_mpu6050_init(void)
{
    // 1. 让6050里的所有寄存器复位
    port_mpu6050_write_reg(MPU6050_REG_PWR_MGMT_1, 0x80);
    HAL_Delay(150);
    // 让 6050退出睡眠模式
    port_mpu6050_write_reg(MPU6050_REG_PWR_MGMT_1, 0x00);

    // 2. 让6050的陀螺仪量程为±2000dps
    port_mpu6050_write_reg(MPU6050_REG_GYRO_CONFIG, 0x18);
    // 3. 让6050的加速度量程为±2g
    port_mpu6050_write_reg(MPU6050_REG_ACCEL_CONFIG, 0x00); // 其实可以不写 因为默认值符合需求

    // 4. 让6050的DLFP只开1档 如果开太高 会引入过高的延迟 不太好。
    port_mpu6050_write_reg(MPU6050_REG_CONFIG, 0x01);

    // 5. 6050的采样率保持1khz 不分频
    port_mpu6050_write_reg(MPU6050_REG_SMPRT_DIV, 0x00); // 其实可以不写 因为默认值符合需求

    // 6. 关闭所有中断
    port_mpu6050_write_reg(MPU6050_REG_INT_ENABLE, 0x00); // 其实可以不写 因为默认值符合需求

    // 7. 关闭FIFO使能 关闭主I2C
    port_mpu6050_write_reg(MPU6050_REG_USER_CTRL, 0x00); // 其实可以不写 因为默认值符合需求

    // 8. 关闭所有的FIFO的子开关
    port_mpu6050_write_reg(MPU6050_REG_FIFO_EN, 0x00); // 其实可以不写 因为默认值符合需求

    // 9. 选择了X轴的机械时钟源
    port_mpu6050_write_reg(MPU6050_REG_PWR_MGMT_1, 0x01);

    // 10. 6个轴 都不需要待机
    port_mpu6050_write_reg(MPU6050_REG_PWR_MGMT_2, 0x00); // 其实可以不写 因为默认值符合需求

    
}

uint8_t mpu6050_raw_data_buffer[14];
void port_mpu6050_read_raw(accel_t *accel, gyro_t *gyro)
{
    port_mpu6050_read_reg(MPU6050_REG_ACCEL_XOUT_H, mpu6050_raw_data_buffer, 14);
    accel->accel_x = (int16_t)(mpu6050_raw_data_buffer[0] << 8 | mpu6050_raw_data_buffer[1]);
    accel->accel_y = (int16_t)(mpu6050_raw_data_buffer[2] << 8 | mpu6050_raw_data_buffer[3]);
    accel->accel_z = (int16_t)(mpu6050_raw_data_buffer[4] << 8 | mpu6050_raw_data_buffer[5]);

    gyro->gyro_x = (int16_t)(mpu6050_raw_data_buffer[8] << 8  | mpu6050_raw_data_buffer[9]);
    gyro->gyro_y = (int16_t)(mpu6050_raw_data_buffer[10] << 8 | mpu6050_raw_data_buffer[11]);
    gyro->gyro_z = (int16_t)(mpu6050_raw_data_buffer[12] << 8 | mpu6050_raw_data_buffer[13]);
}

void port_mpu6050_write_reg(uint8_t reg, uint8_t value)
{
    HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, (uint16_t)reg, I2C_MEMADD_SIZE_8BIT, &value, 1, 1000);
}
void port_mpu6050_read_reg(uint8_t reg, uint8_t *pBuf, uint8_t len)
{
    HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, (uint16_t)reg, I2C_MEMADD_SIZE_8BIT, pBuf, len, 1000);
}
