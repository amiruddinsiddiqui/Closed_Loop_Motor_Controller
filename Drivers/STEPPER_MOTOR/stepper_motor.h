/*
 * stepper_motor.h
 *
 *  Created on: Jan 2, 2027
 *      Author: asus
 */

#ifndef STEPPER_MOTOR_STEPPER_MOTOR_H_
#define STEPPER_MOTOR_STEPPER_MOTOR_H_

#include <stdint.h>

typedef enum {
    STEPPER_DIR_CCW = -1,
    STEPPER_DIR_CW  = 1

} StepperDirection_t;

/* Motor functions */
void StepperMotor_Init(void);
void StepperMotor_Step(StepperDirection_t direction);
void StepperMotor_Release(void);

#endif /* STEPPER_MOTOR_STEPPER_MOTOR_H_ */
