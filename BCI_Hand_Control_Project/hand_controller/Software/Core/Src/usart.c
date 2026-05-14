/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.c
  * @brief   This file provides code for the configuration
  *          of the USART instances.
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
/* Includes ------------------------------------------------------------------*/
#include "usart.h"
#include<stdio.h>
/* USER CODE BEGIN 0 */
#include "tim.h"
#include "gpio.h"
//#include  "config.h"

#define RIGHT
//#define LEFT

#define RECIEVEANDSEND
//#define SENDEMG


#define Q15(Float_Value)  \
	  ((Float_Value < 0.0) ? (int16_t)(32768 * (Float_Value) - 0.5) \
	  : (int16_t)(32767 * (Float_Value) + 0.5))
		
int16_t	aKi = Q15(0.005);
int16_t	aKp = Q15(0.6);
int16_t	aKd = Q15(0);
int16_t	bKi = Q15(0.005);
int16_t	bKp = Q15(0.6);
int16_t	bKd = Q15(0);

/* 上位机通信包 */
uint8_t rx_byte;        // 接收到的单字节
uint8_t rx_buf[11];     // 组包缓冲区
uint8_t rx_ptr = 0;     // 缓冲区指针


extern MotorType motor[4];
MainOrderNorm MainNorm = {0};
MainOrderZero MainZero = {0};
SubReplyNorm SubNorm = {0};
SubReplyZero SubZero = {0};
MainRxBLE RxBLE = {0};
MainTxBLE TxBLE = {0};
MainRx485 Rx485 = {0};
MainOrderNorm SubRecvNorm = {0};
extern MainCommunicatingState MainComState;
int Sumcheck;
extern uint16_t EMG[4];
extern uint16_t EMG_weak_count[4];
extern uint16_t remoteEMG[4];
extern uint16_t remoteEMG_weak_count[4];
extern uint32_t emg_threshold_high[4];
extern uint32_t emg_threshold_low[4];
extern uint32_t emg_threshold_weak[4];
extern int16_t motor_max_position[4];
extern int16_t motor_zero_position[4];

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart3;
void InitRS485Pack(void)
{	
	#ifdef RECIEVEANDSEND
	MainNorm.Order = 0x81;
	MainNorm.Length = 0x0A;
	MainNorm.MotorAEnable = 0x01;
	MainNorm.MotorBEnable = 0x01;
//MainNorm.ComLength = 0x0F;
 #endif
	
  #ifdef SENDEMG	
	MainNorm.Order = 0x03;
	MainNorm.Head = 0xA1;
  #endif

	MainZero.Order = 0x82;
	MainZero.Length = 0x04;
	MainZero.MotorAEnable = 1;
	MainZero.MotorBEnable = 1;
	
	MainComState.IsCommunicating = 0x00;
	MainComState.IsReplied = 0x00;
	MainComState.IsSent = 0x00;
	MainComState.Order = 0x81;
	MainComState.Head = 0xA1;
	
	motor[0].position = motor_zero_position[0];
	motor[1].position = motor_zero_position[1];
	motor[2].position = motor_zero_position[2];
	motor[3].position = motor_zero_position[3];
	
	TxBLE.Head = 0xA1;
	TxBLE.Tail = 0x1A;
	RxBLE.Head = 0xA1;
	RxBLE.Tail = 0x1A;
	//For test only
	//SubRecvNorm.ComLength = 0x0F;
}
 #ifdef RECIEVEANDSEND
