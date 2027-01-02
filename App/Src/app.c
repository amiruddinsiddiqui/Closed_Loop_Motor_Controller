/*
 * app.c
 *
 *  Created on: Dec 20, 2026
 *      Author: asus
 */



#include "app.h"
#include "main.h"

#include "mpu6050_task.h"
#include "can_task.h"
#include "stepper_motor_task.h"
#include "spi.h"
#include "i2c.h"
#include "mpu6050.h"


/* Initialize application */
void APP_Init(void) {
	MX_SPI1_Init();
	MX_I2C1_Init();
    MPU6050_Init(&hi2c1);


    /* 1. Create Vibration Queue */
    VibrationQueueHandle = osMessageQueueNew(4, sizeof(VibrationData_t), NULL);
    /* 2. Create MPU6050 monitoring task */
    MPU6050_TaskHandle = osThreadNew(MPU6050Task, NULL, &MPU6050_Task_attributes);
    /* 3. Create CAN communication task */
    CAN_TaskHandle = osThreadNew(StartCAN_Task, NULL, &CAN_Task_attributes);
    /* 4. Create stepper motor task */
    Stepper_TaskHandle = osThreadNew(StepperMotorTask, NULL, &Stepper_Task_attributes);

}

