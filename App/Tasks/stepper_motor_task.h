/*
 * stepper_motor_task.h
 *
 *  Created on: Jan 2, 2027
 *      Author: asus
 */

#ifndef APP_TASKS_STEPPER_MOTOR_TASK_H_
#define APP_TASKS_STEPPER_MOTOR_TASK_H_

#include "cmsis_os2.h"

/* Task definitions */
extern osThreadId_t Stepper_TaskHandle;
extern const osThreadAttr_t Stepper_Task_attributes;

/* Task function */
void StepperMotorTask(void *argument);

#endif /* APP_TASKS_STEPPER_MOTOR_TASK_H_ */
