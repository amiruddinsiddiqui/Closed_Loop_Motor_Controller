/*
 * can_task.h
 *
 *  Created on: Jan 2, 2027
 *      Author: asus
 */

#ifndef APP_TASKS_CAN_TASK_H_
#define APP_TASKS_CAN_TASK_H_

#include "cmsis_os2.h"


#define CAN_ID_VIBRATION     0x200
#define CAN_ID_MOTOR_STATUS  0x201

extern osThreadId_t CAN_TaskHandle;
extern const osThreadAttr_t CAN_Task_attributes;

void StartCAN_Task(void *argument);

#endif /* APP_TASKS_CAN_TASK_H_ */
