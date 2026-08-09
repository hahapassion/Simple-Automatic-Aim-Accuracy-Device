#ifndef	__MOTOR_H__
#define __MOTOR_H__

#include "ti_msp_dl_config.h"

void Motor_speed(int16_t left,int16_t right);
void Motor_up(int32_t up);
void Motor_down(int32_t down);

uint16_t Motor_up_du(int8_t up);


#endif