void RS485_Transmit()
{
	//Enable the Driver
	PAout(8) = 1;
	//MainOrderNorm
	PCout(10) = ~PCout(10);
	if(MainComState.Order == 0x81)
	{
		
		MainNorm.Head = MainComState.Head;
		MainNorm.Order = MainComState.Order;
		
		//Data Packing begins
		if(MainComState.Head == 0xA1)
		{
			MainNorm.MotorAEnable = motor[0].control_type;
			MainNorm.MotorACurF = motor[0].current >> 8;
			MainNorm.MotorACurL = motor[0].current & 0xFF;
			MainNorm.MotorAPosF = motor[0].position >> 8;
			MainNorm.MotorAPosL = motor[0].position & 0xFF;
			
			MainNorm.MotorBEnable = motor[1].control_type;
			MainNorm.MotorBCurF = motor[1].current >> 8;
			MainNorm.MotorBCurL = motor[1].current & 0xFF;
			MainNorm.MotorBPosF = motor[1].position >> 8;
			MainNorm.MotorBPosL = motor[1].position & 0xFF;
			MainNorm.Tail = 0x1A;
		}
		else if(MainComState.Head == 0xA2)
		{
			MainNorm.MotorAEnable = motor[2].control_type;
			MainNorm.MotorACurF = motor[2].current >> 8;
			MainNorm.MotorACurL = motor[2].current & 0xFF;
			MainNorm.MotorAPosF = motor[2].position >> 8;
			MainNorm.MotorAPosL = motor[2].position & 0xFF;
			
			MainNorm.MotorBEnable = motor[3].control_type;
			MainNorm.MotorBCurF = motor[3].current >> 8;
			MainNorm.MotorBCurL = motor[3].current & 0xFF;
			MainNorm.MotorBPosF = motor[3].position >> 8;
			MainNorm.MotorBPosL = motor[3].position & 0xFF;
			MainNorm.Tail = 0x2A;
		}
		Sumcheck = MainNorm.Head + MainNorm.Order;
		Sumcheck += MainNorm.Length;
		Sumcheck += MainNorm.MotorAEnable;
		Sumcheck += MainNorm.MotorBEnable;
		Sumcheck += MainNorm.MotorAPosL;
		Sumcheck += MainNorm.MotorACurL;
		Sumcheck += MainNorm.MotorBPosL;
		Sumcheck += MainNorm.MotorBCurL;
		Sumcheck += MainNorm.MotorAPosF;
		Sumcheck += MainNorm.MotorACurF;
		Sumcheck += MainNorm.MotorBPosF;
		Sumcheck += MainNorm.MotorBCurF;
		MainNorm.SumCheck = Sumcheck & 0x000000FF;
		//Data Packing ends
		
		//For test only
//		HAL_UART_Receive_DMA(&huart3, &SubRecvNorm.Head, SubRecvNorm.ComLength);
		//Initiate Transmission
		HAL_UART_Transmit_DMA(&huart1, &MainNorm.Head, 0x0F);
	}
	//MainOrderZero
	else if(MainComState.Order == 0x82)
	{
		MainZero.Head = MainComState.Head;
		MainZero.Order = MainComState.Order;
		//Data Packing begins
		if(MainComState.Head == 0xA1)
		{
			MainZero.MotorADirection = 1;
			MainZero.MotorBDirection = 1;
			MainZero.Tail = 0x1A;
		}
		else if(MainComState.Head == 0xA2)
		{
			// 复位方向，拇指弯复位方向  left 1 right 0
			#ifdef LEFT
			MainZero.MotorADirection = 1; 
			#endif
			#ifdef RIGHT
			MainZero.MotorADirection = 1; 
			#endif
			
			// 复位方向，拇指侧摆复位方向  left 1 right 0
			#ifdef LEFT
			MainZero.MotorBDirection = 1; 
			#endif
			#ifdef RIGHT
			MainZero.MotorBDirection = 0; 
			#endif
			MainZero.Tail = 0x2A;
		}
		Sumcheck = MainZero.Order + MainZero.Head;
		Sumcheck += MainZero.Length;
		Sumcheck += MainZero.MotorAEnable;
		Sumcheck += MainZero.MotorBEnable;
		Sumcheck += MainZero.MotorADirection;
		Sumcheck += MainZero.MotorBDirection;
		MainZero.SumCheck = Sumcheck & 0x000000FF;
		//Data Packing ends
		
		//For test only
//		HAL_UART_Receive_DMA(&huart3, &SubRecvNorm.Head, SubRecvNorm.ComLength);
		//Initiate Transmission
		HAL_UART_Transmit_DMA(&huart1, &MainZero.Head, 0x09);
	}
	else if(MainComState.Order == 0x83)
	{
        MainNorm.Head = MainComState.Head;
		MainNorm.Order = MainComState.Order;

		MainNorm.MotorAEnable = aKi >> 8;
		MainNorm.MotorBEnable = aKi & 0xFF;
		MainNorm.MotorAPosF = aKp >> 8;
		MainNorm.MotorAPosL = aKp & 0xFF;
		MainNorm.MotorACurF = aKd >> 8;
		MainNorm.MotorACurL = aKd & 0xFF;
		MainNorm.MotorBPosF = 0;
		MainNorm.MotorBPosL = 0;
		
		MainNorm.MotorBCurF = 0;
		MainNorm.MotorBCurL = 0;		
		MainNorm.Tail = 0x1A;
		
		Sumcheck = MainNorm.Head + MainNorm.Order;
		Sumcheck += MainNorm.Length;
		Sumcheck += MainNorm.MotorAEnable;
		Sumcheck += MainNorm.MotorBEnable;
		Sumcheck += MainNorm.MotorAPosL;
		Sumcheck += MainNorm.MotorACurL;
		Sumcheck += MainNorm.MotorBPosL;
		Sumcheck += MainNorm.MotorBCurL;
		Sumcheck += MainNorm.MotorAPosF;
		Sumcheck += MainNorm.MotorACurF;
		Sumcheck += MainNorm.MotorBPosF;
		Sumcheck += MainNorm.MotorBCurF;
		MainNorm.SumCheck = Sumcheck & 0x000000FF;
		
		HAL_UART_Transmit_DMA(&huart1, &MainNorm.Head, 0x0F);
	}
}
  #endif
