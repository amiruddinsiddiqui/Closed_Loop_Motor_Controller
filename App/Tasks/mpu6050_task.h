/*
 * mpu6050_task.h
 *
 *  Created on: Jan 2, 2027
 *      Author: asus
 */

#ifndef APP_TASKS_MPU6050_TASK_H_
#define APP_TASKS_MPU6050_TASK_H_


#include "main.h"
#include "cmsis_os2.h"
#include <stdint.h>



/* Motor condition */
typedef enum {
    MOTOR_STATUS_NORMAL = 0,
    MOTOR_STATUS_WARNING,
    MOTOR_STATUS_FAULT,
    MOTOR_STATUS_SENSOR_ERROR

} MotorStatus_t;


/* Processed vibration data */
typedef struct {
    uint16_t rmsX_mg;
    uint16_t rmsY_mg;
    uint16_t rmsZ_mg;
    uint16_t peak_mg;

    uint8_t status;
    uint8_t reserved;

} VibrationData_t;


/* Task definitions */
extern osThreadId_t MPU6050_TaskHandle;
extern const osThreadAttr_t MPU6050_Task_attributes;

/* Shared queue */
extern osMessageQueueId_t VibrationQueueHandle;

void MPU6050Task(void *argument);


#endif /* APP_TASKS_MPU6050_TASK_H_ */
