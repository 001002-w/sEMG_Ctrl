/**
  ******************************************************************************
  * @file    config.h
  * @brief   This file contains the configuration parameters for the tim.c file
  ******************************************************************************
  * @attention
  * 
  * global EMG and Motor parameters
  *
  ******************************************************************************
  */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __CONFIG_H__
#define __CONFIG_H__

#include <stdint.h>

//#define LEFT
//#define RIGHT
#define FAST
//#define FASTLEFT


//#define PID_TEST


/* ----------- EMG_THRESHOLD ----------- */

/* ------- YJH ------- */
//2022
////YJH-0413-test
//#ifdef FAST
//uint32_t emg_max[4] = {  40,  40, 50,  50 };
//uint32_t emg_threshold_high[4]  = {  35,  40, 35,  30 };
//uint32_t emg_threshold_low[4]  = {  15,  15, 15,  15 };
//uint32_t emg_threshold_weak[4] = {  15,  15, 15,  15 };
//#endif

//#ifdef FAST
//uint32_t emg_max[4] = {  40,  40, 50,  50 };
//uint32_t emg_threshold_high[4]  = {  50,  50, 50,  45 };
//uint32_t emg_threshold_low[4]  = {  50,  50, 50,  45 }; // {  20,  20, 20,  15 };   { 35,  35, 35,  25 }
////uint32_t emg_threshold_low[4] = {  10,  10, 12,  10 }; // {  20,  20, 20,  15 };
//uint32_t emg_threshold_weak[4] = {  20,  20, 20,  20 }; // {  20,  20, 20,  15 };
//#endif

//#ifdef FAST 
//uint32_t emg_max[4] = {  50,  50, 50,  50 };
//uint32_t emg_threshold_high[4]  = {  50,  50, 13,  70 };
//uint32_t emg_threshold_low[4]  = {  25,  25, 25,  20 }; // {  20,  20, 20,  15 };   { 35,  35, 35,  25 }
////uint32_t emg_threshold_low[4] = {  10,  10, 12,  10 }; // {  20,  20, 20,  15 };
//uint32_t emg_threshold_weak[4] = {  10,  10, 8,  15 }; // {  20,  20, 20,  15 };
//#endif

////1741
//#ifdef FAST
//uint32_t emg_max[4] = {  40,  40, 50,  50 };
//uint32_t emg_threshold_high[4]  = {  40,  48,  38, 35};
//uint32_t emg_threshold_low[4]  = {  20,  20, 20,  15 };
//uint32_t emg_threshold_weak[4] = {  20,  20, 20,  15 };
//#endif

//MS-0503-exam
//#ifdef FAST
//uint32_t emg_max[4] = {  40,  40, 50,  50 };
//uint32_t emg_threshold_high[4]  = {  15,  15, 18,  18 };
//uint32_t emg_threshold_low[4]  = {  5,  5, 8,  5 };
//uint32_t emg_threshold_weak[4] = {  5,  5, 8,  5 };
//#endif

//MJJ-0503-exam
//#ifdef FAST
//uint32_t emg_max[4] = {  40,  40, 50,  50 };
//uint32_t emg_threshold_high[4]  = {  30,  30, 50,  25 };
//uint32_t emg_threshold_low[4]  = {  5,  5, 8,  5 };
//uint32_t emg_threshold_weak[4] = {  15, 10, 15,  10 };
//#endif

#ifdef RIGHT
uint32_t emg_max[4] = {  70,  70, 70,  70 };//{  40,  40, 48,  50 }
uint32_t emg_threshold_high[4]  = {  30,  30, 15, 10 };//{  30,  33, 30, 35 }
uint32_t emg_threshold_low[4]  = {  7, 7, 7, 7 };//{  24,  23, 14, 6 }
uint32_t emg_threshold_weak[4] = {  10, 3, 3, 2 };//{  8, 8, 14, 6 }
#endif

#ifdef FAST
uint32_t emg_max[4] = {  70,  70, 70,  70 };//{  40,  40, 40,  50 }
uint32_t emg_threshold_high[4]  = {  25,  25, 25, 50 }; //{  27,  27, 15,  13 }
uint32_t emg_threshold_low[4]  = {  15, 15, 12, 20 }; //{  8,  8, 5, 5 }
uint32_t emg_threshold_weak[4] = {  12, 15, 12, 20 }; //{  8,  8, 5, 5 }
#endif

////LuXiaoFan
//#ifdef FAST
//uint32_t emg_max[4] = {  40,  40, 50,  50 };
//uint32_t emg_threshold_high[4]  = {  42,  40, 35,  30 };
//uint32_t emg_threshold_low[4]  = {  20,  20, 20,  25 };
//uint32_t emg_threshold_weak[4] = {  20,  20, 20,  25 };
//#endif