//传肌电信号给电脑
  #ifdef SENDEMG
void RS485_Transmit()
{
	//Enable the Driver
	PAout(8) = 1;
	//MainOrderNorm
	//PCout(10) = ~PCout(10);
	
	MainNorm.Data1F = (EMG[0]<0xff) ? EMG[0] : 0xff;
	MainNorm.Data1L = (EMG[1]<0xff) ? EMG[1] : 0xff;
	MainNorm.Data2F = (EMG[2]<0xff) ? EMG[2] : 0xff;
	MainNorm.Data2L = (EMG[3]<0xff) ? EMG[3] : 0xff;
			
	MainNorm.Data3F = (EMG_weak_count[0]<0xff) ? EMG_weak_count[0] : 0xff;
	MainNorm.Data3L = (EMG_weak_count[1]<0xff) ? EMG_weak_count[1] : 0xff;
	MainNorm.Data4F = (EMG_weak_count[2]<0xff) ? EMG_weak_count[2] : 0xff;
	MainNorm.Data4L = (EMG_weak_count[3]<0xff) ? EMG_weak_count[3] : 0xff;

	MainNorm.Tail = 0x1A;

	
		//Data Packing ends
		
		//For test only
//		HAL_UART_Receive_DMA(&huart3, &SubRecvNorm.Head, SubRecvNorm.ComLength);
		//Initiate Transmission
  	HAL_UART_Transmit_DMA(&huart1, &MainNorm.Head, 0x0B);
//  	printf("%d,%d\n",MainNorm.Data1F,MainNorm.Data1L);              //R485通信：使用VOFA+中的数据引擎为FireWater

}
  #endif



