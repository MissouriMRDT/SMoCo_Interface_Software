/*
 * SMoCo_CAN.h
 *
 *  Created on: Dec 1, 2026
 *      Author: gavin
 */

#ifndef SMOCO_CAN_H_
#define SMOCO_CAN_H_

#include "main.h"
#include "can.h"

typedef CANObj SMOCOObj;

void initSmoco(SMOCOObj* smoco, uint8_t id, CAN_HANDLER* canHandler);

int32_t getPosition(SMOCOObj* smoco);
int16_t getVelocity(SMOCOObj* smoco);
uint8_t getCurrent(SMOCOObj* smoco);
float getP(SMOCOObj* smoco);
float getI(SMOCOObj* smoco);
float getD(SMOCOObj* smoco);
uint8_t getLimitEnabled(SMOCOObj* smoco);
int32_t getALim(SMOCOObj* smoco);
int32_t getBLim(SMOCOObj* smoco);
float getRampRate(SMOCOObj* smoco);
uint16_t getCalibrationDutyCycle(SMOCOObj* smoco);
uint32_t getCalibrationPosition(SMOCOObj* smoco);
int16_t getFwdMax(SMOCOObj* smoco);
int16_t getFwdMin(SMOCOObj* smoco);
int16_t getRevMin(SMOCOObj* smoco);
int16_t getRevMax(SMOCOObj* smoco);
uint16_t getDutyCycle(SMOCOObj* smoco);
int16_t getPositionFeedForward(SMOCOObj* smoco);
int32_t getTargetPosition(SMOCOObj* smoco);
int16_t getVelocityFeedForward(SMOCOObj* smoco);
float getTargetVelocity(SMOCOObj* smoco);
int16_t getCurrentFeedForward(SMOCOObj* smoco);
int16_t getTargetCurrent(SMOCOObj* smoco);
void sendTargetPosition(SMOCOObj* smoco, int16_t feedForward, int32_t targetPosition);
void sendTargetVelocity(SMOCOObj* smoco, int16_t feedForward, float targetVelocity);
void sendTargetCurrent(SMOCOObj* smoco, int16_t feedForward, int32_t targetCurrent);
void sendPID(SMOCOObj* smoco, float P, float I, float D);
void sendLimitEnable(SMOCOObj* smoco, uint8_t l);
void sendLimitPositions(SMOCOObj* smoco, int32_t a, int32_t b);
void sendRamp(SMOCOObj* smoco, float ramp);
void sendDutyRange(SMOCOObj* smoco, int16_t fwdMax, int16_t fwdMin, int16_t revMax, int16_t revMin);
void sendDuty(SMOCOObj* smoco, uint16_t duty);
void sendCalibrate(SMOCOObj* smoco, uint16_t duty, uint32_t position);

#endif /* SMOCO_CAN_H_ */