/* ------- Zhang ------- */

//// Zhang-0115-right
//uint32_t emg_max[4] = {  40,  50, 50,  50 };
//uint32_t emg_threshold_high[4]  = {  30,  45, 16,  30 };20
//uint32_t emg_max[4] = {  40,  50, 50,  50 };
//uint32_t emg_threshold_high[4]  = {  10,  18, 100,  6 };
//uint32_t emg_threshold_low[4]  = {  6,  12, 80,  5 };
//uint32_t emg_threshold_weak[4] = {  6,  12, 80,  5 };

//// Zhang-0123-right //抓鱼复现参数！！保留！
//#ifdef FAST
//uint32_t emg_max[4] = {  50,  50, 180,  50 };
//uint32_t emg_threshold_high[4]  = {  20,  35, 25,  20 };
//uint32_t emg_threshold_low[4]  = {  7,  7, 8,  5 };
//uint32_t emg_threshold_weak[4] = {  7,  7, 8,  5 };
//#endif

//// Zhang-0119-left  //抓鱼复现参数！！保留！
//#ifdef LEFT
//uint32_t emg_max[4] = {  40,  50, 50,  50 };
//uint32_t emg_threshold_high[4]  = {  30,  30, 20,  12 };
//uint32_t emg_threshold_low[4]  = {  8,  8, 8,  10 };
//uint32_t emg_threshold_weak[4] = {  8,  8, 8,  10 };
//#endif

//// Zhang-0120-fast
//#ifdef FAST
//uint32_t emg_max[4] = {  50,  50, 180,  50 };
//uint32_t emg_threshold_high[4]  = {  45,  55, 25,  65 };  //{  40,  35, 20,  50 }
//uint32_t emg_threshold_low[4]  = {  35,  35, 25,  40 }; //{  20,  15, 20,  40 }
//uint32_t emg_threshold_weak[4] = {  15,  15, 15,  15 };  // {  8,  8, 8,  10 }
//#endif

//#ifdef FAST
//uint32_t emg_max[4] = {  50,  50, 180,  50 };
//uint32_t emg_threshold_high[4]  = {  30,  35, 25,  30 };  //{  40,  35, 20,  50 }
//uint32_t emg_threshold_low[4]  = {  23,  20, 7,  23 }; //{  20,  15, 20,  40 }
//uint32_t emg_threshold_weak[4] = {  10,  10, 7,  10 };  // {  8,  8, 8,  10 }
//#endif

//#ifdef LEFT
//uint32_t emg_max[4] = {  50,  50, 180,  50 };
//uint32_t emg_threshold_high[4]  = {  35,  32, 15,  30 };  //{  40,  35, 20,  50 }
//uint32_t emg_threshold_low[4]  = {  23,  20, 10,  23 }; //{  20,  15, 20,  40 }
//uint32_t emg_threshold_weak[4] = {  10,  10, 10,  15 };  // {  8,  8, 8,  10 }
//#endif

/* ------- Chen ------- */

//// ChenWei-0116-right
//uint32_t emg_max[4] = {  40,  50, 50,  50 };
//uint32_t emg_threshold_high[4]  = {  30,  28, 33,  24 };
//uint32_t emg_threshold_low[4]  = {  15,  10, 6,  8 };
//uint32_t emg_threshold_weak[4] = {  15,  10, 6,  8 };

//// ChenWei-0117-fast
//#ifdef FAST
//uint32_t emg_max[4] = {  40,  50, 50,  50 };
//uint32_t emg_threshold_high[4]  = {  15,  15,  12,  15 };
//uint32_t emg_threshold_low[4]   = {   5,   5,  13,  15 };
//uint32_t emg_threshold_weak[4]  = {   5,   5,  13,   3 };
//#endif

//// ChenWei-0117-right
//#ifdef RIGHT 
//uint32_t emg_max[4] = {  40,  40, 30,  30 };
//uint32_t emg_threshold_high[4]  = {  34,  25,  10,  25 };
//uint32_t emg_threshold_low[4]   = {   5,   5,  5,   6 };
//uint32_t emg_threshold_weak[4]  = {   5,   5,  5,   6 };
//#endif

// ChenWei-0117-fast
//#ifdef FAST
//uint32_t emg_max[4] = {  40,  40, 150,  15 };
//uint32_t emg_threshold_high[4]  = {  25,  25,  25,  25 };
//uint32_t emg_threshold_low[4]   = {  20,  20,  20,  20 };
//uint32_t emg_threshold_weak[4]  = {  10,  10,  10,  10 };
//#endif