void HAL_UART_TxCpltCallback(UART_HandleTypeDef * huart)
{
	if(huart->Instance == huart1.Instance)
	{
		//huart1 transmission is complete, time to change to rx state
		PAout(8) = 0;
		MainComState.IsSent = 0x01;
		//Initiate DMA recieving
		if(MainComState.Order == 0x81)
		{
			HAL_UART_Receive_DMA(&huart1, &SubNorm.Head, 0x0D);
		}
		else if(MainComState.Order == 0x82)
		{
			HAL_UART_Receive_DMA(&huart1, &SubZero.Head, 0x07);
		}
	}
	else if(huart->Instance == huart2.Instance)
	{
		HAL_UART_Receive_DMA(&huart2, &RxBLE.Head, 0x0B);
		//huart2 (BLE) transmission is complete
	}
	else if(huart->Instance == huart3.Instance)
	{
		//huart3 transmission is complete, time to change to rx state
		PBout(1) = 0;
    MainComState.IsSent = 0x01; 
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == huart1.Instance)
	{
		//huart1 recieving is complete, time to tell timerloop
		MainComState.IsReplied = 0x01;
	}
	else if(huart->Instance == huart2.Instance)
	{
		//huart2 (BLE) recieving is complete
		if(RxBLE.Order == 0x01)
		{
			emg_threshold_high[RxBLE.Data1L] = RxBLE.Data2F << 8;
			emg_threshold_high[RxBLE.Data1L] += RxBLE.Data2L;
//			emg_threshold_high[RxBLE.Data1L] *= 10;
			emg_threshold_low[RxBLE.Data1L] = RxBLE.Data3F << 8;
			emg_threshold_low[RxBLE.Data1L] += RxBLE.Data3L;
//			emg_threshold_low[RxBLE.Data1L] *= 10;
			emg_threshold_weak[RxBLE.Data1L] = RxBLE.Data4F << 8;
			emg_threshold_weak[RxBLE.Data1L] += RxBLE.Data4L;
//			emg_threshold_weak[RxBLE.Data1L] *= 10;
		}
		else if(RxBLE.Order == 0x02)
		{
			motor_max_position[0] = RxBLE.Data1F << 8;
			motor_max_position[0] += RxBLE.Data1L;
			motor_max_position[1] = RxBLE.Data2F << 8;
			motor_max_position[1] += RxBLE.Data2L;
			motor_max_position[2] = RxBLE.Data3F << 8;
			motor_max_position[2] += RxBLE.Data3L;
			motor_max_position[3] = RxBLE.Data4F << 8;
			motor_max_position[3] += RxBLE.Data4L;
		}
		else if (RxBLE.Order == 0x03)
		{
			remoteEMG[0] = RxBLE.Data1F;
			remoteEMG[1] = RxBLE.Data1L;
			remoteEMG[2] = RxBLE.Data2F;
			remoteEMG[3] = RxBLE.Data2L;
			remoteEMG_weak_count[0] = RxBLE.Data3F;
			remoteEMG_weak_count[1] = RxBLE.Data3L;
			remoteEMG_weak_count[2] = RxBLE.Data4F;
			remoteEMG_weak_count[3] = RxBLE.Data4L; 
		}
		HAL_UART_Receive_DMA(&huart2, &RxBLE.Head, 0x0B);
		
	}
	else if(huart->Instance == huart3.Instance)
  {
      rx_buf[rx_ptr++] = rx_byte;

      // 1. 检查包头，如果第一个字节不是 0xA1，直接丢弃重来
      if(rx_buf[0] != 0xA1) 
      {
          rx_ptr = 0;
      }
      // 2. 只有收够了完整的 11 字节才进入解析
      else if(rx_ptr >= 11) 
      {
          // 校验包尾（可选，增加鲁棒性）
          if(rx_buf[10] == 0x1A) 
          {
              uint8_t m_idx = rx_buf[3];
              uint8_t c_type = rx_buf[4];
              int16_t val = (int16_t)((rx_buf[5] << 8) | rx_buf[6]);
              
              if(m_idx < 4) 
              {
                  switch((MotorControlType)c_type)
                  {
                      case POSITION_CONTROL:
                          motor[m_idx].control_type = POSITION_CONTROL;
                          motor[m_idx].position = val;
                          motor[m_idx].speed = 0;
                          motor[m_idx].current = 0;
                          break;

                      case SPEED_CONTROL:
                          motor[m_idx].control_type = SPEED_CONTROL;
                          motor[m_idx].speed = val;
                          /* speed mode reuses position field as command value */
                          motor[m_idx].position = val;
                          motor[m_idx].current = 0;
                          break;

                      case CURRENT_CONTROL:
                          motor[m_idx].control_type = CURRENT_CONTROL;
                          motor[m_idx].current = val;
                          motor[m_idx].speed = 0;
                          motor[m_idx].position = 0;
                          break;

                      default:
                          break;
                  }
              }
          }
          
          // 3. 【关键】处理完一帧，无论校验是否成功，必须清零偏移量
          rx_ptr = 0; 
      }

      // 继续开启中断接收
      __HAL_UART_CLEAR_OREFLAG(huart); 
      HAL_UART_Receive_IT(&huart3, &rx_byte, 1);
  }
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == huart3.Instance)
    {
        __HAL_UART_CLEAR_OREFLAG(huart);
        // 发生错误后，强行重启 1 字节接收
        HAL_UART_Receive_IT(&huart3, &rx_byte, 1); 
    }
}

