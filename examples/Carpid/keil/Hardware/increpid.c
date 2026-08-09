#include "increpid.h"
#include <stdio.h>
#include <stdlib.h>
#include "motor.h"
You_PID Right_pid = {0, 0, 0, 0, 0, 0, 0};
Zuo_PID Left_pid = {0, 0, 0, 0, 0, 0, 0};
extern volatile int Left_Speed, Right_Speed;

float kp = 0.275f;
float ki = 0.82f;
float kd = 0.036f;

float kp1 = 0.265f;
float ki1 = 0.82f;
float kd1 = 0.036f;

/*
Lspeed   左目标速度
Rspeed   右目-标速度
lastlastError   上上次误差
LastError   上次误差
Error    误差
result   结果
*/
void increment_PID(float Lspeed, float Rspeed)
{
	Left_pid._Error1 = (Lspeed - Left_Speed);
	Left_pid._p1 = (Left_pid._Error1 - Left_pid._LastError1);
	Left_pid._i1 = Left_pid._Error1;
	Left_pid._d1 = Left_pid._Error1 - 2 * Left_pid._LastError1 + Left_pid.lastlastError1;
	Left_pid.result1 += Left_pid._p1 * kp + Left_pid._i1 * ki + Left_pid._d1 * kd;
	Left_pid.lastlastError1 = Left_pid._LastError1;
	Left_pid._LastError1 = Left_pid._Error1;
	if(Left_pid.result1>400) Left_pid.result1=400;
	if(Left_pid.result1<-400) Left_pid.result1=-400;
	
	Right_pid._Error2 = (Rspeed - Right_Speed);
	Right_pid._p2 = (Right_pid._Error2 - Right_pid._LastError2);
	Right_pid._i2 = Right_pid._Error2;
	Right_pid._d2 = Right_pid._Error2 - 2 * Right_pid._LastError2 + Right_pid.lastlastError2; // 等于这次误差减去两倍上次误差加上上上次误差
	Right_pid.result2 += Right_pid._p2 * kp1 + Right_pid._i2 * ki1 + Right_pid._d2 * kd1;
	Right_pid.lastlastError2 = Right_pid._LastError2;
	Right_pid._LastError2 = Right_pid._Error2;
	if(Right_pid.result2>400) Right_pid.result2=400;
	if(Right_pid.result2<-400) Right_pid.result2=-400;

	Motor_speed(Left_pid.result1, Right_pid.result2);
}

// 新增上下电机的PID结构体和参数
typedef struct {
    float Error;
    float LastError;
    float SumError;
    float result;
} Position_PID;

Position_PID Up_pid = {0, 0, 0, 0};
Position_PID Down_pid = {0, 0, 0, 0};

// 上电机PID参数
float up_kp = 0.3f;
float up_ki = 0.1f;
float up_kd = 0.05f;

// 下电机PID参数
float down_kp = 0.3f;
float down_ki = 0.1f;
float down_kd = 0.05f;

// 上电机位置式PID控制函数
void up_position_PID(float target_position, float current_position)
{
    Up_pid.Error = target_position - current_position;
    Up_pid.SumError += Up_pid.Error;
    
    // 积分限幅，防止积分饱和
    if(Up_pid.SumError > 1000) Up_pid.SumError = 1000;
    if(Up_pid.SumError < -1000) Up_pid.SumError = -1000;
    
    Up_pid.result = up_kp * Up_pid.Error + 
                    up_ki * Up_pid.SumError + 
                    up_kd * (Up_pid.Error - Up_pid.LastError);
    
    Up_pid.LastError = Up_pid.Error;
    
    // 输出限幅
    if(Up_pid.result > 1000) Up_pid.result = 1000;
    if(Up_pid.result < -1000) Up_pid.result = -1000;
    
    Motor_up((int32_t)Up_pid.result);
}

// 下电机位置式PID控制函数
void down_position_PID(float target_position, float current_position)
{
    Down_pid.Error = target_position - current_position;
    Down_pid.SumError += Down_pid.Error;
    
    // 积分限幅，防止积分饱和
    if(Down_pid.SumError > 1000) Down_pid.SumError = 1000;
    if(Down_pid.SumError < -1000) Down_pid.SumError = -1000;
    
    Down_pid.result = down_kp * Down_pid.Error + 
                      down_ki * Down_pid.SumError + 
                      down_kd * (Down_pid.Error - Down_pid.LastError);
    
    Down_pid.LastError = Down_pid.Error;
    
    // 输出限幅
    if(Down_pid.result > 1000) Down_pid.result = 1000;
    if(Down_pid.result < -1000) Down_pid.result = -1000;
    
    Motor_down((int32_t)Down_pid.result);
}

