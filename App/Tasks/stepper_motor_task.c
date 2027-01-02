/*
 * stepper_motor_task.c
 *
 *  Created on: Jan 2, 2027
 *      Author: asus
 */



#include "stepper_motor_task.h"
#include "stepper_motor.h"
#include "mpu6050_task.h"
#include "vibration_analysis.h"


/* Motor configuration */
#define STEPPER_STEP_DELAY_MS     10U
#define STEPPER_DIRECTION         STEPPER_DIR_CW
//#define STEPPER_DIRECTION         STEPPER_DIR_CCW

/* Task definitions */
osThreadId_t Stepper_TaskHandle;

const osThreadAttr_t Stepper_Task_attributes = {
    .name = "Stepper",
    .stack_size = 512 * 4,
    .priority = osPriorityLow,
};

/* Stepper Motor Task */
void StepperMotorTask(void *argument) {
    (void)argument;

    /* Initialize stepper */
    StepperMotor_Init();
    osDelay(500);

    /* Continuous motor operation */
    for (;;)
    {
        if (fault_flag) {
        	fault_flag = 0;

        	StepperMotor_Release();
        	osDelay(5000);
        }
        StepperMotor_Step(STEPPER_DIRECTION);
        osDelay(STEPPER_STEP_DELAY_MS);
    }
}

