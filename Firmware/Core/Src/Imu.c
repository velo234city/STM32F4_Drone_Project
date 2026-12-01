#include "Imu.h"
#define ACCEL_FILTER_SIZE 16
#define GYRO_FILTER_SIZE 16

// Accel filter buffers
static int32_t ax_buf[ACCEL_FILTER_SIZE] = {0};
static int32_t ay_buf[ACCEL_FILTER_SIZE] = {0};
static int32_t az_buf[ACCEL_FILTER_SIZE] = {0};
static uint8_t accel_filter_idx = 0;

//Gyro filter buffers
static int32_t gx_buf[GYRO_FILTER_SIZE] = {0};
static int32_t gy_buf[GYRO_FILTER_SIZE] = {0};	
static int32_t gz_buf[GYRO_FILTER_SIZE] = {0};
static uint8_t gyro_filter_idx = 0;
//Initialize MPU6050
uint8_t IMU_Init(I2C_HandleTypeDef *hi2c){
  
      uint8_t who_am_i = 0;
    uint8_t config;

    // 1. Verify sensor is present and responding
    HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR, WHO_AM_I_REG, 1, &who_am_i, 1, 100);
    if (who_am_i != 0x68)
        return 0; // sensor not found

    // 2. Wake up — clear sleep bit in PWR_MGMT_1
    config = 0x00;
    HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, PWR_MGMT_1_REG, 1, &config, 1, 100);
    HAL_Delay(100); // give sensor time to fully wake up

  

    // 3. Set sample rate divider ->200Hz internal sample rate
    // Rate = 1kHz / (1 + SMPLRT_DIV) = 1000 / (1+4) = 200Hz
    config = 0x04;
    HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, SMPLRT_DIV_REG, 1, &config, 1, 100);

    // 4. Set DLPF to 44Hz — filters high frequency vibration noise
    // Works together with your software filter in IMU_FilterAccel/Gyro
    config = DLPF_44HZ;
    HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, CONFIG_REG, 1, &config, 1, 100);

    // 5. Set Gyro full scale range to ±500°/s
    // Good balance for drone — handles fast rotations
    // IMPORTANT: main.c must divide by 65.5f instead of 131.0f
    config = GYRO_RANGE_500;
    HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, GYRO_CONFIG_REG, 1, &config, 1, 100);

    // 6. Set Accel full scale range to ±4g
    // Handles moderate drone acceleration without saturating
    // IMPORTANT: main.c must divide by 8192.0f instead of 16384.0f
    config = ACCEL_RANGE_4G;
    HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, ACCEL_CONFIG_REG, 1, &config, 1, 100);

   

    return 1; // success

}

// Read all raw data (accelerometer, temperature, gyroscope)
uint8_t IMU_ReadAll(I2C_HandleTypeDef *hi2c, IMU_RawData *data){
    uint8_t buffer[14];

    // Attempt to read 14 bytes from the sensor
    if (HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR, ACCEL_XOUT_H_REG, 1, buffer, 14, 100) != HAL_OK) {
        // Error:

        return 0;
    }



    // Convert the raw data (big-endian) to signed 16-bit values
    data->ax   = (int16_t)((buffer[0]  << 8) | buffer[1]);
    data->ay   = (int16_t)((buffer[2]  << 8) | buffer[3]);
    data->az   = (int16_t)((buffer[4]  << 8) | buffer[5]);
    data->temp = (int16_t)((buffer[6]  << 8) | buffer[7]);
    data->gx   = (int16_t)((buffer[8]  << 8) | buffer[9]);
    data->gy   = (int16_t)((buffer[10] << 8) | buffer[11]);
    data->gz   = (int16_t)((buffer[12] << 8) | buffer[13]);

    return 1;
}


//calibrate gyro by averaging many samples while stationary
void IMU_CalibrateGyro(I2C_HandleTypeDef *hi2c, int32_t offsets[3], uint16_t samples){
    

    IMU_RawData data;
    int32_t sum_gx = 0, sum_gy = 0, sum_gz = 0;

    for(uint16_t i = 0; i < samples; i++){
        

        if (!IMU_ReadAll(hi2c, &data)) {
           
            // Optionally set offsets to zero and return
            offsets[0] = offsets[1] = offsets[2] = 0;
            return;
        }

        sum_gx += data.gx;
        sum_gy += data.gy;
        sum_gz += data.gz;
        HAL_Delay(5);
    }

    offsets[0] = sum_gx / samples;
    offsets[1] = sum_gy / samples;
    offsets[2] = sum_gz / samples;


}

// filtering the noise from the acceleratioin

void IMU_FilterAccel(IMU_RawData *data)
{
    // Store new sample into circular buffer
    ax_buf[accel_filter_idx] = data->ax;
    ay_buf[accel_filter_idx] = data->ay;
    az_buf[accel_filter_idx] = data->az;

    // Advance circular buffer index
    accel_filter_idx = (accel_filter_idx + 1) % ACCEL_FILTER_SIZE;

    // Average all samples in the buffer
    int32_t sum_ax = 0, sum_ay = 0, sum_az = 0;
    for (int i = 0; i < ACCEL_FILTER_SIZE; i++) {
        sum_ax += ax_buf[i];
        sum_ay += ay_buf[i];
        sum_az += az_buf[i];
    }

    // Write averaged result back into data struct
    data->ax = (int16_t)(sum_ax / ACCEL_FILTER_SIZE);
    data->ay = (int16_t)(sum_ay / ACCEL_FILTER_SIZE);
    data->az = (int16_t)(sum_az / ACCEL_FILTER_SIZE);
}

// Moving average filter for gyroscope
void IMU_FilterGyro(IMU_RawData *data)
{
    gx_buf[gyro_filter_idx] = data->gx;
    gy_buf[gyro_filter_idx] = data->gy;
    gz_buf[gyro_filter_idx] = data->gz;

    gyro_filter_idx = (gyro_filter_idx + 1) % GYRO_FILTER_SIZE;

    int32_t sum_gx = 0, sum_gy = 0, sum_gz = 0;
    for (int i = 0; i < GYRO_FILTER_SIZE; i++) {
        sum_gx += gx_buf[i];
        sum_gy += gy_buf[i];
        sum_gz += gz_buf[i];
    }
    data->gx = (int16_t)(sum_gx / GYRO_FILTER_SIZE);
    data->gy = (int16_t)(sum_gy / GYRO_FILTER_SIZE);
    data->gz = (int16_t)(sum_gz / GYRO_FILTER_SIZE);
}