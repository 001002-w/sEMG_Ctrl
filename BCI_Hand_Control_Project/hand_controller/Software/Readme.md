# 核心控制软件部分

![Controller_Software_Ver](https://img.shields.io/badge/Controller_Software_Ver-1.0-lightgray.svg)



暂时未改通信协议,速度模式和位置模式公用通信中定义的位置数值的数据段,在`usart.c`中为做出特定修改,在状态机中速度模式会copy数值到`motor.position`.



## 核心控制逻辑修改记录

### 肌电

未除去直流偏置

采用滑动平均滤波

~~提取包络~~

### 控制逻辑

#### 状态对应控制模式

**FORWAD**

速度模式：速度值$\propto$肌电信号

**BACK**

速度模式--设定最大速度返回

**HALT**

**目前为：**电流=0

位置保持：只可设定一次，速度转位置控制存在延迟，多次设定目标位置会存在抖动

速度模式：#TODO 复位时会使得电流持续在一个很大的范围内

电流模式：保持时如果接触到物体没发保证接触力。

**CURRENT**

电流模式：电流值$\propto$肌电信号



#### 状态机备份

如果返回采用电流模式会反向拉出很多所以需要采用下述新的方法判断位置.

```c
void UpdateMotorStatus(int  channel_index)
{
	switch(motor[channel_index].state)
	{
	case BACK:
		//电机位于初始位置则 变为HALT状态
//		if( neg(motor_zero_position[channel_index]) * 
//		   (motor_zero_position[channel_index] - motor[channel_index].cur_position)
//		   >-POSITION_ERROR) {
		if (abs(motor[channel_index].cur_position - motor_zero_position[channel_index]) < POSITION_ERROR) {
			
			motor[channel_index].state = HALT;
			break;
		}

		//肌电信号大于上阈值 变为FORWARD状态
		if(EMG[channel_index] > emg_threshold_high[channel_index]) {

			motor[channel_index].state = FORWARD;
			break;
		}
		break;
	case HALT:
		//肌电信号大于上阈值 变为FORWARD状态
		if(( neg(motor_max_position[channel_index]) * 
			(motor_max_position[channel_index] - motor[channel_index].cur_position) 
			>POSITION_ERROR ) &&
			 EMG[channel_index] > emg_threshold_high[channel_index]) {

			motor[channel_index].state = FORWARD;
			break;
		}

		//电机位于非初始位置,且肌电信号小于弱阈值 变为BACK状态
//		if( neg(motor_zero_position[channel_index]) * 
//		   (motor_zero_position[channel_index] - motor[channel_index].cur_position)
//		   < -POSITION_ERROR &&
//		   (EMG_weak_count[channel_index] > EMG_WEAK_TIME)) {
		if( abs(motor[channel_index].cur_position - motor_zero_position[channel_index]) > POSITION_ERROR &&
		   (EMG_weak_count[channel_index] > EMG_WEAK_TIME)) {

			motor[channel_index].state = BACK;
			break;
		}
		break;
	case FORWARD:
		//电机电流大于电流阈值进入,(这里可以用电流平均值进行判断,需根据协议来看拿到的电机数据是什么)
		if(abs(motor[channel_index].cur_current) > motor_current_threshold[channel_index]) {
			
			motor[channel_index].state = CURRENT;
			break;
		} else {
			//此时电机电流小于电流阈值
			//肌电信号大于弱阈值且小于等于下阈值时 变为HALT状态
			if(EMG[channel_index] > emg_threshold_weak[channel_index] &&
			        EMG[channel_index] <= emg_threshold_low[channel_index]) {

				motor[channel_index].state = HALT;
				break;
			}
			//肌电信号小于弱阈值时 变为BACK状态
//			if(  neg(motor_zero_position[channel_index]) * 
//				(motor_zero_position[channel_index] - motor[channel_index].cur_position)
//				< -POSITION_ERROR &&
//				(EMG_weak_count[channel_index] > EMG_WEAK_TIME)) {
			if( abs(motor[channel_index].cur_position - motor_zero_position[channel_index]) > POSITION_ERROR &&
				(EMG_weak_count[channel_index] > EMG_WEAK_TIME)) {

				motor[channel_index].state = BACK;
				break;
			}
			//电机位置超过最大位置限制
			if ( neg(motor_max_position[channel_index]) * 
			    (motor_max_position[channel_index] - motor[channel_index].cur_position) 
			    <POSITION_ERROR ) {
				motor[channel_index].state = HALT;
				break;
			}
		}
		break;
	case CURRENT:
		//肌电信号大于弱阈值且小于等于下阈值时 变为HALT状态
		if(EMG[channel_index] > emg_threshold_weak[channel_index] &&
		        EMG[channel_index] <= emg_threshold_low[channel_index]) {

			motor[channel_index].state = HALT;
			break;
		}

		//肌电信号小于弱阈值的时候 变为BACK状态
		if(EMG_weak_count[channel_index] > EMG_WEAK_TIME) {

			motor[channel_index].state = BACK;
			break;
		}

		break;
	}
}

```



