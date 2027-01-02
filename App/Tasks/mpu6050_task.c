/*
 * mpu6050_task.c
 *
 *  Created on: Jan 2, 2027
 *      Author: asus
 */



#include "mpu6050_task.h"
#include "vibration_analysis.h"
#include "mpu6050.h"
#include "i2c.h"

/* Sampling configuration */

#define WINDOW_SAMPLES    500U
#define SAMPLE_RATE_HZ    500U

/* Task definitions */
osThreadId_t MPU6050_TaskHandle;
const osThreadAttr_t MPU6050_Task_attributes = {
    .name = "MPU6050",
    .stack_size = 1024 * 4,
    .priority = osPriorityAboveNormal
};

/* Shared queue */
osMessageQueueId_t VibrationQueueHandle;

/* Debug variables */
volatile float debugRMS_X_mg = 0;
volatile float debugRMS_Y_mg = 0;
volatile float debugRMS_Z_mg = 0;
volatile float debugPeak_mg = 0;

volatile uint8_t debugMotorStatus = 0;


/* MPU6050 Task */
void MPU6050Task(void *argument)
{
    (void)argument;

    uint32_t sampleTicks = osKernelGetTickFreq() / SAMPLE_RATE_HZ;

    if (sampleTicks == 0)
        sampleTicks = 1;

    for (;;)
    {
        VibrationStats_t vibration;
        VibrationData_t result = {0};

        Vibration_Reset(&vibration);

        uint32_t nextTick = osKernelGetTickCount();

        /* Read 500 samples */
        for (uint16_t i = 0; i < WINDOW_SAMPLES; i++) {
            float ax, ay, az;

            if (MPU6050_ReadAcceleration(&hi2c1, &ax, &ay, &az) == HAL_OK) {
                Vibration_AddSample(&vibration, ax, ay, az);
            }

            nextTick += sampleTicks;
            osDelayUntil(nextTick);
        }

        /* Calculate vibration and detect fault */
        Vibration_Calculate(&vibration, &result);

        /* Update Live Expressions */
        debugRMS_X_mg = result.rmsX_mg;
        debugRMS_Y_mg = result.rmsY_mg;
        debugRMS_Z_mg = result.rmsZ_mg;

        debugPeak_mg = result.peak_mg;
        debugMotorStatus = result.status;

        /* Send results to CAN task */
        osMessageQueuePut(VibrationQueueHandle, &result, 0, 10);
    }

}


