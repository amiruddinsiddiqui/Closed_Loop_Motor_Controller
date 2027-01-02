/*
 * vibration_analysis.h
 *
 *  Created on: Jan 2, 2027
 *      Author: asus
 */

#ifndef APP_INC_VIBRATION_ANALYSIS_H_
#define APP_INC_VIBRATION_ANALYSIS_H_

#include "mpu6050_task.h"

extern volatile int fault_flag;

typedef struct {
    float sumX, sumY, sumZ;
    float sqX, sqY, sqZ;

    float minX, minY, minZ;
    float maxX, maxY, maxZ;

    uint16_t samples;

} VibrationStats_t;

void Vibration_Reset(VibrationStats_t *v);
void Vibration_AddSample(VibrationStats_t *v, float x, float y, float z);

void Vibration_Calculate(VibrationStats_t *v, VibrationData_t *result);

#endif /* APP_INC_VIBRATION_ANALYSIS_H_ */
