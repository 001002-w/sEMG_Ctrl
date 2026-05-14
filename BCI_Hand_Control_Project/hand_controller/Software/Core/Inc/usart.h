/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.h
  * @brief   This file contains all the function prototypes for
  *          the usart.c file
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
#ifndef __USART_H__
#define __USART_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

//#define RECIEVEANDSEND
#define RECIEVEANDSEND
//#define SENDEMG

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart3;

/* USER CODE BEGIN Private defines */
#pragma pack (1)
typedef struct{
	uint8_t Head;		//0xA1
	uint8_t Order;		//0x01 or 0x02
	uint8_t Data1F;
	uint8_t Data1L;
	uint8_t Data2F;
	uint8_t Data2L;
	uint8_t Data3F;
	uint8_t Data3L;
	uint8_t Data4F;
	uint8_t Data4L;
	uint8_t Tail;		//0x1A
}
MainRxBLE;

typedef struct{
	uint8_t Head;		//0xA1
	uint8_t Order;		//0x01 or 0x02
	uint8_t Data1F;
	uint8_t Data1L;
	uint8_t Data2F;
	uint8_t Data2L;
	uint8_t Data3F;
	uint8_t Data3L;
	uint8_t Data4F;
	uint8_t Data4L;
	uint8_t Tail;		//0x1A
}
MainRx485;

typedef struct{
	uint8_t Head;		//0xA1
	uint8_t EMG1F;
	uint8_t EMG1L;
	uint8_t EMG2F;
	uint8_t EMG2L;
	uint8_t EMG3F;
	uint8_t EMG3L;
	uint8_t EMG4F;
	uint8_t EMG4L;
	uint8_t MotorCur1F;
	uint8_t MotorCur1L;
	uint8_t MotorCur2F;
	uint8_t MotorCur2L;
	uint8_t MotorCur3F;
	uint8_t MotorCur3L;
	uint8_t MotorCur4F;
	uint8_t MotorCur4L;
	uint8_t MotorPos1F;
	uint8_t MotorPos1L;
	uint8_t MotorPos2F;
	uint8_t MotorPos2L;
	uint8_t MotorPos3F;
	uint8_t MotorPos3L;
	uint8_t MotorPos4F;
	uint8_t MotorPos4L;
	uint8_t SumCheck;		//0x01 or 0x02
	uint8_t Tail;		//0x1A	
}
MainTxBLE;

 #ifdef RECIEVEANDSEND
typedef struct{
	uint8_t Head;		//0xA1 or 0xA2
	uint8_t Order;		//0x81 for this one
	uint8_t Length;		//0x0A for this one
	//Data
	uint8_t MotorAEnable;	//1:Enable, 0:Disable
	uint8_t MotorBEnable;
	uint8_t MotorAPosF;	//-32767~32768 * 0.5 degree
	uint8_t MotorAPosL;	//-32767~32768 * 0.5 degree
	uint8_t MotorACurF;	//0~400 mA
	uint8_t MotorACurL;	//0~400 mA
	uint8_t MotorBPosF;
	uint8_t MotorBPosL;
	uint8_t MotorBCurF;
	uint8_t MotorBCurL;
	//Data
	uint8_t SumCheck;		//sum of all data before this byte
	uint8_t Tail;		//0x1A or 0x2A
	//Not Send
//	uint8_t ComLength;	//15B total
}MainOrderNorm;
 #endif
 
//传肌电信号给电脑
 #ifdef SENDEMG
typedef struct{
  uint8_t Head;		//0xA1
	uint8_t Order;		//0x01 or 0x02
	uint8_t Data1F;
	uint8_t Data1L;
	uint8_t Data2F;
	uint8_t Data2L;
	uint8_t Data3F;
	uint8_t Data3L;
	uint8_t Data4F;
	uint8_t Data4L;
	uint8_t Tail;		//0x1A
}MainOrderNorm;
 #endif

typedef struct{
	uint8_t Head;		//0xA1 or 0xA2
	uint8_t Order;		//0x82 for this one
	uint8_t Length;		//0x04 for this one
	//Data
	uint8_t MotorAEnable;	//1:Enable, 0:Disable
	uint8_t MotorBEnable;
	uint8_t MotorADirection;//1:Forward, 0:Reverse
	uint8_t MotorBDirection;
	//Data
	uint8_t SumCheck;		//sum of all data before this byte
	uint8_t Tail;		//0x1A or 0x2A
	//Not Send
//	uint8_t ComLength;	//9B total
}MainOrderZero;

typedef struct{
	uint8_t Head;		//0x1A or 0x2A
	uint8_t Order;		//0x81 for this one
	uint8_t Length;		//0x08 for this one
	//Data
	uint8_t MotorAPosF;	//-32767~32768 * 0.1 degree
	uint8_t MotorAPosL;	//-32767~32768 * 0.1 degree
	uint8_t MotorACurF;	//0~400 mA
	uint8_t MotorACurL;	//0~400 mA
	uint8_t MotorBPosF;
	uint8_t MotorBPosL;
	uint8_t MotorBCurF;
	uint8_t MotorBCurL;
	//Data
	uint8_t SumCheck;		//sum of all data before this byte
	uint8_t Tail;		//0xA1 or 0xA2
	//Not Send
//	uint8_t ComLength;	//13B total
}SubReplyNorm;		

typedef struct{
	uint8_t Head;		//0x1A or 0x2A
	uint8_t Order;		//0x82 for this one
	uint8_t Length;		//0x02 for this one
	//Data
	uint8_t MotorAisZero;	//1:MotorA has returned Zero, 0:not yet
	uint8_t MotorBisZero;
	//Data
	uint8_t SumCheck;		//sum of all data before this byte
	uint8_t Tail;		//0xA1 or 0xA2
	//Not Send
//	uint8_t ComLength;	//7B total
}SubReplyZero;		

typedef struct{
	uint8_t Head;		//0x1A or 0x2A for Drivers
	uint8_t Order;		//0x81 or 0x82 for Norm or Zero
	uint8_t IsCommunicating;
	uint8_t IsSent;
	uint8_t IsReplied;
}MainCommunicatingState;
#pragma pack ()

/* USER CODE END Private defines */

void MX_USART1_UART_Init(void);
void MX_USART2_UART_Init(void);
void MX_USART3_UART_Init(void);

/* USER CODE BEGIN Prototypes */
void RS485_Transmit(void);
void InitRS485Pack(void);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __USART_H__ */

