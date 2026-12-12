/*
 * SMoCo_CAN.c
 *
 *  Created on: Dec 1, 2026
 *      Author: gavin
 */


#include "SMoCo_CAN.h"

void initSmoco(SMOCOObj* smoco, uint8_t id, CAN_HANDLER* canHandler)
{
	smoco->hcan = canHandler;
	smoco->id = id;
	initCan(smoco);
}

int32_t getPosition(SMOCOObj* smoco){
	return smoco->params.rPosition;
}
int16_t getVelocity(SMOCOObj* smoco){
	return smoco->params.rVelocity;
}
uint8_t getCurrent(SMOCOObj* smoco){
	return smoco->params.rCurrent;
}
float getP(SMOCOObj* smoco){
	return smoco->params.p;
}
float getI(SMOCOObj* smoco){
	return smoco->params.i;
}
float getD(SMOCOObj* smoco){
	return smoco->params.d;
}
uint8_t getLimitEnabled(SMOCOObj* smoco){
	return smoco->params.le;
}
int32_t getALim(SMOCOObj* smoco){
	return smoco->params.alim;
}
int32_t getBLim(SMOCOObj* smoco){
	return smoco->params.blim;
}
float getRampRate(SMOCOObj* smoco){
	return smoco->params.rampRate;
}
uint16_t getCalibrationDutyCycle(SMOCOObj* smoco){
	return smoco->params.calibrationDutyCycle;
}
uint32_t getCalibrationPosition(SMOCOObj* smoco){
	return smoco->params.calibrationPosition;
}
int16_t getFwdMax(SMOCOObj* smoco){
	return smoco->params.fwdMax;
}
int16_t getFwdMin(SMOCOObj* smoco){
	return smoco->params.fwdMin;
}
int16_t getRevMin(SMOCOObj* smoco){
	return smoco->params.revMin;
}
int16_t getRevMax(SMOCOObj* smoco){
	return smoco->params.revMax;
}
uint16_t getDutyCycle(SMOCOObj* smoco){
	return smoco->params.dutyCycle;
}
int16_t getPositionFeedForward(SMOCOObj* smoco){
	return smoco->params.feedForwardP;
}
int32_t getTargetPosition(SMOCOObj* smoco){
	return smoco->params.tPosition;
}
int16_t getVelocityFeedForward(SMOCOObj* smoco){
	return smoco->params.feedForwardV;
}
float getTargetVelocity(SMOCOObj* smoco){
	return smoco->params.tVelocity;
}
int16_t getCurrentFeedForward(SMOCOObj* smoco){
	return smoco->params.feedForwardC;
}
int16_t getTargetCurrent(SMOCOObj* smoco){
	return smoco->params.tCurrent;
}

void sendTargetPosition(SMOCOObj* smoco, int16_t feedForward, int32_t targetPosition)
{
	smoco->params.tPosition = targetPosition;
	smoco->params.feedForwardP = feedForward;
	smocoPushTXBuffer(smoco, SMOCO_TARGET_POSITION);
}

void sendTargetVelocity(SMOCOObj* smoco, int16_t feedForward, float targetVelocity)
{
	smoco->params.tVelocity = targetVelocity;
	smoco->params.feedForwardV = feedForward;
	smocoPushTXBuffer(smoco, SMOCO_TARGET_VELOCITY);
}

void sendTargetCurrent(SMOCOObj* smoco, int16_t feedForward, int32_t targetCurrent)
{
	smoco->params.tPosition = targetCurrent;
	smoco->params.feedForwardC = feedForward;
	smocoPushTXBuffer(smoco, SMOCO_TARGET_CURRENT);
}

void sendPID(SMOCOObj* smoco, float P, float I, float D)
{
	smoco->params.p = P;
	smoco->params.i = I;
	smoco->params.d = D;
	smocoPushTXBuffer(smoco, SMOCO_PI);
	smocoPushTXBuffer(smoco, SMOCO_D);
}

void sendLimitEnable(SMOCOObj* smoco, uint8_t l)
{
	smoco->params.le = l;
	smocoPushTXBuffer(smoco, SMOCO_LIMIT_ENABLE);
}

void sendLimitPositions(SMOCOObj* smoco, int32_t a, int32_t b)
{
	smoco->params.alim = a;
	smoco->params.blim = b;
	smocoPushTXBuffer(smoco, SMOCO_LIMIT_POSITIONS);
}

void sendRamp(SMOCOObj* smoco, float ramp)
{
	smoco->params.rampRate = ramp;
	smocoPushTXBuffer(smoco, SMOCO_RAMP);
}

void sendDutyRange(SMOCOObj* smoco, int16_t fwdMax, int16_t fwdMin, int16_t revMax, int16_t revMin)
{
	smoco->params.fwdMax = fwdMax;
	smoco->params.fwdMin = fwdMin;
	smoco->params.revMax = revMax;
	smoco->params.revMin = revMin;
	smocoPushTXBuffer(smoco, SMOCO_DUTY_RANGE);
}

void sendDuty(SMOCOObj* smoco, uint16_t duty)
{
	smoco->params.dutyCycle = duty;
	smocoPushTXBuffer(smoco, SMOCO_DUTY);
}

void sendCalibrate(SMOCOObj* smoco, uint16_t duty, uint32_t position)
{
	smoco->params.calibrationDutyCycle = duty;
	smoco->params.calibrationPosition = position;
	smocoPushTXBuffer(smoco, SMOCO_CALIBRATE);
}
