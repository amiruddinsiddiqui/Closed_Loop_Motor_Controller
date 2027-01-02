/*
 * vibration_analysis.c
 *
 *  Created on: Jan 2, 2027
 *      Author: asus
 */



#include "vibration_analysis.h"
#include <math.h>
#include <float.h>

volatile int fault_flag = 0;

/* Experimental thresholds */
#define WARNING_THRESHOLD_MG    150.0f
#define FAULT_THRESHOLD_MG      250.0f

/* Reset measurements */
void Vibration_Reset(VibrationStats_t *v) {
    v->sumX = v->sumY = v->sumZ = 0;
    v->sqX = v->sqY = v->sqZ = 0;

    v->minX = v->minY = v->minZ = FLT_MAX;
    v->maxX = v->maxY = v->maxZ = -FLT_MAX;

    v->samples = 0;
}

/* Add one sensor reading */
void Vibration_AddSample(VibrationStats_t *v, float x, float y, float z) {
    v->sumX += x;
    v->sumY += y;
    v->sumZ += z;

    v->sqX += x * x;
    v->sqY += y * y;
    v->sqZ += z * z;

    if (x < v->minX) v->minX = x;
    if (y < v->minY) v->minY = y;
    if (z < v->minZ) v->minZ = z;

    if (x > v->maxX) v->maxX = x;
    if (y > v->maxY) v->maxY = y;
    if (z > v->maxZ) v->maxZ = z;

    v->samples++;
}

/* Calculate RMS and motor condition */
void Vibration_Calculate(VibrationStats_t *v, VibrationData_t *result) {
    if (v->samples < 450) {
        result->status = MOTOR_STATUS_SENSOR_ERROR;
        return;
    }

    float meanX = v->sumX / v->samples;
    float meanY = v->sumY / v->samples;
    float meanZ = v->sumZ / v->samples;

    float rmsX = sqrtf(fmaxf(0, v->sqX / v->samples - meanX * meanX));
    float rmsY = sqrtf(fmaxf(0, v->sqY / v->samples - meanY * meanY));
    float rmsZ = sqrtf(fmaxf(0, v->sqZ / v->samples - meanZ * meanZ));

    float peakX = fmaxf(fabsf(v->maxX - meanX), fabsf(v->minX - meanX));
    float peakY = fmaxf(fabsf(v->maxY - meanY), fabsf(v->minY - meanY));
    float peakZ = fmaxf(fabsf(v->maxZ - meanZ), fabsf(v->minZ - meanZ));

    float peak = fmaxf(peakX, fmaxf(peakY, peakZ));
    float maxRMS = fmaxf(rmsX, fmaxf(rmsY, rmsZ));

    /* Motor condition */
    if (maxRMS >= FAULT_THRESHOLD_MG) {
        result->status = MOTOR_STATUS_FAULT;
    	fault_flag = 1;
    } else if (maxRMS >= WARNING_THRESHOLD_MG)
        result->status = MOTOR_STATUS_WARNING;
    else
        result->status = MOTOR_STATUS_NORMAL;

    /* Store measurements */
    result->rmsX_mg = (uint16_t)rmsX;
    result->rmsY_mg = (uint16_t)rmsY;
    result->rmsZ_mg = (uint16_t)rmsZ;

    result->peak_mg = (uint16_t)peak;
}

