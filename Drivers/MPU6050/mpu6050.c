/*
 * mpu6050.c
 *
 *  Created on: Jan 2, 2027
 *      Author: asus
 */


#include "mpu6050.h"
#include "i2c.h"

#include <stdint.h>
#include <stddef.h>

/* I2C configuration */
#define MPU6050_I2C_ADDR          (0x68U << 1)

#define I2C_TIMEOUT               10U

/* MPU6050 registers */
#define MPU6050_REG_WHO_AM_I      0x75
#define MPU6050_REG_PWR_MGMT_1    0x6B
#define MPU6050_REG_CONFIG        0x1A
#define MPU6050_REG_SMPLRT_DIV    0x19
#define MPU6050_REG_ACCEL_CONFIG  0x1C
#define MPU6050_REG_ACCEL_XOUT_H  0x3B

/* Accelerometer sensitivity: +/- 2g */
#define MPU6050_ACCEL_SENSITIVITY 16384.0f


/* Write MPU6050 register */
static HAL_StatusTypeDef MPU6050_WriteRegister(I2C_HandleTypeDef *hi2c, uint8_t reg, uint8_t value) {
    return HAL_I2C_Mem_Write(hi2c, MPU6050_I2C_ADDR, reg, I2C_MEMADD_SIZE_8BIT, &value, 1, I2C_TIMEOUT);
}


/* Initialize MPU6050 */
HAL_StatusTypeDef MPU6050_Init(I2C_HandleTypeDef *hi2c) {
    uint8_t whoAmI = 0;

    if (hi2c == NULL) return HAL_ERROR;

    /* Check sensor identity */
    if (HAL_I2C_Mem_Read(hi2c,
    		MPU6050_I2C_ADDR,
			MPU6050_REG_WHO_AM_I,
			I2C_MEMADD_SIZE_8BIT,
			&whoAmI, 1,
			I2C_TIMEOUT) != HAL_OK)
    {
        return HAL_ERROR;
    }

    if (whoAmI != 0x68U) {
        return HAL_ERROR;
    }

    /* Reset sensor */
    if (MPU6050_WriteRegister(hi2c, MPU6050_REG_PWR_MGMT_1, 0x80) != HAL_OK) {
        return HAL_ERROR;
    }

    HAL_Delay(100);

    /* Wake up sensor and select PLL clock */
    if (MPU6050_WriteRegister(hi2c,MPU6050_REG_PWR_MGMT_1, 0x01) != HAL_OK) {
        return HAL_ERROR;
    }

    /* Configure DLPF: approximately 94 Hz bandwidth */
    if (MPU6050_WriteRegister(hi2c, MPU6050_REG_CONFIG, 0x02) != HAL_OK) {
        return HAL_ERROR;
    }

    /* Configure sample rate: 500 Hz */
    if (MPU6050_WriteRegister(hi2c, MPU6050_REG_SMPLRT_DIV, 0x01) != HAL_OK) {
        return HAL_ERROR;
    }

    /* Accelerometer range: +/- 2g */
    if (MPU6050_WriteRegister(hi2c, MPU6050_REG_ACCEL_CONFIG, 0x00) != HAL_OK) {
        return HAL_ERROR;
    }

    HAL_Delay(20);

    return HAL_OK;
}


/* Read acceleration in milligravity */
HAL_StatusTypeDef MPU6050_ReadAcceleration(I2C_HandleTypeDef *hi2c, float *ax_mg, float *ay_mg, float *az_mg) {
    uint8_t rawData[6];

    if (hi2c == NULL || ax_mg == NULL || ay_mg == NULL || az_mg == NULL) {
        return HAL_ERROR;
    }

    /* Read all three accelerometer axes */
    if (HAL_I2C_Mem_Read(
            hi2c,
            MPU6050_I2C_ADDR,
            MPU6050_REG_ACCEL_XOUT_H,
            I2C_MEMADD_SIZE_8BIT,
            rawData,
            6,
            I2C_TIMEOUT) != HAL_OK) {
        return HAL_ERROR;
    }

    /* Combine high and low bytes */
    int16_t rawX = (int16_t)(((uint16_t)rawData[0] << 8) | rawData[1]);
    int16_t rawY = (int16_t)(((uint16_t)rawData[2] << 8) | rawData[3]);
    int16_t rawZ = (int16_t)(((uint16_t)rawData[4] << 8) | rawData[5]);

    /* Convert raw acceleration into mg */
    *ax_mg = ((float)rawX * 1000.0f) / MPU6050_ACCEL_SENSITIVITY;
    *ay_mg = ((float)rawY * 1000.0f) / MPU6050_ACCEL_SENSITIVITY;
    *az_mg = ((float)rawZ * 1000.0f) / MPU6050_ACCEL_SENSITIVITY;

    return HAL_OK;
}

