/*
 * can_task.c
 *
 *  Created on: Jan 2, 2027
 *      Author: asus
 */


#include "can_task.h"

#include "mpu6050_task.h"
#include "CANSPI.h"

#include <stdint.h>
#include <stdbool.h>

/* Task definitions */
osThreadId_t CAN_TaskHandle;
const osThreadAttr_t CAN_Task_attributes = {
  .name = "CAN_Task",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};

/* Live Expressions debug variables */
volatile uint8_t debugCANReady = 0;
volatile uint8_t debugCANBusOff = 0;
volatile uint32_t debugCANTransmitErrors = 0;
volatile uint32_t debugCANFramesQueued = 0;


/* Set CAN payload */
static void CAN_SetPayload(uCAN_MSG *message, const uint8_t payload[8]) {
    message->frame.data0 = payload[0];
    message->frame.data1 = payload[1];
    message->frame.data2 = payload[2];
    message->frame.data3 = payload[3];

    message->frame.data4 = payload[4];
    message->frame.data5 = payload[5];
    message->frame.data6 = payload[6];
    message->frame.data7 = payload[7];
}


/* Send CAN frame */
static bool CAN_SendFrame(uint16_t id, uint8_t dlc, const uint8_t payload[8]) {
    uCAN_MSG message = {0};

    message.frame.idType = dSTANDARD_CAN_MSG_ID_2_0B;
    message.frame.id = id;
    message.frame.dlc = dlc;

    CAN_SetPayload(&message, payload);

    /* Retry if all MCP2515 transmit buffers are busy */
    for (uint8_t attempt = 0; attempt < 10; attempt++) {
        if (CANSPI_Transmit(&message) == 1) {
            debugCANFramesQueued++;

            return true;
        }

        osDelay(2);
    }

    debugCANTransmitErrors++;

    return false;
}

/* Convert uint16 into big-endian bytes */
static void CAN_WriteUint16(uint8_t *buffer,uint16_t value) {
    buffer[0] = (uint8_t)(value >> 8);

    buffer[1] = (uint8_t)(value & 0xFF);
}

/* Transmit vibration measurements */
static bool CAN_SendVibration(VibrationData_t *data) {
    uint8_t payload[8] = {0};

    /* RMS X */
    CAN_WriteUint16(&payload[0], data->rmsX_mg);
    /* RMS Y */
    CAN_WriteUint16(&payload[2], data->rmsY_mg);
    /* RMS Z */
    CAN_WriteUint16(&payload[4], data->rmsZ_mg);
    /* Maximum peak */
    CAN_WriteUint16(&payload[6], data->peak_mg);

    return CAN_SendFrame(CAN_ID_VIBRATION, 8, payload);
}


/* Transmit motor condition */
static bool CAN_SendMotorStatus(VibrationData_t *data, uint8_t sequence) {
    uint8_t payload[8] = {0};

    payload[0] = data->status;
    payload[1] = sequence;

    return CAN_SendFrame(CAN_ID_MOTOR_STATUS, 2, payload);
}


/* CAN Task */
void StartCAN_Task(void *argument) {
    (void)argument;

    /* 1. Wait for vibration queue */
    while (VibrationQueueHandle == NULL) {
        osDelay(10);
    }

    /* 2. Initialize MCP2515 */
    while (!CANSPI_Initialize()) {
        debugCANReady = 0;

        osDelay(1000);
    }

    debugCANReady = 1;

    uint8_t sequence = 0;

    /* 3. Main CAN communication loop */
    for (;;)
    {
        VibrationData_t vibrationData;

        /* Receive processed data from MPU6050 task */
        if (osMessageQueueGet(VibrationQueueHandle, &vibrationData, NULL, osWaitForever) == osOK) {
            /* 4. Send vibration measurements */
            bool measurementSent = CAN_SendVibration(&vibrationData);

            /* 5. Send motor fault status */
            sequence++;

            bool statusSent = CAN_SendMotorStatus(&vibrationData, sequence);

            /* 6. Check CAN bus condition */
            debugCANBusOff = CANSPI_isBusOff();

            /* Debug information */
            if (!measurementSent || !statusSent) {
                debugCANTransmitErrors++;
            }

        }

    }

}

