#include "board.h"
#include "stdio.h"
#include "Motor.h"

void Motor_speed(int16_t left,int16_t right)
{
	if(left>=0)
	{
		// 设置GPIOA的Pin_8为高电平，用于控制左轮
		DL_GPIO_setPins(Motor_PORT,Motor_Left_AIN1_PIN);
		// 设置GPIOA的Pin_22为低电平，用于控制左轮
		DL_GPIO_clearPins(Motor_PORT, Motor_Left_AIN2_PIN);
		// 设置TIM2定时器的比较值3为left，用于控制左轮的转速
		DL_TimerG_setCaptureCompareValue(PWM_Left_INST,left,GPIO_PWM_Left_C0_IDX);
	}
	if(left<0)
	{
		// 设置GPIOA的Pin_8为高电平，用于控制左轮
		DL_GPIO_clearPins(Motor_PORT,Motor_Left_AIN1_PIN);
		// 设置GPIOA的Pin_22为低电平，用于控制左轮
		DL_GPIO_setPins(Motor_PORT, Motor_Left_AIN2_PIN);
		
		// 设置TIM2定时器的比较值3为left，用于控制左轮的转速
		DL_TimerG_setCaptureCompareValue(PWM_Left_INST,-left,GPIO_PWM_Left_C0_IDX);
	}

	if(right>=0)
	{
		// 设置GPIOA的Pin_15为高电平，用于控制左轮
		DL_GPIO_setPins(Motor_PORT,Motor_Right_BIN1_PIN);
		// 设置GPIOA的Pin_18为低电平，用于控制左轮
		DL_GPIO_clearPins(Motor_PORT, Motor_Right_BIN2_PIN);
		// 设置TIM2定时器的比较值3为left，用于控制左轮的转速
		DL_TimerG_setCaptureCompareValue(PWM_Right_INST,right,GPIO_PWM_Right_C0_IDX);
	}
	if(right<0)
	{
		// 设置GPIOA的Pin_15为高电平，用于控制左轮
		DL_GPIO_clearPins(Motor_PORT,Motor_Right_BIN1_PIN);
		// 设置GPIOA的Pin_18为低电平，用于控制左轮
		DL_GPIO_setPins(Motor_PORT, Motor_Right_BIN2_PIN);
		// 设置TIM2定时器的比较值3为left，用于控制左轮的转速
		DL_TimerG_setCaptureCompareValue(PWM_Right_INST,-right,GPIO_PWM_Right_C0_IDX);
	}
}

void Motor_up(int32_t up)
{
	if(up>=0)
	{
		DL_GPIO_clearPins(DIR_PORT,DIR_A_PIN);
		DL_TimerA_setLoadValue(PWM_up_INST, up); // 3. 设置PWM周期，决定转速
		// 设置TIM2定时器的比较值3为left，用于控制左轮的转速
		DL_TimerG_setCaptureCompareValue(PWM_up_INST,up/2,GPIO_PWM_up_C1_IDX);
	}
	if(up<0)
	  {
		DL_GPIO_setPins(DIR_PORT,DIR_A_PIN);
		DL_TimerA_setLoadValue(PWM_up_INST, -up); // 3. 设置PWM周期，决定转速
		// 设置TIM2定时器的比较值3为left，用于控制左轮的转速
		DL_TimerG_setCaptureCompareValue(PWM_up_INST,-up/2,GPIO_PWM_up_C1_IDX);
	}
}
void Motor_down(int32_t down)
{

	if(down>=0)
	{
		DL_GPIO_setPins(DIR_PORT,DIR_B_PIN);
		DL_TimerA_setLoadValue(PWM_down_INST, down); // 3. 设置PWM周期，决定转速
		// 设置TIM2定时器的比较值3为left，用于控制左轮的转速
		DL_TimerG_setCaptureCompareValue(PWM_down_INST,down,GPIO_PWM_down_C0_IDX);
	}
	if(down<0)
	{
		DL_GPIO_clearPins(DIR_PORT,DIR_B_PIN);
		DL_TimerA_setLoadValue(PWM_down_INST, -down); // 3. 设置PWM周期，决定转速
		// 设置TIM2定时器的比较值3为left，用于控制左轮的转速
		DL_TimerG_setCaptureCompareValue(PWM_down_INST,-down/2,GPIO_PWM_down_C0_IDX);
	}
}

uint16_t Motor_up_du(int8_t up)
{
	return (int)(3.61*up);
}

