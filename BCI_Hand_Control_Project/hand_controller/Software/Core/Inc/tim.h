/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    tim.h
  * @brief   This file contains all the function prototypes for
  *          the tim.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2022 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __TIM_H__
#define __TIM_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern TIM_HandleTypeDef htim3;

/* USER CODE BEGIN Private defines */
#define SAMPLES (10)
#define ControlRate (500)
#define BLERate (1000) 
#define CH_NUM    4       // 通道数升级为 4
#define SEND_RATE 5
#define RAW_BATCH 20      // 【修改】2kHz下，每 20 个点打一个包 (保持10ms/100Hz的发送频率)


enum
{
	LITTLE_FINGER = 0,
	INDEX_FINGER,
	THUMB_BEND,
	THUMB_SWING,
};
typedef enum _MotorState
{
	BACK = 0,
	HALT,
	FORWARD,
	CURRENT,
} MotorState;

typedef enum _MotorControlType
{
	POSITION_CONTROL = 1,
	SPEED_CONTROL    = 2,
	CURRENT_CONTROL  = 3,
} MotorControlType;

typedef struct
{
	MotorState state;
	MotorControlType control_type;
	//set parameter
	int speed;
	int position;
	int current;
	//current parameter
	int cur_speed;
	int cur_position;
	int cur_current;
	int last_position;
} MotorType;


// #pragma pack(1)
// typedef struct {
//     uint8_t  head;
//     uint16_t raw_adc[RAW_BATCH][CH_NUM];
//     uint32_t tick;
//     uint8_t  tail;
// } RawBatchPacket_t;
// #pragma pack()
/* 专门用于配合数据手套采集的，实际控制时候不要用这个branch */
#pragma pack(1)
typedef struct {
    uint8_t  head;
    uint16_t raw_adc[RAW_BATCH][CH_NUM];       // 原始 ADC (160 bytes)
    uint16_t filtered_emg[RAW_BATCH][CH_NUM];  // 同步的滤波肌电 (160 bytes)
    uint32_t tick;
    uint8_t  tail;
} RawBatchPacket_t;
#pragma pack()
/* USER CODE END Private defines */

void MX_TIM3_Init(void);

/* USER CODE BEGIN Prototypes */
void MotorInit(void);
void UpdateMotorFeedback(void);
void Process_EMG_RealTime(uint16_t raw_array[4], uint16_t filtered_out[4]);
int linear(float p,int value, int value_max, int value_min, int aim_max, int aim_min);
void PIDTEST(int i,int mode);
void ApplySoftwareLimits(void);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __TIM_H__ */

