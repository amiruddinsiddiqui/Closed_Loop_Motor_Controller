/*
 * mpu6050.h
 *
 *  Created on: Jan 2, 2027
 *      Author: asus
 */

#ifndef MPU6050_MPU6050_H_
#define MPU6050_MPU6050_H_


#include "main.h"

// Sensor initialization
HAL_StatusTypeDef MPU6050_Init(I2C_HandleTypeDef *hi2c);
// Read acceleration in milli-gravity
HAL_StatusTypeDef MPU6050_ReadAcceleration(I2C_HandleTypeDef *hi2c, float *ax_mg, float *ay_mg, float *az_mg);


#endif /* MPU6050_MPU6050_H_ */