/* ------- Wu ------- */

// Wu-0116-left
//uint32_t emg_max[4] = {  7,  10, 15,  10 };
//uint32_t emg_threshold_high[4]  = {  5,  5, 30,  7 };
//uint32_t emg_threshold_low[4]  = {  3,  3, 8,  3 };
//uint32_t emg_threshold_weak[4] = {  3,  3, 8,  3 };

/* ------- Jiang ------- */

//#ifdef FAST
//uint32_t emg_max[4] = {  40,  40, 40,  30 };
//uint32_t emg_threshold_high[4]  = {  20,  25,  20,  20 };
//uint32_t emg_threshold_low[4]   = {  15,  18,  15,  15 };
//uint32_t emg_threshold_weak[4]  = {  10,  10,  10,  10 };
//#endif

/* ------- Xiong ------- */

//#ifdef FAST
//uint32_t emg_max[4] = {  40,  40, 40,  30 };
//uint32_t emg_threshold_high[4]  = {  25,  20,  16,  30 };
//uint32_t emg_threshold_low[4]   = {  10,  10,  10,  10 };
//uint32_t emg_threshold_weak[4]  = {  10,  10,  10,  10 };
//#endif
#ifdef LEFT
uint32_t emg_max[4] = {  40,  40, 40,  30 };
uint32_t emg_threshold_high[4]  = {  25,  20,  16,  30 };
uint32_t emg_threshold_low[4]   = {  10,  10,  10,  10 };
uint32_t emg_threshold_weak[4]  = {  10,  10,  10,  10 };
#endif

/* ----------- MOTOR_PARAMETERS ----------- */

// MOTOR_POSITION & SPEED & CURRENT
// 小左手
#ifdef LEFT
#define EMG_WEAK_TIME (30)

uint16_t motor_current_threshold[4] = { 280, 280, 280, 280 };
int16_t motor_max_current[4] = { -235, -235, -235, -235 };
int16_t motor_min_current[4] = { -200, -200, -200, -200 };

////SLOW
//int16_t motor_zero_position[4] = { -100, -100, -50, -20 };  
//int16_t motor_max_position[4] = { -5700, -5700, -350, -240 }; 
//int16_t motor_max_speed[4] = { -400, -400, -50, -20 };  //{ -800, -800, 30, -10 }
//int16_t motor_min_speed[4] = { -300, -300, -30, -20 };

//FAST
float linear_p[4]={0.02,0.015,0.1,0.1};
int16_t motor_zero_position[4] = { -50, -50, -10, -10 };  
int16_t motor_max_position[4] = { -1800, -1800, -300, -150 }; 
int16_t motor_position_error[4] = {20,20,20,20};
int16_t motor_max_speed[4] = { -150, -150, -40, -20 };  // { -200, -200, 50, 15 }
int16_t motor_min_speed[4] = {  -60,  -60, -10, -10 };
#endif


// 小右手
#ifdef RIGHT
#define EMG_WEAK_TIME (20)
uint8_t motor_current_threshold[4] = { 200, 200, 200, 200 };
int16_t motor_max_current[4] = { -200, -200, 250, 250 };
int16_t motor_min_current[4] = { -180, -180, 200, 200 };

int16_t motor_zero_position[4] = { -100, -100, 50, 20 };  
int16_t motor_max_position[4] = { -6200, -5000, 350, 300 }; 
int16_t motor_max_speed[4] = { -600, -600, 50, 30 }; //{ -800, -800, 50, 25 } // 驱动器速度pid有问题，感觉kp过大，多次运动后速度变化会好一些
int16_t motor_min_speed[4] = { -300, -300, 15, 15 };
#endif


// 小快手
#ifdef FAST
#define EMG_WEAK_TIME (50) //150
int16_t motor_current_threshold[4] = { 600, 1500, 1100, 800 };//大手{ 1500, 1500, 800, 300 };
//int16_t motor_max_current[4] = { -240, -240, 200, 200 };
//int16_t motor_min_current[4] = { -200, -200, 180, 150 };
int16_t motor_max_current[4] = { -1500, -1300, -350, 200 };//大手{ -1500, -1500, 800, 300 }
int16_t motor_min_current[4] = { -200, -200, -200, 200 }; //{ -100, -100, 100, 100 }  { -200, -200, 200, 200 }