/* USER CODE END 0 */

UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;
UART_HandleTypeDef huart3;
DMA_HandleTypeDef hdma_usart1_rx;
DMA_HandleTypeDef hdma_usart1_tx;
DMA_HandleTypeDef hdma_usart2_rx;
DMA_HandleTypeDef hdma_usart2_tx;
DMA_HandleTypeDef hdma_usart3_rx;
DMA_HandleTypeDef hdma_usart3_tx;

/* USART1 init function */

void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}
/* USART2 init function */

void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}
/* USART3 init function */

void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 460800;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspInit 0 */

  /* USER CODE END USART1_MspInit 0 */
    /* USART1 clock enable */
    __HAL_RCC_USART1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* USART1 DMA Init */
    /* USART1_RX Init */
    hdma_usart1_rx.Instance = DMA2_Stream2;
    hdma_usart1_rx.Init.Channel = DMA_CHANNEL_4;
    hdma_usart1_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart1_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_rx.Init.Mode = DMA_NORMAL;
    hdma_usart1_rx.Init.Priority = DMA_PRIORITY_LOW;
    hdma_usart1_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_usart1_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmarx,hdma_usart1_rx);

    /* USART1_TX Init */
    hdma_usart1_tx.Instance = DMA2_Stream7;
    hdma_usart1_tx.Init.Channel = DMA_CHANNEL_4;
    hdma_usart1_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart1_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_tx.Init.Mode = DMA_NORMAL;
    hdma_usart1_tx.Init.Priority = DMA_PRIORITY_LOW;
    hdma_usart1_tx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_usart1_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmatx,hdma_usart1_tx);

    /* USART1 interrupt Init */
    HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspInit 1 */

  /* USER CODE END USART1_MspInit 1 */
  }
  else if(uartHandle->Instance==USART2)
  {
  /* USER CODE BEGIN USART2_MspInit 0 */

  /* USER CODE END USART2_MspInit 0 */
    /* USART2 clock enable */
    __HAL_RCC_USART2_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART2 GPIO Configuration
    PA2     ------> USART2_TX
    PA3     ------> USART2_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* USART2 DMA Init */
    /* USART2_RX Init */
    hdma_usart2_rx.Instance = DMA1_Stream5;
    hdma_usart2_rx.Init.Channel = DMA_CHANNEL_4;
    hdma_usart2_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart2_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart2_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart2_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart2_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart2_rx.Init.Mode = DMA_NORMAL;
    hdma_usart2_rx.Init.Priority = DMA_PRIORITY_LOW;
    hdma_usart2_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_usart2_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmarx,hdma_usart2_rx);

    /* USART2_TX Init */
    hdma_usart2_tx.Instance = DMA1_Stream6;
    hdma_usart2_tx.Init.Channel = DMA_CHANNEL_4;
    hdma_usart2_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart2_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart2_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart2_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart2_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart2_tx.Init.Mode = DMA_NORMAL;
    hdma_usart2_tx.Init.Priority = DMA_PRIORITY_LOW;
    hdma_usart2_tx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_usart2_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmatx,hdma_usart2_tx);

    /* USART2 interrupt Init */
    HAL_NVIC_SetPriority(USART2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART2_IRQn);
  /* USER CODE BEGIN USART2_MspInit 1 */

  /* USER CODE END USART2_MspInit 1 */
  }
  else if(uartHandle->Instance==USART3)
  {
  /* USER CODE BEGIN USART3_MspInit 0 */

  /* USER CODE END USART3_MspInit 0 */
    /* USART3 clock enable */
    __HAL_RCC_USART3_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**USART3 GPIO Configuration
    PB10     ------> USART3_TX
    PB11     ------> USART3_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART3;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_11;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART3;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* USART3 DMA Init */
    /* USART3_RX Init */
    hdma_usart3_rx.Instance = DMA1_Stream1;
    hdma_usart3_rx.Init.Channel = DMA_CHANNEL_4;
    hdma_usart3_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart3_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart3_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart3_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart3_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart3_rx.Init.Mode = DMA_NORMAL;
    hdma_usart3_rx.Init.Priority = DMA_PRIORITY_LOW;
    hdma_usart3_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_usart3_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmarx,hdma_usart3_rx);

    /* USART3_TX Init */
    hdma_usart3_tx.Instance = DMA1_Stream3;
    hdma_usart3_tx.Init.Channel = DMA_CHANNEL_4;
    hdma_usart3_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart3_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart3_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart3_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart3_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart3_tx.Init.Mode = DMA_NORMAL;
    hdma_usart3_tx.Init.Priority = DMA_PRIORITY_LOW;
    hdma_usart3_tx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_usart3_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmatx,hdma_usart3_tx);

    /* USART3 interrupt Init */
    HAL_NVIC_SetPriority(USART3_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART3_IRQn);
  /* USER CODE BEGIN USART3_MspInit 1 */

  /* USER CODE END USART3_MspInit 1 */
  }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{

  if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspDeInit 0 */

  /* USER CODE END USART1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART1_CLK_DISABLE();

    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_9|GPIO_PIN_10);

    /* USART1 DMA DeInit */
    HAL_DMA_DeInit(uartHandle->hdmarx);
    HAL_DMA_DeInit(uartHandle->hdmatx);

    /* USART1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspDeInit 1 */

  /* USER CODE END USART1_MspDeInit 1 */
  }
  else if(uartHandle->Instance==USART2)
  {
  /* USER CODE BEGIN USART2_MspDeInit 0 */

  /* USER CODE END USART2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART2_CLK_DISABLE();

    /**USART2 GPIO Configuration
    PA2     ------> USART2_TX
    PA3     ------> USART2_RX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_2|GPIO_PIN_3);

    /* USART2 DMA DeInit */
    HAL_DMA_DeInit(uartHandle->hdmarx);
    HAL_DMA_DeInit(uartHandle->hdmatx);

    /* USART2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART2_IRQn);
  /* USER CODE BEGIN USART2_MspDeInit 1 */

  /* USER CODE END USART2_MspDeInit 1 */
  }
  else if(uartHandle->Instance==USART3)
  {
  /* USER CODE BEGIN USART3_MspDeInit 0 */

  /* USER CODE END USART3_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART3_CLK_DISABLE();

    /**USART3 GPIO Configuration
    PB10     ------> USART3_TX
    PB11     ------> USART3_RX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_10|GPIO_PIN_11);

    /* USART3 DMA DeInit */
    HAL_DMA_DeInit(uartHandle->hdmarx);
    HAL_DMA_DeInit(uartHandle->hdmatx);

    /* USART3 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART3_IRQn);
  /* USER CODE BEGIN USART3_MspDeInit 1 */

  /* USER CODE END USART3_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
