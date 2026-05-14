/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    tim.c
  * @brief   This file provides code for the configuration
  *          of the TIM instances.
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
#include "tim.h"

/* USER CODE BEGIN 0 */
#include<stdio.h>
#include <stdbool.h>
#include "usart.h"
#include "gpio.h"
#include "adc.h"
#include "config.h"
#include "history.h"

#define BLE
//#define RECIEVEANDSEND
#define SENDEMG
#define abs(x) ((x)>0?(x):(-(x)))
#define neg(x) ((x)<0?(-1):(1))

uint32_t ADC_RawValue[10][4] = {0};
uint32_t AAAAAAAA[4]={0};//用来提取ADC原始数据。
uint32_t ADC_SumValue[4] = {0};
uint8_t haltMode[4] = {0}; // 0 无标志 1 中间保持标志 2 初始位置保持 3 极限位置保持
uint16_t ADCnum = 0;
uint16_t Round = 0;
uint16_t BLETxRound = 0;
int32_t temp = 0;
uint32_t  t_swap = 0;
int32_t FreqThreshold = 100;
extern MotorType motor[4];
extern MainOrderNorm MainNorm;
extern MainOrderZero MainZero;
extern SubReplyNorm SubNorm;
extern SubReplyZero SubZero;
extern MainTxBLE TxBLE;
extern MainRxBLE RxBLE;

MainCommunicatingState MainComState = {0};

MotorType motor[4];
uint16_t remoteEMG[4]= { 0, 0, 0, 0 };
uint16_t remoteEMG_weak_count[4] = { 0, 0, 0, 0 };
uint16_t EMG[4] = { 0, 0, 0, 0 };
uint16_t EMG_weak_count[4] = {0};

//#define WIRELESSCONTROL_CONTROL
//#define WIRELESSCONTROL_REMOTE

/* LAQ */

uint16_t EMG_Result[4] = {0};
// 准备两个缓冲区供 Ping-Pong 切换
RawBatchPacket_t RawPacket_A;
RawBatchPacket_t RawPacket_B;
RawBatchPacket_t *write_ptr = &RawPacket_A; // 正在写的
RawBatchPacket_t *send_ptr = &RawPacket_B;  // 正在发的

uint8_t raw_cnt = 0;
// 在 User Code Begin 2 中初始化

//寄存器版本
#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif

#define ONLINE_READ 0
PUTCHAR_PROTOTYPE
{
    //具体哪个串口可以更改USART1为其它串口
    while ((USART3->SR & 0X40) == 0); //循环发送,直到发送完毕
    USART3->DR = (uint8_t) ch;
    return ch;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == htim3.Instance) // 2000Hz 核心心跳
    {
        UpdateMotorFeedback();
        // 核心：始终保持 ADC 的 DMA 循环采集 (2kHz)
        ADCnum++;
        if (ADCnum > 4) ADCnum = 0;
        HAL_ADC_Start_DMA(&hadc1, (uint32_t *)ADC_RawValue[ADCnum], CH_NUM);

        #if ONLINE_READ
        #else 
        /* --- 模式 2: 纯原始与滤波数据双路采集打包模式 --- */
        #if SEND_RATE == 5
        uint8_t last_idx = (ADCnum == 0) ? 4 : (ADCnum - 1);
        
        // 准备一个临时数组提取原始ADC
        uint16_t current_raw[CH_NUM];
        uint16_t current_filtered[CH_NUM];
        
        for (int ch = 0; ch < CH_NUM; ch++) {
            current_raw[ch] = (uint16_t)ADC_RawValue[last_idx][ch];
            write_ptr->raw_adc[raw_cnt][ch] = current_raw[ch];
        }
        
        // 调用封装好的核心处理逻辑 (完美复刻 Ver1)
        Process_EMG_RealTime(current_raw, current_filtered);
        
        // 将处理完的结果存入发送包结构体中
        for (int ch = 0; ch < CH_NUM; ch++) {
            write_ptr->filtered_emg[raw_cnt][ch] = current_filtered[ch];
        }
        
        raw_cnt++;

        // 打包满 20 个点 (10ms) 后触发DMA发送
        if(raw_cnt >= RAW_BATCH) 
        {
            raw_cnt = 0;
            // 交换指针 (Ping-Pong 切换)
            RawBatchPacket_t *temp = write_ptr;
            write_ptr = send_ptr;
            send_ptr = temp;

            send_ptr->head = 0xAA;
            send_ptr->tail = 0x55;
            send_ptr->tick = HAL_GetTick();

            // 触发 DMA 发送
            if(huart3.gState == HAL_UART_STATE_READY) 
            {
                PBout(1) = 1; // 开门，使能 485 TX
                HAL_UART_Transmit_DMA(&huart3, (uint8_t*)send_ptr, sizeof(RawBatchPacket_t));
            }
        }
        #endif
        #endif
        
        // === 电机控制部分保持不变，纯采集就不用电机控制了 ===
        // static int refresh_cnt = 0;
        // if(++refresh_cnt >= 40) // 2000 / 40 = 50Hz
        // {
        //     refresh_cnt = 0;
        //     static uint8_t m_toggle = 0;
        //     MainComState.Order = 0x81;
        //     MainComState.Head = (m_toggle == 0) ? 0xA1 : 0xA2;
        //     ApplySoftwareLimits(); 
        //     RS485_Transmit();
        //     m_toggle = !m_toggle;
        // }
    }
}

