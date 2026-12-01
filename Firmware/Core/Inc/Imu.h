#ifndef IMU_H
#define IMU_H
#include "stm32f4xx_hal.h"

// MPU6050 I2C Address (8-bit, shift left for HAL)
#define MPU6050_ADDR        0xD0  // 0x68 << 1

// Existing registers 
#define WHO_AM_I_REG        0x75
#define PWR_MGMT_1_REG      0x6B
#define ACCEL_XOUT_H_REG    0x3B
#define GYRO_XOUT_H_REG     0x43

// Configuration registers 
#define SMPLRT_DIV_REG      0x19  // Sample rate divider
#define CONFIG_REG          0x1A  // DLPF config
#define GYRO_CONFIG_REG     0x1B  // Gyro full scale range
#define ACCEL_CONFIG_REG    0x1C  // Accel full scale range

//  Gyro range options (write to GYRO_CONFIG_REG) 
#define GYRO_RANGE_250      0x00  // ±250°/s  -> divide by 131.0
#define GYRO_RANGE_500      0x08  // ±500°/s  -> divide by 65.5
#define GYRO_RANGE_1000     0x10  // ±1000°/s ->  divide by 32.8
#define GYRO_RANGE_2000     0x18  // ±2000°/s -> divide by 16.4

//  Accel range (write to ACCEL_CONFIG_REG) 
#define ACCEL_RANGE_2G      0x00  // ±2g  -> divide by 16384.0
#define ACCEL_RANGE_4G      0x08  // ±4g  -> divide by 8192.0
#define ACCEL_RANGE_8G      0x10  // ±8g  -> divide by 4096.0
#define ACCEL_RANGE_16G     0x18  // ±16g -> divide by 2048.0

// DLPF bandwidth options (write to CONFIG_REG) 
#define DLPF_260HZ          0x00  // disabled — most noise
#define DLPF_184HZ          0x01
#define DLPF_94HZ           0x02
#define DLPF_44HZ           0x03  // recommended for drone
#define DLPF_21HZ           0x04
#define DLPF_10HZ           0x05
#define DLPF_5HZ            0x06  // very smooth, slow response

// Structure to hold raw sensor data
typedef struct {
    int16_t ax, ay, az;  // accelerometer
    int16_t temp;         // temperature
    int16_t gx, gy, gz;  // gyroscope
} IMU_RawData;

// Function prototypes
uint8_t IMU_Init(I2C_HandleTypeDef *hi2c);
uint8_t IMU_ReadAll(I2C_HandleTypeDef *hi2c, IMU_RawData *data);
void    IMU_CalibrateGyro(I2C_HandleTypeDef *hi2c, int32_t offsets[3], uint16_t samples);
void    IMU_FilterAccel(IMU_RawData *data);
void    IMU_FilterGyro(IMU_RawData *data);

#endif // IMU_H