//int16_t motor_zero_position[4] = { -10, -10, 10, 10 };  
int16_t motor_zero_position[4] = { -30, -30, -50, 10 };  //{ -100, -100, 20, 20 };
int16_t motor_max_position[4] = { -2000, -2000, -800, 160 };  //大手{ -2000, -2000, 800, 180 };
int16_t motor_position_error[4] = {20,20,20,30};//大手{20,20,20,20};
//int16_t motor_max_position[4] = { -1000, -1000, 200, 150 }; 
//int16_t motor_max_speed[4] = { -50, -50, 10, 10 };  // { -200, -200, 50, 15 }
//int16_t motor_min_speed[4] = {  -50,  -50, 10, 10 };
//int16_t motor_max_position[4] = { -1800, -1800, 300, 150 }; 
float linear_p[4]={0.02,0.015,0.1,0.1};
//int16_t motor_max_speed[4] = { -500, -500, 150, 30 } ;  //  
//int16_t motor_min_speed[4] = { -450, -450, 100, 20 }; // 
int16_t motor_max_speed[4] = { -150, -150, -50, 20 } ; //大手{ -300, -300, 70, 30 } ;  //  { -140, -130, 50, 15 }     { -200, -200, 50, 20 }
int16_t motor_min_speed[4] = { -150, -150, -20, 5 };//{ -300, -300, 50, 20 }; // {  -110,  -100, 30, 10 }  { -30, -30, 10, 5 }
#endif

#ifdef FASTLEFT
#define EMG_WEAK_TIME (50) //150
int16_t motor_current_threshold[4] = { 1350, 1350, 1000, 800 };//大手{ 1500, 1500, 800, 300 };
//int16_t motor_max_current[4] = { -240, -240, 200, 200 };
//int16_t motor_min_current[4] = { -200, -200, 180, 150 };
int16_t motor_max_current[4] = { -1500, -1500, -300, -200 };//大手{ -1500, -1500, 800, 300 }
int16_t motor_min_current[4] = { -200, -200, -200, -200 }; //{ -100, -100, 100, 100 }  { -200, -200, 200, 200 }

//int16_t motor_zero_position[4] = { -10, -10, 10, 10 };  
int16_t motor_zero_position[4] = { -50, -50, -20, -20 };  //{ -100, -100, 20, 20 };
int16_t motor_max_position[4] = { -14000, -14000, -280, -130 };  //大手{ -2000, -2000, 800, 180 };
int16_t motor_position_error[4] = {20,20,20,20};//大手{20,20,20,20};
//int16_t motor_max_position[4] = { -1000, -1000, 200, 150 }; 
//int16_t motor_max_speed[4] = { -50, -50, 10, 10 };  // { -200, -200, 50, 15 }
//int16_t motor_min_speed[4] = {  -50,  -50, 10, 10 };
//int16_t motor_max_position[4] = { -1800, -1800, 300, 150 }; 
float linear_p[4]={0.02,0.015,0.1,0.1};
//int16_t motor_max_speed[4] = { -500, -500, 150, 30 } ;  //  
//int16_t motor_min_speed[4] = { -450, -450, 100, 20 }; // 
int16_t motor_max_speed[4] = { -45, -45, -50, -20 } ; //大手{ -300, -300, 70, 30 } ;  //  { -140, -130, 50, 15 }     { -200, -200, 50, 20 }
int16_t motor_min_speed[4] = { -15, -15, -20, -5 };//{ -300, -300, 50, 20 }; // {  -110,  -100, 30, 10 }  { -30, -30, 10, 5 }
#endif

//// 小快手 1741
//#ifdef FAST
//#define EMG_WEAK_TIME (50) //1500
//int16_t motor_current_threshold[4] = { 280, 280, 280, 280 };
//int16_t motor_max_current[4] = { -230, -230, 230, 230 };
//int16_t motor_min_current[4] = { -200, -200, 200, 200 }; //{ -100, -100, 100, 100 }  { -200, -200, 200, 200 }

//int16_t motor_zero_position[4] = { -100, -100, 20, 10 };  
//int16_t motor_max_position[4] = { -1700, -1300, 300, 160 }; 
//float linear_p[4]={0.02,0.015,0.1,0.1};
//int16_t motor_max_speed[4] = { -200, -200, 70, 35 } ;  //  { -140, -130, 50, 15 }     { -200, -200, 50, 20 }
//int16_t motor_min_speed[4] = { -150, -150, 50, 20 }; // {  -110,  -100, 30, 10 }  { -30, -30, 10, 5 }
//#endif

// ***************************抓鱼
//#ifdef LEFT
//#define EMG_WEAK_TIME (30)
//uint16_t motor_current_threshold[4] = { 280, 280, 280, 280 };
//int16_t motor_max_current[4] = { -235, -235, -235, -235 };
//int16_t motor_min_current[4] = { -200, -200, -200, -200 };

