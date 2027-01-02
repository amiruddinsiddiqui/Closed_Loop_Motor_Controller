/*
 * stepper_motor.c
 *
 *  Created on: Jan 2, 2027
 *      Author: asus
 */



#include "stepper_motor.h"
#include "main.h"


/* GPIO pin mapping */
#define STEPPER_IN1_PORT    IN1_Pin_GPIO_Port
#define STEPPER_IN1_PIN     IN1_Pin

#define STEPPER_IN2_PORT    IN2_Pin_GPIO_Port
#define STEPPER_IN2_PIN     IN2_Pin

#define STEPPER_IN3_PORT    IN3_Pin_GPIO_Port
#define STEPPER_IN3_PIN     IN3_Pin

#define STEPPER_IN4_PORT    IN4_Pin_GPIO_Port
#define STEPPER_IN4_PIN     IN4_Pin


/* Half-step sequence */
static const uint8_t stepSequence[8] = {
    0x08,
    0x0C,
    0x04,
    0x06,
    0x02,
    0x03,
    0x01,
    0x09
};

/* Current step position */
static uint8_t stepIndex = 0;

/* Write coil sequence */
static void StepperMotor_WritePhase(uint8_t phase) {
    HAL_GPIO_WritePin(STEPPER_IN1_PORT, STEPPER_IN1_PIN, (phase & 0x08U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEPPER_IN2_PORT, STEPPER_IN2_PIN, (phase & 0x04U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEPPER_IN3_PORT, STEPPER_IN3_PIN, (phase & 0x02U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEPPER_IN4_PORT, STEPPER_IN4_PIN, (phase & 0x01U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}


/* Initialize stepper motor */
void StepperMotor_Init(void) {
    stepIndex = 0;

    StepperMotor_Release();
}

/* Rotate one half-step */
void StepperMotor_Step(StepperDirection_t direction) {
    if (direction == STEPPER_DIR_CW) {
        stepIndex = (stepIndex + 1U) % 8U;
    }
    else if (direction == STEPPER_DIR_CCW) {
        stepIndex = (stepIndex + 7U) % 8U;
    }
    else {
        return;
    }

    StepperMotor_WritePhase(stepSequence[stepIndex]);
}

/* Release all motor coils */
void StepperMotor_Release(void) {
    HAL_GPIO_WritePin(STEPPER_IN1_PORT, STEPPER_IN1_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEPPER_IN2_PORT, STEPPER_IN2_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEPPER_IN3_PORT, STEPPER_IN3_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STEPPER_IN4_PORT, STEPPER_IN4_PIN, GPIO_PIN_RESET);
}

