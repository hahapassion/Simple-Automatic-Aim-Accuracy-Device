#ifndef _INCREPID_H
#define _INCREPID_H
#include <stdio.h>
#include <stdlib.h>
#include "ti_msp_dl_config.h"


typedef struct 
{
	float _p2;
	float _i2;
	float _d2;
	float _Error2;
	float _LastError2;
	float lastlastError2;
	float result2;
}You_PID;

typedef struct 
{
	float _p1;
	float _i1;
	float _d1;
	float _Error1;
	float _LastError1;
	float lastlastError1;
	float result1;
}Zuo_PID;

void increment_PID(float Lspeed, float Rspeed);
// 新增函数声明
void up_position_PID(float target_position, float current_position);
void down_position_PID(float target_position, float current_position);

#endif