/* USER CODE END 0 */

TIM_HandleTypeDef htim3;

/* TIM3 init function */
void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 83;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 499;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM3)
  {
  /* USER CODE BEGIN TIM3_MspInit 0 */

  /* USER CODE END TIM3_MspInit 0 */
    /* TIM3 clock enable */
    __HAL_RCC_TIM3_CLK_ENABLE();

    /* TIM3 interrupt Init */
    HAL_NVIC_SetPriority(TIM3_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(TIM3_IRQn);
  /* USER CODE BEGIN TIM3_MspInit 1 */

  /* USER CODE END TIM3_MspInit 1 */
  }
}

void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM3)
  {
  /* USER CODE BEGIN TIM3_MspDeInit 0 */

  /* USER CODE END TIM3_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_TIM3_CLK_DISABLE();

    /* TIM3 interrupt Deinit */
    HAL_NVIC_DisableIRQ(TIM3_IRQn);
  /* USER CODE BEGIN TIM3_MspDeInit 1 */

  /* USER CODE END TIM3_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

void MotorInit(void)
{
	int i;
	for(i = LITTLE_FINGER; i <= THUMB_SWING; i++)
	{
		motor[i].state = HALT;
		motor[i].control_type = CURRENT_CONTROL;
		motor[i].speed = 0;
		motor[i].position = 0;
		motor[i].current = 0;
	}
}

void UpdateMotorFeedback(void)
{
    // 如果 UART RX DMA 完成了接收，标志位会被置 1
    if(MainComState.IsReplied == 0x01)
    {
        MainComState.IsReplied = 0x00; // 第一时间清除标志位

        if(SubNorm.Head == 0x1A) 
        {
            // 拼接 Motor 0 (A) 的位置和电流
            motor[0].cur_position = (int16_t)((SubNorm.MotorAPosF << 8) | SubNorm.MotorAPosL);
            motor[0].cur_current  = (int16_t)((SubNorm.MotorACurF << 8) | SubNorm.MotorACurL);
            
            // 拼接 Motor 1 (B) 的位置和电流
            motor[1].cur_position = (int16_t)((SubNorm.MotorBPosF << 8) | SubNorm.MotorBPosL);
            motor[1].cur_current  = (int16_t)((SubNorm.MotorBCurF << 8) | SubNorm.MotorBCurL);
        }
        else if(SubNorm.Head == 0x2A) 
        {
            // 拼接 Motor 2 (A) 的位置和电流
            motor[2].cur_position = (int16_t)((SubNorm.MotorAPosF << 8) | SubNorm.MotorAPosL);
            motor[2].cur_current  = (int16_t)((SubNorm.MotorACurF << 8) | SubNorm.MotorACurL);
            
            // 拼接 Motor 3 (B) 的位置和电流
            motor[3].cur_position = (int16_t)((SubNorm.MotorBPosF << 8) | SubNorm.MotorBPosL);
            motor[3].cur_current  = (int16_t)((SubNorm.MotorBCurF << 8) | SubNorm.MotorBCurL);
        }
    }
}

void ApplySoftwareLimits(void)
{
    for(int i = 0; i < 4; i++) 
    {
        if (i == 0 || i == 1 || i == 2) continue;
        int32_t cur_pos = motor[i].cur_position;
        
        // 计算运动方向：max大于zero为1，反之为-1
        int dir = (motor_max_position[i] > motor_zero_position[i]) ? 1 : -1;
        int32_t limit_max = motor_max_position[i] - (dir * motor_position_error[i]);
        int32_t limit_zero = motor_zero_position[i] + (dir * motor_position_error[i]);

        // ==========================================
        // 1. 触发【上限位】保护 (抓紧到底)
        // ==========================================
        bool is_over_max = (dir == 1) ? (cur_pos >= limit_max) : (cur_pos <= limit_max);
        if (is_over_max) 
        {
            // 意图判断：还在往 max 方向推？
            bool intent_is_forward = (motor[i].control_type == SPEED_CONTROL && (motor[i].speed * dir) > 0) ||
                                     (motor[i].control_type == CURRENT_CONTROL && (motor[i].current * dir) > 0);
            // 如果企图继续推，强制切断动力，但不改变你的控制模式！
            if (intent_is_forward) 
            {
                motor[i].speed = 0;
                motor[i].current = 0;
            }
        }

        // ==========================================
        // 2. 触发【下限位】保护 (张开到底)
        // ==========================================
        bool is_over_zero = (dir == 1) ? (cur_pos <= limit_zero) : (cur_pos >= limit_zero);

        if (is_over_zero) 
        {
            // 意图判断：还在往 zero 方向退？
            bool intent_is_backward = (motor[i].control_type == SPEED_CONTROL && (motor[i].speed * dir) < 0) ||
                                      (motor[i].control_type == CURRENT_CONTROL && (motor[i].current * dir) < 0);
            
            // 如果企图继续退，强制切断动力
            if (intent_is_backward) 
            {
                motor[i].speed = 0;
                motor[i].current = 0;
            }
        }
    }
}

// 肌电数据处理适配器（每次定时器调用一次传入当前点的原始值，返回最新滤波值）
void Process_EMG_RealTime(uint16_t raw_array[4], uint16_t filtered_out[4])
{
    static uint32_t Raw_Buffer[SAMPLES][4] = {0};
    static uint8_t  sample_idx = 0;
    
    // 1. 转换电压存入缓存 (使用整数替代原来的浮点: raw * 3.3 * 1000 / 4096 * 1.5)
    for(int k = 0; k < 4; k++) {
        Raw_Buffer[sample_idx][k] = ((uint32_t)raw_array[k] * 4950) / 4096;
    }
    
    sample_idx++;
    
    // 2. 攒满 Samples 个点后，执行原始的 EMG_Pretreatment 核心逻辑
    if(sample_idx >= SAMPLES)
    {
        sample_idx = 0;
        
        static uint32_t sum1[SAMPLES][4] = {0};
        static uint32_t sum2[SAMPLES][4] = {0};
        int i, k;
        
        for(k = 0; k < 4; k++) { // 0 到 3 对应 LITTLE_FINGER 到 THUMB_SWING
            // raw_data -> sum1
            for(i = 4; i < SAMPLES; i++) {
                sum1[9][k] += Raw_Buffer[i][k];
            }
            sum1[9][k] = sum1[9][k] / SAMPLES;
            
            // sum1 -> sum2
            for(i = 0; i < SAMPLES; i++) {
                sum2[9][k] += sum1[i][k];
                
                if(i != SAMPLES - 1)
                    sum1[i][k] = sum1[i+1][k];
                else
                    sum1[i][k] = 0;
            }
            sum2[9][k] = sum2[9][k] / SAMPLES;
            
            EMG_Result[k] = sum2[9][k];
            
            // 弱肌电计数器逻辑
            if (EMG_Result[k] < emg_threshold_weak[k])
                EMG_weak_count[k]++;
            else
                EMG_weak_count[k] = 0;
        }
    }
    
    // 3. 将最新的计算结果复制到输出数组
    for(int k = 0; k < 4; k++) {
        filtered_out[k] = EMG_Result[k];
    }
}

int linear(float p,int value, int value_max, int value_min, int aim_max, int aim_min)
{
    //return (int)((value - value_min) / (value_max - value_min) * (aim_max - aim_min) + aim_min);
	return (int)(p * (value - value_max) * (aim_max - aim_min) + aim_min);
}

void PIDTEST(int i,int mode)
{
    switch (mode) {
        // POS TEST
        case 1:
            motor[i].control_type = POSITION_CONTROL;
            if (motor[i].state == FORWARD) {
                motor[i].position = motor_max_position[i];
                break;
            }
            if (motor[i].state == BACK) {
                motor[i].position = motor_zero_position[i];
                break;
            }
            break;
            
        // VEL TEST
        case 2:
            motor[i].control_type = SPEED_CONTROL;
            if (motor[i].state == FORWARD) {
                motor[i].position = motor_max_speed[i];
                break;
            }
            if (motor[i].state == BACK) {
                motor[i].position = -1 * motor_min_speed[i];
                break;
            }
            break;
        
        // CUL TEST
        case 3:
            motor[i].control_type = CURRENT_CONTROL;
            if (motor[i].state == FORWARD) {
                motor[i].current = motor_max_current[i];
                break;
            }
            if (motor[i].state == BACK) {
                motor[i].current = -1 * motor_min_current[i];
                break;
            }
            break;
            
        default:
            break;
    }
}

/* USER CODE END 1 */
