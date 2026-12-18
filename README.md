# 2027 SMOCO Integration System

## STM32 MX Setup:

These are the configuration settings to use when setting up your can peripheral in Cube MX

<img src="SMOCOFDCANConfig.png">
<img src="SMOCOFDCANNVIC.png">

<br>

## General Use Guidelines: 

Reference Notes from the SMOCO_CAN_Protocol subrepo inorder to configure CAN vs CANFD:

 <div style="width:100%; background-color: #525252; color: white; border-radius: 20px; padding: 40px;">
<div class="markdown-heading" dir="auto"><h3 tabindex="-1" class="heading-element" dir="auto">CAN Mode</h3></div>
<p dir="auto">The packet format the the SMoCo communication system is purely common mode. However,  it does support implementation with STM32 CANFD peripheral. Inorder to switch between support for normal CAN and CANFD you must change the CAN_MODE definition in the can.h header file.</p>
<p dir="auto"><em>Set mode, CANFD:</em></p>
<div class="highlight highlight-source-c++ notranslate position-relative overflow-auto" dir="auto" data-snippet-clipboard-copy-content="#define CAN_MODE CAN_MODE_FD//change this to set canmode"><pre>#<span class="pl-k">define</span> <span class="pl-en">CAN_MODE</span> <span class="pl-c1">CAN_MODE_FD</span><span class="pl-c"><span class="pl-c">//</span>change this to set canmode</span></pre></div>
<p dir="auto"><em>Set mode, CAN:</em></p>
<div class="highlight highlight-source-c++ notranslate position-relative overflow-auto" dir="auto" data-snippet-clipboard-copy-content="#define CAN_MODE CAN_MODE_COMMON//change this to set canmode"><pre>#<span class="pl-k">define</span> <span class="pl-en">CAN_MODE</span> <span class="pl-c1">CAN_MODE_COMMON</span><span class="pl-c"><span class="pl-c">//</span>change this to set canmode</span></pre></div>

</div>
<br>

### Setup and Initialization:

All operations and data are handled through the SMOCOObj data type. In order to utilize any of the CAN communication architecture you must allocate and initialize it utilizing the initSmoco function along with the CAN ID of the SMoCo and the CAN/FDCAN handler. For every SMoCo you want to communicate with you need one SMOCOObj object, they are able to share the same CAN Peripheral.

*e.g.*
```c++
SMOCOObj smoco1;
initSmoco(&smoco1, 25, &hfdcan2);
```

### CAN ID

The CAN ID, which is set in the initSmoco function, determines the range of packet ids from CAN ID - CAN ID + number of packets.

### Sending Data to the SMoCo

The SMoCo interaction library implements a series of functions to send data to the SMoCo:
```c++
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
```
These require the SMOCOObj pointer and the data you wish to send in order to add it to the buffer.

### Recieving Packet Data

The SMOCO CAN library automatically processes and receives packet information. All parameter data is saved by the library and is retrievable through a series of get functions:
```c++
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
```