////SLOW
////int16_t motor_zero_position[4] = { -100, -100, -50, -20 };  
////int16_t motor_max_position[4] = { -5700, -5700, -350, -240 }; 
////int16_t motor_max_speed[4] = { -400, -400, -50, -20 };  //{ -800, -800, 30, -10 }
////int16_t motor_min_speed[4] = { -300, -300, -30, -20 };

//////FAST
//float linear_p[4]={0.02,0.015,0.1,0.1};
//int16_t motor_zero_position[4] = { -50, -50, -10, -10 };  
//int16_t motor_max_position[4] = { -1800, -1800, -300, -150 }; 
//int16_t motor_max_speed[4] = { -250, -250, -40, -15 };  // { -200, -200, 50, 15 }
//int16_t motor_min_speed[4] = {  -60,  -60, -10, -10 };
//#endif

//#ifdef FAST
//#define EMG_WEAK_TIME (50) //150
//int16_t motor_current_threshold[4] = { 280, 280, 280, 280 };
////int16_t motor_max_current[4] = { -240, -240, 200, 200 };
////int16_t motor_min_current[4] = { -200, -200, 180, 150 };
//int16_t motor_max_current[4] = { -240, -240, 240, 240 };
//int16_t motor_min_current[4] = { -240, -200, 240, 240 };

////int16_t motor_zero_position[4] = { -10, -10, 10, 10 };  
//int16_t motor_zero_position[4] = { -100, -100, 10, 10 };  
//int16_t motor_max_position[4] = { -1800, -1800, 300, 150}; 
////int16_t motor_max_position[4] = { -1000, -1000, 200, 150 }; 
////int16_t motor_max_speed[4] = { -50, -50, 10, 10 };  // { -200, -200, 50, 15 }
////int16_t motor_min_speed[4] = {  -50,  -50, 10, 10 };
////int16_t motor_max_position[4] = { -1800, -1800, 300, 150 }; 
//float linear_p[4]={0.02,0.015,0.1,0.1};
//int16_t motor_max_speed[4] = { -80, -50, 50, 25 };  // { -200, -200, 50, 15 }
//int16_t motor_min_speed[4] = {  -100,  -100, 30, 15 };
//#endif


//int16_t motor_zero_position[4] = { -100, -100, 30, 20 };   //  {-300, -300, -300, 50 } 大右手
//int16_t motor_max_position[4] = { -5700, -5700, 400, -240 };  // MAX { -7500, -7500, -370, 250 } 大右手
//                                                             // MAX { -5700, -5700, 650, 300 } 小右手 测试极限 { -5923, -5776, 700, 334 }
//		                                                     // MAX { -6000, -6000, 400, -240} 小左手 测试极限 { -6490, -6290, 551, -256 }
//int16_t motor_max_speed[4] = { -100, -100, 50, -35 };  // MAX { -400, -400, -50, 50 } 大右手
//	                                                     // { -400, -400, 50, 50 }小右手 
                                                       // {-100, -100, 50, -35 }小左手

// FOR PID TEST
// FORWARD USE MAX;  BACKWARD USE MIN
//#ifdef PID_TEST
//#define EMG_WEAK_TIME (50) //150
//int16_t motor_current_threshold[4] = { 280, 280, 280, 280 };
////int16_t motor_max_current[4] = { -240, -240, 200, 200 };
////int16_t motor_min_current[4] = { -200, -200, 180, 150 };
//int16_t motor_max_current[4] = { -230, -150, 230, 150 };
//int16_t motor_min_current[4] = { -100, -30, 100, 50 };

////int16_t motor_zero_position[4] = { -10, -10, 10, 10 };  
//int16_t motor_zero_position[4] = { -500, -50, 50, 10 };  
//int16_t motor_max_position[4] = { -1500, -1000, 300, 150 }; 
////int16_t motor_max_position[4] = { -1000, -1000, 200, 150 }; 
////int16_t motor_max_speed[4] = { -50, -50, 10, 10 };  // { -200, -200, 50, 15 }
////int16_t motor_min_speed[4] = {  -50,  -50, 10, 10 };
////int16_t motor_max_position[4] = { -1800, -1800, 300, 150 }; 
//int16_t motor_max_speed[4] = { -200, -150, 40, 20 };  // { -200, -200, 50, 15 }
//int16_t motor_min_speed[4] = { -100,  -50, 10, 5 };
//#endif

#endif /* __CONFIG_H__ */
